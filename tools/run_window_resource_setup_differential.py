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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_resource_setup.tsv'
WORKER = ROOT / 'tools' / 'window_resource_setup_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x0045F8CE
IMPORT_HOOKS = ('CreateWindowExA', 'ClientToScreen')
INTERNAL_HOOKS = (0x0047CA88, 0x0047CAE3)
VECTOR_FIELDS = (
    'register_failure', 'window_failure', 'instance', 'main_window',
    'maximum_width', 'maximum_height', 'offset_x', 'offset_y',
    'client_result', 'window_handle_base',
)
HEADER = ('case',) + VECTOR_FIELDS + ('expected',)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in modules['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe digest missing from reference manifest')


def base_vector(name):
  return {
      'name': name,
      'register_failure': 0xFFFFFFFF,
      'window_failure': 0xFFFFFFFF,
      'instance': 0x44440000,
      'main_window': 0x50000000,
      'maximum_width': 0x280,
      'maximum_height': 0x1E0,
      'offset_x': 0x10,
      'offset_y': 0x20,
      'client_result': 1,
      'window_handle_base': 0x70000000,
      'expected': '',
  }


def default_vectors():
  result = [base_vector('all-success-baseline')]
  negative = base_vector('all-success-negative-client')
  negative.update(offset_x=0xFFFFFFF0, offset_y=0xFFFFFFE8,
                  client_result=0, window_handle_base=0x68000000)
  result.append(negative)
  wrapping = base_vector('all-success-wrapping-high-bit')
  wrapping.update(maximum_width=0x80000000, maximum_height=0x7FFFFFFF,
                  offset_x=0xF0000000, offset_y=0x80000010,
                  window_handle_base=0x60000000)
  result.append(wrapping)
  for index in range(17):
    vector = base_vector(f'register-class-fails-{index:02d}')
    vector['register_failure'] = index
    result.append(vector)
  for index in range(21):
    vector = base_vector(f'create-window-fails-{index:02d}')
    vector['window_failure'] = index
    result.append(vector)
  return result


def write_vectors(path, vectors):
  lines = ['\t'.join(HEADER)]
  for vector in vectors:
    fields = [vector['name']]
    fields.extend(f"0x{vector[field]:08X}" for field in VECTOR_FIELDS)
    fields.append(vector.get('expected', ''))
    lines.append('\t'.join(fields))
  path.parent.mkdir(parents=True, exist_ok=True)
  path.write_text('\n'.join(lines) + '\n', encoding='utf-8')


def load_vectors(path):
  vectors = []
  for number, line in enumerate(
      path.read_text(encoding='utf-8').splitlines()[1:], 2):
    if not line:
      continue
    fields = line.split('\t')
    if len(fields) != len(HEADER):
      raise ValueError(f'invalid vector row {number}: {line}')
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

  iat = {
      name: find_import_iat(executable, name) for name in IMPORT_HOOKS
  }
  source = (WORKER.read_text(encoding='utf-8')
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(120):
      raise RuntimeError('window-resource worker produced no snapshot')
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
  parser.add_argument('--exe', type=Path)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  parser.add_argument('--seed-inputs', action='store_true')
  parser.add_argument('--capture-expected', action='store_true')
  parser.add_argument('--show-native', action='store_true')
  args = parser.parse_args()

  vectors_path = args.vectors.resolve()
  if args.seed_inputs:
    write_vectors(vectors_path, default_vectors())
    print(f'wrote {len(default_vectors())} input vectors to {vectors_path}')
    return 0
  if args.exe is None or args.cxx_probe is None:
    parser.error('--exe and --cxx-probe are required')

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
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
            f'snapshot {index} differs\nnative: {native}\ncxx:    {cxx}')
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')

  if args.capture_expected:
    for vector, row in zip(vectors, native_rows):
      prefix = 'name=' + vector['name'] + ' '
      if not row.startswith(prefix):
        raise RuntimeError('native snapshot name mismatch: ' + vector['name'])
      vector['expected'] = row[len(prefix):]
    write_vectors(vectors_path, vectors)

  for vector, row in zip(vectors, cxx_rows):
    expected = 'name=' + vector['name'] + ' ' + vector['expected']
    if row != expected:
      raise RuntimeError('vector expectation mismatch: ' + vector['name'] +
                         '\nactual:   ' + row + '\nexpected: ' + expected)

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'window-resource-setup',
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
        ' window-resource-setup snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
