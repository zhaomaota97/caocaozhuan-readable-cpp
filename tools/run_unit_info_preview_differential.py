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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'unit_info_preview.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let receiverObject = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function hexText(pointer) {
  let output = '';
  for (let index = 0; index < 0x100; index += 1) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += byte.toString(16).padStart(2, '0');
  }
  throw new Error('unit-info text exceeded 255 bytes');
}
function controlLabel(pointer) {
  const value = pointer.toUInt32() >>> 0;
  return value >= 0x700000 && value < 0x701000
      ? String((value - 0x700000) | 0) : hex32(value);
}
function windowLabel(pointer) {
  const value = pointer.toUInt32() >>> 0;
  if (value === 0x710001) return 'hit';
  if (value === 0x710002) return 'effect';
  return controlLabel(pointer);
}
function destinationLabel(pointer) {
  if (receiverObject === null) return 'none';
  if (pointer.equals(receiverObject.add(0x24))) return 'hit';
  if (pointer.equals(receiverObject.add(0x1024))) return 'effect';
  return 'other';
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

function makeThiscallCaller() {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x45, 0x08, 0x8b, 0x4d, 0x0c,
                0xff, 0xd0, 0x5d, 0xc2, 0x08, 0x00];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === 'sndPlaySoundA' ? noSound : noMci;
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

function replaceThiscall(rva, callback, externalArguments) {
  Interceptor.replace(address(rva),
      makeThiscallCallbackWrapper(callback, externalArguments));
}

muteNativeAudioImports();

const getItem = new NativeCallback((_dialog, id) => {
  event('g=' + (id | 0));
  return ptr(0x700000 + (id | 0));
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setWindowText = new NativeCallback((window, text) => {
  event('t=' + windowLabel(window) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setItemText = new NativeCallback((_dialog, id, text) => {
  event('d=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const setItemInt = new NativeCallback((_dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const setParent = new NativeCallback((child, parent) => {
  event('A=' + windowLabel(child) + ':' + controlLabel(parent));
  return parent;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const setWindowPos = new NativeCallback((window, _after, x, y, width,
                                         height, flags) => {
  event('W=' + controlLabel(window) + ':' + (x | 0) + ':' + (y | 0) + ':' +
        (width | 0) + ':' + (height | 0) + ':' + (flags >>> 0)
        .toString(16).padStart(8, '0'));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');
const moveWindow = new NativeCallback((window, x, y, width, height, repaint) => {
  event('U=' + windowLabel(window) + ':' + (x | 0) + ':' + (y | 0) + ':' +
        (width | 0) + ':' + (height | 0) + ':' + (repaint | 0));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('S=' + windowLabel(window) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

replaceIat('GetDlgItem', getItem);
replaceIat('SetWindowTextA', setWindowText);
replaceIat('SetDlgItemTextA', setItemText);
replaceIat('SetDlgItemInt', setItemInt);
replaceIat('SetParent', setParent);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('MoveWindow', moveWindow);
replaceIat('ShowWindow', showWindow);

const recordName = new NativeCallback(record => {
  event('n');
  return record;
}, 'pointer', ['pointer'], 'mscdecl');
const attachControl = new NativeCallback((_tracker, control) => {
  event('a=' + controlLabel(control));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const hitAreaIndex = new NativeCallback(_record => {
  event('H=' + hex32(current.hitArea));
  return current.hitArea & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const effectAreaIndex = new NativeCallback(_record => {
  event('E=' + hex32(current.effectArea));
  return current.effectArea & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const movementValue = new NativeCallback(_record => {
  event('V=' + hex32(current.movement));
  return current.movement & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const classIndex = new NativeCallback(_record => {
  event('K=' + hex32(current.classIndex));
  return current.classIndex & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const trackerY = new NativeCallback(_record => {
  event('Y=' + hex32(current.trackerY));
  return current.trackerY & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const imageList = new NativeCallback(_source => {
  event('L=' + hex32(current.imageList));
  return current.imageList >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const moveTo = new NativeCallback((_rectangle, x, y) => {
  event('m=' + (x | 0) + ':' + (y | 0));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const formatName = new NativeCallback((output, index) => {
  event('F=' + hex32(index));
  output.writeUtf8String(current.formattedName + '\0');
}, 'void', ['pointer', 'uint'], 'mscdecl');
const resetResource = new NativeCallback(resource => {
  event('R0');
  return resource;
}, 'pointer', ['pointer'], 'mscdecl');
const openResource = new NativeCallback((_resource, path) => {
  event('R1=' + path.readUtf8String());
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const decodeResource = new NativeCallback((_resource, index, output) => {
  event('R2=' + (index | 0) + ':' + destinationLabel(output));
  return 0;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const closeResource = new NativeCallback(_resource => {
  event('R3');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const destroyResource = new NativeCallback(_resource => {
  event('R4');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const selectSurface = new NativeCallback(surface => {
  event('P=' + (surface | 0));
}, 'void', ['int'], 'mscdecl');
const setSurfaceMode = new NativeCallback(mode => {
  event('M=' + hex32(mode));
}, 'void', ['uint'], 'mscdecl');
const configureSurface = new NativeCallback((state, color, tail) => {
  event('C=' + hex32(state) + ':' + hex32(color) + ':' + hex32(tail));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event('D=' + (x | 0) + ':' + (y | 0) + ':' + (width >>> 0) + ':' +
        (height | 0) + ':' + destinationLabel(bitmap));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const clientRectangle = new NativeCallback((window, rectangle) => {
  const label = controlLabel(window);
  event('Q=' + label);
  const source = label === '1319' ? current.hitRectangle
                                  : current.effectRectangle;
  for (let index = 0; index < 4; index += 1) {
    rectangle.add(index * 4).writeS32(source[index] | 0);
  }
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(getItem, setWindowText, setItemText, setItemInt, setParent,
               setWindowPos, moveWindow, showWindow, recordName,
               attachControl, hitAreaIndex, effectAreaIndex, movementValue,
               classIndex, trackerY, imageList, moveTo, formatName,
               resetResource, openResource, decodeResource, closeResource,
               destroyResource, selectSurface, setSurfaceMode,
               configureSurface, drawBitmap, clientRectangle);

replaceThiscall(0x45f710, recordName, 0);
replaceThiscall(0x46280a, attachControl, 1);
replaceThiscall(0x418c90, hitAreaIndex, 0);
replaceThiscall(0x425b50, effectAreaIndex, 0);
replaceThiscall(0x425ad0, movementValue, 0);
replaceThiscall(0x43e320, classIndex, 0);
replaceThiscall(0x41c330, trackerY, 0);
replaceThiscall(0x45f670, imageList, 0);
replaceThiscall(0x46341d, moveTo, 2);
replaceThiscall(0x4032b0, resetResource, 0);
replaceThiscall(0x41fb35, openResource, 1);
replaceThiscall(0x41fc89, decodeResource, 2);
replaceThiscall(0x4192c5, closeResource, 0);
replaceThiscall(0x4032d0, destroyResource, 0);
Interceptor.replace(address(0x40bf82), formatName);
Interceptor.replace(address(0x47cae3), selectSurface);
Interceptor.replace(address(0x47d1ca), setSurfaceMode);
Interceptor.replace(address(0x47d1f1), configureSurface);
Interceptor.replace(address(0x47e09b), drawBitmap);
Interceptor.replace(address(0x461b6a), clientRectangle);
Interceptor.flush();

const callThiscall = new NativeFunction(
    makeThiscallCaller(), 'void', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(callThiscall);

function zeroed(size) {
  const block = Memory.alloc(size);
  block.writeByteArray(new Array(size).fill(0));
  keepAlive.push(block);
  return block;
}

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x486898).writeU32(vector.hitWidth >>> 0);
  address(0x48689c).writeU32(vector.hitHeight >>> 0);
  address(0x4868a8).writeU32(vector.effectWidth >>> 0);
  address(0x4868ac).writeU32(vector.effectHeight >>> 0);
  address(0x4b5ff8).writePointer(ptr(0x710001));
  address(0x4b5ffc).writePointer(ptr(0x710002));

  const record = address(0x4af4c0 + (vector.selection & 0xff) * 0x46);
  record.writeByteArray(new Array(0x46).fill(0));
  record.writeUtf8String(vector.recordName + '\0');
  const receiver = zeroed(0x3000);
  receiver.add(4).writePointer(ptr(vector.dialog));
  receiver.add(0x2024).writeU8(vector.selection & 0xff);
  receiverObject = receiver;
  callThiscall(address(vector.operation), receiver);
  receiverObject = null;
  return 'case=' + vector.case + ' events=' + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def signed32(value):
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('unit-info vector file is empty')
  vectors = []
  for row in rows:
    vector = {
        'case': row['case'],
        'operation': int(row['operation'], 16),
        'selection': int(row['selection'], 16),
        'hitArea': int(row['hit_area'], 16),
        'effectArea': int(row['effect_area'], 16),
        'movement': int(row['movement'], 16),
        'classIndex': int(row['class_index'], 16),
        'trackerY': int(row['tracker_y'], 16),
        'imageList': int(row['image_list'], 16),
        'hitWidth': int(row['hit_width'], 16),
        'hitHeight': int(row['hit_height'], 16),
        'effectWidth': int(row['effect_width'], 16),
        'effectHeight': int(row['effect_height'], 16),
        'recordName': row['record_name'],
        'formattedName': row['formatted_name'],
        'classNameHex': row['class_name_hex'],
        'dialog': 0x600000,
    }
    vector['hitRectangle'] = [signed32(int(row[name], 16)) for name in
        ('hit_left', 'hit_top', 'hit_right', 'hit_bottom')]
    vector['effectRectangle'] = [signed32(int(row[name], 16)) for name in
        ('effect_left', 'effect_top', 'effect_right', 'effect_bottom')]
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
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


def run_native(vectors, executable, working_directory, iat):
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

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__IAT__', json.dumps(iat, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(60):
      raise RuntimeError('unit-info worker produced no snapshot')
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  names = ('GetDlgItem', 'SetWindowTextA', 'SetDlgItemTextA', 'SetDlgItemInt',
           'SetParent', 'SetWindowPos', 'MoveWindow', 'ShowWindow')
  iat = {name: find_import_iat(executable, name) for name in names}
  native_rows = run_native(vectors, executable, working_directory, iat)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + expected)
        print('native: ' + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'unit-info-preview',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [
          '0x0046FA85', '0x0046FC40', '0x0046FD6F', '0x0046FE96'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' unit-info snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
