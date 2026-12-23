#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'ansi_character_flags.tsv'
WORKER = ROOT / 'tools' / 'ansi_character_flags_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x004848F0
INTERNAL_HOOK = 0x00484990
FIELDS = ('character', 'flags', 'table_word', 'type_result', 'type_output')
HEADER = ('case',) + FIELDS + ('expected',)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe digest missing from reference manifest')


def default_vectors():
  values = [
      ('byte-zero-preserves-table', 0x00000000, 0xFFFFFFFF, 0xA55A, 0, 0),
      ('byte-ascii-mask', 0x00000041, 0x000000F0, 0x1234, 0, 0),
      ('byte-z-low-bit', 0x0000005A, 0x00000001, 0x0001, 0, 0),
      ('byte-ff-high-bit', 0x000000FF, 0x0000FFFF, 0x8000, 0, 0),
      ('wide-100-single', 0x00000100, 0x0000FFFF, 0x0000, 1, 0xCDEF),
      ('wide-single-low-byte', 0x00001234, 0x000000FF, 0x0000, 1, 0x0034),
      ('wide-lead-pair', 0x00008140, 0x0000FFFF, 0x8000, 1, 0x0002),
      ('wide-lead-low-ff', 0x000081FF, 0x00000003, 0x8000, 1, 0x0003),
      ('wide-three-byte-dword', 0x00018041, 0x0000FFFF, 0x8000, 1, 0x0041),
      ('wide-high-bits-single', 0x12345641, 0x0000FFFF, 0x0000, 1, 0x4321),
      ('wide-high-bits-lead', 0xFFFFFF41, 0x0000FFFF, 0x8000, 1, 0x4141),
      ('type-failure', 0x00008140, 0x0000FFFF, 0x8000, 0, 0xFFFF),
      ('mask-selected-bits', 0x00008140, 0x00000F00, 0x8000, 1, 0xABCD),
      ('drop-high-mask-bits', 0x00000041, 0xFFFF0000, 0x0000, 1, 0xFFFF),
      ('low-lead-bit-is-not-lead', 0x00008142, 0x0000FFFF, 0x0080, 1, 0x0201),
      ('both-lead-bits-are-lead', 0x00008142, 0x0000FFFF, 0x8080, 1, 0x0201),
      ('high-byte-zero-single', 0x00010000, 0x0000FFFF, 0x0000, 1, 0x0007),
      ('high-byte-one-single', 0x00010100, 0x0000FFFF, 0x0000, 1, 0x0008),
      ('byte-boundary-fe', 0x000000FE, 0x000FFFFF, 0x8000, 0, 0),
      ('wide-boundary-101', 0x00000101, 0x0000FFFF, 0x0000, 1, 0x0100),
  ]
  return [
      {'name': name, 'character': character, 'flags': flags,
       'table_word': table, 'type_result': result, 'type_output': output,
       'expected': ''}
      for name, character, flags, table, result, output in values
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
      raise RuntimeError('ANSI character-flag worker produced no snapshot')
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
      'suite': 'ansi-character-flags',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
      'internalHooks': [f'0x{INTERNAL_HOOK:08X}'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print(f'PASS: {len(vectors)} ANSI character-flag snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
