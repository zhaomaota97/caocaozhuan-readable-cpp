#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'character_case_mapping.tsv'
WORKER = ROOT / 'tools' / 'character_case_mapping_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x00482CE0
INTERNAL_HOOKS = (0x00484690, 0x004848F0)
FIELDS = ('character', 'locale', 'code_page_version', 'low_flags',
          'high_flags', 'classify_result', 'map_result', 'mapped_value')
HEADER = ('case',) + FIELDS + ('expected',)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe digest missing from reference manifest')


def vector(name, character, locale=1, version=0, low=0, high=0,
           classify=0, result=0, mapped=0):
  return {'name': name, 'character': character, 'locale': locale,
          'code_page_version': version, 'low_flags': low,
          'high_flags': high, 'classify_result': classify,
          'map_result': result, 'mapped_value': mapped, 'expected': ''}


def default_vectors():
  return [
      vector('c-locale-uppercase-a', 0x41, locale=0),
      vector('c-locale-uppercase-z', 0x5A, locale=0),
      vector('c-locale-before-range', 0x40, locale=0),
      vector('c-locale-after-range', 0x5B, locale=0),
      vector('c-locale-high-bit', 0xFFFFFFC1, locale=0),
      vector('locale-table-not-alpha', 0x41, low=0),
      vector('locale-table-map-zero', 0x41, low=1, result=0),
      vector('locale-map-one-byte', 0x41, low=1, result=1, mapped=0x61),
      vector('locale-map-two-bytes', 0x41, low=1, result=2,
             mapped=0x1261),
      vector('locale-map-three-bytes', 0x41, low=1, result=3,
             mapped=0x2261),
      vector('locale-lead-zero-byte', 0x80, low=1, high=0x8000,
             result=2, mapped=0xA1A2),
      vector('locale-lead-high-byte', 0x8140, high=0x8000,
             result=2, mapped=0xB1B2),
      vector('high-bits-single-byte', 0x12345641, high=0,
             result=1, mapped=0x62),
      vector('high-bits-lead-ff', 0xFFFFFF41, high=0x8000,
             result=2, mapped=0xB1B2),
      vector('map-one-ignores-high-output', 0x41, low=1,
             result=1, mapped=0x1234),
      vector('classifier-zero-v2', 0x41, version=2, low=1,
             classify=0, result=1, mapped=0x61),
      vector('classifier-one-v2', 0x41, version=2,
             classify=1, result=1, mapped=0x61),
      vector('signed-version-uses-table', 0x41, version=0xFFFFFFFF,
             low=0),
      vector('version-two-zero-output', 0x5A, version=2,
             classify=1, result=2, mapped=0),
      vector('locale-lead-low-ff', 0xFF, low=1, high=0x8000,
             result=2, mapped=0xC1C2),
  ]


def write_vectors(path, vectors):
  lines = ['\t'.join(HEADER)]
  for item in vectors:
    fields = [item['name']]
    fields.extend(f"0x{item[field]:08X}" for field in FIELDS)
    fields.append(item.get('expected', ''))
    lines.append('\t'.join(fields))
  path.parent.mkdir(parents=True, exist_ok=True)
  path.write_text('\n'.join(lines) + '\n', encoding='utf-8')


def load_vectors(path):
  rows = []
  for number, line in enumerate(
      path.read_text(encoding='utf-8').splitlines()[1:], 2):
    if not line:
      continue
    fields = line.split('\t')
    if len(fields) != len(HEADER):
      raise ValueError(f'invalid vector row {number}')
    item = {'name': fields[0]}
    for index, field in enumerate(FIELDS, 1):
      item[field] = int(fields[index], 16)
    item['expected'] = fields[-1]
    rows.append(item)
  return rows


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
      raise RuntimeError('character-case worker produced no snapshot')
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
  cxx_rows = run_cxx(probe, vectors_path)
  if native_rows != cxx_rows:
    for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
      if native != cxx:
        raise RuntimeError(
            f'snapshot {index} differs\nnative: {native}\ncxx:    {cxx}')
    raise RuntimeError('row count mismatch')

  if args.capture_expected:
    for item, row in zip(vectors, native_rows):
      prefix = 'name=' + item['name'] + ' '
      if not row.startswith(prefix):
        raise RuntimeError('native snapshot name mismatch: ' + item['name'])
      item['expected'] = row[len(prefix):]
    write_vectors(vectors_path, vectors)

  for item, row in zip(vectors, cxx_rows):
    expected = 'name=' + item['name'] + ' ' + item['expected']
    if row != expected:
      raise RuntimeError('vector expectation mismatch: ' + item['name'])

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'character-case-mapping',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
      'internalHooks': [f'0x{value:08X}' for value in INTERNAL_HOOKS],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print(f'PASS: {len(vectors)} character-case snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
