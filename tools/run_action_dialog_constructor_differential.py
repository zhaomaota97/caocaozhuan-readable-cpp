#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_constructor.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046BFA5,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let receiverBase = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) {
  return (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

const initialize = new NativeCallback(subobject => {
  event('init=' + hex32(offset(subobject)));
  return subobject;
}, 'pointer', ['pointer'], 'mscdecl');
const storePrimary = new NativeCallback((subobject, value) => {
  event('store-primary=' + hex32(offset(subobject)) + ':' +
        hex32(value - receiverBase.toUInt32()));
  subobject.add(0x50).writeU32(value >>> 0);
}, 'void', ['pointer', 'uint'], 'mscdecl');
const storeSecondary = new NativeCallback((subobject, value) => {
  event('store-secondary=' + hex32(offset(subobject)) + ':' +
        hex32(value - receiverBase.toUInt32()));
  subobject.add(0x24).writeU32(value >>> 0);
}, 'void', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(initialize, storePrimary, storeSecondary);
Interceptor.replace(address(0x4730b0),
                    makeThiscallCallbackWrapper(initialize, 0, 0));
Interceptor.replace(address(0x4730d0),
                    makeThiscallCallbackWrapper(initialize, 0, 0));
Interceptor.replace(address(0x472a30),
                    makeThiscallCallbackWrapper(storePrimary, 1, 1));
Interceptor.replace(address(0x472fd0),
                    makeThiscallCallbackWrapper(storeSecondary, 1, 1));
Interceptor.flush();

const construct = new NativeFunction(
    address(0x46bfa5), 'pointer', ['pointer'], 'thiscall');
keepAlive.push(construct);
function snapshot(vector) {
  events = '';
  const receiver = Memory.alloc(0x700);
  receiverBase = receiver;
  const bytes = new Uint8Array(0x700);
  for (let index = 0; index < bytes.length; index += 1)
    bytes[index] = (vector.seed + index) & 0xff;
  receiver.writeByteArray(bytes);
  const returned = construct(receiver);
  event('return=' + (returned.equals(receiver) ? '1' : '0'));
  receiver.add(0x58).writeU32(0x6a0);
  receiver.add(0x6c4).writeU32(0x08);
  event('words=' + hex32(receiver.add(0).readU32()) + ':' +
        hex32(receiver.add(8).readU32()) + ':' +
        hex32(receiver.add(0x50).readU32()) + ':' +
        hex32(receiver.add(0x58).readU32()) + ':' +
        hex32(receiver.add(0x6a0).readU32()) + ':' +
        hex32(receiver.add(0x6c4).readU32()));
  const state = fnv1a(receiver, 0x700);
  return events + 'state=' + hex32(state);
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
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError('action dialog constructor vector file is empty')
  return [{'name': row['name'], 'seed': int(row['seed'], 16)}
          for row in rows]


def run_native(vectors, executable, working_directory):
  import frida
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
      raise RuntimeError('action dialog constructor worker produced no snapshot')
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
      'suite': 'action-dialog-constructor',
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
  print(f'PASS: {len(vectors)} action dialog constructor snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
