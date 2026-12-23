#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_command_finish.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'action_dialog_command_finish_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = (
    '0x00467E57',
    '0x00468028',
    '0x004682D6',
    '0x00468B3E',
)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['name'],
        'operation': int(row['operation'], 16),
        'window': int(row['window'], 16),
        'mode': int(row['mode'], 16),
        'high': int(row['high'], 16),
        'visible': int(row['visible'], 16),
        'argument': int(row['argument'], 16),
    } for row in csv.DictReader(stream, delimiter='\t')]


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def import_iat(executable, names):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  wanted = {name.encode('ascii') for name in names}
  result = {}
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name in wanted:
        result[imported.name.decode('ascii')] = (
            imported.address - image.OPTIONAL_HEADER.ImageBase)
  missing = set(names) - set(result)
  if missing:
    raise RuntimeError('missing imports: ' + ', '.join(sorted(missing)))
  return result


def run_native(vectors, executable, working_directory, imports):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get(
          'description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = (NATIVE_SOURCE.read_text(encoding='utf-8')
            .replace('__VECTORS__',
                     json.dumps(vectors, separators=(',', ':')))
            .replace('__IMPORTS__', json.dumps(imports, separators=(',', ':'))))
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
      raise RuntimeError('action-dialog finish worker produced no snapshot')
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
    raise RuntimeError(process.stderr or process.stdout or
                       'C++ probe failed')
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
  vectors = load_vectors(args.vectors)
  imports = import_iat(executable, ('SendMessageA', 'IsWindowVisible',
                                    'ShowWindow'))
  native_rows = run_native(vectors, executable, working_directory, imports)
  cxx_rows = run_cxx(probe, args.vectors)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError('native and C++ row counts differ')
  for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
    if native != cxx:
      raise RuntimeError(
          f'snapshot {index} differs\nnative: {native}\ncxx:    {cxx}')

  result = {
      'schemaVersion': 1,
      'suite': 'action-dialog-command-finish',
      'nativeImage': executable.name,
      'nativeImageSha256': reference_digest(),
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'snapshotCount': len(native_rows),
      'outputSha256': hashlib.sha256(
          ('\n'.join(native_rows) + '\n').encode('utf-8')).hexdigest(),
      'functions': list(FUNCTIONS),
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + '\n',
                           encoding='utf-8')
  print(f'PASS: {len(native_rows)} action-dialog command finish snapshots '
        'match')
  print('output sha256:', result['outputSha256'])
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
