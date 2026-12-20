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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_detail_panel.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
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
  throw new Error('detail text exceeded 255 bytes');
}
function hexPointer(pointer) {
  return (pointer.toUInt32() >>> 0).toString(16).padStart(8, '0');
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

function makeThiscallCdeclCleanupWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const entryStrings = [];
for (let unit = 0; unit < 0x68; unit++) {
  const value = Memory.allocUtf8String('E' + (unit % 10));
  entryStrings.push(value);
  keepAlive.push(value);
}

const getItem = new NativeCallback((_dialog, id) => {
  event('g=' + (id | 0));
  if (id === 0x56f && current.found === 0) return ptr(0);
  return ptr(0x700000 + (id | 0) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('s=' + controlId(window) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setItemText = new NativeCallback((_dialog, id, text) => {
  event('w=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const setWindowText = new NativeCallback((window, text) => {
  event('n=' + controlId(window) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setItemInt = new NativeCallback((_dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const redraw = new NativeCallback((window, _rect, _region, flags) => {
  event('r=' + controlId(window) + ':' + (flags >>> 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
keepAlive.push(getItem, showWindow, setItemText, setWindowText, setItemInt,
               redraw);
replaceIat('GetDlgItem', getItem);
replaceIat('ShowWindow', showWindow);
replaceIat('SetDlgItemTextA', setItemText);
replaceIat('SetWindowTextA', setWindowText);
replaceIat('SetDlgItemInt', setItemInt);
replaceIat('RedrawWindow', redraw);

const recordUnit = new NativeCallback((_record, index) => {
  event('u=' + (index | 0) + ':' + (current.units[index] >>> 0));
  return current.units[index] & 0xff;
}, 'uint', ['pointer', 'int'], 'mscdecl');
const recordValue = new NativeCallback((_record, index) => {
  event('v=' + (index | 0) + ':' + (current.values[index] >>> 0));
  return current.values[index] & 0xff;
}, 'uint', ['pointer', 'int'], 'mscdecl');
keepAlive.push(recordUnit, recordValue);
Interceptor.replace(address(0x4065f0), makeThiscallCallbackWrapper(recordUnit, 1));
Interceptor.replace(address(0x4095e0), makeThiscallCallbackWrapper(recordValue, 1));

const resolveEntry = new NativeCallback(entry => {
  const unit = ((entry.toUInt32() - 0x4a1140) / 0x19) | 0;
  event('e=' + unit);
  return entryStrings[unit];
}, 'pointer', ['pointer'], 'mscdecl');
const formatUnit = new NativeCallback((_record, output, unit, value) => {
  event('d=' + (unit >>> 0) + ':' + (value >>> 0));
  output.writeUtf8String('D' + ((unit >>> 0) % 10));
  return 0;
}, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');
const colorField = new NativeCallback(entry => {
  const unit = ((entry.toUInt32() - 0x4a1140) / 0x19) | 0;
  const row = current.units.indexOf(unit);
  const color = row >= 0 ? current.colors[row] : 0;
  event('c=' + unit + ':' + (color >>> 0));
  return color & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const setColor = new NativeCallback((object, value) => {
  event('k=' + hexPointer(object) + ':' + (value >>> 0));
  return 0;
}, 'int', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(resolveEntry, formatUnit, colorField, setColor);
Interceptor.replace(address(0x45f710),
                    makeThiscallCallbackWrapper(resolveEntry, 0));
Interceptor.replace(address(0x462005),
                    makeThiscallCdeclCleanupWrapper(formatUnit, 3));
Interceptor.replace(address(0x472c70),
                    makeThiscallCallbackWrapper(colorField, 0));
Interceptor.replace(address(0x4633cf),
                    makeThiscallCallbackWrapper(setColor, 1));

const refresh = new NativeFunction(address(0x476eab), 'void',
                                   ['pointer', 'pointer'], 'thiscall');
keepAlive.push(refresh);

function snapshot(vector) {
  current = vector;
  events = '';
  const record = Memory.alloc(0x48);
  record.writeByteArray(new Array(0x48).fill(0));
  for (let index = 0; index < 3; index++) {
    record.add(0x2e + index * 3).writeU8(vector.units[index] & 0xff);
    record.add(0x2f + index * 3).writeU8(vector.values[index] & 0xff);
  }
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
    raise ValueError('detail-panel vector file is empty')
  vectors = []
  for row in source:
    vector = {'case': row['case'], 'found': int(row['found'], 16),
              'units': [], 'values': [], 'colors': []}
    for index in range(3):
      vector['units'].append(int(row['unit' + str(index)], 16))
      vector['values'].append(int(row['value' + str(index)], 16))
      vector['colors'].append(int(row['color' + str(index)], 16))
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

  names = ('GetDlgItem', 'ShowWindow', 'SetDlgItemTextA', 'SetWindowTextA',
           'SetDlgItemInt', 'RedrawWindow')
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
      raise RuntimeError('detail-panel worker produced no snapshot')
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
    'suite': 'action-detail-panel',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(vectors),
    'outputSha256': output_digest,
    'functions': ['0x00476EAB'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-detail snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
