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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'koeicda_cd_audio.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'koeicda_cd_audio_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def parse_word_list(text):
  if text == '-' or not text:
    return []
  return [int(value, 16) for value in text.split(',')]


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['name'],
        'helperWindow': int(row['helper_window'], 16),
        'launchEnabled': int(row['launch_enabled'], 16),
        'findResults': parse_word_list(row['find_results']),
        'createProcessResult': int(row['create_process_result'], 16),
        'startupFlags': int(row['startup_flags'], 16),
        'startupShowWindow': int(row['startup_show_window'], 16),
        'operations': row['operations'],
    } for row in csv.DictReader(stream, delimiter='\t')]


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Koeicda.dll':
      return module['sha256']
  raise RuntimeError('Koeicda.dll is absent from the reference manifest')


def run_native(vectors, host, dll):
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
      raise RuntimeError('Koeicda differential worker timed out')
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
  host = args.host.resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = hashlib.sha256(dll.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('Koeicda.dll digest does not match the reference manifest')

  native_rows = run_native(vectors, host, dll)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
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
      print('row count:', len(cxx_rows), len(native_rows))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'koeicda-cd-audio',
        'nativeImage': 'Koeicda.dll',
        'nativeImageSha256': digest,
        'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [
            '0x10001000', '0x10001010', '0x10001080', '0x100010F0',
            '0x10001110', '0x10001140', '0x10001160', '0x10001180',
        ],
    }, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d Koeicda CD audio snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
