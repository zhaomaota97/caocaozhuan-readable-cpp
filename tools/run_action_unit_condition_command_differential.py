#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_unit_condition_command.tsv'
WORKER = ROOT / 'tools' / 'action_unit_condition_command_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x414D15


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
    fields = line.split()
    if not fields:
      continue
    if len(fields) < 13:
      raise ValueError(f'invalid vector row: {line}')
    vectors.append({
        'name': fields[0],
        'command_seed': int(fields[1], 16),
        'action_index_result': int(fields[2], 16),
        'selector_result': int(fields[3], 16),
        'first_mode_result': int(fields[4], 16),
        'second_mode_result': int(fields[5], 16),
        'validated_identity': int(fields[6], 16),
        'unit_index_result': int(fields[7], 16),
        'condition_0_result': int(fields[8], 16),
        'condition_1_result': int(fields[9], 16),
        'condition_2_result': int(fields[10], 16),
        'condition_seed': int(fields[11], 16),
        'expected': ' '.join(fields[12:]),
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
      raise RuntimeError('action-unit condition worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows'], payloads[0].get('traces', [])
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows, native_traces = run_native(
      vectors, executable, working_directory)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')
  for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
    if native != cxx:
      raise RuntimeError(
          f'snapshot {index} differs\nnative: {native}\ncxx:    {cxx}\n'
          f'native trace: {native_traces[index - 1]}')

  for vector, row in zip(vectors, cxx_rows):
    expected = 'name=' + vector['name'] + ' ' + vector['expected']
    if row != expected:
      raise RuntimeError(
          f"vector expectation mismatch: {vector['name']}\n"
          f'actual:   {row}\nexpected: {expected}')

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-unit-condition-command',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-unit condition snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
