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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'session_unit_detail_refresh.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'session_unit_detail_refresh_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def load_vectors(path):
  with path.open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['case'],
        'window': int(row['window'], 16),
        'selection': int(row['selection'], 16),
        'seed': int(row['seed'], 16),
        'level_0': int(row['level_0'], 16),
        'level_1': int(row['level_1'], 16),
        'level_2': int(row['level_2'], 16),
        'class_index': int(row['class_index'], 16),
    } for row in csv.DictReader(stream, delimiter='\t')]


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, import_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == import_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(f'{import_name} import is absent')


def run_native(vectors, executable, working_directory):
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

  source = NATIVE_SOURCE.read_text(encoding='utf-8')
  source = source.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  source = source.replace(
      '__SET_TEXT_IAT__', hex(find_import_iat(executable, 'SetDlgItemTextA')))
  source = source.replace(
      '__SET_INT_IAT__', hex(find_import_iat(executable, 'SetDlgItemInt')))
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
      raise RuntimeError('session unit detail worker produced no snapshot')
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
  directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for vector, cxx, native in zip(vectors, cxx_rows, native_rows):
      if cxx == native:
        continue
      print('FAIL:', vector['name'])
      print('cxx:   ', cxx)
      print('native:', native)
      break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: cxx={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'session-unit-detail-refresh',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x0045C697'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} session unit detail snapshots match')
  print(f'output sha256: {output_digest}')
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
