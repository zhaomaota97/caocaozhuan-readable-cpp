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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_state.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';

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

const isVisibleReplacement = new NativeCallback(window => {
  const handle = window.toUInt32() >>> 0;
  let visible = 0;
  if (handle === currentVector.aux1) {
    visible = currentVector.aux1Visible;
  } else if (handle === currentVector.popup) {
    visible = currentVector.popupVisible;
  } else if (handle === currentVector.secondary) {
    visible = currentVector.secondaryVisible;
  }
  events += 'visible:' + hex8(handle) + ':' + hex8(visible) + '/';
  return visible | 0;
}, 'int', ['pointer'], 'stdcall');

const showReplacement = new NativeCallback((window, command) => {
  events += 'show:' + hex8(window.toUInt32()) + ':' +
            hex8(command) + '/';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const sendMessageReplacement = new NativeCallback(
    (window, message, wParam, lParam) => {
      events += 'send:' + hex8(window.toUInt32()) + ':' + hex8(message) +
                ':' + hex8(wParam.toUInt32()) + ':' +
                hex8(lParam.toUInt32()) + '/';
      return ptr(0);
    }, 'pointer', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');

const invalidateRectReplacement = new NativeCallback(
    (window, rectangle, erase) => {
      events += 'inv:' + hex8(window.toUInt32()) + ':' +
                hex8(rectangle.isNull() ? 0 : rectangle.toUInt32()) + ':' +
                hex8(erase >>> 0) + ':' +
                hex8(currentVector.invalidateResult) + '/';
      return currentVector.invalidateResult | 0;
    }, 'int', ['pointer', 'pointer', 'int'], 'stdcall');

const updateWindowReplacement = new NativeCallback(window => {
  events += 'upd:' + hex8(window.toUInt32()) + ':' +
            hex8(currentVector.updateResult) + '/';
  return currentVector.updateResult | 0;
}, 'int', ['pointer'], 'stdcall');

const setParentReplacement = new NativeCallback((child, parent) => {
  events += 'parent:' + hex8(child.toUInt32()) + ':' +
            hex8(parent.toUInt32()) + '/';
  return ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const selectSurfaceReplacement = new NativeCallback(value => {
  events += 'surface:' + hex8(value) + '/';
}, 'void', ['int'], 'mscdecl');

const setSurfaceModeReplacement = new NativeCallback(value => {
  events += 'mode:' + hex8(value) + '/';
}, 'void', ['uint'], 'mscdecl');

const plotPixelReplacement = new NativeCallback((x, y) => {
  events += 'pixel:' + hex8(x) + ':' + hex8(y) + '/';
}, 'void', ['int', 'int'], 'mscdecl');

keepAlive.push(isVisibleReplacement, showReplacement, sendMessageReplacement,
               invalidateRectReplacement, updateWindowReplacement,
               setParentReplacement, selectSurfaceReplacement,
               setSurfaceModeReplacement, plotPixelReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('IsWindowVisible', isVisibleReplacement);
replaceIat('ShowWindow', showReplacement);
replaceIat('SendMessageA', sendMessageReplacement);
replaceIat('InvalidateRect', invalidateRectReplacement);
replaceIat('UpdateWindow', updateWindowReplacement);
replaceIat('SetParent', setParentReplacement);

Interceptor.replace(address(0x47cae3), selectSurfaceReplacement);
Interceptor.replace(address(0x47d1ca), setSurfaceModeReplacement);
Interceptor.replace(address(0x47d3eb), plotPixelReplacement);

const hideAuxiliaryWindows = new NativeFunction(
    address(0x47c0e9), 'void', [], 'mscdecl');
const repaintWindow = new NativeFunction(
    address(0x47257e), 'void', ['pointer'], 'mscdecl');
const reparentWindow = new NativeFunction(
    address(0x47252b), 'void', ['pointer'], 'mscdecl');
keepAlive.push(hideAuxiliaryWindows, repaintWindow, reparentWindow);

function snapshot(vector) {
  currentVector = vector;
  events = '';
  setWord(0x4b5fdc, vector.aux1);
  setWord(0x4b5fd8, vector.popup);
  setWord(0x4b7508, vector.secondary);
  setWord(0x4b6014, vector.repaint1);
  setWord(0x4b6018, vector.repaint2);
  setWord(0x4b6a68, vector.game);
  setWord(0x4b6020, vector.aux1);
  if (vector.function === 0x47c0e9) {
    hideAuxiliaryWindows();
  } else if (vector.function === 0x47257e) {
    repaintWindow(ptr(vector.target));
  } else if (vector.function === 0x47252b) {
    reparentWindow(ptr(vector.target));
  } else {
    throw new Error('unknown window-state function');
  }
  return 'name=' + vector.name + ' function=' + hex8(vector.function) +
      ' target=' + hex8(vector.target) +
      ' aux1=' + hex8(readWord(0x4b5fdc)) +
      ' popup=' + hex8(readWord(0x4b5fd8)) +
      ' secondary=' + hex8(readWord(0x4b7508)) +
      ' repaint1=' + hex8(readWord(0x4b6014)) +
      ' repaint2=' + hex8(readWord(0x4b6018)) +
      ' game=' + hex8(readWord(0x4b6a68)) +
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
                'function': parse_hex(row['function']),
                'target': parse_hex(row['target']),
                'repaint1': parse_hex(row['repaint_4b6014']),
                'repaint2': parse_hex(row['repaint_4b6018']),
                'game': parse_hex(row['game_4b6a68']),
                'aux1': parse_hex(row['aux1']),
                'popup': parse_hex(row['popup']),
                'secondary': parse_hex(row['secondary']),
                'aux1Visible': parse_hex(row['aux1_visible']),
                'popupVisible': parse_hex(row['popup_visible']),
                'secondaryVisible': parse_hex(row['secondary_visible']),
                'invalidateResult': parse_hex(row['invalidate_result']),
                'updateResult': parse_hex(row['update_result']),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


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


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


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

    import_names = ('IsWindowVisible', 'ShowWindow', 'SendMessageA',
                    'InvalidateRect', 'UpdateWindow', 'SetParent')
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
        if not finished.wait(30):
            raise RuntimeError('window state worker produced no snapshot')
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
            'suite': 'window-state',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': sorted(
                '0x%08X' % function
                for function in {vector['function'] for vector in vectors}),
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window state snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
