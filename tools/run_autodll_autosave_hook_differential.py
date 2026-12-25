#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_autosave_hook.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_autosave_hook_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x100012B0']


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = []
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['name'],
          'zeroPath': int(row['zero_path'], 16),
          'enabled': int(row['enabled'], 16),
          'slot': int(row['slot'], 16),
          'originalFirst': int(row['original_first'], 16),
          'temporaryFirst': int(row['temporary_first'], 16),
          'originalFirstByte': int(row['original_first_byte'], 16),
          'temporaryFirstByte': int(row['temporary_first_byte'], 16),
          'originalAuxiliary': int(row['original_auxiliary'], 16),
          'temporaryAuxiliary': int(row['temporary_auxiliary'], 16),
          'originalSecond': int(row['original_second'], 16),
          'temporarySecond': int(row['temporary_second'], 16),
          'originalSecondByte': int(row['original_second_byte'], 16),
          'temporarySecondByte': int(row['temporary_second_byte'], 16),
      })
    return rows


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return next(module['sha256'] for module in data['modules']
              if module['file'] == 'AutoDLL.dll')


def run_native(vectors, host, dll):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', ''))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
      '__DLL_PATH__', json.dumps(str(dll))).replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(host)], stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('AutoDLL autosave hook worker timed out')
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
  parser.add_argument('--dll', type=Path, required=True)
  parser.add_argument('--host', type=Path, required=True)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()
  dll = args.dll.resolve()
  digest = hashlib.sha256(dll.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('AutoDLL.dll digest does not match the reference')
  vectors = load_vectors(args.vectors.resolve())
  native_rows = run_native(vectors, args.host.resolve(), dll)
  completed = subprocess.run(
      [str(args.cxx_probe.resolve()), str(args.vectors.resolve())],
      check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for vector, cxx, native in zip(vectors, cxx_rows, native_rows):
      if cxx != native:
        print('FAIL:', vector['name'])
        print('cxx:   ', cxx)
        print('native:', native)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  evidence = {
      'schemaVersion': 1,
      'suite': 'autodll-autosave-hook',
      'nativeImage': 'AutoDLL.dll',
      'nativeImageSha256': digest,
      'cxxProbeSha256': hashlib.sha256(
          args.cxx_probe.resolve().read_bytes()).hexdigest(),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': FUNCTIONS,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(evidence, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: %d AutoDLL autosave hook snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
