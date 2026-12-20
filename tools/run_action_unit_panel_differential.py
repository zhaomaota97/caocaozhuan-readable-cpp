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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_unit_panel.tsv'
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
function hexText(pointer) {
  let output = '';
  for (let index = 0; index < 0x100; index++) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += byte.toString(16).padStart(2, '0');
  }
  throw new Error('unit text exceeded 255 bytes');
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

const getItem = new NativeCallback((_dialog, id) => {
  event('g=' + (id | 0));
  if (id === 0x5a6 && current.found === 0) return ptr(0);
  return ptr(0x700000);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setItemInt = new NativeCallback((_dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const setItemText = new NativeCallback((_dialog, id, text) => {
  event('w=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
keepAlive.push(getItem, setItemInt, setItemText);
replaceIat('GetDlgItem', getItem);
replaceIat('SetDlgItemInt', setItemInt);
replaceIat('SetDlgItemTextA', setItemText);

function selectorCallback(index) {
  const callback = new NativeCallback((_record, doubled) => {
    event('q' + index + '=' + (doubled >>> 0));
    return current.selectors[index] & 0xff;
  }, 'uint', ['pointer', 'uint'], 'mscdecl');
  keepAlive.push(callback);
  return callback;
}

const selectorAddresses = [0x41de30, 0x41de70, 0x41deb0, 0x41df30, 0x41def0];
for (let index = 0; index < selectorAddresses.length; index++) {
  Interceptor.replace(address(selectorAddresses[index]),
                      makeThiscallCallbackWrapper(selectorCallback(index), 1));
}

const statusId = new NativeCallback(_record => {
  event('u=' + (current.status >>> 0));
  return current.status & 0xffff;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(statusId);
Interceptor.replace(address(0x409500),
                    makeThiscallCallbackWrapper(statusId, 0));

const formatStatus = new NativeCallback((output, status) => {
  event('f=' + (status >>> 0));
  output.writeUtf8String('S' + (status & 0xff).toString(16)
      .toUpperCase().padStart(2, '0'));
}, 'void', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(formatStatus);
Interceptor.replace(address(0x40bfe8), formatStatus);

const configuration = new NativeCallback(status => {
  event('c=' + (status >>> 0));
  return current.visible ? 1 : 0;
}, 'int', ['uint'], 'mscdecl');
keepAlive.push(configuration);
Interceptor.replace(address(0x41a190), configuration);

const refresh = new NativeFunction(address(0x4783c1), 'void',
                                   ['pointer', 'pointer'], 'thiscall');
keepAlive.push(refresh);

function snapshot(vector) {
  current = vector;
  events = '';
  const record = Memory.alloc(0x48);
  record.writeByteArray(new Array(0x48).fill(0));
  record.writeU16(vector.status & 0xffff);
  record.add(0x27).writeU8(vector.counts[0] & 0xff);
  record.add(0x29).writeU8(vector.counts[1] & 0xff);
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
    raise ValueError('unit-panel vector file is empty')
  vectors = []
  for row in source:
    vector = {
        'case': row['case'],
        'found': int(row['found'], 16),
        'status': int(row['status'], 16),
        'selectors': [int(row['selector' + str(index)], 16)
                      for index in range(5)],
        'visible': int(row['visible'], 16),
        'counts': [int(row['count0'], 16), int(row['count1'], 16)],
    }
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

  names = ('GetDlgItem', 'SetDlgItemInt', 'SetDlgItemTextA')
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
      raise RuntimeError('unit-panel worker produced no snapshot')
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
      'suite': 'action-unit-panel',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004783C1'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-unit snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
