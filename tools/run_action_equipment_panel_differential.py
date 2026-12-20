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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_equipment_panel.tsv'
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
  return current.found !== 0 ? ptr(0x700000) : ptr(0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('m=' + hex8(window.toUInt32()) + ':' + hex8(message) + ':' +
        hex8(wparam.toUInt32()) + ':' + hex8(lparam.toUInt32()));
  return ptr(0);
}, 'pointer', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(getItem, sendMessage);
replaceIat('GetDlgItem', getItem);
replaceIat('SendMessageA', sendMessage);

const initList = new NativeCallback((_object, count, values) => {
  event('l=' + ((count >>> 0) & 0xff) + ':' + values.readU32() + ':' +
        values.add(4).readU32());
  return 0;
}, 'int', ['pointer', 'int', 'pointer'], 'mscdecl');
const populate = new NativeCallback(() => { event('p'); return 0; },
                                    'int', ['pointer'], 'mscdecl');
const addSlot = new NativeCallback((_object, row, slot) => {
  event('a=' + (row >>> 0) + ':' + (slot >>> 0));
  return 0;
}, 'int', ['pointer', 'int', 'int'], 'mscdecl');
const layout = new NativeCallback(() => { event('y'); return 0; },
                                  'int', ['pointer'], 'mscdecl');
const selectRow = new NativeCallback((_object, row, enabled) => {
  event('z=' + (row >>> 0) + ':' + (enabled >>> 0));
  return 0;
}, 'int', ['pointer', 'int', 'int'], 'mscdecl');
keepAlive.push(initList, populate, addSlot, layout, selectRow);
Interceptor.replace(address(0x463CFB), makeThiscallCallbackWrapper(initList, 2));
Interceptor.replace(address(0x4654E1), makeThiscallCallbackWrapper(populate, 0));
Interceptor.replace(address(0x463D83), makeThiscallCallbackWrapper(addSlot, 2));
Interceptor.replace(address(0x4640CD), makeThiscallCallbackWrapper(layout, 0));
Interceptor.replace(address(0x464D2B), makeThiscallCallbackWrapper(selectRow, 2));

const refreshPanel = new NativeFunction(address(0x478615), 'void',
                                        ['pointer'], 'mscdecl');
const refreshObject = new NativeFunction(address(0x4658C0), 'void',
                                         ['pointer'], 'thiscall');
keepAlive.push(refreshPanel, refreshObject);

function clear(target, size) { target.writeByteArray(new Uint8Array(size)); }

function fnv1a(target, size) {
  let hash = 2166136261;
  for (let index = 0; index < size; index++) {
    hash = Math.imul(hash ^ target.add(index).readU8(), 16777619) >>> 0;
  }
  return hash;
}

function seedObject(target, vector) {
  clear(target, 0x60);
  target.add(0x14).writeU8(vector.object_count & 0xff);
  target.add(0x10).writePointer(ptr(vector.window));
}

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x4B7504).writeU32(vector.selected);
  const table = address(0x4B6CF0);
  for (let index = 0; index < 0x200; index++) {
    table.add(index * 4).writeU32(0xFFFFFFFF);
  }
  if (vector.selected < 0x200) {
    table.add(vector.selected * 4).writeU32(vector.action);
  }
  const record = address(0x4A1B68 + vector.action * 0x48);
  clear(record, 0x48);
  record.add(0x2B).writeU8(vector.class_index & 0xff);
  record.add(0x2C).writeU8(vector.level & 0xff);

  const equipment = address(0x4AF4C0);
  clear(equipment, 0x1288);
  for (let slot = 0; slot < 0x44; slot++) {
    equipment.add(slot * 0x46 + 0x11 + vector.class_index)
        .writeU8((slot + vector.pattern) & 0xff);
  }

  const fixedObject = address(0x4B6C78);
  seedObject(fixedObject, vector);
  const localObject = Memory.alloc(0x60);
  seedObject(localObject, vector);
  if (vector.operation === 'panel') {
    refreshPanel(ptr(0x600000));
  } else {
    refreshObject(localObject);
  }
  return 'name=' + vector.case + ' selected=' +
      hex8(address(0x4B7504).readU32()) + ' object=' +
      hex8(fnv1a(localObject, 0x60)) + ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('equipment-panel vector file is empty')
  vectors = []
  for row in source:
    vector = {'case': row['case'], 'operation': row['operation']}
    for name in ('selected', 'action', 'object_count', 'window', 'found',
                 'level', 'pattern'):
      vector[name] = int(row[name], 16)
    vector['class_index'] = int(row['class'], 16)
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

  names = ('GetDlgItem', 'SendMessageA')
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
      raise RuntimeError('equipment-panel worker produced no snapshot')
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
      'suite': 'action-equipment-panel',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00409580', '0x004658C0', '0x00478615'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-equipment-panel snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
