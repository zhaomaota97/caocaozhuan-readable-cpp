#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'special_terrain_assembly.tsv'
WORKER = ROOT / 'tools' / 'special_terrain_assembly_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x456DE6


def sha256(path):
  digest = hashlib.sha256()
  with path.open('rb') as stream:
    for block in iter(lambda: stream.read(1 << 20), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in modules['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe digest missing from reference manifest')


def load_vectors(path):
  lines = path.read_text(encoding='utf-8').splitlines()
  vectors = []
  for line in lines[1:]:
    if not line.strip():
      continue
    columns = line.split('\t')
    if len(columns) != 4:
      raise ValueError('malformed special terrain assembly vector')
    entries = []
    encoded_entries = [] if columns[3] == '-' else columns[3].split(';')
    for encoded in encoded_entries:
      if not encoded:
        continue
      values = [int(value, 16) for value in encoded.split(':')]
      if len(values) != 6:
        raise ValueError('malformed special terrain record')
      keys = ['index', 'x', 'y', 'tile', 'overlay', 'asset']
      entries.append(dict(zip(keys, values)))
    vectors.append({
        'name': columns[0],
        'width': int(columns[1], 16),
        'height': int(columns[2], 16),
        'entries': entries,
    })
  return vectors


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
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(90):
      raise RuntimeError('special terrain assembly worker produced no snapshot')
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
  if sha256(executable) != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')
  for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
    if native != cxx:
      raise RuntimeError(
          f'snapshot {index} differs\nnative: {native}\ncxx:    {cxx}')

  output_digest = hashlib.sha256(
      ('\n'.join(native_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'special-terrain-assembly',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': sha256(executable),
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
  }
  rendered = json.dumps(report, indent=2) + '\n'
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(rendered, encoding='utf-8', newline='\n')
  print('PASS: ' + str(len(vectors)) +
        ' special terrain assembly snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
