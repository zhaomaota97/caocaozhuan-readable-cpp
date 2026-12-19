#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'tile_lookup.tsv'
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

const mapContainer = Memory.alloc(0x10c80);
keepAlive.push(Interceptor.attach(address(0x47fa40), {
  onEnter(args) {
    event(args[0].toUInt32() === 0 ? 'mapbase0' : 'mapbase-c80');
  },
}));

const tileLookup = new NativeFunction(
    address(0x435991), 'int', ['pointer'], 'mscdecl');
keepAlive.push(tileLookup);
const occupantLookup = new NativeFunction(
    address(0x435884), 'int', ['pointer'], 'mscdecl');
keepAlive.push(occupantLookup);
const coordinates = Memory.alloc(2);

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x4aeb38).add(0x04).writeU32(0x10000);
  address(0x4aeb38).add(0x0c).writePointer(mapContainer);
  address(0x4aeb38).add(0x10).writeU8(4);
  const mapBytes = new Uint8Array(0x10c80);
  mapBytes.fill(0xa5);
  mapContainer.writeByteArray(mapBytes);
  address(0x4b422c).writeU8(vector.width & 0xff);
  address(0x4b422d).writeU8(vector.height & 0xff);
  const x = vector.x & 0xff;
  const y = vector.y & 0xff;
  const width = vector.width & 0xff;
  const height = vector.height & 0xff;
  if (x < width && y < height) {
    const linearIndex = x + y * width;
    mapContainer.add(0x640 + linearIndex).writeU8(
        vector.mapValue & 0xff);
    mapContainer.add(0xc80 + linearIndex).writeU8(
        vector.occupantMapValue & 0xff);
  }
  coordinates.add(0).writeU8(x);
  coordinates.add(1).writeU8(y);
  const result = tileLookup(coordinates) & 0xff;
  const occupant = occupantLookup(coordinates) & 0xff;
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' occupant=' + hex8(occupant) +
      ' events=' + events;
}

const rows = vectors.map(snapshot);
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
          'x': parse_number(row['x']),
          'y': parse_number(row['y']),
          'width': parse_number(row['width']),
          'height': parse_number(row['height']),
          'mapValue': parse_number(row['map_value']),
          'expected': parse_number(row['expected']),
          'occupantMapValue': parse_number(row['occupant_map_value']),
          'occupantExpected': parse_number(row['occupant_expected']),
      })
  if not rows:
    raise ValueError('tile-lookup vector file is empty')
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
      raise RuntimeError('tile-lookup worker produced no snapshot')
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
      'suite': 'tile-lookup',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
    'functions': ['0x00435991', '0x00435884'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' tile-lookup snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
