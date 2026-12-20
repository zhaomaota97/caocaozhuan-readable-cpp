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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'native_action_initialization.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }
function word(pointer) { return pointer.toUInt32(); }
function handle(pointer) { return hex8(word(pointer)); }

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

function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function rectText(rectangle) {
  return rectangle.readS32() + ':' + rectangle.add(4).readS32() + ':' +
      rectangle.add(8).readS32() + ':' + rectangle.add(12).readS32();
}

function textBytes(pointer) {
  let output = '';
  const bytes = pointer.readByteArray(64);
  const view = new Uint8Array(bytes);
  for (let index = 0; index < view.length && view[index] !== 0; index++) {
    output += view[index].toString(16).padStart(2, '0');
  }
  return output;
}

const visibleWindow = new NativeCallback(window => {
  event('v=' + handle(window) + ':' + current.visible);
  return current.visible | 0;
}, 'int', ['pointer'], 'stdcall');
const iconicWindow = new NativeCallback(window => {
  event('i=' + handle(window) + ':' + current.iconic);
  return current.iconic | 0;
}, 'int', ['pointer'], 'stdcall');
const windowRectangle = new NativeCallback((window, rectangle) => {
  const source = word(window) === 0x1000 ? current.window : current.anchor;
  event('r=' + handle(window) + ':' + source.join(':'));
  rectangle.writeS32(source[0] | 0);
  rectangle.add(4).writeS32(source[1] | 0);
  rectangle.add(8).writeS32(source[2] | 0);
  rectangle.add(12).writeS32(source[3] | 0);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const parametersInfo = new NativeCallback((action, parameter, data, ini) => {
  event('spi=' + (action >>> 0) + ':' + (parameter >>> 0) + ':' + (ini >>> 0));
  if ((action >>> 0) === 0x30 && !data.isNull()) {
    data.writeS32(current.work[0] | 0);
    data.add(4).writeS32(current.work[1] | 0);
    data.add(8).writeS32(current.work[2] | 0);
    data.add(12).writeS32(current.work[3] | 0);
  }
  return 1;
}, 'int', ['uint', 'uint', 'pointer', 'uint'], 'stdcall');
const setPosition = new NativeCallback((window, insertAfter, x, y, width,
                                        height, flags) => {
  event('x=' + handle(window) + ':' + handle(insertAfter) + ':' +
        (x | 0) + ':' + (y | 0) + ':' + (width | 0) + ':' + (height | 0) +
        ':' + hex8(flags));
  return 1;
}, 'int',
   ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');
const getDialogItem = new NativeCallback((dialog, identifier) => {
  event('g=' + (identifier | 0));
  return ptr(identifier === 0x409 ? 0x4090 : 0x4130);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const queryMode = new NativeCallback(() => {
  event('q=' + current.mode);
  return current.mode | 0;
}, 'uint', [], 'mscdecl');
const setSessionEnd = new NativeCallback((window, ending) => {
  event('s=' + handle(window) + ':' + (ending | 0));
}, 'void', ['pointer', 'int'], 'mscdecl');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x101b) {
    const style = lparam.add(4).readS32();
    const width = lparam.add(8).readU32();
    const text = lparam.add(12).readPointer();
    event('m=' + hex8(message) + ':' + (wparam >>> 0) + ':' + style + ':' +
          (width >>> 0) + ':' + textBytes(text));
  } else {
    event('m=' + hex8(message) + ':' + hex8(wparam) + ':' + handle(lparam));
  }
  return 1;
}, 'int', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('xsw=' + handle(window) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const updateLayout = new NativeCallback(() => { event('u'); },
                                        'void', ['pointer'], 'mscdecl');
const getDeviceContext = new NativeCallback(window => {
  event('dc=' + handle(window));
  return ptr(0x4000);
}, 'pointer', ['pointer'], 'stdcall');
const getDeviceCaps = new NativeCallback((deviceContext, index) => {
  event('caps=' + (index | 0) + ':' + current.caps);
  return current.caps | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const createImageList = new NativeCallback((width, height, flags, initial, grow) => {
  event('create=' + (width | 0) + ':' + (height | 0) + ':' + (flags >>> 0) +
        ':' + (initial | 0) + ':' + (grow | 0));
  return ptr(0x3000);
}, 'pointer', ['int', 'int', 'uint', 'int', 'int'], 'stdcall');
const releaseDeviceContext = new NativeCallback((window, deviceContext) => {
  event('release=' + handle(window) + ':' + handle(deviceContext));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const layoutWidth = new NativeCallback((object, index) => {
  const width = 10 + (index >>> 0);
  event('w=' + (index >>> 0) + ':' + width);
  return width;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(visibleWindow, iconicWindow, windowRectangle, parametersInfo,
               setPosition, getDialogItem, queryMode, setSessionEnd,
               sendMessage, showWindow, updateLayout, getDeviceContext,
               getDeviceCaps, createImageList, releaseDeviceContext,
               layoutWidth);

for (const name of ['IsWindowVisible', 'IsIconic', 'GetWindowRect',
                    'SystemParametersInfoA', 'SetWindowPos', 'GetDlgItem',
                    'ShowWindow', 'SendMessageA', 'GetDC', 'GetDeviceCaps',
                    'ImageList_Create', 'ReleaseDC']) {
  const replacements = {
    IsWindowVisible: visibleWindow,
    IsIconic: iconicWindow,
    GetWindowRect: windowRectangle,
    SystemParametersInfoA: parametersInfo,
    SetWindowPos: setPosition,
    GetDlgItem: getDialogItem,
    ShowWindow: showWindow,
    SendMessageA: sendMessage,
    GetDC: getDeviceContext,
    GetDeviceCaps: getDeviceCaps,
    ImageList_Create: createImageList,
    ReleaseDC: releaseDeviceContext
  };
  replaceIat(name, replacements[name]);
}

keepAlive.push(Interceptor.replace(
    address(0x40b922), makeCdeclCallbackWrapper(queryMode, 0)));
keepAlive.push(Interceptor.replace(
    address(0x41b8cf), makeCdeclCallbackWrapper(setSessionEnd, 2)));
keepAlive.push(Interceptor.replace(
    address(0x479d12), makeThiscallCallbackWrapper(updateLayout, 0)));
const widthReplacement = makeThiscallCallbackWrapper(layoutWidth, 1);
keepAlive.push(widthReplacement);

const centerWindow = new NativeFunction(
    address(0x4623a6), 'void', ['pointer', 'pointer'], 'mscdecl');
const initializeImageList = new NativeFunction(
    address(0x46436d), 'void', ['pointer'], 'thiscall');
const initializeContent = new NativeFunction(
    address(0x47a3cc), 'void', ['pointer'], 'thiscall');

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x60);
  object.writeByteArray(new Array(0x60).fill(0));
  const table = Memory.alloc(0x18);
  table.writeByteArray(new Array(0x18).fill(0));
  table.add(0x14).writePointer(widthReplacement);
  object.writePointer(table);
  object.add(0x0c).writeU32(0x1000);
  object.add(0x10).writeU32(0x2000);
  object.add(0x50).writeU32(0x2000);
  object.add(0x14).writeU8(vector.count & 0xff);
  const values = Memory.alloc(Math.max(4, vector.values.length * 4));
  values.writeByteArray(new Array(Math.max(4, vector.values.length * 4)).fill(0));
  for (let index = 0; index < vector.values.length; index++) {
    values.add(index * 4).writeU32(vector.values[index] >>> 0);
  }
  object.add(0x18).writePointer(values);
  object.add(0x54).writeU32(0xdeadbeef);
  object.add(0x58).writeU32(0xcafebabe);

  switch (vector.address) {
    case 0x004623A6: centerWindow(ptr(0x1000), ptr(0x2000)); break;
    case 0x0046436D: initializeImageList(object); break;
    case 0x0047A3CC: initializeContent(object); break;
    default: throw new Error('unknown action-initialization address');
  }
  return 'name=' + vector.name + ' result=00000000 mode=' +
      hex8(object.add(0x54).readU32()) + ' selector=' +
      hex8(object.add(0x58).readU32()) + ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('action-initialization vector file is empty')
  vectors = []
  for row in rows:
    vectors.append({
        'name': row['case'],
        'address': int(row['address'], 16),
        'mode': int(row['mode']),
        'visible': int(row['visible']),
        'iconic': int(row['iconic']),
        'count': int(row['count']),
        'values': [int(value) for value in row['values'].split(',')
                   if value != ''],
        'caps': int(row['caps']),
        'work': [int(row[name]) for name in
                 ('work_left', 'work_top', 'work_right', 'work_bottom')],
        'anchor': [int(row[name]) for name in
                   ('anchor_left', 'anchor_top', 'anchor_right',
                    'anchor_bottom')],
        'window': [int(row[name]) for name in
                   ('window_left', 'window_top', 'window_right',
                    'window_bottom')],
    })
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

  names = ('IsWindowVisible', 'IsIconic', 'GetWindowRect',
           'SystemParametersInfoA', 'SetWindowPos', 'GetDlgItem', 'ShowWindow',
           'SendMessageA', 'GetDC', 'GetDeviceCaps', 'ImageList_Create',
           'ReleaseDC')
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
      raise RuntimeError('action-initialization worker produced no snapshot')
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
      'suite': 'native-action-initialization',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'totalVectorCount': len(vectors),
      'comparableVectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004623A6', '0x0046436D', '0x0047A3CC'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-initialization snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
