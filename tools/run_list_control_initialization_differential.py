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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'list_control_initialization.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function pointerValue(value) {
  return value.isNull() ? 0 : value.toUInt32();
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

const storeObject = new NativeCallback((object, value) => {
  object.add(8).writeU32(value >>> 0);
  events += 'store:object=51000000:value=' + hex8(value) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const drawDialog = new NativeCallback(
    (object, x, y, width, height, style, mode) => {
      events += 'dialog:object=' + hex8(object.toUInt32()) + ':x=' + hex8(x) +
          ':y=' + hex8(y) + ':w=' + hex8(width) + ':h=' + hex8(height) +
          ':style=' + hex8(style) + ':mode=' + hex8(mode) + ';';
    }, 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const selectSurface = new NativeCallback((surface) => {
  events += 'surface=' + hex8(surface) + ';';
}, 'void', ['int'], 'mscdecl');
const retainFrame = new NativeCallback(() => {
  events += 'frame+;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  events += 'frame-;';
}, 'void', [], 'mscdecl');
const containerExtent = new NativeCallback(
    (object, offset, first, count) => {
      let output = currentVector.imageOutput;
      if ((offset >>> 0) === 0x198C0) output = currentVector.bitmapLeft;
      else if ((offset >>> 0) === 0x19AC0) output = currentVector.bitmapMiddle;
      else if ((offset >>> 0) === 0x19EC0) output = currentVector.bitmapRight;
      events += 'container:object=' + hex8(object.toUInt32()) + ':offset=' +
          hex8(offset) + ':first=' + hex8(first) + ':count=' +
          hex8(count) + ':out=' + hex8(output) + ';';
      return ptr(output);
    }, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const recordWidth = new NativeCallback((record) => {
  events += 'record:object=' + hex8(record.toUInt32()) + ':width=' +
      hex8(currentVector.recordWidth) + ';';
  return currentVector.recordWidth | 0;
}, 'int', ['pointer'], 'thiscall');
const decodeResource = new NativeCallback((resource, index, output) => {
  events += 'decode:object=' + hex8(resource.toUInt32()) + ':index=' +
      hex8(index) + ':output=' + hex8(output.toUInt32()) + ':size=' +
      hex8(currentVector.decodedSize) + ';';
  return currentVector.decodedSize >>> 0;
}, 'uint', ['pointer', 'int', 'pointer'], 'thiscall');
const probeContainer = new NativeCallback((object) => {
  events += 'probe:object=' + hex8(object.toUInt32()) + ':out=' +
      hex8(currentVector.probeImage) + ';';
  return ptr(currentVector.probeImage);
}, 'pointer', ['pointer'], 'thiscall');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  events += 'bitmap:x=' + hex8(x) + ':y=' + hex8(y) + ':w=' + hex8(width) +
      ':h=' + hex8(height) + ':data=' + hex8(bitmap.toUInt32()) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const setColor = new NativeCallback((object, color) => {
  events += 'color:object=' + hex8(object.toUInt32()) + ':value=' +
      hex8(color) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const setTailColor = new NativeCallback((object, color) => {
  events += 'tail:object=' + hex8(object.toUInt32()) + ':value=' +
      hex8(color) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const moveText = new NativeCallback((object, x, y) => {
  events += 'move:object=' + hex8(object.toUInt32()) + ':x=' + hex8(x) +
      ':y=' + hex8(y) + ';';
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const copyNondigits = new NativeCallback((record) => {
  events += 'nondigits:object=' + hex8(record.toUInt32()) + ':out=' +
      hex8(currentVector.textPointer) + ';';
  return ptr(currentVector.textPointer);
}, 'pointer', ['pointer'], 'thiscall');
const formatText = new NativeCallback((ignored, format, value) => {
  events += 'format:ignored=' + hex8(ignored.toUInt32()) + ':format=' +
      hex8(format.toUInt32()) + ':value=' + hex8(value) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const configurePrimary = new NativeCallback((state, color, tail) => {
  events += 'primary:state=' + hex8(state) + ':color=' + hex8(color) +
      ':tail=' + hex8(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const fillRectangle = new NativeCallback((x, y, width, height, mode, color) => {
  events += 'fill:x=' + hex8(x) + ':y=' + hex8(y) + ':w=' + hex8(width) +
      ':h=' + hex8(height) + ':mode=' + hex8(mode) + ':color=' +
      hex8(color) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const setParent = new NativeCallback((window, parent) => {
  events += 'parent:window=' + hex8(window.toUInt32()) + ':parent=' +
      hex8(parent.toUInt32()) + ';';
  return ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const moveWindow = new NativeCallback(
    (window, x, y, width, height, repaint) => {
      events += 'movewindow:window=' + hex8(window.toUInt32()) + ':x=' +
          hex8(x) + ':y=' + hex8(y) + ':w=' + hex8(width) + ':h=' +
          hex8(height) + ':repaint=' + hex8(repaint) + ';';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  events += 'show:window=' + hex8(window.toUInt32()) + ':command=' +
      hex8(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const clientToScreen = new NativeCallback((window, point) => {
  events += 'client:window=' + hex8(window.toUInt32()) + ':x=' +
      hex8(point.readS32()) + ':y=' + hex8(point.add(4).readS32()) + ';';
  point.writeS32(currentVector.pointX);
  point.add(4).writeS32(currentVector.pointY);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setWindowPos = new NativeCallback(
    (window, after, x, y, width, height, flags) => {
      events += 'windowpos:window=' + hex8(window.toUInt32()) + ':after=' +
          hex8(pointerValue(after)) + ':x=' + hex8(x) + ':y=' + hex8(y) +
          ':w=' + hex8(width) + ':h=' + hex8(height) + ':flags=' +
          hex8(flags) + ';';
      return currentVector.finalResult | 0;
    }, 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');
keepAlive.push(storeObject, drawDialog, selectSurface, retainFrame,
               releaseFrame, containerExtent, recordWidth, decodeResource,
               probeContainer, drawBitmap, setColor, setTailColor, moveText,
               copyNondigits, formatText, configurePrimary, fillRectangle,
               setParent, moveWindow, showWindow, clientToScreen,
               setWindowPos);

function replaceInternal(rva, replacement) {
  Interceptor.replace(address(rva), replacement);
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function makeThiscallWrapper(targetAddress) {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08];
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(targetAddress - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(callOffset + 5)).toInt32());
  const wrapper = new NativeFunction(trampoline, 'int', ['pointer']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

muteNativeAudioImports();
replaceIat('SetParent', setParent);
replaceIat('MoveWindow', moveWindow);
replaceIat('ShowWindow', showWindow);
replaceIat('ClientToScreen', clientToScreen);
replaceIat('SetWindowPos', setWindowPos);
replaceInternal(0x4730F0, storeObject);
replaceInternal(0x473202, drawDialog);
replaceInternal(0x47CAE3, selectSurface);
replaceInternal(0x41E5DB, retainFrame);
replaceInternal(0x47FA40, containerExtent);
replaceInternal(0x4075A7, recordWidth);
replaceInternal(0x41FC89, decodeResource);
replaceInternal(0x40E090, probeContainer);
replaceInternal(0x47E09B, drawBitmap);
replaceInternal(0x40EC84, setColor);
replaceInternal(0x40ECBC, setTailColor);
replaceInternal(0x40EBD7, moveText);
replaceInternal(0x407757, copyNondigits);
replaceInternal(0x40FAA0, formatText);
replaceInternal(0x47D1F1, configurePrimary);
replaceInternal(0x41E6A3, fillRectangle);
replaceInternal(0x41E5F6, releaseFrame);
const initialize = makeThiscallWrapper(0x46D749);

function snapshot(vector) {
  currentVector = vector;
  currentObject = Memory.alloc(0x80);
  currentObject.writeByteArray(new Array(0x80).fill(0xa5));
  currentObject.add(4).writeU32(vector.window >>> 0);
  currentObject.add(0x24).writeU32(vector.recordIndex >>> 0);
  Memory.protect(address(0x4B601C), 4, 'rw-');
  Memory.protect(address(0x4B6A68), 4, 'rw-');
  Memory.protect(address(0x486928), 8, 'rw-');
  address(0x4B601C).writePointer(ptr(vector.listWindow));
  address(0x4B6A68).writePointer(ptr(vector.mainWindow));
  address(0x486928).writeU32(vector.width >>> 0);
  address(0x48692C).writeU32(vector.height >>> 0);
  events = '';
  const result = initialize(currentObject) | 0;
  let buffer = '';
  for (let index = 0; index < 0x80; index += 1) {
    buffer += currentObject.add(index).readU8().toString(16).padStart(2, '0');
  }
  keepAlive.push(currentObject);
  return events + 'result=' + hex8(result) + ' buffer=' + buffer;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def parse_s32(text):
    value = parse_hex(text)
    return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'window': parse_hex(row['window']),
                'recordIndex': parse_hex(row['record_index']),
                'listWindow': parse_hex(row['list_window']),
                'mainWindow': parse_hex(row['main_window']),
                'imageOutput': parse_hex(row['image_output']),
                'probeImage': parse_hex(row['probe_image']),
                'bitmapLeft': parse_hex(row['bitmap_left']),
                'bitmapMiddle': parse_hex(row['bitmap_middle']),
                'bitmapRight': parse_hex(row['bitmap_right']),
                'recordWidth': parse_s32(row['record_width']),
                'decodedSize': parse_hex(row['decoded_size']),
                'textPointer': parse_hex(row['text_pointer']),
                'pointX': parse_s32(row['point_x']),
                'pointY': parse_s32(row['point_y']),
                'finalResult': parse_s32(row['final_result']),
                'width': parse_s32(row['width']),
                'height': parse_s32(row['height']),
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
            errors.append(message.get('description', 'native worker failed') +
                          '\n' + message.get('stack', ''))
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

    import_names = ('SetParent', 'MoveWindow', 'ShowWindow',
                    'ClientToScreen', 'SetWindowPos')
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
            raise RuntimeError('list-control initialization produced no snapshot')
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
    all_vectors = load_vectors(args.vectors.resolve())
    vectors = all_vectors
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
        capture_output=True, text=True, encoding='utf-8')
    all_cxx_rows = completed.stdout.splitlines()
    if args.case:
        selected = {vector['name'] for vector in vectors}
        cxx_rows = [row for name, row in zip(
            [vector['name'] for vector in all_vectors], all_cxx_rows)
                    if name in selected]
    else:
        cxx_rows = all_cxx_rows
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
            'suite': 'list-control-initialization',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0046D749'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} list-control initialization snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
