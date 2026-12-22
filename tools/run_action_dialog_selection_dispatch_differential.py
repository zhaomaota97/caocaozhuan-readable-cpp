#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_selection_dispatch.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046B3DA, 0x0046B671)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function bytesHex(pointer, count) {
  let result = '';
  for (let index = 0; index < count; index += 1)
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  return result;
}
function event(text) { events += text + ';'; }

const selectedStorage = Memory.alloc(3);
const selectEntry = new NativeCallback((receiver, index) => {
  event('select=' + hex32(index));
  selectedStorage.writeByteArray(current.selected);
  return selectedStorage;
}, 'pointer', ['pointer', 'int'], 'thiscall');
const gateEntry = new NativeCallback((receiver, index) => {
  event('gate=' + hex32(index) + ':' + hex32(current.gate));
  return current.gate;
}, 'uint32', ['pointer', 'int'], 'thiscall');
const soundEntry = new NativeCallback(() => {
  event('sound');
}, 'void', [], 'mscdecl');
const affordabilityEntry = new NativeCallback((receiver, selected) => {
  event('affordability=' + bytesHex(selected, 3));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const quantityEntry = new NativeCallback((receiver, selected) => {
  event('quantity=' + bytesHex(selected, 3));
}, 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(selectEntry, gateEntry, soundEntry, affordabilityEntry,
               quantityEntry);
Interceptor.replace(address(0x463f9c), selectEntry);
Interceptor.replace(address(0x465392), soundEntry);
Interceptor.replace(address(0x46b043), affordabilityEntry);
Interceptor.replace(address(0x46b479), quantityEntry);
Interceptor.flush();

const vtable = Memory.alloc(0x24);
vtable.add(0x20).writePointer(gateEntry);
const selectionDispatch = new NativeFunction(
    address(0x46b3da), 'void', ['pointer', 'int'], 'thiscall');
const quantityDispatch = new NativeFunction(
    address(0x46b671), 'void', ['pointer', 'int'], 'thiscall');
keepAlive.push(selectionDispatch, quantityDispatch);
function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x100);
  object.writeByteArray(new Array(0x100).fill(0xa5));
  object.writePointer(vtable);
  if (vector.operation === 'gate') {
    selectionDispatch(object, vector.argument | 0);
  } else {
    quantityDispatch(object, vector.argument | 0);
  }
  return events;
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
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter=chr(9)))
  if len(rows) == 0:
    raise ValueError('selection dispatch vector file is empty')
  return [{
      'name': row['name'],
      'operation': row['operation'],
      'argument': int(row['argument'], 16),
      'selected': [int(row['selected'][index:index + 2], 16)
                   for index in range(0, 6, 2)],
      'gate': int(row['gate'], 16),
  } for row in rows]


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', ''))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if finished.wait(45) is False:
      raise RuntimeError('selection dispatch worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["name"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-selection-dispatch',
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
  print(f'PASS: {len(vectors)} selection dispatch snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
