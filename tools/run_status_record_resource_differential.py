#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_record_resource.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const imageBase = 0x400000;
const keepAlive = [];
const mapBuffer = Memory.alloc(0x3c000);
const records = moduleBase.add(0x49CF68 - imageBase);
const selectedWord = moduleBase.add(0x49CEE4 - imageBase);
const resourceSelection = moduleBase.add(0x48BAEC - imageBase);
let events = [];
let activeSeed = 0;
let activeHandle = 0;

function at(address) {
  return moduleBase.add(address - imageBase);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(value) {
  events.push(value);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const imports = ntHeaders.add(20).add(0x60 + 8);
  for (let descriptor = moduleBase.add(imports.readU32()); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      if (lookup.add(index * 4).readU32() === 0) break;
      iat.add(index * 4).writePointer(
          dll === 'winmm.dll' ? noSound : noMci);
    }
  }
}

function makeReplacement(callback, externalArguments, passEcx, calleeCleans) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  if (passEcx) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + (passEcx ? 1 : 0)) * 4, 0xc9);
  if (calleeCleans && externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (calleeCleans && externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function hashBytes(address, count) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < count; index++)
    hash = Math.imul(hash ^ address.add(index).readU8(), 16777619) >>> 0;
  return hash;
}

function mapOffset(pointer) {
  return pointer.sub(mapBuffer).toUInt32();
}

const resetEntry = new NativeCallback(resource => {
  event('reset');
  resource.writeU32(0);
  return resource;
}, 'pointer', ['pointer'], 'mscdecl');
const openEntry = new NativeCallback((resource, path) => {
  event('open:' + path.readUtf8String());
  resource.writeU32(activeHandle);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const decodeEntry = new NativeCallback((_resource, index, output) => {
  event('decode:' + hex32(index) + ':' + hex32(mapOffset(output)));
  for (let offset = 0; offset < 0xf000; offset++)
    output.add(offset).writeU8(
        (activeSeed + (index & 0xff) + offset) & 0xff);
  return 0xf000;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const closeEntry = new NativeCallback(handle => {
  event('close:' + hex32(handle.readU32()));
  handle.writeU32(0);
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const destroyEntry = new NativeCallback(handle => {
  event('destroy:' + hex32(handle.readU32()));
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const containerEntry = new NativeCallback((_object, offset, first, count) => {
  event('container:' + hex32(offset) + ':' + hex32(first) + ':' +
        hex32(count));
  return mapBuffer;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const copyEntry = new NativeCallback((width, rows, source, destination) => {
  event('copy:' + hex32(width & 0xffff) + ':' + hex32(rows) + ':' +
        hex32(mapOffset(source)) + ':' + hex32(mapOffset(destination)));
  for (let row = 0; row < rows; row++) {
    for (let column = 0; column < (width & 0xffff); column++) {
      destination.add(row * width + column).writeU8(
          source.add(row * width + (width & 0xffff) - column - 1).readU8());
    }
  }
}, 'void', ['uint', 'int', 'pointer', 'pointer'], 'mscdecl');
const addressEntry = new NativeCallback(index => {
  const selected = index & 0xffff;
  event('address:' + hex32(selected));
  return ptr('0x' + hex32(0x50000000 + selected * 0x40));
}, 'pointer', ['uint'], 'mscdecl');
keepAlive.push(resetEntry, openEntry, decodeEntry, closeEntry, destroyEntry,
               containerEntry, copyEntry, addressEntry);

const resetStub = makeReplacement(resetEntry, 0, true, false);
const openStub = makeReplacement(openEntry, 1, true, true);
const decodeStub = makeReplacement(decodeEntry, 2, true, true);
const closeStub = makeReplacement(closeEntry, 0, true, false);
const destroyStub = makeReplacement(destroyEntry, 0, true, false);
const containerStub = makeReplacement(containerEntry, 3, true, true);
let resourceInstalled = false;
let addressInstalled = false;

function installResourceBoundaries() {
  if (resourceInstalled) return;
  Interceptor.replace(at(0x4032B0), resetStub);
  Interceptor.replace(at(0x41FB35), openStub);
  Interceptor.replace(at(0x41FC89), decodeStub);
  Interceptor.replace(at(0x4192C5), closeStub);
  Interceptor.replace(at(0x4032D0), destroyStub);
  Interceptor.replace(at(0x47FA40), containerStub);
  Interceptor.replace(at(0x41EE53), copyEntry);
  resourceInstalled = true;
}

const initializeSlot = new NativeFunction(
    at(0x426C6A), 'void', ['uint', 'uint'], 'mscdecl');
const finishSelection = new NativeFunction(
    at(0x426ABD), 'pointer', [], 'mscdecl');
const checkSelection = new NativeFunction(
    at(0x426AF3), 'uint', [], 'mscdecl');
keepAlive.push(initializeSlot, finishSelection, checkSelection);

function seed(vector) {
  events = [];
  activeSeed = vector.seed & 0xff;
  activeHandle = (0x13572400 | activeSeed) >>> 0;
  selectedWord.writeU16(vector.selected);
  resourceSelection.writeU32(0x12345678);
  for (let offset = 0; offset < 0x3c000; offset++)
    mapBuffer.add(offset).writeU8((activeSeed + offset * 13) & 0xff);
}

function run(vector) {
  seed(vector);
  let result = 0;
  if (vector.function === 0x00426C6A) {
    installResourceBoundaries();
    initializeSlot(vector.type, vector.slot);
  } else if (vector.function === 0x00426ABD) {
    if (!addressInstalled) {
      Interceptor.replace(at(0x426AA8), addressEntry);
      addressInstalled = true;
    }
    result = finishSelection().toUInt32();
  } else if (vector.function === 0x00426AF3) {
    for (let index = 0; index < 0x2000; index++)
      records.add(index).writeU8(0);
    if (vector.type < 0x80)
      records.add(vector.type * 0x40 + 0x28).writeU16(vector.slot);
    result = checkSelection();
  } else {
    throw new Error('unsupported function ' + hex32(vector.function));
  }
  return 'case=' + vector.name + ' result=' + hex32(result) +
      ' global=' + hex32(resourceSelection.readU32()) +
      ' map=' + hex32(hashBytes(mapBuffer, 0x3c000)) +
      ' trace=' + events.join(',');
}

muteNativeAudioImports();
setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    return [{
        'name': row['name'],
        'function': int(row['function'], 0),
        'type': int(row['type'], 0),
        'slot': int(row['slot'], 0),
        'seed': int(row['seed'], 0),
        'selected': int(row['selected'], 0),
    } for row in rows]


def reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in modules['modules']
                if module['file'] == 'Ekd5.exe')


def run_native(vectors, executable, cwd):
    finished = threading.Event()
    result = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                result.extend(payload.get('rows', []))
                finished.set()

    source = FRIDA_SOURCE.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(45):
            raise RuntimeError('status record resource worker timed out')
        if errors:
            raise RuntimeError(errors[0])
        return result
    finally:
        if session is not None:
            session.detach()
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
                break
        if len(cxx_rows) != len(native_rows):
            print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'status-record-resource',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00426C6A', '0x00426ABD', '0x00426AF3'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status record resource traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
