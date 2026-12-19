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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_layout.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(value) {
  const bytes = new Uint8Array(value);
  let output = '';
  for (const byte of bytes) output += byte.toString(16).padStart(2, '0');
  return output;
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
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

const iconicReplacement = new NativeCallback((window) => {
  events += 'iconic:' + hex8(window.toUInt32()) + '/';
  return current.is_iconic;
}, 'int', ['pointer'], 'stdcall');
const zoomedReplacement = new NativeCallback((window) => {
  events += 'zoomed:' + hex8(window.toUInt32()) + '/';
  return current.is_zoomed;
}, 'int', ['pointer'], 'stdcall');
const showReplacement = new NativeCallback((window, command) => {
  events += 'show:' + hex8(window.toUInt32()) + ':' + hex8(command) + '/';
  return current.show_result;
}, 'int', ['pointer', 'int'], 'stdcall');
const sendReplacement = new NativeCallback((window, message, wparam, lparam) => {
  events += 'send:' + hex8(window.toUInt32()) + ':' + hex8(message) + ':' +
            hex8(wparam) + ':' + hex8(lparam) + '/';
  return current.send_result;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const getStyleReplacement = new NativeCallback((window, index) => {
  events += 'getstyle:' + hex8(window.toUInt32()) + ':' + hex8(index) + '/';
  return current.style;
}, 'int', ['pointer', 'int'], 'stdcall');
const setStyleReplacement = new NativeCallback((window, index, value) => {
  events += 'setstyle:' + hex8(window.toUInt32()) + ':' + hex8(index) + ':' +
            hex8(value) + '/';
  return current.set_style_result;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');
const adjustReplacement = new NativeCallback((rectangle, style, menu) => {
  const left = rectangle.readS32();
  const top = rectangle.add(4).readS32();
  const right = rectangle.add(8).readS32();
  const bottom = rectangle.add(12).readS32();
  events += 'adjust:' + hex8(style) + ':' + hex8(menu) + '/' +
            hex8(left) + ':' + hex8(top) + ':' + hex8(right) + ':' +
            hex8(bottom) + '/';
  rectangle.writeS32((left + current.adjust_left) | 0);
  rectangle.add(4).writeS32((top + current.adjust_top) | 0);
  rectangle.add(8).writeS32((right + current.adjust_right) | 0);
  rectangle.add(12).writeS32((bottom + current.adjust_bottom) | 0);
  return current.adjust_result;
}, 'int', ['pointer', 'uint', 'int'], 'stdcall');
const textReplacement = new NativeCallback((window, text) => {
  events += 'text:' + hex8(window.toUInt32()) + ':' +
            hexBytes(text.readByteArray(13)) + '/';
  return current.set_text_result;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const repaintReplacement = new NativeCallback((window) => {
  events += 'repaint:' + hex8(window.toUInt32()) + '/';
  return current.repaint_result;
}, 'int', ['pointer'], 'stdcall');
const selectReplacement = new NativeCallback((index) => {
  events += 'select:' + hex8(index) + '/';
}, 'void', ['int'], 'mscdecl');
const resizeReplacement = new NativeCallback((width, height, flags) => {
  events += 'resize:' + hex8(width) + ':' + hex8(height) + ':' +
            hex8(flags) + '/';
}, 'void', ['int', 'int', 'uint'], 'mscdecl');
const metricReplacement = new NativeCallback((index) => {
  events += 'metric:' + hex8(index) + '/';
  if (index === 1) return current.metric_screen_height || 0;
  if (index === 4) return current.metric_4 || 0;
  if (index === 0x37) return current.metric_55 || 0;
  return 0;
}, 'int', ['int'], 'stdcall');
const parametersReplacement = new NativeCallback((action, parameter, data, ini) => {
  events += 'spi:' + hex8(action) + ':' + hex8(parameter) + ':' + hex8(ini) + '/';
  if (action === 0x30 && !data.isNull()) {
    data.writeS32(current.workarea_left || 0);
    data.add(4).writeS32(current.workarea_top || 0);
    data.add(8).writeS32(current.workarea_right || 0);
    data.add(12).writeS32(current.workarea_bottom || 0);
  }
  return current.workarea_result || 0;
}, 'int', ['uint', 'uint', 'pointer', 'uint'], 'stdcall');
const windowRectReplacement = new NativeCallback((window, rectangle) => {
  events += 'windowrect:' + hex8(window.toUInt32()) + '/';
  if (!rectangle.isNull()) {
    rectangle.writeS32(current.window_rect_left || 0);
    rectangle.add(4).writeS32(current.window_rect_top || 0);
    rectangle.add(8).writeS32(current.window_rect_right || 0);
    rectangle.add(12).writeS32(current.window_rect_bottom || 0);
  }
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setPositionReplacement = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  events += 'setpos:' + hex8(window.toUInt32()) + ':' +
            hex8(insertAfter.toUInt32()) + ':' + hex8(x) + ':' + hex8(y) + ':' +
            hex8(width) + ':' + hex8(height) + ':' + hex8(flags) + '/';
  return current.position_result || 0;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');

keepAlive.push(iconicReplacement, zoomedReplacement, showReplacement,
               sendReplacement, getStyleReplacement, setStyleReplacement,
               adjustReplacement, textReplacement, repaintReplacement,
               selectReplacement, resizeReplacement, metricReplacement,
               parametersReplacement, windowRectReplacement,
               setPositionReplacement);

muteNativeAudioImports();
replaceIat('IsIconic', iconicReplacement);
replaceIat('IsZoomed', zoomedReplacement);
replaceIat('ShowWindow', showReplacement);
replaceIat('SendMessageA', sendReplacement);
replaceIat('GetWindowLongA', getStyleReplacement);
replaceIat('SetWindowLongA', setStyleReplacement);
replaceIat('AdjustWindowRect', adjustReplacement);
replaceIat('SetWindowTextA', textReplacement);
replaceIat('UpdateWindow', repaintReplacement);
replaceIat('GetSystemMetrics', metricReplacement);
replaceIat('SystemParametersInfoA', parametersReplacement);
replaceIat('GetWindowRect', windowRectReplacement);
replaceIat('SetWindowPos', setPositionReplacement);

const resizeHook = Interceptor.replace(address(0x47ec82), resizeReplacement);
const selectHook = Interceptor.replace(address(0x47cae3), selectReplacement);
keepAlive.push(resizeHook, selectHook);
const constrain = new NativeFunction(
    address(0x47b410), 'void', ['int', 'int'], 'mscdecl');
const reset = new NativeFunction(address(0x47b4f7), 'void', [], 'mscdecl');
const setOrigin = new NativeFunction(
    address(0x47b739), 'void', ['int', 'int'], 'mscdecl');
const frameBounds = new NativeFunction(
    address(0x47b75a), 'pointer', ['pointer'], 'mscdecl');
const auxiliaryBounds = new NativeFunction(
    address(0x47bac7), 'pointer', ['pointer'], 'mscdecl');
const restoreFrame = new NativeFunction(
    address(0x47bb9f), 'void', [], 'mscdecl');
const maximizeWindow = new NativeFunction(
    address(0x47bc6b), 'void', [], 'mscdecl');
const setBorder = new NativeFunction(
    address(0x47bc88), 'void', ['int'], 'mscdecl');
const preserveExtents = new NativeFunction(
    address(0x47bd6e), 'void', [], 'mscdecl');
const choosePlacement = new NativeFunction(
    address(0x47bde5), 'pointer', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(constrain, reset, setOrigin, frameBounds, auxiliaryBounds,
               restoreFrame, maximizeWindow, setBorder, preserveExtents,
               choosePlacement);

const rows = [];
for (const vector of vectors) {
  current = vector;
  events = '';
  for (let index = 0; index < 15; index += 1) {
    setWord(0x4b4250 + index * 4, vector['layout_' + index]);
  }
  setWord(0x4b4250 + 15 * 4, vector.layout_15 || 0);
  setWord(0x4b4250 + 16 * 4, vector.layout_16 || 0);
  setWord(0x48e858, vector.width_limit);
  setWord(0x48e85c, vector.height_limit);
  setWord(0x4b6a68, vector.game_window);
  setWord(0x4b6a8c, vector.size_window);
  setWord(0x4b7548, vector.window_rect_left || 0);
  setWord(0x4b754c, vector.window_rect_top || 0);
  setWord(0x4b7550, vector.window_rect_right || 0);
  setWord(0x4b7554, vector.window_rect_bottom || 0);
  setWord(0x4bc028, 1);
  setWord(0x4bd044, 0);
  setWord(0x4b9220, vector.surface_width);
  setWord(0x4b9ae0, vector.surface_height);
  let queryRectangle = [0, 0, 0, 0];
  let placement = [0x11223344, 0x11223344, 0x11223344, 0x11223344,
                   0x11223344, 0x11223344, 0x11223344, 0x11223344,
                   0x11223344, 0x11223344];
  if (vector.operation === 0) {
    constrain(vector.x, vector.y);
  } else if (vector.operation === 1) {
    reset();
  } else if (vector.operation === 2) {
    setOrigin(vector.x, vector.y);
  } else if (vector.operation === 3 || vector.operation === 4) {
    const output = Memory.alloc(16);
    output.writeByteArray([0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 0, 0, 0, 0, 0]);
    if (vector.operation === 3) frameBounds(output);
    else if (vector.operation === 4) auxiliaryBounds(output);
    else throw new Error('unsupported window-layout operation');
    queryRectangle = [output.readS32(), output.add(4).readS32(),
                      output.add(8).readS32(), output.add(12).readS32()];
  } else if (vector.operation === 5) {
    restoreFrame();
  } else if (vector.operation === 6) {
    maximizeWindow();
  } else if (vector.operation === 7) {
    setBorder(vector.x);
  } else if (vector.operation === 8) {
    preserveExtents();
  } else if (vector.operation === 9) {
    const output = Memory.alloc(40);
    for (let index = 0; index < 10; index += 1) {
      output.add(index * 4).writeS32(0x11223344);
    }
    choosePlacement(address(vector.game_window), output);
    placement = [];
    for (let index = 0; index < 10; index += 1) {
      placement.push(output.add(index * 4).readS32());
    }
  } else {
    throw new Error('unsupported window-layout operation');
  }

  let row = 'name=' + vector.name + ' rect=';
  for (let index = 0; index < 15; index += 1) {
    if (index !== 0) row += ':';
    row += hex8(readWord(0x4b4250 + index * 4));
  }
  row += ' events=' + events + ' limits=' + hex8(readWord(0x48e858)) + ':' +
         hex8(readWord(0x48e85c)) + ' handles=' +
         hex8(readWord(0x4b6a68)) + ':' + hex8(readWord(0x4b6a8c)) +
         ' clip=' + hex8(readWord(0x4bd120)) + ':' +
         hex8(readWord(0x4bd124)) + ':' + hex8(readWord(0x4bd128)) + ':' +
         hex8(readWord(0x4bd12c)) + ' bounds=' +
         queryRectangle.map(hex8).join(':') + ' windowrect=' +
         [readWord(0x4b7548), readWord(0x4b754c), readWord(0x4b7550),
          readWord(0x4b7554)].map(hex8).join(':') + ' placement=' +
         placement.map(hex8).join(':');
  rows.push(row);
}
send({done: true, rows: rows});
'''


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('window-layout vector file is empty')
    loaded = []
    for row in rows:
        vector = {'name': row['case']}
        for field, value in row.items():
            if field != 'case' and value not in (None, ''):
                vector[field] = int(value, 16)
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
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                payloads.append(payload)
                finished.set()

    names = ('IsIconic', 'IsZoomed', 'ShowWindow', 'SendMessageA',
             'GetWindowLongA', 'SetWindowLongA', 'AdjustWindowRect',
             'SetWindowTextA', 'UpdateWindow', 'GetSystemMetrics',
             'SystemParametersInfoA', 'GetWindowRect', 'SetWindowPos')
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
            raise RuntimeError('window-layout worker produced no snapshot')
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
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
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
            'suite': 'window-layout',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047B410', '0x0047B4F7', '0x0047B739',
                          '0x0047B75A', '0x0047BAC7', '0x0047BB9F',
                          '0x0047BC6B', '0x0047BC88', '0x0047BD6E',
                          '0x0047BDE5'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window-layout snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
