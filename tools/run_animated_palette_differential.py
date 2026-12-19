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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'animated_palette.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';
let depth = 8;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function hexBytes(pointer, count) {
  let text = '';
  for (let index = 0; index < count; index += 1) {
    text += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return text;
}

function crc32(pointer, count) {
  let crc = 0xffffffff;
  for (let index = 0; index < count; index += 1) {
    crc ^= pointer.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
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

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const selectPaletteReplacement = new NativeCallback(
    (dc, palette, background) => {
      events += 'select:' + hex8(dc.toUInt32()) + ':' +
                hex8(palette.toUInt32()) + ':' + hex8(background) + '/';
      return ptr(0x60000000);
    }, 'pointer', ['pointer', 'pointer', 'int'], 'stdcall');
const realizePaletteReplacement = new NativeCallback((dc) => {
  events += 'realize:' + hex8(dc.toUInt32()) + '/';
  return 1;
}, 'uint', ['pointer'], 'stdcall');
const animatePaletteReplacement = new NativeCallback(
    (palette, first, count, entries) => {
      events += 'animate:' + hex8(palette.toUInt32()) + ':' + hex8(first) +
                ':' + hex8(count) + ':' + hexBytes(entries, count * 4) + '/';
      return 1;
    }, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const setDibReplacement = new NativeCallback(
    (dc, first, count, colors) => {
      events += 'dib:' + hex8(dc.toUInt32()) + ':' + hex8(first) + ':' +
                hex8(count) + ':' + hex8(crc32(colors, count * 4)) + ':' +
                hexBytes(colors, 16) + '/';
      return count | 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const getDcReplacement = new NativeCallback((window) => {
  events += 'getdc:' + hex8(window.toUInt32()) + '/';
  return ptr(0x50000000);
}, 'pointer', ['pointer'], 'stdcall');
const releaseDcReplacement = new NativeCallback((window, dc) => {
  events += 'releasedc:' + hex8(window.toUInt32()) + ':' +
            hex8(dc.toUInt32()) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getDeviceCapsReplacement = new NativeCallback((dc, index) => {
  events += 'caps:' + hex8(dc.toUInt32()) + ':' + hex8(index) + '/';
  return index === 12 ? depth : 0;
}, 'int', ['pointer', 'int'], 'stdcall');
keepAlive.push(selectPaletteReplacement, realizePaletteReplacement,
               animatePaletteReplacement, setDibReplacement,
               getDcReplacement, releaseDcReplacement,
               getDeviceCapsReplacement);

muteNativeAudioImports();
replaceIat('SelectPalette', selectPaletteReplacement);
replaceIat('RealizePalette', realizePaletteReplacement);
replaceIat('AnimatePalette', animatePaletteReplacement);
replaceIat('SetDIBColorTable', setDibReplacement);
replaceIat('GetDC', getDcReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);
replaceIat('GetDeviceCaps', getDeviceCapsReplacement);

const updatePalette = new NativeFunction(
    address(0x47e867), 'void', ['int', 'uint', 'pointer'], 'mscdecl');
keepAlive.push(updatePalette);

function fillPalette(seed) {
  for (let offset = 0; offset < 0x400; offset += 4) {
    setWord(0x4b9548 + offset,
            (seed + offset * 0x01010101 + 0x07060504) >>> 0);
    setWord(0x4b9e10 + offset,
            (seed ^ (offset * 0x001b1b1b) ^ 0xa5a5a5a5) >>> 0);
  }
}

const rows = [];
for (const vector of vectors) {
  events = '';
  depth = vector.depth;
  const wordOffset = vector.selected_index * 4;
  fillPalette(vector.palette_seed);
  setWord(0x4bd044, vector.selected_index);
  setWord(0x4b88b8 + wordOffset, vector.render_mode);
  setWord(0x4ba228 + wordOffset, vector.palette_shift);
  setWord(0x4b9220 + wordOffset, vector.surface_width);
  setWord(0x4b9ae0 + wordOffset, vector.surface_height);
  setWord(0x4b8bdc, 0x21000000);
  setWord(0x4b7db0, vector.legacy_mode);
  setWord(0x4bc028, vector.surface_count);
  setWord(0x4bc02c, vector.block_copy);
  for (let surface = 0; surface < 16; surface += 1) {
    setWord(0x4b9948 + surface * 4, 0x30000000 + surface * 0x01000000);
  }
  const source = Memory.alloc(vector.count * 3);
  for (let index = 0; index < vector.count * 3; index += 1) {
    source.add(index).writeU8(
        (vector.source_seed + index * 29 + 3) & 0xff);
  }
  updatePalette(vector.first | 0, vector.count, source);
  const block = address(0x4b9548);
  const nativeEntries = address(0x4b9e10);
  rows.push('name=' + vector.name + ' events=' + events +
            ' block_crc=' + hex8(crc32(block, 0x400)) +
            ' block_sample=' + hexBytes(block, 64) +
            ' native_crc=' + hex8(crc32(nativeEntries, 0x400)) +
            ' native_sample=' + hexBytes(nativeEntries, 64));
}
send({done: true, rows: rows});
'''


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('differential vector file is empty')
    loaded = []
    for row in rows:
        vector = {'name': row['case']}
        for field in ('selected_index', 'render_mode', 'palette_shift',
                      'first', 'count', 'source_seed', 'legacy_mode',
                      'surface_count', 'depth', 'block_copy', 'palette_seed',
                      'surface_width', 'surface_height'):
            vector[field] = int(row[field], 16)
        loaded.append(vector)
    return loaded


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

    names = ('SelectPalette', 'RealizePalette', 'AnimatePalette',
             'SetDIBColorTable', 'GetDC', 'ReleaseDC', 'GetDeviceCaps')
    iat = {name: find_import_iat(executable, name) for name in names}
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
        if not finished.wait(30):
            raise RuntimeError('animated palette worker produced no snapshot')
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
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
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
            'suite': 'animated-palette',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047E867'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} animated palette snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
