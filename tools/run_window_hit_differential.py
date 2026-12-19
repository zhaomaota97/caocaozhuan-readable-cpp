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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_hit.tsv'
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

function rectangleText(rectangle) {
  return hex8(rectangle.left) + ':' + hex8(rectangle.top) + ':' +
      hex8(rectangle.right) + ':' + hex8(rectangle.bottom);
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

const getActiveWindowReplacement = new NativeCallback(() => {
  events += 'active:' + hex8(currentVector.game) + '/';
  return ptr(currentVector.game);
}, 'pointer', [], 'stdcall');

const getCursorPositionReplacement = new NativeCallback(point => {
  point.writeS32(currentVector.cursorX | 0);
  point.add(4).writeS32(currentVector.cursorY | 0);
  events += 'cursor:' + hex8(currentVector.cursorX) + ':' +
            hex8(currentVector.cursorY) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');

const screenToClientReplacement = new NativeCallback((window, point) => {
  events += 'screen:' + hex8(window.toUInt32()) + ':' +
            hex8(point.readU32()) + ':' + hex8(point.add(4).readU32()) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const clientToScreenReplacement = new NativeCallback((window, point) => {
  events += 'client:' + hex8(window.toUInt32()) + ':' +
            hex8(point.readU32()) + ':' + hex8(point.add(4).readU32()) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getWindowRectReplacement = new NativeCallback((window, rectangle) => {
  const handle = window.toUInt32() >>> 0;
  let source = currentVector.secondaryRect;
  if (handle === currentVector.game) source = currentVector.gameRect;
  if (handle === currentVector.popup) source = currentVector.popupRect;
  rectangle.writeS32(source.left | 0);
  rectangle.add(4).writeS32(source.top | 0);
  rectangle.add(8).writeS32(source.right | 0);
  rectangle.add(12).writeS32(source.bottom | 0);
  events += 'rect:' + hex8(handle) + ':' + rectangleText(source) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const isVisibleReplacement = new NativeCallback(window => {
  const handle = window.toUInt32() >>> 0;
  const visible = handle === currentVector.popup ?
      currentVector.popupVisible : currentVector.secondaryVisible;
  events += 'visible:' + hex8(handle) + ':' + hex8(visible) + '/';
  return visible | 0;
}, 'int', ['pointer'], 'stdcall');

keepAlive.push(getActiveWindowReplacement, getCursorPositionReplacement,
               screenToClientReplacement, clientToScreenReplacement,
               getWindowRectReplacement, isVisibleReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('GetActiveWindow', getActiveWindowReplacement);
replaceIat('GetCursorPos', getCursorPositionReplacement);
replaceIat('ScreenToClient', screenToClientReplacement);
replaceIat('ClientToScreen', clientToScreenReplacement);
replaceIat('GetWindowRect', getWindowRectReplacement);
replaceIat('IsWindowVisible', isVisibleReplacement);

const hitTest = new NativeFunction(address(0x47c156), 'int', [], 'mscdecl');
keepAlive.push(hitTest);

function snapshot(vector) {
  currentVector = vector;
  events = '';
  setWord(0x4b6a68, vector.game);
  setWord(0x4b5fd8, vector.popup);
  setWord(0x4b7508, vector.secondary);
  const result = hitTest() >>> 0;
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def parse_rectangle(text):
    left, top, right, bottom = (parse_hex(value) for value in text.split(':'))
    return {'left': left, 'top': top, 'right': right, 'bottom': bottom}


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'game': parse_hex(row['game']),
                'popup': parse_hex(row['popup']),
                'secondary': parse_hex(row['secondary']),
                'cursorX': parse_hex(row['cursor_x']),
                'cursorY': parse_hex(row['cursor_y']),
                'gameRect': parse_rectangle(row['game_rect']),
                'popupRect': parse_rectangle(row['popup_rect']),
                'secondaryRect': parse_rectangle(row['secondary_rect']),
                'popupVisible': parse_hex(row['popup_visible']),
                'secondaryVisible': parse_hex(row['secondary_visible']),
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

    import_names = ('GetActiveWindow', 'GetCursorPos', 'ScreenToClient',
                    'ClientToScreen', 'GetWindowRect', 'IsWindowVisible')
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
            raise RuntimeError('window hit worker produced no snapshot')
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
            'suite': 'window-hit',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047C156'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window hit snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
