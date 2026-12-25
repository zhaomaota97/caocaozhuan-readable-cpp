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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_crt_startup.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_crt_startup_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x1000134B']

HEX_FIELDS = [
    'reason', 'startup_count', 'shutdown_state', 'query_result', 'heap_result',
    'thread_result', 'io_result', 'command_line_result', 'environment_result',
    'initializer_result', 'allocation_result', 'set_result', 'thread_id',
]
PROPERTIES = {
    'reason': 'reason', 'startup_count': 'startupCount',
    'shutdown_state': 'shutdownState', 'query_result': 'queryResult',
    'heap_result': 'heapResult', 'thread_result': 'threadResult',
    'io_result': 'ioResult', 'command_line_result': 'commandLineResult',
    'environment_result': 'environmentResult',
    'initializer_result': 'initializerResult',
    'allocation_result': 'allocationResult', 'set_result': 'setResult',
    'thread_id': 'threadId',
}


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = []
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {'name': row['name']}
      for field in HEX_FIELDS:
        vector[PROPERTIES[field]] = int(row[field], 16)
      rows.append(vector)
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
      raise RuntimeError('AutoDLL CRT startup worker timed out')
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
      'suite': 'autodll-crt-startup',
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
  print('PASS: %d AutoDLL CRT startup snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
