#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_entry_helpers.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046B41F, 0x0046B742, 0x0046B6B6)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function bytesHex(pointer, count) {
  let result = '';
  for (let index = 0; index < count; index += 1)
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  return result;
}
function event(text) { events += text + ';'; }

function makeThiscallWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9,
            0xc2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + externalArguments * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const selectedStorage = Memory.alloc(3);
const selectEntry = new NativeCallback((receiver, index) => {
  event('select=' + hex32(index));
  selectedStorage.writeByteArray(current.selected);
  return selectedStorage;
}, 'pointer', ['pointer', 'int'], 'mscdecl');
const conditionValue = new NativeCallback((entry, modifier) => {
  const index = Math.floor((entry.toUInt32() - address(0x4a1140).toUInt32()) /
                           0x19) & 0xff;
  event('condition=' + hex32(index) + ':' + hex32(modifier & 0xff));
  return current.condition >>> 0;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');
const dispatchAction = new NativeCallback((receiver, actionRecord) => {
  event('dispatch=' + bytesHex(actionRecord, 8));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(selectEntry, conditionValue, dispatchAction);
Interceptor.replace(address(0x463f9c), makeThiscallWrapper(selectEntry, 1));
Interceptor.replace(address(0x40c7a9),
                    makeThiscallWrapper(conditionValue, 1));
Interceptor.replace(address(0x473080),
                    makeThiscallWrapper(dispatchAction, 1));
Interceptor.flush();

const modifiedAvailable = new NativeFunction(
    address(0x46b41f), 'uint32', ['pointer', 'int'], 'thiscall');
const plainAvailable = new NativeFunction(
    address(0x46b742), 'uint32', ['pointer', 'int'], 'thiscall');
const registerCommand = new NativeFunction(
    address(0x46b6b6), 'void', ['pointer', 'uint32'], 'thiscall');
keepAlive.push(modifiedAvailable, plainAvailable, registerCommand);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x900);
  object.writeByteArray(new Array(0x900).fill(0xa5));
  let result = 0;
  let slotBytes = '';
  if (vector.operation === 'modified') {
    result = modifiedAvailable(object, vector.argument | 0) >>> 0;
  } else if (vector.operation === 'plain') {
    result = plainAvailable(object, vector.argument | 0) >>> 0;
  } else {
    registerCommand(object, vector.argument >>> 0);
    const command = vector.argument & 0xff;
    const slotIndex = (command - 0x57) & 0xff;
    const slot = object.add(0x50 + slotIndex * 8);
    slotBytes = bytesHex(slot, 8);
  }
  return 'name=' + vector.name + ' result=' + hex32(result) + ' events=' +
      events + ' slot=' + slotBytes;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      selected = row['selected']
      if len(selected) != 6:
        raise ValueError('invalid selected triplet')
      vectors.append({
          'name': row['name'],
          'operation': row['operation'],
          'argument': int(row['argument'], 16),
          'selected': [int(selected[index:index + 2], 16)
                       for index in range(0, 6, 2)],
          'condition': int(row['condition'], 16),
      })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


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
    if not finished.wait(60):
      raise RuntimeError('dialog entry worker produced no snapshot')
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
      'suite': 'action-dialog-entry-helpers',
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
  print(f'PASS: {len(vectors)} dialog entry snapshots match')
  print(f'output sha256: {output_digest}')
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
