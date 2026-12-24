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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_realloc.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_realloc_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x100048BC']
SEQUENCE_FIELDS = (
    'heap_realloc_results', 'heap_alloc_results', 'small_alloc_results',
    'new_handler_results')
WORD_FIELDS = (
    'memory_present', 'size', 'heap_mode', 'old_size', 'threshold',
    'new_handler_mode', 'region_present', 'refind_region_present',
    'resize_result')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return next(module['sha256'] for module in data['modules']
              if module['file'] == 'AutoDLL.dll')


def camel_case(field):
  head, *tail = field.split('_')
  return head + ''.join(part.capitalize() for part in tail)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    result = []
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {'name': row['name']}
      vector.update({camel_case(field): int(row[field], 16)
                     for field in WORD_FIELDS})
      for field in SEQUENCE_FIELDS:
        value = row[field]
        vector[camel_case(field)] = [] if value == '-' else [
            int(item, 16) for item in value.split(',')]
      result.append(vector)
    return result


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
    if not finished.wait(60):
      raise RuntimeError('AutoDLL realloc worker timed out')
    if errors:
      raise RuntimeError(errors[0])
    if not payloads:
      raise RuntimeError('AutoDLL realloc worker produced no rows')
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
  digest = sha256(dll)
  if digest != reference_digest():
    raise ValueError('AutoDLL.dll digest does not match the reference manifest')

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
      print('row count:', len(cxx_rows), '!=', len(native_rows))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  evidence = {
      'schemaVersion': 1,
      'suite': 'autodll-realloc',
      'nativeImage': 'AutoDLL.dll',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': FUNCTIONS,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(
        json.dumps(evidence, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d AutoDLL realloc snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
