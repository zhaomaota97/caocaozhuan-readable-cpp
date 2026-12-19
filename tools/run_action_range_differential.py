#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_range.tsv'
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

const actionClass = new NativeCallback(() => {
  event('class:' + hex8(current.classInput));
  return current.classInput;
}, 'uint', ['pointer'], 'thiscall');

const branch = new NativeCallback(() => {
  event('branch:' + hex8(current.branchInput));
  return current.branchInput;
}, 'uint', ['pointer'], 'thiscall');

function byteReplacement(name, field) {
  return new NativeCallback(() => {
    event(name + ':' + hex8(current[field]));
    return current[field];
  }, 'int', ['pointer'], 'thiscall');
}

const byte18 = byteReplacement('byte18', 'byte18');
const byte19 = byteReplacement('byte19', 'byte19');
const byte1a = byteReplacement('byte1a', 'byte1a');
const byte1b = byteReplacement('byte1b', 'byte1b');
const byte1c = byteReplacement('byte1c', 'byte1c');
const byte1d = byteReplacement('byte1d', 'byte1d');

const replacements = [
  [0x4077d0, actionClass],
  [0x41df90, byte18],
  [0x41dfb0, byte19],
  [0x41dfd0, byte1a],
  [0x41dff0, byte1b],
  [0x41e010, byte1c],
  [0x425b30, byte1d],
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const actionClassFunction = new NativeFunction(
    address(0x43b470), 'uint', ['pointer'], 'thiscall');
const rangeBranchFunction = new NativeFunction(
    address(0x43ffed), 'uint', ['pointer'], 'thiscall');
const actionRangeFunction = new NativeFunction(
    address(0x420bbd), 'uint', ['uint', 'uint'], 'mscdecl');
keepAlive.push(actionClassFunction, rangeBranchFunction, actionRangeFunction);

const record = Memory.alloc(0x24);

function snapshot(vector) {
  current = vector;
  events = '';
  let result = 0;
  if (vector.operation === 'class') {
    record.writeU32(vector.actionIndex);
    result = actionClassFunction(record) >>> 0;
  } else if (vector.operation === 'branch') {
    result = rangeBranchFunction(record) >>> 0;
  } else if (vector.operation === 'range') {
    result = actionRangeFunction(vector.action, vector.target) & 0xff;
  } else {
    throw new Error('unknown action-range operation: ' + vector.operation);
  }
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events;
}

const rows = [];
for (const vector of vectors.filter(vector => vector.operation === 'class')) {
  rows.push(snapshot(vector));
}

Interceptor.replace(address(0x43b470), branch);
for (const vector of vectors.filter(vector => vector.operation === 'branch')) {
  rows.push(snapshot(vector));
}

Interceptor.replace(address(0x43ffed), branch);
for (const vector of vectors.filter(vector => vector.operation === 'range')) {
  rows.push(snapshot(vector));
}

send({rows, done: true});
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
          'operation': row['operation'],
          'action': parse_number(row['action']),
          'target': parse_number(row['target']),
          'actionIndex': parse_number(row['action_index']),
          'classInput': parse_number(row['class_input']),
          'branchInput': parse_number(row['branch_input']),
          'byte18': parse_number(row['byte18']),
          'byte19': parse_number(row['byte19']),
          'byte1a': parse_number(row['byte1a']),
          'byte1b': parse_number(row['byte1b']),
          'byte1c': parse_number(row['byte1c']),
          'byte1d': parse_number(row['byte1d']),
      })
  if not rows:
    raise ValueError('action-range vector file is empty')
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
      raise RuntimeError('action-range worker produced no snapshot')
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
      'suite': 'action-range',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0043B470', '0x0043FFED', '0x00420BBD'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-range snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
