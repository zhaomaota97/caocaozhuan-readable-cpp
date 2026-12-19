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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'surface_cleanup.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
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

function initialValue(storage, index) {
  return asU32(0x5a5a5a5a + Math.imul(index, 0x01010101) +
               Math.imul(storage, 0x00010001));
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

function patchIat(rva, replacement) {
  const target = moduleBase.add(rva);
  Memory.protect(target, Process.pointerSize, 'rw-');
  target.writePointer(replacement);
}

muteNativeAudioImports();

const selectObjectReplacement = new NativeCallback((deviceContext, object) => {
  events.push('select:' + hex8(deviceContext) + ':' + hex8(object));
  return object;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const deleteObjectReplacement = new NativeCallback(object => {
  events.push('object:' + hex8(object));
  return 1;
}, 'int', ['pointer'], 'stdcall');

const setMapModeReplacement = new NativeCallback((deviceContext, mode) => {
  events.push('setmap:' + hex8(deviceContext) + ':' + hex8(mode));
  return 1;
}, 'int', ['pointer', 'int32'], 'stdcall');

const deleteDcReplacement = new NativeCallback(deviceContext => {
  events.push('dc:' + hex8(deviceContext));
  return 1;
}, 'int', ['pointer'], 'stdcall');

keepAlive.push(selectObjectReplacement, deleteObjectReplacement,
               setMapModeReplacement, deleteDcReplacement);
patchIat(__SELECTOBJECT_IAT_RVA__, selectObjectReplacement);
patchIat(__DELETEOBJECT_IAT_RVA__, deleteObjectReplacement);
patchIat(__SETMAPMODE_IAT_RVA__, setMapModeReplacement);
patchIat(__DELETEDC_IAT_RVA__, deleteDcReplacement);

const releaseSurface = new NativeFunction(
    address(0x47ef1f), 'void', ['uint32'], 'mscdecl');
const destroySurfaces = new NativeFunction(
    address(0x47d107), 'void', [], 'mscdecl');
keepAlive.push(releaseSurface, destroySurfaces);

function wordList(base, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(hex8(readWord(base + index * 4)));
  }
  return values.join(',');
}

function snapshot(vector) {
  events = [];
  setWord(0x4bc028, vector.surface_count);
  for (let index = 0; index < 16; index += 1) {
    setWord(0x4b9948 + index * 4, initialValue(1, index));
    setWord(0x4b78f8 + index * 4, initialValue(2, index));
    setWord(0x4b7750 + index * 4, initialValue(3, index));
  }
  const surfaces = [vector.surface_0, vector.surface_1, vector.surface_2];
  const retained = [vector.retained_0, vector.retained_1, vector.retained_2];
  const objects = [vector.object_0, vector.object_1, vector.object_2];
  for (let index = 0; index < 3; index += 1) {
    setWord(0x4b9948 + index * 4, surfaces[index]);
    setWord(0x4b78f8 + index * 4, retained[index]);
    setWord(0x4b7750 + index * 4, objects[index]);
  }
  setWord(0x4b78e0, vector.main_device_context);
  setWord(0x4ba3bc, vector.main_map_mode);
  setWord(0x4ba218, vector.main_selected_0);
  setWord(0x4b7a88, vector.main_selected_1);
  setWord(0x4b9e00, vector.main_object_0);
  setWord(0x4b9e04, vector.main_object_1);
  setWord(0x4b8bdc, vector.palette);

  if (vector.function === 0x47ef1f) {
    releaseSurface(vector.release_index);
  } else if (vector.function === 0x47d107) {
    destroySurfaces();
  } else {
    throw new Error('unknown vector function: ' + vector.name);
  }

  return 'name=' + vector.name + ' count=' + hex8(readWord(0x4bc028)) +
      ' surfaces=' + wordList(0x4b9948, 16) +
      ' retained=' + wordList(0x4b78f8, 16) +
      ' objects=' + wordList(0x4b7750, 16) +
      ' main=' + hex8(readWord(0x4b78e0)) + ',' +
      hex8(readWord(0x4ba3bc)) + ',' + hex8(readWord(0x4ba218)) + ',' +
      hex8(readWord(0x4b7a88)) + ',' + hex8(readWord(0x4b9e00)) + ',' +
      hex8(readWord(0x4b9e04)) + ' palette=' + hex8(readWord(0x4b8bdc)) +
      ' events=' + (events.length === 0 ? 'none' : events.join('|'));
}

send({rows: vectors.map(snapshot), done: true});
'''

INTEGER_FIELDS = (
    'function', 'surface_count', 'surface_0', 'surface_1', 'surface_2',
    'retained_0', 'retained_1', 'retained_2', 'object_0', 'object_1',
    'object_2', 'main_device_context', 'main_map_mode', 'main_selected_0',
    'main_selected_1', 'main_object_0', 'main_object_1', 'palette',
    'release_index',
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
    for name in ('SelectObject', 'DeleteObject', 'SetMapMode', 'DeleteDC'):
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
            raise RuntimeError('surface cleanup worker produced no snapshot')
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
            'suite': 'surface-cleanup',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047EF1F', '0x0047D107'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} surface cleanup snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
