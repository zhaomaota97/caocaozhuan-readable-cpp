#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'main_window_creation.tsv'
WORKER = ROOT / 'tools' / 'main_window_creation_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x00475264
IMPORT_HOOKS = (
    'FindWindowA', 'IsIconic', 'SendMessageA', 'GetLastActivePopup',
    'BringWindowToTop', 'GetDC', 'GetDeviceCaps', 'ReleaseDC', 'LoadIconA',
    'RegisterClassA', 'CreateWindowExA', 'SystemParametersInfoA', 'SetTimer',
)
INTERNAL_HOOKS = (
    0x00474BD7, 0x0047EC2B, 0x0047B410, 0x0047CA88, 0x0047B739,
    0x0047CAE3, 0x0047EC82, 0x00425C60, 0x0045F8CE, 0x00476894,
)
VECTOR_FIELDS = (
    'existing', 'register_class_argument', 'iconic', 'popup', 'dc_valid',
    'bits', 'register_result', 'create_result', 'query_width',
    'query_height', 'work_width', 'work_height', 'maximum_width',
    'maximum_height', 'cursor_result', 'setup_result', 'init_result',
)


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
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
  vectors = []
  lines = path.read_text(encoding='utf-8').splitlines()
  for line in lines[1:]:
    fields = line.split('\t')
    if not fields or not fields[0]:
      continue
    if len(fields) != len(VECTOR_FIELDS) + 2:
      raise ValueError(f'invalid vector row: {line}')
    vector = {'name': fields[0]}
    for index, name in enumerate(VECTOR_FIELDS, 1):
      vector[name] = int(fields[index], 16)
    vector['expected'] = fields[-1]
    vectors.append(vector)
  return vectors


def find_import_iat(executable, symbol):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for entry in image.DIRECTORY_ENTRY_IMPORT:
    for imported in entry.imports:
      if imported.name and imported.name.decode('ascii') == symbol:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError('missing import: ' + symbol)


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
      elif payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  import_iat = {
      name: find_import_iat(executable, name) for name in IMPORT_HOOKS
  }
  source = (WORKER.read_text(encoding='utf-8')
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(import_iat, separators=(',', ':'))))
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
      raise RuntimeError('main-window worker produced no snapshot')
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
  parser.add_argument('--show-native', action='store_true')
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
  if args.show_native:
    for row in native_rows:
      print(row)
  cxx_rows = run_cxx(probe, vectors_path)
  if native_rows != cxx_rows:
    for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
      if native != cxx:
        raise RuntimeError(
            f'snapshot {index} differs\\nnative: {native}\\ncxx:    {cxx}')
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')
  for vector, row in zip(vectors, cxx_rows):
    expected = 'name=' + vector['name'] + ' ' + vector['expected']
    if row != expected:
      raise RuntimeError('vector expectation mismatch: ' + vector['name'] +
                           '\\nactual: ' + row + '\\nexpected: ' + expected)

  output_digest = hashlib.sha256(
      ('\\n'.join(cxx_rows) + '\\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'main-window-creation',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
      'importHooks': list(IMPORT_HOOKS),
      'internalHooks': [f'0x{value:08X}' for value in INTERNAL_HOOKS],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' main-window-creation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
