#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'ansi_character_type.tsv'
WORKER = ROOT / 'tools' / 'ansi_character_type_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x00484990
INTERNAL_HOOKS = (0x00484E30, 0x00482940, 0x004861F4,
                  0x004861F8, 0x0048617C)
FIELDS = ('character_type', 'input', 'input_length', 'code_page',
          'default_code_page', 'locale', 'conversion_flags',
          'initial_api_mode', 'wide_probe_result', 'ansi_probe_result',
          'ansi_lookup_result', 'wide_count_first', 'wide_count_second',
          'allocation_result', 'wide_lookup_result', 'wide_output')
HEADER = ('case',) + FIELDS + ('expected',)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe digest missing from reference manifest')


def vector(name, character_type=1, input_value=0x44434241,
           input_length=4, code_page=0, default_code_page=0, locale=0,
           conversion_flags=1, initial_api_mode=0, wide_probe_result=1,
           ansi_probe_result=0, ansi_lookup_result=0,
           wide_count_first=3, wide_count_second=2,
           allocation_result=1, wide_lookup_result=1,
           wide_output=0xABCD):
  return {
      'name': name,
      'character_type': character_type,
      'input': input_value,
      'input_length': input_length,
      'code_page': code_page,
      'default_code_page': default_code_page,
      'locale': locale,
      'conversion_flags': conversion_flags,
      'initial_api_mode': initial_api_mode,
      'wide_probe_result': wide_probe_result,
      'ansi_probe_result': ansi_probe_result,
      'ansi_lookup_result': ansi_lookup_result,
      'wide_count_first': wide_count_first,
      'wide_count_second': wide_count_second,
      'allocation_result': allocation_result,
      'wide_lookup_result': wide_lookup_result,
      'wide_output': wide_output,
      'expected': '',
  }


def default_vectors():
  return [
      vector('wide-probe-success-conversion', default_code_page=936),
      vector('wide-probe-success-no-conversion', conversion_flags=0,
             wide_count_first=1, wide_count_second=1,
             wide_output=0x1234),
      vector('wide-probe-failure-ansi-probe', input_value=0xA9C3,
             input_length=2, wide_probe_result=0, ansi_probe_result=1,
             ansi_lookup_result=1, default_code_page=0x409,
             wide_count_first=0, wide_count_second=0,
             allocation_result=0, wide_output=0x00FF),
      vector('both-probes-fail', wide_probe_result=0,
             ansi_probe_result=0, wide_count_first=0,
             wide_count_second=0, allocation_result=0),
      vector('initial-ansi', initial_api_mode=2, locale=0x411,
             ansi_lookup_result=1, wide_count_first=0,
             wide_count_second=0, allocation_result=0,
             wide_output=0x1111),
      vector('initial-wide-default-codepage', input_value=0x42,
             input_length=1, initial_api_mode=1,
             wide_count_first=1, wide_count_second=1,
             wide_output=1),
      vector('first-conversion-zero', initial_api_mode=1,
             wide_count_first=0, wide_count_second=0),
      vector('allocation-failure', initial_api_mode=1,
             allocation_result=0),
      vector('second-conversion-failure', initial_api_mode=1,
             wide_count_second=0),
      vector('lookup-zero', initial_api_mode=1,
             wide_count_first=1, wide_count_second=1,
             wide_lookup_result=0),
      vector('invalid-mode-three', initial_api_mode=3),
      vector('ansi-lookup-zero', initial_api_mode=2,
             ansi_lookup_result=0),
      vector('explicit-ansi-locale', initial_api_mode=2, locale=0x40C,
             ansi_lookup_result=1, wide_output=0x2222),
      vector('explicit-codepage', input_value=0xBDA0E4,
             input_length=3, code_page=65001, default_code_page=936,
             initial_api_mode=1, wide_count_first=1,
             wide_count_second=1, wide_output=0x3333),
      vector('conversion-flag-high', conversion_flags=0xFFFFFFFE,
             initial_api_mode=1, wide_count_first=1,
             wide_count_second=1, wide_output=0x3443),
      vector('second-count-larger', initial_api_mode=1,
             wide_count_first=2, wide_count_second=3,
             wide_output=0x4444),
      vector('ansi-negative-result', initial_api_mode=2,
             ansi_lookup_result=0xFFFFFFFF, wide_output=0x5555),
      vector('wide-negative-result', initial_api_mode=1,
             wide_count_first=1, wide_count_second=1,
             wide_lookup_result=0xFFFFFFFF, wide_output=0x6666),
      vector('high-character-type', character_type=0x12345678,
             input_value=0x80, input_length=1, initial_api_mode=2,
             ansi_lookup_result=1, wide_output=0x00FA),
      vector('zero-length-input', initial_api_mode=2, input_value=0,
             input_length=0, ansi_lookup_result=1,
             wide_output=0xFFFF),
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
      raise RuntimeError('ANSI character-type worker produced no snapshot')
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
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=False, text=True,
      stdout=subprocess.PIPE, stderr=subprocess.PIPE)
  if completed.returncode != 0:
    raise RuntimeError(completed.stderr or completed.stdout or
                       'C++ probe failed')
  cxx_rows = completed.stdout.splitlines()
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
      'suite': 'ansi-character-type',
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
  print(f'PASS: {len(vectors)} ANSI character-type snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
