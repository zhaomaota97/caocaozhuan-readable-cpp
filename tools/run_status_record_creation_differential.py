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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_record_creation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const imageBase = 0x400000;
const keepAlive = [];
const records = moduleBase.add(0x49CF68 - imageBase);
const recordEnd = records.add(0x2000);
const states = moduleBase.add(0x49EFB0 - imageBase);
const ages = moduleBase.add(0x498060 - imageBase);
const bases = moduleBase.add(0x49CF30 - imageBase);
const selectedWord = moduleBase.add(0x49CEE4 - imageBase);
const sourceObject = Memory.alloc(4);
let events = [];
let validationResult = 0;
let searchResult = 0;
let choiceX = 0;
let choiceY = 0;
let childResult = 0x80;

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

function replaceWith(address, callback) {
  keepAlive.push(callback);
  Interceptor.replace(at(address), callback);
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
  for (let index = 0; index < count; index++) {
    hash = Math.imul(hash ^ address.add(index).readU8(), 16777619) >>> 0;
  }
  return hash;
}

function recordResult(pointer) {
  const value = pointer.toUInt32();
  const base = records.toUInt32();
  const end = recordEnd.toUInt32();
  if (value === end) return 'end';
  if (value < base || value >= end || (value - base) % 0x40 !== 0) {
    return 'other';
  }
  return 'index:' + hex32((value - base) / 0x40);
}

function seedRecord(index, identifier, active, state) {
  if (index >= 0x80) return;
  const record = records.add(index * 0x40);
  record.add(0x28).writeU16(active);
  record.add(0x3a).writeU16(identifier);
  record.add(0x2e).writeU16(state);
  record.add(0x30).writeU16(state);
}

function seedState(vector) {
  for (let index = 0; index < 0x2000; index++) records.add(index).writeU8(0);
  sourceObject.writeByteArray([0, 0, 0, 0]);
  sourceObject.writeU16(vector.source_word);
  sourceObject.add(2).writeU8(vector.source_type);
  for (let index = 0; index < 15; index++) {
    states.add(index).writeU8(0xff);
    ages.add(index).writeU8((vector.record_age + index) & 0xff);
  }
  if (vector.state_slot < 15) {
    states.add(vector.state_slot).writeU8(vector.state_value & 0xff);
  }
  if (vector.all_active) {
    for (let index = 0; index < 0x80; index++) {
      records.add(index * 0x40 + 0x28).writeU16(0x8000);
    }
  }
  seedRecord(vector.record_index, vector.identifier, vector.record_active,
             vector.record_state);
  seedRecord(vector.existing_index, vector.existing_identifier,
             vector.existing_active, vector.record_state);
  for (let index = 0; index < 0x38; index++) bases.add(index).writeU8(0);
  for (let index = 0; index < 4; index++) {
    const base = vector.bases[index];
    const destination = bases.add(index * 0x0e);
    destination.writeU16(base[0]);
    destination.add(2).writeU16(base[1]);
    destination.add(4).writeU16(base[2]);
  }
  selectedWord.writeU16(vector.selected_word);
  events = [];
  validationResult = vector.validation_result;
  searchResult = vector.search_result;
  choiceX = vector.choice_x;
  choiceY = vector.choice_y;
  childResult = vector.child_result;
}

muteNativeAudioImports();
replaceWith(0x4268CC, new NativeCallback(identifier => {
  event('source:' + hex32(identifier));
  return sourceObject;
}, 'pointer', ['uint'], 'mscdecl'));
replaceWith(0x426C6A, new NativeCallback((type, slot) => {
  event('slot:' + hex32(type) + ':' + hex32(slot));
}, 'void', ['uint', 'uint'], 'mscdecl'));
const containerEntry = new NativeCallback((_object, offset, first, count) => {
  event('container:' + hex32(offset) + ':' + hex32(first) + ':' +
        hex32(count));
  return (0x50000000 + offset) >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(containerEntry);
Interceptor.replace(at(0x47FA40),
                    makeReplacement(containerEntry, 3, true, true));
replaceWith(0x42830A, new NativeCallback((_x, _y, width, height, direction) => {
  event('validate:' + width + ':' + height + ':' + direction);
  return validationResult;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl'));
const searchEntry = new NativeCallback((x, y) => {
  event('search');
  if (searchResult !== 0) {
    x.writeU16(0x1111);
    y.writeU16(0x2222);
  }
  return searchResult;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(searchEntry);
replaceWith(0x428DAB, new NativeCallback((x, y, mode) => {
  event('choose:' + (mode & 0xffff));
  x.writeU16(choiceX);
  y.writeU16(choiceY);
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl'));
replaceWith(0x41E405, new NativeCallback(() => {
  event('restore');
}, 'void', [], 'mscdecl'));
replaceWith(0x426ABD, new NativeCallback(() => {
  event('finish');
}, 'void', [], 'mscdecl'));
const typedEntry = new NativeCallback(
    (a0, a1, a2, a3, a4, a5, a6, a7, a8) => {
      const args = [a0, a1, a2, a3, a4, a5, a6, a7, a8]
          .map(value => hex32(value & 0xffff));
      event('typed:' + args.join(':'));
      return 0;
    }, 'uint', ['uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint',
                'uint', 'uint'], 'mscdecl');
keepAlive.push(typedEntry);

const createRecord = new NativeFunction(
    at(0x426DB2), 'pointer', ['uint', 'uint'], 'mscdecl');
const createFallback = new NativeFunction(
    at(0x428EB0), 'uint',
    ['uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'mscdecl');
const searchPosition = new NativeFunction(
    at(0x429017), 'uint', ['pointer', 'pointer'], 'mscdecl');
const createTyped = new NativeFunction(
    at(0x42909D), 'uint',
    ['uint', 'uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const isNotFour = new NativeFunction(
    at(0x4290FB), 'uint', ['uint'], 'mscdecl');
keepAlive.push(createRecord, createFallback, searchPosition, createTyped,
               isNotFour);
const xBuffer = Memory.alloc(4);
const yBuffer = Memory.alloc(4);
let searchReplacementActive = false;
let typedReplacementActive = false;

function run(vector) {
  if (searchReplacementActive && vector.function !== 0x00428EB0) {
    Interceptor.revert(at(0x429017));
    searchReplacementActive = false;
  }
  if (typedReplacementActive && vector.function !== 0x0042909D) {
    Interceptor.revert(at(0x428EB0));
    typedReplacementActive = false;
  }
  seedState(vector);
  const pre = hashBytes(records, 0x2000);
  xBuffer.writeU16(vector.x);
  yBuffer.writeU16(vector.y);
  let result = 0;
  let returnValue = '';
  if (vector.function === 0x00426DB2) {
    returnValue = recordResult(createRecord(vector.identifier, vector.source_type));
  } else if (vector.function === 0x00428EB0) {
    if (!searchReplacementActive) {
      Interceptor.replace(at(0x429017), searchEntry);
      searchReplacementActive = true;
    }
    result = createFallback(vector.identifier, xBuffer.readU16(),
        yBuffer.readU16(), vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3], vector.arguments[4],
        vector.arguments[5]);
  } else if (vector.function === 0x00429017) {
    result = searchPosition(xBuffer, yBuffer);
  } else if (vector.function === 0x0042909D) {
    if (!typedReplacementActive) {
      Interceptor.replace(at(0x428EB0), typedEntry);
      typedReplacementActive = true;
    }
    result = createTyped(vector.identifier, xBuffer.readU16(),
        yBuffer.readU16(), vector.arguments[0], vector.arguments[1],
        vector.arguments[2]);
  } else if (vector.function === 0x004290FB) {
    result = isNotFour(vector.identifier);
  } else {
    throw new Error('unsupported function ' + hex32(vector.function));
  }
  return 'case=' + vector.name + ' result=' + hex32(result) +
      ' return=' + returnValue + ' pre=' + hex32(pre) +
      ' records=' + hex32(hashBytes(records, 0x2000)) +
      ' state=' + hex32(hashBytes(states, 15)) +
      ' age=' + hex32(hashBytes(ages, 15)) +
      ' bases=' + hex32(hashBytes(bases, 0x38)) +
      ' x=' + hex32(xBuffer.readU16()) +
      ' y=' + hex32(yBuffer.readU16()) +
      ' selected=' + hex32(selectedWord.readU16()) +
      ' trace=' + events.join(',');
}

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
    scalar_fields = ('identifier', 'x', 'y', 'source_word', 'source_type',
                     'selected_word', 'all_active', 'record_index',
                     'record_active', 'record_state', 'record_age',
                     'existing_index', 'existing_active',
                     'existing_identifier', 'child_result', 'choice_x',
                     'choice_y', 'validation_result', 'search_result',
                     'state_slot', 'state_value')
    vectors = []
    for row in rows:
        vector = {'name': row['name'], 'function': int(row['function'], 0)}
        vector.update({field: int(row[field], 0) for field in scalar_fields})
        vector['arguments'] = [int(row['a' + str(index)], 0)
                               for index in range(6)]
        vector['bases'] = [
            [int(row['base' + str(index) + '_marker'], 0),
             int(row['base' + str(index) + '_x'], 0),
             int(row['base' + str(index) + '_y'], 0)]
            for index in range(4)
        ]
        vectors.append(vector)
    return vectors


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
            raise RuntimeError('status record creation worker timed out')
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
            'suite': 'status-record-creation',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00426DB2', '0x00428EB0', '0x00429017',
                          '0x0042909D', '0x004290FB'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status record creation traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
