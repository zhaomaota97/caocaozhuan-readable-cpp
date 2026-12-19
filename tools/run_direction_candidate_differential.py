#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'direction_candidate.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  events += text + '/';
}

const boundsCallback = new NativeCallback(position => {
  event('bounds:' + hex8(position.readU8()) + ':' +
        hex8(position.add(1).readU8()));
  return current.bounds & 0xffffffff;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(boundsCallback);
Interceptor.replace(address(0x435cd1), boundsCallback);

const occupantCallback = new NativeCallback(position => {
  event('occupant:' + hex8(position.readU8()) + ':' +
        hex8(position.add(1).readU8()));
  return current.occupant & 0xff;
}, 'int', ['pointer'], 'mscdecl');
keepAlive.push(occupantCallback);
Interceptor.replace(address(0x435884), occupantCallback);

const object = Memory.alloc(8);
const output = Memory.alloc(4);

const groupCallback = new NativeCallback(record => {
  if (record.equals(object)) {
    const group = current.objectGroup & 0xff;
    event('group:object:' + hex8(group));
    return group;
  }
  const value = record.toUInt32();
  const index = value < 0x4b2c50
      ? 0xffffffff : Math.floor((value - 0x4b2c50) / 0x24);
  const group = current.targetGroup & 0xff;
  event('group:target:' + hex8(index) + ':' + hex8(group));
  return group;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(groupCallback);
Interceptor.replace(address(0x406710), groupCallback);

const addDirection = new NativeFunction(
    address(0x435bf2), 'pointer',
    ['pointer', 'uint', 'uint', 'pointer', 'uint'], 'thiscall');
keepAlive.push(addDirection);

function snapshot(vector) {
  current = vector;
  events = '';
  output.writeByteArray([0xcc, 0xcc, 0xcc, 0xcc]);
  const result = addDirection(
      object, vector.first, vector.second, output, vector.filter);
  return 'name=' + vector.name +
      ' result=' + hex8(result.sub(output).toUInt32()) +
      ' byte=' + hex8(output.readU8()) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def parse_number(text):
  return int(text, 16)


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'objectGroup': parse_number(row['object_group']),
          'targetGroup': parse_number(row['target_group']),
          'bounds': parse_number(row['bounds']),
          'occupant': parse_number(row['occupant']),
          'filter': parse_number(row['filter']),
          'first': parse_number(row['first']),
          'second': parse_number(row['second']),
          'resultOffset': parse_number(row['result_offset']),
          'resultByte': parse_number(row['result_byte']),
      })
  if not rows:
    raise ValueError('direction-candidate vector file is empty')
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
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
    if not finished.wait(30):
      raise RuntimeError('direction-candidate worker produced no snapshot')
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
  parser.add_argument('--case')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows
                if line.startswith('name=' + args.case + ' ')]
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
    'suite': 'direction-candidate',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(vectors),
    'outputSha256': output_digest,
    'functions': ['0x00435BF2'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' direction-candidate snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
