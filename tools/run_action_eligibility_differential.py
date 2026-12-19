#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_eligibility.tsv'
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

function objectIndex(pointer, base, stride) {
  const value = pointer.toUInt32();
  if (value < base) return 0xffffffff;
  return Math.floor((value - base) / stride);
}

const recordValidation = new NativeCallback((action, unit, showMessage) => {
  event('record:' + hex8(action & 0xff) + ':' + hex8(unit & 0xff) + ':' +
        hex8(showMessage) + ':' + hex8(current.recordResult));
  return current.recordResult;
}, 'int', ['int', 'uint', 'int'], 'mscdecl');

const targetValidation = new NativeCallback(
    (action, unit, target, showMessage) => {
  event('target:' + hex8(action & 0xff) + ':' + hex8(unit & 0xff) + ':' +
        hex8(target & 0xff) + ':' + hex8(showMessage) + ':' +
        hex8(current.targetResult));
  return current.targetResult;
}, 'int', ['int', 'uint', 'uint', 'int'], 'mscdecl');

const actionState = new NativeCallback(pointer => {
  const index = objectIndex(pointer, 0x4af4c0, 0x46);
  event('state:' + hex8(index) + ':' + hex8(current.tableState));
  return current.tableState & 0xff;
}, 'int', ['pointer'], 'thiscall');

const unitFriendly = new NativeCallback(pointer => {
  const index = objectIndex(pointer, 0x4b2c50, 0x24);
  const result = index === current.target
      ? current.targetFriendly
      : current.unitFriendly;
  event('friendly:' + hex8(index) + ':' + hex8(result));
  return result & 0xff;
}, 'int', ['pointer'], 'thiscall');

const replacements = [
  [0x41fec9, recordValidation],
  [0x420422, targetValidation],
  [0x425ab0, actionState],
  [0x406710, unitFriendly],
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const canExecute = new NativeFunction(
    address(0x4390ef), 'uint', ['uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(canExecute);

function snapshot(vector) {
  current = vector;
  events = '';
  const result = canExecute(vector.unit, vector.target, vector.action) >>> 0;
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events;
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
          'unit': parse_number(row['unit']),
          'target': parse_number(row['target']),
          'action': parse_number(row['action']),
          'recordResult': parse_number(row['record_result']),
          'targetResult': parse_number(row['target_result']),
          'tableState': parse_number(row['table_state']),
          'unitFriendly': parse_number(row['unit_friendly']),
          'targetFriendly': parse_number(row['target_friendly']),
          'expected': parse_number(row['expected']),
      })
  if not rows:
    raise ValueError('action-eligibility vector file is empty')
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
      raise RuntimeError('action-eligibility worker produced no snapshot')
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
      'suite': 'action-eligibility',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004390EF'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-eligibility snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
