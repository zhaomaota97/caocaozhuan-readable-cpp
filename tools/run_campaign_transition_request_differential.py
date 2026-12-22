#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'campaign_transition_request.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0040D79C,)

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
function hexByte(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text + ';'; }
function bytesHex(pointer, count) {
  let result = '';
  for (let index = 0; index < count; index += 1)
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  return result;
}

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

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

const initializeObject = new NativeCallback(object => {
  event('init');
  return object;
}, 'pointer', ['pointer'], 'mscdecl');
const destroyObject = new NativeCallback(() => {
  event('destroy');
}, 'void', ['pointer'], 'mscdecl');
const titleAction = new NativeCallback((mode, argumentsPointer) => {
  event('title=' + hex32(mode) + ':' + hex32(argumentsPointer));
  return 1;
}, 'uint32', ['uint32', 'pointer'], 'mscdecl');
const readBand = new NativeCallback(() => 0, 'uint8', ['pointer'], 'mscdecl');
const openDetail = new NativeCallback((dialog, resource, parent) => {
  event('detail=' + hex32(dialog.add(0x0c).readU8()) + ':' +
        hex32(dialog.add(0x0e).readU8()) + ':' +
        hex32(dialog.add(0x0f).readU8()));
  return 1;
}, 'int', ['pointer', 'uint32', 'pointer'], 'mscdecl');

keepAlive.push(initializeObject, destroyObject, titleAction, readBand,
               openDetail);
Interceptor.replace(address(0x40e0b0),
                    makeThiscallWrapper(initializeObject, 0));
Interceptor.replace(address(0x40e120),
                    makeThiscallWrapper(destroyObject, 0));
Interceptor.replace(address(0x42f699),
                    makeCdeclWrapper(titleAction, 2));
Interceptor.replace(address(0x40c6ea),
                    makeThiscallWrapper(readBand, 0));
Interceptor.replace(address(0x46d098),
                    makeThiscallWrapper(openDetail, 2));
Interceptor.flush();

const insertRequest = new NativeFunction(
    address(0x40d79c), 'uint8',
    ['pointer', 'uint8', 'uint8', 'uint8'], 'thiscall');
keepAlive.push(insertRequest);
const kTableSize = 0x13 + 200 * 3;

function snapshot(vector) {
  current = vector;
  events = '';
  const table = Memory.alloc(kTableSize);
  table.writeByteArray(new Array(kTableSize).fill(0xa5));
  for (const slot of vector.blanks)
    table.add(0x13 + slot * 3).writeU8(0xff);
  const result = insertRequest(table, vector.target & 0xff,
                               vector.index & 0xff, vector.extra & 0xff);
  return 'name=' + vector.name + ' result=' + hexByte(result) +
      ' table=' + bytesHex(table, kTableSize) + ' events=' + events;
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
      if row['blanks'] == 'all':
        blanks = list(range(200))
      elif row['blanks'] == 'none':
        blanks = []
      else:
        blanks = [int(item, 16) for item in row['blanks'].split(',')]
      vectors.append({
          'name': row['name'],
          'target': int(row['target'], 16),
          'index': int(row['index'], 16),
          'extra': int(row['extra'], 16),
          'blanks': blanks,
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
      raise RuntimeError('transition request worker produced no snapshot')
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
      'suite': 'campaign-transition-request',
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
  print(f'PASS: {len(vectors)} transition request snapshots match')
  print(f'output sha256: {output_digest}')
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
