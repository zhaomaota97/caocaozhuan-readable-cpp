#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = (
    ROOT / 'tests' / 'vectors' / 'initialize_action_visual_layout.tsv')
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x00423D6C,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const object = Memory.alloc(0x4b0);
let current = null;
let dimensionIndex = 0;
let selectionIndex = 0;
let metricIndex = 0;
let objectMetricIndex = 0;
let trace = '';

function address(value) {
  return moduleBase.add((value - 0x400000) >>> 0);
}
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ':' + hex32(u32(value));
  trace += ';';
}
function next(first, second, cursor) {
  return (cursor.i++ === 0 ? first : second) >>> 0;
}
function record(value) {
  return address((0x4a1b68 + Math.imul(value >>> 0, 0x48)) >>> 0);
}

const activation = new NativeCallback((byte0, byte1, byteC, selector) => {
  const result = current.activation;
  log('activation', [byte0, byte1, byteC, selector, result]);
  return result;
}, 'uint', ['uint8', 'uint8', 'uint8', 'uint'], 'mscdecl');
const dimension = new NativeCallback(receiver => {
  const result = next(current.dimension1, current.dimension2,
                      globalThis.dimensionCursor);
  log('dimension', [receiver, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const selected = new NativeCallback(receiver => {
  const result = next(current.selection1, current.selection2,
                      globalThis.selectionCursor);
  log('selected-unit', [receiver, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const recordMetric = new NativeCallback(receiver => {
  const result = next(current.metric1, current.metric2,
                      globalThis.metricCursor);
  log('record-metric', [receiver, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const objectMetric = new NativeCallback(receiver => {
  const result = next(current.objectMetric1, current.objectMetric2,
                      globalThis.objectMetricCursor);
  log('object-metric', [receiver, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const prepareVisual = new NativeCallback(() => {
  log('prepare-visual');
}, 'void', ['pointer'], 'thiscall');
const computePanel = new NativeCallback((_receiver, selector) => {
  const result = current.panelResult;
  log('action-panel', [selector, result]);
  return result;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const computeState = new NativeCallback(() => {
  const result = current.stateResult;
  log('action-state', [result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const finalizeLayout = new NativeCallback(() => {
  log('finalize-layout');
}, 'void', ['pointer'], 'thiscall');

for (const [target, callback] of [
  [0x420422, activation], [0x472c90, dimension],
  [0x45f670, selected], [0x40724a, recordMetric],
  [0x472840, objectMetric], [0x4214bf, prepareVisual],
  [0x420efb, computePanel], [0x42128b, computeState],
  [0x4224a8, finalizeLayout],
]) {
  Interceptor.replace(address(target), callback);
}
keepAlive.push(activation, dimension, selected, recordMetric, objectMetric,
               prepareVisual, computePanel, computeState, finalizeLayout);

const initialize = new NativeFunction(
    address(0x423d6c), 'void', ['pointer'], 'thiscall');
keepAlive.push(initialize);

function state() {
  return 'b0=' + hex32(object.add(0x00).readU8()) +
      ',b1=' + hex32(object.add(0x01).readU8()) +
      ',bc=' + hex32(object.add(0x0c).readU8()) +
      ',bd=' + hex32(object.add(0x0d).readU8()) +
      ',b254=' + hex32(object.add(0x254).readU8()) +
      ',b255=' + hex32(object.add(0x255).readU8()) +
      ',x=' + hex32(object.add(0x84).readU32()) +
      ',height=' + hex32(object.add(0x88).readU32()) +
      ',panel=' + hex32(object.add(0x2d0).readU32()) +
      ',state=' + hex32(object.add(0x2d4).readU32()) +
      ',initialized=' + hex32(object.add(0x4ac).readU32()) + ';';
}

function snapshot(vector) {
  current = vector;
  globalThis.dimensionCursor = {i: 0};
  globalThis.selectionCursor = {i: 0};
  globalThis.metricCursor = {i: 0};
  globalThis.objectMetricCursor = {i: 0};
  trace = '';
  object.writeByteArray(new Array(0x4b0).fill(0xa5));
  object.add(0x00).writeU8(vector.initial0);
  object.add(0x01).writeU8(vector.initial1);
  object.add(0x0c).writeU8(vector.initialC);
  object.add(0x0d).writeU8(vector.initialD);
  object.add(0x254).writeU8(vector.initial254);
  object.add(0x255).writeU8(vector.initial255);
  object.add(0x08).writeU32(vector.object8);
  object.add(0x4a8).writeU32(vector.selector4a8);
  object.add(0x4ac).writeU32(0xa5a5a5a5);
  object.add(0x84).writeU32(0xdeadbeef);
  object.add(0x88).writeU32(0xdeadbeef);
  object.add(0x2d0).writeU32(0xdeadbeef);
  object.add(0x2d4).writeU32(0xdeadbeef);
  initialize(object);
  return trace + state();
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def parse_hex(text):
  if not text or text == '-':
    return 0
  return int(text, 16)


def load_vectors(path):
  vectors = []
  names = (
      'initial0', 'initial1', 'initialC', 'initialD', 'initial254',
      'initial255', 'object8', 'selector4a8', 'activation', 'dimension1',
      'dimension2', 'selection1', 'metric1', 'objectMetric1', 'selection2',
      'metric2', 'objectMetric2', 'panelResult', 'stateResult')
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {'name': row['case']}
      for name in names:
        column = {
            'initialC': 'initialC',
            'initialD': 'initialD',
            'initial254': 'initial254',
            'initial255': 'initial255',
            'selector4a8': 'selector4a8',
            'objectMetric1': 'objectMetric1',
            'objectMetric2': 'objectMetric2',
            'panelResult': 'panelResult',
            'stateResult': 'stateResult',
        }.get(name, name)
        vector[name] = parse_hex(row[column])
      vectors.append(vector)
  return vectors


def run_native(vectors, executable, working_directory):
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
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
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
      raise RuntimeError('action visual worker produced no snapshot')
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
  if len(vectors) != 12:
    raise ValueError('action visual vector count is not twelve')
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'initialize-action-visual-layout',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{operation:08X}' for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action visual snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
