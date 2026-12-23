#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_visual_preparation.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'action_visual_preparation_native.js'
REFERENCE = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def digest(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{
      'name': row['name'],
      'action': int(row['action'], 16),
      'sourceRecord': int(row['source_record'], 16),
      'relatedCount': int(row['related_count'], 16),
      'presentationPosition': int(row['presentation_position'], 16),
      'coordinateX': int(row['coordinate_x'], 16),
      'coordinateY': int(row['coordinate_y'], 16),
      'recordX': int(row['record_x'], 16),
      'recordY': int(row['record_y'], 16),
      'width': int(row['width'], 16),
      'height': int(row['height'], 16),
      'originLow': int(row['origin_low'], 16),
      'originHigh': int(row['origin_high'], 16),
      'appendResult': int(row['append_result'], 16),
      'lookupOutput': int(row['lookup_output'], 16),
      'expected': row['expected'],
  } for row in rows]


def reference_digest():
  data = json.loads(REFERENCE.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, working_directory):
  done = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get(
          'description', 'native worker failed'))
      done.set()
      return
    if message.get('type') != 'send':
      return
    payload = message.get('payload', {})
    if 'stage' in payload:
      print('native stage:', payload['stage'], flush=True)
    if 'progress' in payload:
      print('native progress:', payload['progress'], flush=True)
    if 'error' in payload:
      errors.append(payload['error'])
      done.set()
    elif payload.get('done'):
      payloads.append(payload)
      done.set()

  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  import frida
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not done.wait(60):
      raise TimeoutError('action visual worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    if not payloads:
      raise RuntimeError('action visual worker returned no rows')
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
  image_digest = digest(executable)
  if image_digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual == expected:
        continue
      print('FAIL:', vectors[index]['name'])
      print('C++:   ', actual)
      print('native:', expected)
      break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: cxx=%d native=%d' %
            (len(cxx_rows), len(native_rows)))
    raise RuntimeError('native and C++ action visual rows differ')

  for vector, row in zip(vectors, native_rows):
    if not vector['expected']:
      print('snapshot[' + vector['name'] + ']: ' + row)
      continue
    expected = 'name=' + vector['name'] + ' ' + vector['expected']
    if row != expected:
      raise RuntimeError('vector expectation mismatch: ' + vector['name'])

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'action-visual-preparation',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': image_digest,
        'cxxProbeSha256': digest(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004214BF'],
    }, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(cxx_rows)) +
        ' action visual preparation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
