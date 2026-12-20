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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_terrain_panel.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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
    const targetIat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      targetIat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function pointerValue(pointer) { return pointer.toUInt32() >>> 0; }
function controlPointer(id) { return ptr(0x700000 + (id | 0)); }
function hexText(pointer) {
  let output = '';
  for (let index = 0; index < 0x100; index++) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += byte.toString(16).padStart(2, '0');
  }
  throw new Error('terrain text exceeded 255 bytes');
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function replaceInternal(rva, callback, externalArguments) {
  const replacement = makeThiscallCallbackWrapper(callback,
                                                   externalArguments);
  Interceptor.replace(address(rva), replacement);
}

muteNativeAudioImports();

const getItem = new NativeCallback((_dialog, id) => {
  event('g=' + (id | 0));
  if (id === 0x5A6 && current.found === 0) return ptr(0);
  return controlPointer(id);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setText = new NativeCallback((_dialog, id, text) => {
  event('w=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const setInt = new NativeCallback((_dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const setParent = new NativeCallback((child, parent) => {
  event('N=' + pointerValue(child) + ':' + pointerValue(parent));
  return parent;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const setWindowPos = new NativeCallback((window, _after, x, y, width,
                                         height, flags) => {
  event('W=' + pointerValue(window) + ':' + (x | 0) + ':' + (y | 0) +
        ':' + (width | 0) + ':' + (height | 0) + ':' + (flags >>> 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');
const moveWindow = new NativeCallback((window, x, y, width, height,
                                       repaint) => {
  event('Q=' + pointerValue(window) + ':' + (x | 0) + ':' + (y | 0) +
        ':' + (width | 0) + ':' + (height | 0) + ':' + (repaint | 0));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('H=' + pointerValue(window) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
keepAlive.push(getItem, setText, setInt, setParent, setWindowPos,
               moveWindow, showWindow);
replaceIat('GetDlgItem', getItem);
replaceIat('SetDlgItemTextA', setText);
replaceIat('SetDlgItemInt', setInt);
replaceIat('SetParent', setParent);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('MoveWindow', moveWindow);
replaceIat('ShowWindow', showWindow);

const ratingByte = new NativeCallback((_record, index) => {
  const slot = index | 0;
  const value = slot >= 0 && slot < current.ratings.length
      ? current.ratings[slot] : 0;
  event('r2=' + slot + ':' + (value >>> 0));
  return value & 0xff;
}, 'uint', ['pointer', 'int'], 'mscdecl');
const equipmentByte = new NativeCallback((_record, index) => {
  const slot = Math.floor((index | 0) / 2);
  const value = slot >= 0 && slot < current.equipment.length
      ? current.equipment[slot] : 0;
  event('r9=' + (index | 0) + ':' + (value >>> 0));
  return value & 0xff;
}, 'uint', ['pointer', 'int'], 'mscdecl');
const firstByte = new NativeCallback(_record => {
  event('v=' + (current.first >>> 0));
  return current.first & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const hitShape = new NativeCallback(_record => {
  event('h=' + (current.hitShape >>> 0));
  return current.hitShape & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const identify = new NativeCallback(_record => {
  event('u=identify');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const actionIcon = new NativeCallback(_record => {
  event('a=' + (current.icon >>> 0));
  return current.icon & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const findUnit = new NativeCallback(_record => {
  event('s=' + (current.unit >>> 0));
  return current.unit & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const mode = new NativeCallback(() => {
  event('m=' + (current.mode >>> 0));
  return current.mode !== 0 ? 1 : 0;
}, 'int', [], 'mscdecl');
const unitState = new NativeCallback(_record => {
  event('t=' + (current.state >>> 0));
  return current.state & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const resetResource = new NativeCallback(resource => {
  event('R');
  return resource;
}, 'pointer', ['pointer'], 'mscdecl');
const closeResource = new NativeCallback(_resource => {
  event('C');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const destroyResource = new NativeCallback(_resource => {
  event('X');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const openResource = new NativeCallback((_resource, path) => {
  event('o=' + path.readUtf8String());
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const decodeResource = new NativeCallback((_resource, index, _output) => {
  event('x=' + (index | 0));
  return 1;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const movementOverlay = new NativeCallback(unit => {
  event('M=' + (unit >>> 0));
  return ptr(0x720000 + (unit >>> 0));
}, 'pointer', ['uint'], 'mscdecl');
const container = new NativeCallback((_object, offset, _first, _count) => {
  event('b=' + (offset >>> 0));
  return ptr(0x730000 + (offset >>> 0));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const description = new NativeCallback((output, classIndex) => {
  event('d=' + (classIndex >>> 0));
  output.writeUtf8String('D' + ((classIndex >>> 0) & 0xff).toString(16)
      .toUpperCase().padStart(2, '0'));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const clientRect = new NativeCallback((window, rectangle) => {
  event('L=' + pointerValue(window));
  rectangle.writeS32(current.rectangle[0]);
  rectangle.add(4).writeS32(current.rectangle[1]);
  rectangle.add(8).writeS32(current.rectangle[2]);
  rectangle.add(12).writeS32(current.rectangle[3]);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const selectSurface = new NativeCallback(index => {
  event('S=' + (index | 0));
}, 'void', ['int'], 'mscdecl');
const surfaceMode = new NativeCallback(value => {
  event('P=' + (value >>> 0));
}, 'void', ['uint'], 'mscdecl');
const configureSurface = new NativeCallback((state, color, tail) => {
  event('K=' + (state >>> 0) + ':' + (color >>> 0) + ':' + (tail >>> 0));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event('D=' + (x | 0) + ':' + (y | 0) + ':' + (width >>> 0) + ':' +
        (height | 0) + ':' + pointerValue(bitmap));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
keepAlive.push(ratingByte, equipmentByte, firstByte, hitShape, identify,
               actionIcon, findUnit, mode, unitState, resetResource,
               closeResource, destroyResource, openResource, decodeResource,
               movementOverlay, container, description, clientRect,
               selectSurface, surfaceMode, configureSurface, drawBitmap);

replaceInternal(0x4095A0, ratingByte, 1);
replaceInternal(0x4095C0, equipmentByte, 1);
replaceInternal(0x40B8B0, firstByte, 0);
replaceInternal(0x44F9A0, hitShape, 0);
replaceInternal(0x409500, identify, 0);
replaceInternal(0x406947, actionIcon, 0);
replaceInternal(0x477ADC, findUnit, 0);
replaceInternal(0x40B922, mode, 0);
replaceInternal(0x43FC1A, unitState, 0);
replaceInternal(0x4032B0, resetResource, 0);
replaceInternal(0x4192C5, closeResource, 0);
replaceInternal(0x4032D0, destroyResource, 0);
replaceInternal(0x41FB35, openResource, 1);
replaceInternal(0x41FC89, decodeResource, 2);
replaceInternal(0x47FA40, container, 3);
Interceptor.replace(address(0x43E572), movementOverlay);
Interceptor.replace(address(0x40BFC6), description);
Interceptor.replace(address(0x461B6A), clientRect);
Interceptor.replace(address(0x47CAE3), selectSurface);
Interceptor.replace(address(0x47D1CA), surfaceMode);
Interceptor.replace(address(0x47D1F1), configureSurface);
Interceptor.replace(address(0x47E09B), drawBitmap);

const refresh = new NativeFunction(address(0x477B62), 'void',
                                   ['pointer', 'pointer'], 'thiscall');
keepAlive.push(refresh);

function writeGlobal(rva, value) {
  moduleBase.add(rva - 0x400000).writeU32(value >>> 0);
}

function snapshot(vector) {
  current = vector;
  events = '';
  writeGlobal(0x486808, vector.iconWidth);
  writeGlobal(0x48680C, vector.iconHeight);
  writeGlobal(0x4868F8, vector.hitWidth);
  writeGlobal(0x4868FC, vector.hitHeight);
  moduleBase.add(0x4B5FD4 - 0x400000).writePointer(ptr(0x810000));
  moduleBase.add(0x4B6010 - 0x400000).writePointer(ptr(0x820000));
  const record = Memory.alloc(0x48);
  record.writeByteArray(new Array(0x48).fill(0));
  record.add(0x2B).writeU8(vector.classIndex & 0xff);
  refresh(record, ptr(0x600000));
  return 'name=' + vector.case + ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('terrain-panel vector file is empty')
  vectors = []
  for row in source:
    vector = {
        'case': row['case'],
        'found': int(row['found'], 16),
        'classIndex': int(row['class_index'], 16),
        'first': int(row['first'], 16),
        'hitShape': int(row['hit_shape'], 16),
        'equipment': [int(row['equip' + str(index)], 16)
                      for index in range(9)],
        'ratings': [int(row['rating' + str(index)], 16)
                    for index in range(5)],
        'icon': int(row['icon'], 16),
        'unit': int(row['unit'], 16),
        'mode': int(row['mode'], 16),
        'state': int(row['state'], 16),
        'iconWidth': int(row['icon_width'], 16),
        'iconHeight': int(row['icon_height'], 16),
        'hitWidth': int(row['hit_width'], 16),
        'hitHeight': int(row['hit_height'], 16),
        'rectangle': [int(row['rect_left'], 16),
                      int(row['rect_top'], 16),
                      int(row['rect_right'], 16),
                      int(row['rect_bottom'], 16)],
    }
    for index in range(4):
      if vector['rectangle'][index] & 0x80000000:
        vector['rectangle'][index] -= 0x100000000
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


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or json.dumps(message))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  names = ('GetDlgItem', 'SetDlgItemTextA', 'SetDlgItemInt', 'SetParent',
           'SetWindowPos', 'MoveWindow', 'ShowWindow')
  iat = {name: find_import_iat(executable, name) for name in names}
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
    if not finished.wait(30):
      raise RuntimeError('terrain-panel worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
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
      'suite': 'action-terrain-panel',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00477B62'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-terrain snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
