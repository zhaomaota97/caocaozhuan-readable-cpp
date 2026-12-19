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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'renderer_setup.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';
let selectCount = 0;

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

function hexBytes(pointer, size) {
  if (pointer.isNull()) return 'null';
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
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

const createSurfaceReplacement = new NativeCallback((index, width, height) => {
  const result = index === currentVector.failIndex ? 0 :
      (currentVector.seed + 0x1000 + index * 0x100) >>> 0;
  events += 'create:' + hex8(index) + ':' + hex8(width) + ':' +
            hex8(height) + ':' + hex8(result) + '/';
  return ptr(result);
}, 'pointer', ['uint', 'int', 'int'], 'mscdecl');

const initializePaletteReplacement = new NativeCallback(() => {
  const value = (currentVector.seed + 0x9000) >>> 0;
  events += 'palette:' + hex8(value) + '/';
  setWord(0x4b8bdc, value);
}, 'void', [], 'mscdecl');

const createFontReplacement = new NativeCallback(
    (height, width, escapement, orientation, weight, italic, underline,
     strikeOut, characterSet, outputPrecision, clipPrecision, quality,
     pitchAndFamily, faceName) => {
      events += 'font:' + hex8(height) + ':' + hex8(width) + ':' +
                hex8(escapement) + ':' + hex8(orientation) + ':' +
                hex8(weight) + ':' + hex8(italic) + ':' + hex8(underline) +
                ':' + hex8(strikeOut) + ':' + hex8(characterSet) + ':' +
                hex8(outputPrecision) + ':' + hex8(clipPrecision) + ':' +
                hex8(quality) + ':' + hex8(pitchAndFamily) + ':' +
                hexBytes(faceName, 4) + '/';
      return ptr((currentVector.seed + 0xa000) >>> 0);
    }, 'pointer',
    ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'uint', 'uint',
     'uint', 'uint', 'uint', 'uint', 'pointer'], 'stdcall');

const createDibBitmapReplacement = new NativeCallback(
    (deviceContext, bitmapInfoHeader, init, bits, bitmapInfo, usage) => {
      events += 'cdib:' + hex8(deviceContext) + ':' + hex8(init) + ':' +
                hex8(usage) + ':' +
                hex8(bitmapInfoHeader.equals(bitmapInfo) ? 1 : 0) + ':' +
                hexBytes(bitmapInfoHeader, 40) + ':' + hexBytes(bits, 64) +
                '/';
      return ptr((currentVector.seed + 0xb000) >>> 0);
    }, 'pointer',
    ['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall');

const selectObjectReplacement = new NativeCallback((deviceContext, object) => {
  const result = (currentVector.seed + 0xc000 + selectCount * 0x100) >>> 0;
  events += 'sel:' + hex8(deviceContext) + ':' + hex8(object) + ':' +
            hex8(result) + '/';
  selectCount += 1;
  return ptr(result);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const setMapModeReplacement = new NativeCallback((deviceContext, mode) => {
  const result = (currentVector.seed + 0xd000) >>> 0;
  events += 'map:' + hex8(deviceContext) + ':' + hex8(mode) + ':' +
            hex8(result) + '/';
  return result | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const getDcReplacement = new NativeCallback((window) => {
  const result = (currentVector.seed + 0xe000) >>> 0;
  events += 'gdc:' + hex8(window) + ':' + hex8(result) + '/';
  return ptr(result);
}, 'pointer', ['pointer'], 'stdcall');

const createCompatibleDcReplacement = new NativeCallback((source) => {
  const result = (currentVector.seed + 0xf000) >>> 0;
  events += 'cdc:' + hex8(source) + ':' + hex8(result) + '/';
  return ptr(result);
}, 'pointer', ['pointer'], 'stdcall');

const releaseDcReplacement = new NativeCallback((window, deviceContext) => {
  events += 'rdc:' + hex8(window) + ':' + hex8(deviceContext) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getTextMetricsReplacement = new NativeCallback((deviceContext, metrics) => {
  events += 'metrics:' + hex8(deviceContext) + ':buffer/';
  for (let index = 0; index < 0x38; index += 1) {
    metrics.add(index).writeU8(
        (currentVector.seed + index * 0x11 + (index >>> 2)) & 0xff);
  }
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getVersionExReplacement = new NativeCallback((versionInfo) => {
  const size = versionInfo.readU32() >>> 0;
  for (let index = 0; index < 0x94; index += 1) {
    versionInfo.add(index).writeU8(0);
  }
  versionInfo.writeU32(size);
  versionInfo.add(16).writeU32(currentVector.platform);
  events += 'version:' + hex8(size) + ':' +
            hex8(currentVector.platform) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');

const getObjectBitsReplacement = new NativeCallback((object, output) => {
  events += 'obj:' + hex8(object) + ':00000018/';
  if (!output.isNull()) {
    output.add(20).writeU32((currentVector.seed + 0x7000) >>> 0);
  }
  return ptr((currentVector.seed + 0x7000) >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const setDibColorTableReplacement = new NativeCallback(
    (deviceContext, first, count, colors) => {
      events += 'setdib:' + hex8(deviceContext) + ':' + hex8(first) + ':' +
                hex8(count) + ':' + hex8(colors.isNull() ? 0 : 1) + '/';
      return 1;
    }, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');

keepAlive.push(createSurfaceReplacement, initializePaletteReplacement,
               createFontReplacement, createDibBitmapReplacement,
               selectObjectReplacement, setMapModeReplacement,
               getDcReplacement, createCompatibleDcReplacement,
               releaseDcReplacement, getTextMetricsReplacement,
               getVersionExReplacement, getObjectBitsReplacement,
               setDibColorTableReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('GetDC', getDcReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);
replaceIat('CreateCompatibleDC', createCompatibleDcReplacement);
replaceIat('CreateDIBitmap', createDibBitmapReplacement);
replaceIat('CreateFontA', createFontReplacement);
replaceIat('GetTextMetricsA', getTextMetricsReplacement);
replaceIat('GetVersionExA', getVersionExReplacement);
replaceIat('SelectObject', selectObjectReplacement);
replaceIat('SetMapMode', setMapModeReplacement);
Interceptor.replace(address(0x47ee63), createSurfaceReplacement);
Interceptor.replace(address(0x47cd4f), initializePaletteReplacement);
Interceptor.replace(address(0x47f3e6), getObjectBitsReplacement);
Interceptor.replace(address(0x47f402), setDibColorTableReplacement);

const rebuildSurfaces = new NativeFunction(
    address(0x47cb16), 'uint', [], 'mscdecl');
const rebuildSurfacesKeptAlive = rebuildSurfaces;
keepAlive.push(rebuildSurfacesKeptAlive);

function readWords(base, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(readWord(base + index * 4));
  }
  return values;
}

function snapshot(vector) {
  currentVector = vector;
  events = '';
  selectCount = 0;
  for (let index = 0; index < 16; index += 1) {
    const delta = (index * 0x101) >>> 0;
    setWord(0x4b9220 + index * 4, (vector.seed + delta) >>> 0);
    setWord(0x4b9ae0 + index * 4, (vector.seed + 0x1000 + delta) >>> 0);
    setWord(0x4b7750 + index * 4, (vector.seed + 0x2000 + delta) >>> 0);
    setWord(0x4b78f8 + index * 4, (vector.seed + 0x3000 + delta) >>> 0);
    setWord(0x4b9948 + index * 4,
            vector.earlyExit && index === 0 ?
                (vector.seed + 0x4000) >>> 0 : 0);
  }
  setWord(0x4bc028, vector.surfaceCount);
  setWord(0x4bbe80, (vector.seed + 0x5000) >>> 0);
  setWord(0x4b8bdc, (vector.seed + 0x6000) >>> 0);
  setWord(0x4ba21c, (vector.seed + 0x8000) >>> 0);
  setWord(0x4b78e0, (vector.seed + 0x8100) >>> 0);
  setWord(0x4ba3bc, (vector.seed + 0x8200) >>> 0);
  setWord(0x4ba218, (vector.seed + 0x8300) >>> 0);
  setWord(0x4b7a88, (vector.seed + 0x8400) >>> 0);
  setWord(0x4b9e00, (vector.seed + 0x8500) >>> 0);
  setWord(0x4b9e04, (vector.seed + 0x8600) >>> 0);
  setWord(0x4b7db0, (vector.seed + 0x8700) >>> 0);
  setWord(0x4bd044, (vector.seed + 0x8800) >>> 0);
  for (let offset = 0; offset < 0x38; offset += 4) {
    setWord(0x4b7580 + offset, 0);
  }
  for (let offset = 0; offset < 0x38; offset += 4) {
    setWord(0x4bd0e0 + offset, 0);
  }

  const result = rebuildSurfaces() >>> 0;
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' selected=' + hex8(readWord(0x4bd044)) +
      ' count=' + hex8(readWord(0x4bc028)) +
      ' draw=' + hex8(readWord(0x4ba21c)) +
      ' main_dc=' + hex8(readWord(0x4b78e0)) +
      ' map=' + hex8(readWord(0x4ba3bc)) +
      ' sel0=' + hex8(readWord(0x4ba218)) +
      ' sel1=' + hex8(readWord(0x4b7a88)) +
      ' obj0=' + hex8(readWord(0x4b9e00)) +
      ' obj1=' + hex8(readWord(0x4b9e04)) +
      ' palette=' + hex8(readWord(0x4b8bdc)) +
      ' legacy=' + hex8(readWord(0x4b7db0)) +
      ' objects=' + arrayText(readWords(0x4b7750, 16)) +
      ' retained=' + arrayText(readWords(0x4b78f8, 16)) +
      ' surfaces=' + arrayText(readWords(0x4b9948, 16)) +
      ' pre=' + hexBytes(address(0x4b7580), 0x38) +
      ' metrics=' + hexBytes(address(0x4bd0e0), 0x38) +
      ' events=' + events;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'surfaceCount': parse_hex(row['surface_count']),
                'failIndex': parse_hex(row['fail_index']),
                'platform': parse_hex(row['platform']),
                'earlyExit': parse_hex(row['early_exit']) != 0,
                'seed': parse_hex(row['seed']),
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
            errors.append(message.get('stack') or
                          message.get('description', 'native worker failed'))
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
        'GetDC', 'ReleaseDC', 'CreateCompatibleDC', 'CreateDIBitmap',
        'CreateFontA', 'GetTextMetricsA', 'GetVersionExA', 'SelectObject',
        'SetMapMode',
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
            raise RuntimeError('renderer setup worker produced no snapshot')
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
            'suite': 'renderer-setup',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047CB16'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} renderer-setup snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
