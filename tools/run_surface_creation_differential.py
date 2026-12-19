#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'surface_creation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';
let bitmapHeader = [];

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
}

function arrayText(values) {
  return values.map(hex8).join(',');
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const getDcReplacement = new NativeCallback((window) => {
  events += 'gdc:' + hex8(window) + '/';
  return ptr(currentVector.dcResult);
}, 'pointer', ['pointer'], 'stdcall');
const getCapsReplacement = new NativeCallback((deviceContext, index) => {
  events += 'caps:' + hex8(deviceContext) + ':' + hex8(index) + '/';
  return 8;
}, 'int', ['pointer', 'int'], 'stdcall');
const releaseDcReplacement = new NativeCallback((window, deviceContext) => {
  events += 'rdc:' + hex8(window) + ':' + hex8(deviceContext) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const createCompatibleDcReplacement = new NativeCallback((source) => {
  events += 'cdc:' + hex8(source) + '/';
  return ptr(currentVector.compatibleResult);
}, 'pointer', ['pointer'], 'stdcall');
const setStretchModeReplacement = new NativeCallback((deviceContext, mode) => {
  events += 'ssbm:' + hex8(deviceContext) + ':' + hex8(mode) + '/';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const createDibSectionReplacement = new NativeCallback(
    (deviceContext, bitmapInfo, usage, bits, section, offset) => {
      events += 'dib:' + hex8(deviceContext) + ':' + hex8(usage) + ':' +
                hex8(section) + ':' + hex8(offset) + '/';
      bitmapHeader = [];
      for (let index = 0; index < 11; index += 1) {
        bitmapHeader.push(bitmapInfo.add(index * 4).readU32() >>> 0);
      }
      if (!bits.isNull()) bits.writePointer(ptr(currentVector.bitsResult));
      return ptr(currentVector.dibResult);
    }, 'pointer',
    ['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall');
const selectObjectReplacement = new NativeCallback((deviceContext, object) => {
  events += 'sel:' + hex8(deviceContext) + ':' + hex8(object) + '/';
  return ptr(currentVector.selectResult);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const deleteDcReplacement = new NativeCallback((deviceContext) => {
  events += 'ddc:' + hex8(deviceContext) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const rebuildSurfacesReplacement = new NativeCallback(() => {
  const result = currentVector.rebuildResult >>> 0;
  events += 'rebuild:' + hex8(result) + '/';
  if (result === 0) setWord(0x4bd044, currentVector.postIndex);
  return result;
}, 'uint', [], 'mscdecl');
const deleteObjectReplacement = new NativeCallback((object) => {
  events += 'del:' + hex8(object) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getObjectBitsReplacement = new NativeCallback((object, output) => {
  events += 'obj:' + hex8(object) + '/';
  if (output.isNull()) return ptr(0);
  output.add(20).writeU32(currentVector.bitsResult >>> 0);
  return ptr(currentVector.bitsResult);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
keepAlive.push(getDcReplacement, getCapsReplacement, releaseDcReplacement,
               createCompatibleDcReplacement, setStretchModeReplacement,
               createDibSectionReplacement, selectObjectReplacement,
               deleteDcReplacement, rebuildSurfacesReplacement,
               deleteObjectReplacement,
               getObjectBitsReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('GetDC', getDcReplacement);
replaceIat('GetDeviceCaps', getCapsReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);
replaceIat('CreateCompatibleDC', createCompatibleDcReplacement);
replaceIat('SetStretchBltMode', setStretchModeReplacement);
replaceIat('CreateDIBSection', createDibSectionReplacement);
replaceIat('SelectObject', selectObjectReplacement);
replaceIat('DeleteDC', deleteDcReplacement);
replaceIat('DeleteObject', deleteObjectReplacement);
Interceptor.replace(address(0x47cb16), rebuildSurfacesReplacement);
Interceptor.attach(address(0x47f3e6), {
  onEnter(args) {
    this.object = args[0];
    events += 'obj:' + hex8(this.object) + '/';
    if (!args[1].isNull()) {
      args[1].add(20).writeU32(currentVector.bitsResult >>> 0);
    }
  },
  onLeave(retval) {
    retval.replace(ptr(currentVector.bitsResult));
  }
});

const createSurface = new NativeFunction(
    address(0x47ee63), 'pointer', ['uint', 'int', 'int'], 'mscdecl');
const resizeSurface = new NativeFunction(
    address(0x47ee0d), 'uint', ['int', 'int'], 'mscdecl');
keepAlive.push(createSurface, resizeSurface);

function readWords(base, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(address(base + index * 4).readU32() >>> 0);
  }
  return values;
}

function snapshot(vector) {
  currentVector = vector;
  events = '';
  bitmapHeader = [];
  for (let index = 0; index < 16; index += 1) {
    const delta = (index * 0x101) >>> 0;
    setWord(0x4b9220 + index * 4, (vector.seed + delta) >>> 0);
    setWord(0x4b9ae0 + index * 4, (vector.seed + 0x1000 + delta) >>> 0);
    setWord(0x4b7750 + index * 4, (vector.seed + 0x2000 + delta) >>> 0);
    setWord(0x4b78f8 + index * 4, (vector.seed + 0x3000 + delta) >>> 0);
    setWord(0x4b8a48 + index * 4, (vector.seed + 0x4000 + delta) >>> 0);
    setWord(0x4ba570 + index * 4, (vector.seed + 0x5000 + delta) >>> 0);
  }
  if (vector.function === 0x0047ee63) {
    const result = createSurface(vector.index, vector.width, vector.height);
    let header = '';
    for (const word of bitmapHeader) header += hex8(word);
    return 'name=' + vector.name + ' result=' + hex8(result.toUInt32()) +
        ' header=' + header +
        ' widths=' + arrayText(readWords(0x4b9220, 16)) +
        ' heights=' + arrayText(readWords(0x4b9ae0, 16)) +
        ' objects=' + arrayText(readWords(0x4b7750, 16)) +
        ' retained=' + arrayText(readWords(0x4b78f8, 16)) +
        ' orientations=' + arrayText(readWords(0x4b8a48, 16)) +
        ' deltas=' + arrayText(readWords(0x4ba570, 16)) +
        ' events=' + events;
  }
  if (vector.function !== 0x0047ee0d) {
    throw new Error('unsupported function: ' + hex8(vector.function));
  }

  setWord(0x4bd044, vector.index);
  setWord(0x4b9220 + vector.index * 4, vector.oldWidth);
  setWord(0x4ba21c, (vector.seed + 0x7000) >>> 0);
  setWord(0x4bc028, 16);
  for (let index = 0; index < 16; index += 1) {
    setWord(0x4b9948 + index * 4, 0);
  }
  setWord(0x4b8bdc, vector.palette);
  const result = resizeSurface(vector.width, vector.height);
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' index=' + hex8(readWord(0x4bd044)) +
      ' widths=' + arrayText(readWords(0x4b9220, 16)) +
      ' heights=' + arrayText(readWords(0x4b9ae0, 16)) +
      ' surfaces=' + arrayText(readWords(0x4b9948, 16)) +
      ' objects=' + arrayText(readWords(0x4b7750, 16)) +
      ' palette=' + hex8(readWord(0x4b8bdc)) +
      ' draw=' + hex8(readWord(0x4ba21c)) +
      ' events=' + events;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def signed32(value):
    return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': parse_hex(row['function']),
                'index': parse_hex(row['index']),
                'width': signed32(parse_hex(row['width'])),
                'height': signed32(parse_hex(row['height'])),
                'dcResult': parse_hex(row['dc_result']),
                'compatibleResult': parse_hex(row['compatible_result']),
                'dibResult': parse_hex(row['dib_result']),
                'selectResult': parse_hex(row['select_result']),
                'bitsResult': parse_hex(row['bits_result']),
                'seed': parse_hex(row['seed']),
                'oldWidth': parse_hex(row['old_width']),
                'rebuildResult': parse_hex(row['rebuild_result']),
                'palette': parse_hex(row['palette']),
                'postIndex': parse_hex(row['post_index']),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY[
            'IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
            finished.set()
            return
        if message.get('type') != 'send':
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif payload.get('done'):
            payloads.append(payload)
            finished.set()

    import_names = (
        'GetDC', 'GetDeviceCaps', 'ReleaseDC', 'CreateCompatibleDC',
        'SetStretchBltMode', 'CreateDIBSection', 'SelectObject', 'DeleteDC',
        'DeleteObject',
    )
    iat = {name: find_import_iat(executable, name) for name in import_names}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(45):
            raise RuntimeError('surface creation worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]['rows']
    finally:
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass
        if session is not None:
            session.detach()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--case')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    command = [str(probe), str(args.vectors.resolve())]
    if args.case:
        command.append(args.case)
    completed = subprocess.run(
        command, check=True, capture_output=True, text=True, encoding='utf-8')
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
            'suite': 'surface-creation',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047EE0D', '0x0047EE63'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} surface-creation snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
