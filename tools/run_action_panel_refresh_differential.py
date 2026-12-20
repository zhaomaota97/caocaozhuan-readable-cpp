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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_panel_refresh.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function controlId(pointer) {
  return ((pointer.toUInt32() - 0x700000) / 4) | 0;
}
function hexText(pointer) {
  let output = '';
  for (let index = 0; index < 0x100; index++) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += byte.toString(16).padStart(2, '0');
  }
  throw new Error('panel text exceeded 255 bytes');
}
function writeCString(target, text) {
  target.writeByteArray(new Uint8Array([...text].map(c => c.charCodeAt(0))));
  target.add(text.length).writeU8(0);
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

const getItem = new NativeCallback((dialog, id) => {
  event('g=' + (id | 0));
  return ptr(0x700000 + (id | 0) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const enable = new NativeCallback((control, enabled) => {
  event('e=' + controlId(control) + ':' + (enabled | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const showWindow = new NativeCallback((control, command) => {
  event('s=' + controlId(control) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setText = new NativeCallback((control, text) => {
  const id = controlId(control);
  if (id >= 0 && id < 0x4000) event('w=' + id + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setItemText = new NativeCallback((dialog, id, text) => {
  event('t=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const setItemInt = new NativeCallback((dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
keepAlive.push(getItem, enable, showWindow, setText, setItemText, setItemInt);
replaceIat('GetDlgItem', getItem);
replaceIat('EnableWindow', enable);
replaceIat('ShowWindow', showWindow);
replaceIat('SetWindowTextA', setText);
replaceIat('SetDlgItemTextA', setItemText);
replaceIat('SetDlgItemInt', setItemInt);

const findUnit = new NativeCallback(identifier => {
  event('f=' + current.unit_index);
  return current.unit_index & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const containerProbe = new NativeCallback((object, offset, first, count) => {
  event('c');
  return ptr(0x620000);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const dialogWidth = new NativeCallback(record => {
  const width = (17 + current.selected) >>> 0;
  event('q=' + width);
  return width;
}, 'int', ['pointer'], 'mscdecl');
const decode = new NativeCallback((object, index, source) => {
  event('x=' + (index | 0));
  return 0x100;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const selectSurface = new NativeCallback(surface => {
  event('u=' + (surface | 0));
  return 0;
}, 'int', ['int'], 'mscdecl');
const surfaceMode = new NativeCallback(value => {
  event('m=' + (value >>> 0));
  return 0;
}, 'int', ['uint'], 'mscdecl');
const configureSurface = new NativeCallback((first, second, third) => {
  event('p=' + (first >>> 0) + ':' + (second >>> 0) + ':' + (third >>> 0));
  return 0;
}, 'int', ['uint', 'uint', 'uint'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event('b=' + (x | 0) + ':' + (y | 0) + ':' + (width >>> 0) + ':' +
        (height | 0));
  return 0;
}, 'int', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const completeLayout = new NativeCallback(() => { event('a'); return 0; },
                                           'int', [], 'mscdecl');
const nested = new NativeCallback((record, dialog) => {
  event('n=' + (dialog.toUInt32() >>> 0).toString(16).padStart(8, '0'));
  return 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(findUnit, containerProbe, dialogWidth, decode, selectSurface,
               surfaceMode, configureSurface, drawBitmap, completeLayout, nested);

Interceptor.replace(address(0x477ADC), makeThiscallCallbackWrapper(findUnit, 0));
Interceptor.replace(address(0x47FA40), makeThiscallCallbackWrapper(containerProbe, 3));
Interceptor.replace(address(0x4075A7), makeThiscallCallbackWrapper(dialogWidth, 0));
Interceptor.replace(address(0x41FC89), makeThiscallCallbackWrapper(decode, 2));
Interceptor.replace(address(0x47CAE3), makeCdeclCallbackWrapper(selectSurface, 1));
Interceptor.replace(address(0x47D1CA), makeCdeclCallbackWrapper(surfaceMode, 1));
Interceptor.replace(address(0x47D1F1), makeCdeclCallbackWrapper(configureSurface, 3));
Interceptor.replace(address(0x47E09B), makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x460863), completeLayout);
for (const rva of [0x476987, 0x476EAB, 0x478615, 0x4783C1, 0x477B62]) {
  Interceptor.replace(address(rva), makeThiscallCallbackWrapper(nested, 1));
}

const refresh = new NativeFunction(
    address(0x478688), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(refresh);
const records = address(0x4B2C50);
const recordSize = 0x24;

function snapshot(vector) {
  current = vector;
  events = '';
  const table = address(0x4B6CF0);
  for (let index = 0; index < 0x200; index++) {
    table.add(index * 4).writeU32(0xFFFFFFFF);
  }
  for (let index = 0; index < vector.table.length; index++) {
    table.add(index * 4).writeU32(vector.table[index] >>> 0);
  }
  address(0x4B7504).writeU32(vector.selected >>> 0);
  writeCString(address(0x4B7540), 'H');
  writeCString(address(0x4B7544), 'U');
  address(0x4867F8).writeU32(vector.width >>> 0);
  address(0x4867FC).writeU32(vector.height >>> 0);
  address(0x4B077C).writeU32(vector.global_level >>> 0);
  const handles = [0x4B6BA8, 0x4B6BAC, 0x4B6BB0, 0x4B6BB4, 0x4B6BB8];
  for (const rva of handles) address(rva).writePointer(address(rva));

  records.writeByteArray(new Uint8Array(0x73 * recordSize));
  const unit = records;
  unit.add(0x05).writeU8(vector.team & 0xff);
  for (const offset of [0x18, 0x1a, 0x19, 0x1b, 0x1c]) {
    unit.add(offset).writeU8(3);
  }

  const action = address(0x4A1B68);
  action.writeByteArray(new Uint8Array(0x48));
  action.writeU16(vector.identity & 0xffff);
  writeCString(action.add(8), vector.name_text);
  action.add(0x2b).writeU8(vector.class & 0xff);
  action.add(0x2c).writeU8(vector.level & 0xff);
  refresh(action, ptr(0x600000));
  return 'name=' + vector.case + ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in source:
    vector = {'case': row['case']}
    vector['selected'] = int(row['selected'], 16)
    vector['table'] = [int(row[name], 16)
                       for name in ('a0', 'a1', 'a2', 'a3')]
    for name in ('identity', 'team', 'level', 'width', 'height'):
      vector[name] = int(row[name], 16)
    vector['unit_index'] = int(row['unit'], 16)
    vector['class'] = int(row['class'], 16)
    vector['global_level'] = int(row['global'], 16)
    vector['name_text'] = row['name_text']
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

  names = ('GetDlgItem', 'EnableWindow', 'ShowWindow', 'SetWindowTextA',
           'SetDlgItemTextA', 'SetDlgItemInt')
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
      raise RuntimeError('action-panel worker produced no snapshot')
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
      'suite': 'action-panel-refresh',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00478688'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-panel snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
