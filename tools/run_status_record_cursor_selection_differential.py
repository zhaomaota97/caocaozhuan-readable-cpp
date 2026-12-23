#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
from pathlib import Path
import threading

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_record_cursor_selection.tsv'
WORKER = ROOT / 'tools' / 'status_record_cursor_selection_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x00429D71']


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
    rows = list(csv.DictReader(stream, delimiter='\t'))
  result = []
  for row in rows:
    result.append({
        'name': row['name'],
        'time': int(row['time'], 16),
        'cursor_x': int(row['cursor_x'], 16),
        'cursor_y': int(row['cursor_y'], 16),
        'gate': int(row['gate'], 16),
        'count': int(row['count'], 16),
        'r1_status': int(row['r1_status'], 16),
        'r1_x': int(row['r1_x'], 16),
        'r1_y': int(row['r1_y'], 16),
        'r2_status': int(row['r2_status'], 16),
        'r2_x': int(row['r2_x'], 16),
        'r2_y': int(row['r2_y'], 16),
        'r3_status': int(row['r3_status'], 16),
        'r3_x': int(row['r3_x'], 16),
        'r3_y': int(row['r3_y'], 16),
        'lookup': int(row['lookup'], 16),
        'source': int(row['source'], 16),
    })
  return result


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
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = WORKER.read_text(encoding='utf-8').replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(60):
      raise RuntimeError('status cursor-selection worker produced no snapshot')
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


def run_cxx(probe, vectors_path):
  import subprocess
  process = subprocess.run(
      [str(probe), str(vectors_path)], check=False, text=True,
      stdout=subprocess.PIPE, stderr=subprocess.PIPE)
  if process.returncode != 0:
    raise RuntimeError(process.stderr or process.stdout or 'C++ probe failed')
  return process.stdout.splitlines()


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
  executable_digest = sha256(executable)
  if executable_digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')
  for vector, native, cxx in zip(vectors, native_rows, cxx_rows):
    if native != cxx:
      raise RuntimeError(
          f'snapshot mismatch for {vector["name"]}:\nC++={cxx}\nnative={native}')

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'status-record-cursor-selection',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': executable_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': FUNCTIONS,
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(cxx_rows)} status cursor-selection snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
