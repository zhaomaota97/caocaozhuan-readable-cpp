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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_summary_panel.tsv'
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
  throw new Error('summary text exceeded 255 bytes');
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
  return (id === 0x566 && current.found === 0) ? ptr(0) :
      ptr(0x700000 + (id | 0) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setItemInt = new NativeCallback((_dialog, id, value, signed) => {
  event('i=' + (id | 0) + ':' + (value >>> 0) + ':' + (signed | 0));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const setItemText = new NativeCallback((_dialog, id, text) => {
  event('w=' + (id | 0) + ':' + hexText(text));
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const redrawWindow = new NativeCallback((window, _rect, _region, flags) => {
  event('r=' + controlId(window) + ':' + (flags >>> 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
keepAlive.push(getItem, setItemInt, setItemText, redrawWindow);
replaceIat('GetDlgItem', getItem);
replaceIat('SetDlgItemInt', setItemInt);
replaceIat('SetDlgItemTextA', setItemText);
replaceIat('RedrawWindow', redrawWindow);

const findUnit = new NativeCallback(identifier => {
  event('f=' + (current.unit >>> 0) + ':' + identifier.readU16());
  return current.unit & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const score = new NativeCallback(record => {
  event('s=' + (current.score >>> 0) + ':' + record.readU16());
  return current.score & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const team = new NativeCallback(record => {
  const index = ((record.toUInt32() - 0x4B2C50) / 0x24) | 0;
  event('t=' + index + ':' + (current.team >>> 0));
  return current.team & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(findUnit, score, team);
Interceptor.replace(address(0x477ADC), makeThiscallCallbackWrapper(findUnit, 0));
Interceptor.replace(address(0x40727B), makeThiscallCallbackWrapper(score, 0));
Interceptor.replace(address(0x425B30), makeThiscallCallbackWrapper(team, 0));

const refresh = new NativeFunction(address(0x476987), 'void',
                                   ['pointer', 'pointer'], 'thiscall');
keepAlive.push(refresh);

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x48E9A8).writeU32(vector.mode);
  const record = Memory.alloc(16);
  record.writeU16(vector.identifier & 0xffff);
  for (let offset = 2; offset < 16; offset += 2) record.add(offset).writeU16(0);
  refresh(record, ptr(0x600000));
  return 'name=' + vector.case + ' mode=' + address(0x48E9A8).readU32() +
      ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('summary-panel vector file is empty')
  vectors = []
  for row in source:
    vector = {'case': row['case']}
    for name in ('found', 'unit', 'team', 'score', 'mode', 'identifier'):
      vector[name] = int(row[name], 16)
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

  names = ('GetDlgItem', 'SetDlgItemInt', 'SetDlgItemTextA', 'RedrawWindow')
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
      raise RuntimeError('summary-panel worker produced no snapshot')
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
      'suite': 'action-summary-panel',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00476987', '0x00476A79'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-summary snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
