#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_action_commit.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046BEFB,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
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
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index++) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

const lookup = new NativeCallback((controller, action) => {
  event('lookup=' + hex32(offset(controller)) + ':' +
        hex32(action & 0xff));
  return current.lookup & 0xff;
}, 'int', ['pointer', 'uint'], 'thiscall');
const count = new NativeCallback(() => {
  event('count');
  return current.count & 0xff;
}, 'int', ['pointer'], 'thiscall');
const sound = new NativeCallback((state, value) => {
  event('sound=' + hex32(value));
}, 'void', ['pointer', 'int'], 'thiscall');
const remove = new NativeCallback((receiver, action) => {
  event('remove=' + hex32(offset(receiver)) + ':' + hex32(action & 0xff));
  return current.remove >>> 0;
}, 'int', ['pointer', 'uint'], 'thiscall');
const notify = new NativeCallback((receiver, action) => {
  event('notify=' + hex32(offset(receiver)) + ':' + hex32(action & 0xff));
}, 'void', ['pointer', 'uint'], 'thiscall');
const overview = new NativeCallback(receiver => {
  event('overview=' + hex32(offset(receiver)));
}, 'void', ['pointer'], 'thiscall');
const word = new NativeCallback(controller => {
  event('word=' + hex32(offset(controller)));
  return current.word >>> 0;
}, 'int', ['pointer'], 'thiscall');
const toggle = new NativeCallback(action => {
  event('toggle=' + hex32(action));
}, 'void', ['uint'], 'mscdecl');
const layout = new NativeCallback(secondary => {
  event('layout=' + hex32(offset(secondary)));
}, 'void', ['pointer'], 'thiscall');
keepAlive.push(lookup, count, sound, remove, notify, overview, word, toggle,
               layout);

Interceptor.replace(address(0x4065f0), lookup);
Interceptor.replace(address(0x40d6e0), count);
Interceptor.replace(address(0x4746ad), sound);
Interceptor.replace(address(0x468cdc), remove);
Interceptor.replace(address(0x46942a), notify);
Interceptor.replace(address(0x4698af), overview);
Interceptor.replace(address(0x409500), word);
Interceptor.replace(address(0x479a01), toggle);
Interceptor.replace(address(0x4640cd), layout);
Interceptor.flush();

const commit = new NativeFunction(
    address(0x46befb), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(commit);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x700);
  receiverBase = object;
  object.writeByteArray(new Array(0x700).fill(0xa5));
  object.add(0x20).writePointer(object.add(0x100));
  object.add(0x24).writePointer(object.add(0x500));
  commit(object, vector.action >>> 0);
  return events + 'state=' + hex32(fnv1a(object.add(0x100), 0x600));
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
    rows = list(csv.DictReader(stream, delimiter='	'))
  if len(rows) == 0:
    raise ValueError('action dialog action commit vector file is empty')
  return [{
      'name': row['name'],
      'action': int(row['action'], 16),
      'lookup': int(row['lookup'], 16),
      'count': int(row['count'], 16),
      'remove': int(row['remove'], 16),
      'word': int(row['word'], 16),
  } for row in rows]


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
      raise RuntimeError('action dialog action commit worker produced no snapshot')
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
      'suite': 'action-dialog-action-commit',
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
  print(f'PASS: {len(vectors)} action dialog action commit snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
