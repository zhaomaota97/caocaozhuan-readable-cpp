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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_reachable_area.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0044A436,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const selectSurface = new NativeCallback(surface => {
  trace += 'select=' + hex32(surface) + ';';
}, 'void', ['int'], 'mscdecl');
const setMode = new NativeCallback(mode => {
  trace += 'mode=' + hex32(mode) + ';';
}, 'void', ['uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace += 'configure=' + hex32(state) + ':' + hex32(color) + ':' +
           hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const rectangle = new NativeCallback((left, top, right, bottom, mode) => {
  trace += 'rectangle=' + hex32(left) + ':' + hex32(top) + ':' +
           hex32(right) + ':' + hex32(bottom) + ':' + hex32(mode) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');
keepAlive.push(selectSurface, setMode, configure, rectangle);
Interceptor.replace(address(0x47CAE3),
                    makeCdeclCallbackWrapper(selectSurface, 1));
Interceptor.replace(address(0x47D1CA),
                    makeCdeclCallbackWrapper(setMode, 1));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x47DBC3),
                    makeCdeclCallbackWrapper(rectangle, 5));

const drawReachableArea = new NativeFunction(
    address(0x44A436), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(drawReachableArea);
const records = address(0x4B2C50);
const recordSize = 0x24;

function seedRecord(index, source) {
  const record = records.add(index * recordSize);
  record.add(0x05).writeU8(source.group & 0xff);
  record.add(0x06).writeU8(source.x & 0xff);
  record.add(0x07).writeU8(source.y & 0xff);
  record.add(0x0c).writeU8(source.type & 0xff);
  record.add(0x0d).writeU8(source.mask & 0xff);
}

function snapshot(vector) {
  trace = '';
  records.writeByteArray(new Uint8Array(0x73 * recordSize));
  for (let index = 0; index < 5; index++) {
    seedRecord(index, vector.records[index]);
  }
  seedRecord(0x72, vector.records[5]);
  const state = Memory.alloc(0x520);
  state.writeByteArray(new Uint8Array(0x520));
  state.add(0x508).writeU8(vector.state_x & 0xff);
  state.add(0x509).writeU8(vector.state_y & 0xff);
  drawReachableArea(state, ptr(0));
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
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
    source = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in source:
    vector = {
        'name': row['case'],
        'state_x': int(row['state_x'], 16),
        'state_y': int(row['state_y'], 16),
        'records': [],
    }
    keys = (
        ('t0', 'g0', 'm0', 'x0', 'y0'),
        ('t1', 'g1', 'm1', 'x1', 'y1'),
        ('t2', 'g2', 'm2', 'x2', 'y2'),
        ('t3', 'g3', 'm3', 'x3', 'y3'),
        ('t4', 'g4', 'm4', 'x4', 'y4'),
        ('last_t', 'last_g', 'last_m', 'last_x', 'last_y'),
    )
    for type_key, group_key, mask_key, x_key, y_key in keys:
      vector['records'].append({
          'type': int(row[type_key], 16),
          'group': int(row[group_key], 16),
          'mask': int(row[mask_key], 16),
          'x': int(row[x_key], 16),
          'y': int(row[y_key], 16),
      })
    vectors.append(vector)
  if not vectors:
    raise ValueError('differential vector file is empty')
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
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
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
      raise RuntimeError('reachable-area worker produced no snapshot')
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
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index) + ': ' + vectors[index]['name'])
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
      'suite': 'map-reachable-area',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{procedure:08X}' for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' map reachable-area snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
