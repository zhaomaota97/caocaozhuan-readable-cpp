#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_validation.tsv'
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

function unitIndex(pointer) {
  const value = pointer.toUInt32();
  if (value >= 0x4b2c50 && value < 0x4b2c50 + 0x24 * 0x100) {
    return Math.floor((value - 0x4b2c50) / 0x24);
  }
  return 0xffffffff;
}

function recordIndex(pointer) {
  const value = pointer.toUInt32();
  if (value >= 0x4a1b68) {
    return Math.floor((value - 0x4a1b68) / 0x48);
  }
  return 0xffffffff;
}

const unitState = new NativeCallback(() => {
  event('state:' + hex8(current.state));
  return current.state;
}, 'int', ['pointer'], 'thiscall');

const actionIndex = new NativeCallback(pointer => {
  event('index:' + hex8(unitIndex(pointer)) + ':' +
        hex8(current.actionIndex));
  return current.actionIndex;
}, 'uint', ['pointer'], 'thiscall');

const targetRecord = new NativeCallback(pointer => {
  event('small:' + hex8(unitIndex(pointer)));
  return pointer;
}, 'pointer', ['pointer'], 'thiscall');

const actionCode = new NativeCallback(() => {
  event('code:' + hex8(current.actionCode));
  return current.actionCode;
}, 'int', ['pointer'], 'mscdecl');

function groupReplacement(index) {
  return new NativeCallback(value => {
    const result = current['group' + index];
    event('group' + index + ':' + hex8(value) + ':' + hex8(result));
    return result;
  }, 'uint', ['uint'], 'mscdecl');
}

const group0 = groupReplacement(0);
const group1 = groupReplacement(1);
const group2 = groupReplacement(2);
const group3 = groupReplacement(3);

function messageName(pointer) {
  switch (pointer.toUInt32()) {
    case 0x48b824:
    case 0x48b838:
    case 0x48b84c:
    case 0x48b860: return 'state';
    case 0x48b874: return 'friendly';
    default: return 'unknown';
  }
}

const message = new NativeCallback((level, format) => {
  event('message:' + messageName(format) + ':' + hex8(level));
  return 1;
}, 'int', ['int', 'pointer'], 'mscdecl');

const targetRange = new NativeCallback((action, target) => {
  event('range:' + hex8(action & 0xff) + ':' + hex8(target) + ':' +
        hex8(current.targetRange));
  return current.targetRange;
}, 'uint', ['uint', 'uint'], 'mscdecl');

function unitField(name, targetField) {
  return new NativeCallback(pointer => {
    const index = unitIndex(pointer);
    const source = name === 'field072c90' ? '072c90' : '072840';
    const value = index === current.target
        ? current['target' + source]
        : current['unit' + source];
    event(name + ':' + hex8(index) + ':' + hex8(value));
    return value;
  }, 'uint', ['pointer'], 'thiscall');
}

const field072c90 = unitField('field072c90', 'target072c90');
const field072840 = unitField('field072840', 'target072840');

const projected5 = new NativeCallback(pointer => {
  event('projected5:' + hex8(recordIndex(pointer)));
  return current.record5;
}, 'uint', ['pointer'], 'thiscall');

const projected6 = new NativeCallback(pointer => {
  event('projected6:' + hex8(recordIndex(pointer)));
  return current.record6;
}, 'uint', ['pointer'], 'thiscall');

const recordMask = new NativeCallback((pointer, mask) => {
  const result = (current.targetRecordBits & mask) === mask ? 1 : 0;
  event('recordmask:' + hex8(mask) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer', 'uint'], 'thiscall');

const stateMask = new NativeCallback((pointer, mask) => {
  const result = (current.targetStateBits & mask) === mask ? 1 : 0;
  event('statemask:' + hex8(mask) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer', 'uint'], 'thiscall');

const byte1e = new NativeCallback(() => {
  event('byte1e:' + hex8(current.targetByte1e));
  return current.targetByte1e;
}, 'int', ['pointer'], 'thiscall');

const byte05 = new NativeCallback(() => {
  event('byte05zero:' + hex8(current.targetByte05Zero));
  return current.targetByte05Zero;
}, 'uint', ['pointer'], 'thiscall');

const replacements = [
  [0x425ad0, unitState],
  [0x45f670, actionIndex],
  [0x403360, targetRecord],
  [0x435991, actionCode],
  [0x420ab6, group0],
  [0x420b17, group1],
  [0x420b42, group2],
  [0x420b98, group3],
  [0x42f699, message],
  [0x420bbd, targetRange],
  [0x472c90, field072c90],
  [0x472840, field072840],
  [0x40721b, projected5],
  [0x40724a, projected6],
  [0x4066e0, recordMask],
  [0x425af0, stateMask],
  [0x41e030, byte1e],
  [0x43ff54, byte05],
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const validate = new NativeFunction(
    address(0x420422), 'uint', ['uint', 'uint', 'uint', 'int'], 'mscdecl');
keepAlive.push(validate);

function snapshot(vector) {
  current = vector;
  events = '';
  const result = validate(
      vector.action, vector.unit, vector.target, vector.show) >>> 0;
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
          'action': parse_number(row['action']),
          'unit': parse_number(row['unit']),
          'target': parse_number(row['target']),
          'show': parse_number(row['show']),
          'state': parse_number(row['state']),
          'actionIndex': parse_number(row['action_index']),
          'actionCode': parse_number(row['action_code']),
          'group0': parse_number(row['group0']),
          'group1': parse_number(row['group1']),
          'group2': parse_number(row['group2']),
          'group3': parse_number(row['group3']),
          'unit072c90': parse_number(row['unit_072c90']),
          'record5': parse_number(row['record5']),
          'unit072840': parse_number(row['unit_072840']),
          'record6': parse_number(row['record6']),
          'target072c90': parse_number(row['target_072c90']),
          'target072840': parse_number(row['target_072840']),
          'targetRange': parse_number(row['target_range']),
          'targetRecordBits': parse_number(row['target_record_bits']),
          'targetByte1e': parse_number(row['target_byte_1e']),
          'targetStateBits': parse_number(row['target_state_bits']),
          'targetByte05Zero': parse_number(row['target_byte05_is_zero']),
      })
  if not rows:
    raise ValueError('action-validation vector file is empty')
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
      raise RuntimeError('action-validation worker produced no snapshot')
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
      'suite': 'action-validation',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00420422'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-validation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
