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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_proc.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';
let realizeResult = 1;
let invalidateResult = 1;
let defResult = 0xdeadbeef;
let beginDc = 0x70000000;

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

const appBoolCallback = new NativeCallback((value) => {
  events += 'callback-bool:' + hex8(value) + '/';
}, 'void', ['int'], 'mscdecl');
const appNoneCallback = new NativeCallback((ignored) => {
  events += 'callback-none/';
  return 0;
}, 'int', ['int'], 'mscdecl');
const beginPaintReplacement = new NativeCallback((window, paint) => {
  events += 'begin:' + hex8(window.toUInt32()) + '/';
  return ptr(beginDc);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const endPaintReplacement = new NativeCallback((window, paint) => {
  events += 'end:' + hex8(window.toUInt32()) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const defWindowProcReplacement = new NativeCallback(
    (window, message, wparam, lparam) => {
      events += 'def:' + hex8(window.toUInt32()) + ':' + hex8(message) +
                ':' + hex8(wparam) + ':' + hex8(lparam) + '/';
      return defResult;
    }, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const postQuitReplacement = new NativeCallback((exitCode) => {
  events += 'quit:' + hex8(exitCode) + '/';
}, 'void', ['int'], 'stdcall');
const destroyWindowReplacement = new NativeCallback((window) => {
  events += 'destroy:' + hex8(window.toUInt32()) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const exitProcessReplacement = new NativeCallback((exitCode) => {
  events += 'exit:' + hex8(exitCode) + '/';
}, 'void', ['uint'], 'stdcall');
const invalidateReplacement = new NativeCallback((window, rectangle, erase) => {
  events += 'invalidate:' + hex8(window.toUInt32()) + ':' +
            hex8(rectangle.toUInt32()) + ':' + hex8(erase) + '/';
  return invalidateResult | 0;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const selectPaletteReplacement = new NativeCallback(
    (dc, palette, background) => {
      events += 'select:' + hex8(dc.toUInt32()) + ':' +
                hex8(palette.toUInt32()) + ':' + hex8(background) + '/';
      return ptr(0);
    }, 'pointer', ['pointer', 'pointer', 'int'], 'stdcall');
const realizePaletteReplacement = new NativeCallback((dc) => {
  events += 'realize:' + hex8(dc.toUInt32()) + '/';
  return realizeResult;
}, 'uint', ['pointer'], 'stdcall');
const setDibReplacement = new NativeCallback((dc, first, count, colors) => {
  events += 'dib:' + hex8(dc.toUInt32()) + ':' + hex8(first) + ':' +
            hex8(count) + '/';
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
keepAlive.push(appBoolCallback, appNoneCallback, beginPaintReplacement,
               endPaintReplacement, defWindowProcReplacement,
               postQuitReplacement, destroyWindowReplacement,
               exitProcessReplacement, invalidateReplacement,
               selectPaletteReplacement, realizePaletteReplacement,
               setDibReplacement, getDcReplacement, releaseDcReplacement);

muteNativeAudioImports();
replaceIat('BeginPaint', beginPaintReplacement);
replaceIat('EndPaint', endPaintReplacement);
replaceIat('DefWindowProcA', defWindowProcReplacement);
replaceIat('PostQuitMessage', postQuitReplacement);
replaceIat('DestroyWindow', destroyWindowReplacement);
replaceIat('ExitProcess', exitProcessReplacement);
replaceIat('InvalidateRect', invalidateReplacement);
replaceIat('SelectPalette', selectPaletteReplacement);
replaceIat('RealizePalette', realizePaletteReplacement);
replaceIat('SetDIBColorTable', setDibReplacement);
replaceIat('GetDC', getDcReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);

const windowProc = new NativeFunction(
    address(0x47ef5f), 'uint32', ['pointer', 'uint', 'uint', 'pointer'],
    'stdcall');
const terminate = new NativeFunction(
    address(0x47f304), 'void', ['uint'], 'mscdecl');
keepAlive.push(windowProc, terminate);

function clearInput() {
  for (let index = 0; index < 0x20; index += 1) {
    address(0x4ba3c0 + index).writeU8(0);
  }
  setWord(0x4bc01c, 0);
  setWord(0x4bc020, 0);
  setWord(0x4bc024, 0);
  setWord(0x4ba3b8, 0);
}

const rows = [];
for (const vector of vectors) {
  events = '';
  realizeResult = vector.realize_result;
  invalidateResult = vector.invalidate_result;
  defResult = vector.def_result;
  beginDc = vector.begin_dc;
  setWord(0x4bc010, 0);
  setWord(0x4bc014, 0);
  if (vector.callback_value !== 0) {
    const callback = vector.message === 6 ? appBoolCallback : appNoneCallback;
    address(0x4bc010).writePointer(callback);
    address(0x4bc014).writePointer(callback);
  }
  setWord(0x4bc02c, vector.block_copy);
  setWord(0x4bc028, vector.surface_count);
  setWord(0x4b8bdc, vector.palette);
  setWord(0x4b7db0, vector.legacy_mode);
  setWord(0x4b93b4, vector.exit_code);
  setWord(0x4bc030, vector.initial_active);
  setWord(0x4bbe80, vector.surface_window_0);
  setWord(0x4bbe84, vector.surface_window_1);
  setWord(0x4b9220, vector.surface_width);
  setWord(0x4b9224, vector.surface_width);
  setWord(0x4b9ae0, vector.surface_height);
  setWord(0x4b9ae4, vector.surface_height);
  setWord(0x4b9948, vector.surface_dc_0);
  setWord(0x4b994c, vector.surface_dc_1);
  setWord(0x4b8bd8, 3);
  setWord(0x4b9ad8, 4);
  clearInput();

  let result = 0;
  if (vector.operation === 0) {
    result = windowProc(ptr(vector.window), vector.message, vector.wparam,
                        ptr(vector.lparam)) >>> 0;
  } else {
    terminate(vector.exit_code);
  }

  let row = 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events + ' callback=' + (readWord(0x4bc014) !== 0 ? 1 : 0) +
      ' block_copy=' + hex8(readWord(0x4bc02c)) + ':' +
      hex8(readWord(0x4bc030)) + ' active=' + hex8(readWord(0x4bc030)) +
      ' input_state=' + hex8(readWord(0x4ba3b8)) +
      ' input_count=' + hex8(readWord(0x4bc01c)) +
      ' input_read=' + hex8(readWord(0x4bc024));
  for (let index = 0; index < 16; index += 1) {
    row += ' i' + index + '=' +
        hex8(address(0x4ba3c0 + index * 2).readU16());
  }
  row += ' exit=' + hex8(readWord(0x4b93b4));
  rows.push(row);
}
send({done: true, rows: rows});
'''


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    fields = ('operation', 'window', 'message', 'wparam', 'lparam',
              'callback_value', 'block_copy', 'surface_count', 'palette',
              'legacy_mode', 'realize_result', 'invalidate_result',
              'def_result', 'begin_dc', 'surface_window_0',
              'surface_window_1', 'surface_width', 'surface_height',
              'exit_code', 'surface_dc_0', 'surface_dc_1', 'initial_active')
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('window procedure vector file is empty')
    loaded = []
    for row in rows:
        vector = {'name': row['case']}
        for field in fields:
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

    names = ('BeginPaint', 'EndPaint', 'DefWindowProcA', 'PostQuitMessage',
             'DestroyWindow', 'ExitProcess', 'InvalidateRect',
             'SelectPalette', 'RealizePalette', 'SetDIBColorTable', 'GetDC',
             'ReleaseDC')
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
            raise RuntimeError('window procedure worker produced no snapshot')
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
            'suite': 'window-proc',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047EF5F', '0x0047F304'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window procedure snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
