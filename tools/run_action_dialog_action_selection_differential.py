#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_action_selection.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046A89E,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let receiverBase = null;
let events = '';
let lookupCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function pointerAt(value) {
  return value === 0 ? ptr(0) : receiverBase.add(value);
}
function digest(pointer, size) {
  let hash = 1469598103934665603n;
  const prime = 1099511628211n;
  for (let index = 0; index < size; index++) {
    hash ^= BigInt(pointer.add(index).readU8());
    hash = BigInt.asUintN(64, hash * prime);
  }
  return hash;
}

const lookup = new NativeCallback((controller, selection) => {
  const call = ++lookupCalls;
  const result = call === 1 ? current.firstLookup : current.secondLookup;
  event('lookup=' + hex32(offset(controller)) + ':' +
        hex32(selection & 0xff) + ':' + hex32(call) + ':' + hex32(result));
  return result;
}, 'int', ['pointer', 'uint'], 'thiscall');
const read2f = new NativeCallback((controller, selection) => {
  event('state-2f=' + hex32(offset(controller)) + ':' +
        hex32(selection & 0xff) + ':' + hex32(current.value2f));
  return current.value2f;
}, 'int', ['pointer', 'uint'], 'thiscall');
const read30 = new NativeCallback((controller, selection) => {
  event('state-30=' + hex32(offset(controller)) + ':' +
        hex32(selection & 0xff) + ':' + hex32(current.value30));
  return current.value30;
}, 'int', ['pointer', 'uint'], 'thiscall');
const commit = new NativeCallback((window, lookupValue, value2f, value30) => {
  event('commit=' + hex32(offset(window)) + ':' +
        hex32(lookupValue & 0xff) + ':' + hex32(value2f & 0xff) + ':' +
        hex32(value30 & 0xff));
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

keepAlive.push(lookup, read2f, read30, commit);
Interceptor.replace(address(0x4065f0), lookup);
Interceptor.replace(address(0x4095e0), read2f);
Interceptor.replace(address(0x409680), read30);
Interceptor.replace(address(0x40bef7), commit);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = '';
  lookupCalls = 0;
  const object = Memory.alloc(0x4000);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x4000).fill(0xa5));
  object.add(0x04).writePointer(object.add(0x300));
  object.add(0x20).writePointer(pointerAt(vector.controllerOffset));
  const before = digest(object, 0x4000);
  const invoke = new NativeFunction(
      address(0x46a89e), 'void', ['pointer', 'uint32'], 'thiscall');
  invoke(object, vector.selection >>> 0);
  const after = digest(object, 0x4000);
  return events + 'unchanged=' + (before === after ? '1' : '0') + ';';
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe digest is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  with path.open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['name'],
          'selection': int(row['selection'], 16),
          'firstLookup': int(row['firstLookup'], 16),
          'secondLookup': int(row['secondLookup'], 16),
          'value2f': int(row['value2f'], 16),
          'value30': int(row['value30'], 16),
          'controllerOffset': int(row['controllerOffset'], 16),
      })
  return vectors


def run_native(vectors, executable, working_directory):
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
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
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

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
      raise RuntimeError('action dialog selection worker produced no snapshot')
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
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        name = vectors[index]['name'] if index < len(vectors) else '<extra>'
        print('mismatch at row ' + str(index) + ': ' + name)
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-action-selection',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'procedures': [f'0x{value:08X}' for value in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-dialog action-selection snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
