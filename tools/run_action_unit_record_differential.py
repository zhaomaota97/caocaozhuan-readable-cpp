#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_unit_record.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0045B5FE, 0x0045B700)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  const number = typeof value === 'number' ? value : value.toUInt32();
  return (number >>> 0).toString(16).padStart(8, '0');
}
function hex8(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text + ';'; }
function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (stackArgumentCount !== 0)
    stub.add(code.length - 2).writeU16(stackArgumentCount * 4);
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

const initialize = new NativeCallback(receiver => {
  event('init');
  return receiver;
}, 'pointer', ['pointer'], 'mscdecl');
const lookup = new NativeCallback(index => {
  event('lookup:' + hex8(index));
  return ptr((0x4b2c50 + (index & 0xff) * 0x24) >>> 0);
}, 'pointer', ['uint'], 'mscdecl');
const suppressed = new NativeCallback(receiver => {
  event('suppress:' + hex8(current.suppressed));
  return current.suppressed;
}, 'uint', ['pointer'], 'mscdecl');
const unitState = new NativeCallback(receiver => {
  event('state:' + hex8(current.unitState));
  return current.unitState;
}, 'uint', ['pointer'], 'mscdecl');
const identity = new NativeCallback(receiver => {
  event('identity:' + hex32(current.identity));
  return current.identity;
}, 'uint', ['pointer'], 'mscdecl');
const coordinates = new NativeCallback(receiver => {
  event('coords');
  receiver.add(6).writeU8(current.x);
  receiver.add(7).writeU8(current.y);
  return receiver.add(6);
}, 'pointer', ['pointer'], 'mscdecl');
const copyPair = new NativeCallback((receiver, source) => {
  event('copy:' + hex8(source.readU8()) + ',' +
        hex8(source.add(1).readU8()));
  receiver.writeU8(source.readU8());
  receiver.add(1).writeU8(source.add(1).readU8());
  return receiver;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const queue = new NativeCallback((receiver, value, x, y) => {
  event('queue:' + hex32(receiver) + ':' + hex32(value) + ':' +
        hex32(x) + ':' + hex32(y));
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const drain = new NativeCallback(receiver => {
  event('drain:' + hex32(receiver));
}, 'void', ['pointer'], 'mscdecl');
const below23 = new NativeCallback(receiver => {
  event('class:' + hex8(current.predicate));
  return current.predicate;
}, 'uint', ['pointer'], 'mscdecl');
const actionState = new NativeCallback(receiver => {
  const index = Math.floor(
      (receiver.toUInt32() - 0x4a1b68) / 0x48) >>> 0;
  event('action-index:' + hex32(index));
  event('action-state:' + hex8(current.actionState));
  return current.actionState;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(initialize, lookup, suppressed, unitState, identity,
               coordinates, copyPair, queue, drain, below23, actionState);

const replacements = [
  [0x45f710, initialize, 0],
  [0x44f9a0, suppressed, 0],
  [0x418c90, unitState, 0],
  [0x45f670, identity, 0],
  [0x403360, coordinates, 0],
  [0x4065a0, copyPair, 1],
  [0x45b910, queue, 3],
  [0x44c601, drain, 0],
  [0x406710, below23, 0],
  [0x418d80, actionState, 0]
];
for (const [rva, callback, argumentCount] of replacements) {
  Interceptor.replace(address(rva),
      makeThiscallCallbackWrapper(callback, argumentCount));
}
const queueNotification = new NativeFunction(
    address(0x45b5fe), 'void', ['pointer', 'uint'], 'thiscall');
const copyRecord = new NativeFunction(
    address(0x45b700), 'pointer', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(queueNotification, copyRecord);

function recordHex(pointer) {
  let result = '';
  for (let index = 0; index < 0x24; index += 1)
    result += hex8(pointer.add(index).readU8());
  return result;
}
function snapshot(vector) {
  current = vector;
  events = '';
  if (vector.function === 'B5FE') {
    queueNotification(ptr(0x12345678), vector.unitIndex);
    return 'B5FE_events=' + events;
  }
  const source = Memory.alloc(0x24);
  const destination = Memory.alloc(0x24);
  destination.writeByteArray(vector.destination);
  if (vector.sameBuffer) {
    destination.writeByteArray(vector.source);
    const returned = copyRecord(destination, destination);
    return 'B700_result=' + (returned.equals(destination) ? '1' : '0') +
        '_events=' + events + 'bytes=' + recordHex(destination);
  }
  source.writeByteArray(vector.source);
  const returned = copyRecord(destination, source);
  return 'B700_result=' + (returned.equals(destination) ? '1' : '0') +
      '_events=' + events + 'bytes=' + recordHex(destination);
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
  manifest = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in manifest['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def byte_array(text):
  return [int(text[index:index + 2], 16) for index in range(0, len(text), 2)]


def load_vectors(path):
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter=chr(9)):
      result.append({
          'name': row['case'],
          'function': row['function'],
          'unitIndex': int(row['unit_index'], 16),
          'suppressed': int(row['suppressed'], 16),
          'unitState': int(row['unit_state'], 16),
          'identity': int(row['identity'], 16),
          'x': int(row['x'], 16),
          'y': int(row['y'], 16),
          'source': byte_array(row['source']),
          'destination': byte_array(row['destination']),
          'predicate': int(row['predicate'], 16),
          'actionState': int(row['action_state'], 16),
          'sameBuffer': row['same_buffer'] == '1',
      })
  if not result:
    raise ValueError('action unit record vector file is empty')
  return result


def run_native(vectors, executable, working_directory):
  import frida
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description'))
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
    if not finished.wait(45):
      raise RuntimeError('action unit record worker produced no snapshot')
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
  working = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  vectors = load_vectors(vectors_path)
  native_rows = run_native(vectors, executable, working)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual == expected:
        continue
      name = vectors[index]['name'] if index < len(vectors) else '<missing>'
      print('mismatch at row ' + str(index) + ': ' + name)
      print('C++:    ' + actual)
      print('native: ' + expected)
      break
    return 1

  output = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-unit-record',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output,
      'functions': [f'0x{value:08X}' for value in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-unit-record snapshots match')
  print('output sha256: ' + output)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
