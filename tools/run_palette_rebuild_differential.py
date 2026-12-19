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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'palette_rebuild.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let active = null;
let events = [];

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

function fillPattern(rva, seed, size) {
  for (let offset = 0; offset < size; offset += 1) {
    address(rva + offset).writeU8(
        (seed + offset * 37 + 11) & 0xff);
  }
}

function readHex(rva, size) {
  const bytes = new Uint8Array(address(rva).readByteArray(size));
  return bytesHex(bytes);
}

function bytesHex(bytes) {
  let result = '';
  for (let index = 0; index < bytes.length; index += 1) {
    result += bytes[index].toString(16).padStart(2, '0');
  }
  return result;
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

const getPaletteEntriesReplacement = new NativeCallback(
    (palette, first, count, output) => {
      events.push('p:' + hex8(palette) + ':' + hex8(first) + ':' + hex8(count));
      for (let index = 0; index < count; index += 1) {
        output.add(index * 4).writeU8((index + 1) & 0xff);
        output.add(index * 4 + 1).writeU8((index + 2) & 0xff);
        output.add(index * 4 + 2).writeU8((index + 3) & 0xff);
        output.add(index * 4 + 3).writeU8((index + 4) & 0xff);
      }
      return count >>> 0;
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');

const getSystemPaletteEntriesReplacement = new NativeCallback(
    (deviceContext, first, count, output) => {
      events.push('y:' + hex8(deviceContext) + ':' + hex8(first) + ':' +
                  hex8(count));
      for (let index = 0; index < count; index += 1) {
        output.add(index * 4).writeU8(index & 0xff);
        output.add(index * 4 + 1).writeU8((index + 0x11) & 0xff);
        output.add(index * 4 + 2).writeU8((index + 0x22) & 0xff);
        output.add(index * 4 + 3).writeU8((index + 0x33) & 0xff);
      }
      return count >>> 0;
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');

const getDcReplacement = new NativeCallback(window => {
  const result = (asU32(window) ^ 0x01000000) >>> 0;
  events.push('g:' + hex8(window) + ':' + hex8(result));
  return ptr(result);
}, 'pointer', ['pointer'], 'stdcall');

const releaseDcReplacement = new NativeCallback((window, deviceContext) => {
  events.push('x:' + hex8(window) + ':' + hex8(deviceContext));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const selectPaletteReplacement = new NativeCallback(
    (deviceContext, palette, background) => {
      const result = (asU32(deviceContext) ^ 0x02000000) >>> 0;
      events.push('s:' + hex8(deviceContext) + ':' + hex8(palette) + ':' +
                  hex8(background));
      return ptr(result);
    }, 'pointer', ['pointer', 'pointer', 'int'], 'stdcall');

const realizePaletteReplacement = new NativeCallback(deviceContext => {
  events.push('r:' + hex8(deviceContext));
  return active.realize >>> 0;
}, 'uint32', ['pointer'], 'stdcall');

const createPaletteReplacement = new NativeCallback(palette => {
  const bytes = new Uint8Array(palette.readByteArray(0x404));
  events.push('c:' + bytesHex(bytes));
  return ptr(active.created_palette >>> 0);
}, 'pointer', ['pointer'], 'stdcall');

const getDeviceCapsReplacement = new NativeCallback((deviceContext, index) => {
  events.push('v:' + hex8(deviceContext) + ':' + hex8(index));
  return active.device_caps | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const deleteObjectReplacement = new NativeCallback(object => {
  events.push('z:' + hex8(object));
  return 1;
}, 'int', ['pointer'], 'stdcall');

const setDibReplacement = new NativeCallback(
    (deviceContext, first, count, colors) => {
      const bytes = new Uint8Array(colors.readByteArray(count * 4));
      events.push('d:' + hex8(deviceContext) + ':' + hex8(first) + ':' +
                  hex8(count) + ':' + hex8(crc32(bytes)));
      return count >>> 0;
    }, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');

const invalidateRectReplacement = new NativeCallback(
    (window, rectangle, erase) => {
      events.push('i:' + hex8(window) + ':' + hex8(rectangle) + ':' +
                  hex8(erase));
      return 1;
    }, 'int', ['pointer', 'pointer', 'int'], 'stdcall');

const updateWindowReplacement = new NativeCallback(window => {
  events.push('u:' + hex8(window));
  return 1;
}, 'int', ['pointer'], 'stdcall');

keepAlive.push(
    getPaletteEntriesReplacement, getSystemPaletteEntriesReplacement,
    getDcReplacement, releaseDcReplacement, selectPaletteReplacement,
    realizePaletteReplacement, createPaletteReplacement,
    getDeviceCapsReplacement, deleteObjectReplacement, setDibReplacement,
    invalidateRectReplacement, updateWindowReplacement);

function patchIat(rva, replacement) {
  const target = moduleBase.add(rva);
  Memory.protect(target, Process.pointerSize, 'rw-');
  target.writePointer(replacement);
}

patchIat(__GETPALETTEENTRIES_IAT_RVA__, getPaletteEntriesReplacement);
patchIat(__GETSYSTEMPALETTEENTRIES_IAT_RVA__, getSystemPaletteEntriesReplacement);
patchIat(__GETDC_IAT_RVA__, getDcReplacement);
patchIat(__RELEASEDC_IAT_RVA__, releaseDcReplacement);
patchIat(__SELECTPALETTE_IAT_RVA__, selectPaletteReplacement);
patchIat(__REALIZEPALETTE_IAT_RVA__, realizePaletteReplacement);
patchIat(__CREATEPALETTE_IAT_RVA__, createPaletteReplacement);
patchIat(__GETDEVICECAPS_IAT_RVA__, getDeviceCapsReplacement);
patchIat(__DELETEOBJECT_IAT_RVA__, deleteObjectReplacement);
patchIat(__SETDIBCOLORTABLE_IAT_RVA__, setDibReplacement);
patchIat(__INVALIDATERECT_IAT_RVA__, invalidateRectReplacement);
patchIat(__UPDATEWINDOW_IAT_RVA__, updateWindowReplacement);

const allocateSystemPalette = new NativeFunction(
    address(0x47f445), 'pointer', ['int32', 'int32', 'pointer'], 'mscdecl');
const rebuildBlackReservedPalette = new NativeFunction(
    address(0x47f56c), 'void', [], 'mscdecl');
const rebuildSurfacePalette = new NativeFunction(
    address(0x47c754), 'void', ['int32', 'int32'], 'mscdecl');
const initializeSurfacePalette = new NativeFunction(
    address(0x47cd4f), 'void', [], 'mscdecl');
keepAlive.push(allocateSystemPalette, rebuildBlackReservedPalette,
               rebuildSurfacePalette, initializeSurfacePalette);

function snapshot(vector) {
  active = vector;
  events = [];
  setWord(0x4bd044, active.selected_index);
  setWord(0x4bc028, active.surface_count);
  setWord(0x4b7db0, active.legacy);
  setWord(0x4b8bdc, active.palette);
  setWord(0x4b9948, active.surface_0);
  setWord(0x4b9948 + 4, active.surface_1);
  setWord(0x4bbe80, active.window_0);
  setWord(0x4bbe80 + 4, active.window_1);
  fillPattern(0x4b9548, active.seed, 0x400);
  fillPattern(0x4b9e10, active.seed ^ 0x5a5a5a5a, 0x400);

  let returned = 0;
  if (active.function === 0x47f445) {
    returned = asU32(allocateSystemPalette(
        active.first | 0, active.count | 0, address(0x4b9548)));
  } else if (active.function === 0x47f56c) {
    rebuildBlackReservedPalette();
  } else if (active.function === 0x47c754) {
    rebuildSurfacePalette(active.first | 0, active.count | 0);
  } else if (active.function === 0x47cd4f) {
    initializeSurfacePalette();
  } else {
    throw new Error('unknown vector function: ' + active.name);
  }

  return 'name=' + active.name + ' function=' + hex8(active.function) +
      ' return=' + hex8(returned) + ' palette=' + hex8(readWord(0x4b8bdc)) +
      ' range=' + hex8(readWord(0x4b8bd8)) + ',' + hex8(readWord(0x4b9ad8)) +
      ' legacy=' + hex8(readWord(0x4b7db0)) +
      ' surfaces=' + hex8(readWord(0x4bc028)) +
      ' block=' + readHex(0x4b9548, 0x400) +
      ' entries=' + readHex(0x4b9e10, 0x400) +
      ' events=' + (events.length === 0 ? 'none' : events.join('|'));
}

send({rows: vectors.map(snapshot), done: true});
'''

INTEGER_FIELDS = (
    'function', 'first', 'count', 'device_caps', 'realize',
    'selected_index', 'surface_count', 'legacy', 'palette',
    'created_palette', 'surface_0', 'surface_1', 'window_0', 'window_1',
    'seed',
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
        'GetPaletteEntries', 'GetSystemPaletteEntries', 'GetDC', 'ReleaseDC',
        'SelectPalette', 'RealizePalette', 'CreatePalette', 'GetDeviceCaps',
        'DeleteObject', 'SetDIBColorTable', 'InvalidateRect', 'UpdateWindow',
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
        if not finished.wait(45):
            raise RuntimeError('palette rebuild worker produced no snapshot')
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
            'suite': 'palette-rebuild',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047F445', '0x0047F56C', '0x0047C754',
                          '0x0047CD4F'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} palette rebuild snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
