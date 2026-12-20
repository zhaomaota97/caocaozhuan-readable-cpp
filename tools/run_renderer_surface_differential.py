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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'renderer_surface.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let active = null;
let events = [];
let scratchBits = null;

function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex8(value) {
  return asU32(value).toString(16).padStart(8, '0');
}

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function crc32(bytes) {
  let crc = 0xffffffff;
  for (let index = 0; index < bytes.length; index += 1) {
    crc ^= bytes[index];
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

const getPaletteReplacement = new NativeCallback(
    (palette, first, count, output) => {
      events.push('p:' + hex8(palette) + ':' + hex8(first) + ':' + hex8(count));
      for (let index = 0; index < count; index += 1) {
        output.add(index * 4).writeU8(index & 0xff);
        output.add(index * 4 + 1).writeU8((index + 0x11) & 0xff);
        output.add(index * 4 + 2).writeU8((index + 0x22) & 0xff);
        output.add(index * 4 + 3).writeU8((index + 0x33) & 0xff);
      }
      return count >>> 0;
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');

const getDcReplacement = new NativeCallback(window => {
  const result = (active.window ^ 0x01000000) >>> 0;
  events.push('g:' + hex8(window) + ':' + hex8(result));
  return ptr(result);
}, 'pointer', ['pointer'], 'stdcall');

const releaseDcReplacement = new NativeCallback((window, deviceContext) => {
  events.push('x:' + hex8(window) + ':' + hex8(deviceContext));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const selectPaletteReplacement = new NativeCallback(
    (deviceContext, palette, background) => {
      events.push('s:' + hex8(deviceContext) + ':' + hex8(palette) + ':' +
                  hex8(background));
      return ptr((active.window ^ 0x02000000) >>> 0);
    }, 'pointer', ['pointer', 'pointer', 'int'], 'stdcall');

const realizePaletteReplacement = new NativeCallback(deviceContext => {
  events.push('r:' + hex8(deviceContext));
  return active.realize >>> 0;
}, 'uint32', ['pointer'], 'stdcall');

const setDibReplacement = new NativeCallback(
    (deviceContext, first, count, colors) => {
      const bytes = new Uint8Array(colors.readByteArray(count * 4));
      events.push('d:' + hex8(deviceContext) + ':' + hex8(first) + ':' +
                  hex8(count) + ':' + hex8(crc32(bytes)));
      return count >>> 0;
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');

const bitBltReplacement = new NativeCallback(
    (destination, x, y, width, height, source, sourceX, sourceY, operation) => {
      const sourceText = active.function === 0x41e68f ?
          'bits' : hex8(source);
      events.push('b:' + hex8(destination) + ':' + hex8(x) + ':' + hex8(y) +
                  ':' + hex8(width) + ':' + hex8(height) + ':' + sourceText +
                  ':' + hex8(sourceX) + ':' + hex8(sourceY) + ':' +
                  hex8(operation));
      return 1;
    }, 'int', ['pointer', 'int32', 'int32', 'int32', 'int32', 'pointer',
               'int32', 'int32', 'uint32'], 'stdcall');

const getObjectReplacement = new NativeCallback((_object, size, output) => {
  for (let index = 0; index < 24; index += 1) {
    output.add(index).writeU8(0x5a);
  }
  let bits = active.object_bits >>> 0;
  if (active.function === 0x41e68f) {
    if (scratchBits === null) scratchBits = Memory.alloc(0x10000);
    bits = scratchBits.toUInt32();
  }
  output.add(20).writeU32(bits);
  return size === 24 ? 24 : 0;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');

keepAlive.push(getPaletteReplacement, getDcReplacement, releaseDcReplacement,
               selectPaletteReplacement, realizePaletteReplacement,
               setDibReplacement, bitBltReplacement, getObjectReplacement);

function patchIat(rva, replacement) {
  const target = moduleBase.add(rva);
  Memory.protect(target, Process.pointerSize, 'rw-');
  target.writePointer(replacement);
}

patchIat(__GETPALETTEENTRIES_IAT_RVA__, getPaletteReplacement);
patchIat(__GETDC_IAT_RVA__, getDcReplacement);
patchIat(__RELEASEDC_IAT_RVA__, releaseDcReplacement);
patchIat(__SELECTPALETTE_IAT_RVA__, selectPaletteReplacement);
patchIat(__REALIZEPALETTE_IAT_RVA__, realizePaletteReplacement);
patchIat(__SETDIBCOLORTABLE_IAT_RVA__, setDibReplacement);
patchIat(__BITBLT_IAT_RVA__, bitBltReplacement);
patchIat(__GETOBJECTA_IAT_RVA__, getObjectReplacement);

const addSurfaceRectangle = new NativeFunction(
    address(0x47c883), 'void', ['int32', 'int32', 'int32', 'int32'],
    'mscdecl');
const blendSurfaceRectangle = new NativeFunction(
    address(0x47c966), 'void', ['int32', 'int32', 'int32', 'int32', 'int32'],
    'mscdecl');
const selectSurfaceDrawBase = new NativeFunction(
    address(0x47cae3), 'void', ['int32'], 'mscdecl');
const refreshSelectedSurface = new NativeFunction(
    address(0x41e68f), 'void', [], 'mscdecl');
keepAlive.push(addSurfaceRectangle, blendSurfaceRectangle,
               selectSurfaceDrawBase, refreshSelectedSurface);

function snapshot(vector) {
  active = vector;
  events = [];
  setWord(0x4bd044, active.current_index);
  setWord(0x4bc018, active.update_mode);
  setWord(0x4bc028, active.surface_count);
  setWord(0x4bc02c, active.copy_disabled);
  const offset = active.current_index * 4;
  setWord(0x4b7db0, active.legacy_mode);
  setWord(0x4b7dc8 + offset, active.rectangle_x);
  setWord(0x4b7f58 + offset, active.rectangle_y);
  setWord(0x4b7a90 + offset, active.rectangle_width);
  setWord(0x4b7c20 + offset, active.rectangle_height);
  setWord(0x4b9220 + offset, active.surface_width);
  setWord(0x4b9ae0 + offset, active.surface_height);
  setWord(0x4b9948 + offset, active.source);
  setWord(0x4bbe80 + offset, active.window);
  setWord(0x4b7750 + offset, (active.source ^ 0x66000000) >>> 0);
  setWord(0x4b8bdc, active.palette);
  setWord(0x4ba21c, 0);

  if (active.function === 0x47c883) {
    addSurfaceRectangle(active.x | 0, active.y | 0, active.width | 0,
                        active.height | 0);
  } else if (active.function === 0x47c966) {
    blendSurfaceRectangle(active.current_index | 0, active.x | 0, active.y | 0,
                          active.width | 0, active.height | 0);
  } else if (active.function === 0x47cae3) {
    selectSurfaceDrawBase(active.current_index | 0);
  } else if (active.function === 0x41e68f) {
    refreshSelectedSurface();
  } else {
    throw new Error('unknown vector function: ' + active.name);
  }

  const index = readWord(0x4bd044);
  const resultOffset = index * 4;
  const rectangle = [0x4b7dc8, 0x4b7f58, 0x4b7a90, 0x4b7c20]
      .map(base => hex8(readWord(base + resultOffset))).join(',');
  return 'name=' + active.name + ' index=' + hex8(index) +
      ' update=' + hex8(readWord(0x4bc018)) +
      ' disable=' + hex8(readWord(0x4bc02c)) +
      ' legacy=' + hex8(readWord(0x4b7db0)) +
      ' rect=' + rectangle + ' draw=' +
      (active.function === 0x41e68f ? 'bits' : hex8(readWord(0x4ba21c))) +
      ' events=' + (events.length === 0 ? 'none' : events.join('|'));
}

send({rows: vectors.map(snapshot), done: true});
'''

INTEGER_FIELDS = (
    'function', 'update_mode', 'copy_disabled', 'legacy_mode', 'x', 'y',
    'width', 'height', 'current_index', 'surface_count', 'rectangle_x',
    'rectangle_y', 'rectangle_width', 'rectangle_height', 'surface_width',
    'surface_height', 'source', 'window', 'palette', 'object_bits',
    'realize',
)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            loaded = {'name': row['case']}
            for field in INTEGER_FIELDS:
                loaded[field] = int(row[field], 16)
            rows.append(loaded)
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, cwd):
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

    replacements = {
        '__VECTORS__': json.dumps(vectors, separators=(',', ':')),
    }
    imports = (
        'GetPaletteEntries', 'GetDC', 'ReleaseDC', 'SelectPalette',
        'RealizePalette', 'SetDIBColorTable', 'BitBlt', 'GetObjectA',
    )
    for name in imports:
        replacements['__' + name.upper() + '_IAT_RVA__'] = hex(
            find_import_iat(executable, name))
    source = FRIDA_SOURCE
    for key, value in replacements.items():
        source = source.replace(key, value)
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('renderer surface worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]['rows']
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
    parser.add_argument('--case')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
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
            'suite': 'renderer-surface',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0041E68F', '0x0047C883', '0x0047C966',
                          '0x0047CAE3'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} renderer surface snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
