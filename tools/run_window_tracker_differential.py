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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_tracker.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const setWindowLongIat = __SET_WINDOW_LONG_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const map = Memory.alloc(4);
const head = Memory.alloc(12);
const tail = Memory.alloc(12);
const allocation4 = Memory.alloc(4);
const allocation12 = Memory.alloc(12);
let currentVector = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function valueOf(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() >>> 0);
}
function pointer(value) { return ptr(value >>> 0); }
function tagValue(value) {
  if (value === 0) return 'null';
  if (value === map.toUInt32()) return 'map';
  if (value === head.toUInt32()) return 'head';
  if (value === tail.toUInt32()) return 'tail';
  if (value === allocation4.toUInt32()) return 'alloc4';
  if (value === allocation12.toUInt32()) return 'alloc12';
  return hex32(value);
}
function tag(pointerValue) { return tagValue(valueOf(pointerValue)); }
function nodeText(node) {
  return tag(node.readPointer()) + ':' + hex32(node.add(4).readU32()) + ':' +
      tag(node.add(8).readPointer());
}

const allocationReplacement = new NativeCallback(size => {
  events += 'alloc:' + hex32(size) + '/';
  if (currentVector.allocationSuccess === 0) return ptr(0);
  if (size === 4) return allocation4;
  if (size === 12) return allocation12;
  return ptr(0);
}, 'pointer', ['uint'], 'mscdecl');
keepAlive.push(allocationReplacement);
Interceptor.replace(address(0x480fe0), allocationReplacement);

const setWindowLongReplacement = new NativeCallback((window, index, value) => {
  events += 'setlong:' + tag(window) + ':' + hex32(index) + ':' +
      hex32(value) + '/';
  return currentVector.windowLongResult | 0;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');
keepAlive.push(setWindowLongReplacement);
const setWindowLongSlot = moduleBase.add(setWindowLongIat);
Memory.protect(setWindowLongSlot, Process.pointerSize, 'rw-');
setWindowLongSlot.writePointer(setWindowLongReplacement);

const initializeMap = new NativeFunction(
    address(0x40b8c0), 'pointer', ['pointer'], 'thiscall');
const initializeNode = new NativeFunction(
    address(0x4624a4), 'pointer', ['pointer', 'uint', 'pointer'],
    'thiscall');
const registerNode = new NativeFunction(
    address(0x46254d), 'uint', ['pointer', 'uint', 'pointer'], 'thiscall');
const installNode = new NativeFunction(
    address(0x46280a), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(initializeMap, initializeNode, registerNode, installNode);

function prepare(vector) {
  map.writePointer(ptr(0));
  head.writeByteArray(new Array(12).fill(0xcc));
  tail.writeByteArray(new Array(12).fill(0xcc));
  allocation4.writeByteArray(new Array(4).fill(0xaa));
  allocation12.writeByteArray(new Array(12).fill(0xbb));
  if (vector.headPresent !== 0) {
    map.writePointer(head);
    head.writePointer(vector.headHasNext !== 0 ? tail : ptr(0));
    head.add(4).writeU32(vector.headKey);
    head.add(8).writePointer(pointer(vector.headHolder));
  }
  tail.writePointer(ptr(0));
  tail.add(4).writeU32(vector.tailKey);
  tail.add(8).writePointer(pointer(vector.tailHolder));
  moduleBase.add(0x4b68cc - 0x400000).writePointer(
      vector.mapPresent !== 0 ? map : ptr(0));
}

function invoke(vector) {
  if (vector.operation === 0x40b8c0) {
    return initializeMap(map);
  }
  if (vector.operation === 0x4624a4) {
    return initializeNode(head, vector.window, pointer(vector.holder));
  }
  if (vector.operation === 0x46254d) {
    return pointer(registerNode(map, vector.window, pointer(vector.holder)));
  }
  if (vector.operation === 0x46280a) {
    installNode(head, vector.window);
    return ptr(0);
  }
  throw new Error('unknown tracker operation');
}

function snapshot(vector) {
  currentVector = vector;
  events = '';
  prepare(vector);
  const resultPointer = invoke(vector);
  const result = valueOf(resultPointer);
  const resultText = result <= 1 ? hex32(result) : tag(resultPointer);
  const global = moduleBase.add(0x4b68cc - 0x400000).readPointer();
  return 'name=' + vector.case + ' result=' + resultText +
      ' map=' + tag(map.readPointer()) + ' head=' + nodeText(head) +
      ' tail=' + nodeText(tail) + ' global=' + tag(global) +
      ' alloc=' + nodeText(allocation12) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      result.append({
          'case': row['case'],
          'operation': int(row['operation'], 16),
          'mapPresent': int(row['map_present'], 16),
          'headPresent': int(row['head_present'], 16),
          'headKey': int(row['head_key'], 16),
          'headHolder': int(row['head_holder'], 16),
          'headHasNext': int(row['head_has_next'], 16),
          'tailKey': int(row['tail_key'], 16),
          'tailHolder': int(row['tail_holder'], 16),
          'tailHasNext': int(row['tail_has_next'], 16),
          'window': int(row['window'], 16),
          'holder': int(row['holder'], 16),
          'allocationSuccess': int(row['allocation_success'], 16),
          'windowLongResult': int(row['window_long_result'], 16),
      })
  return result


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
      payloads.append(message.get('payload', {}))
      finished.set()

  iat = find_import_iat(executable, 'SetWindowLongA')
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__SET_WINDOW_LONG_IAT__', str(iat)))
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
      raise RuntimeError('window tracker worker produced no snapshot')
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
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'window-tracker',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0040B8C0', '0x004624A4', '0x0046254D',
                    '0x0046280A'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' window tracker snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
