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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_runtime_diagnostics.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_runtime_diagnostics_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x10002206', '0x100023BD', '0x10002691',
             '0x10004657', '0x100058F3']


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [{'name': row['name'],
             'operations': row['operations']} for row in
            csv.DictReader(stream, delimiter='\t')]


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return next(module['sha256'] for module in data['modules']
              if module['file'] == 'AutoDLL.dll')


def run_native(vectors, host, dll):
  finished = threading.Event()
  rows = []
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
        rows.extend(payload.get('rows', []))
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
    try:
      script.load()
    except frida.TransportError:
      # The security fast-exit vectors terminate the disposable host process
      # on purpose. Their row is sent immediately before ExitProcess.
      if not finished.wait(2):
        raise
    if not finished.wait(30):
      raise RuntimeError('AutoDLL diagnostics differential timed out')
    if errors:
      raise RuntimeError(errors[0])
    return rows
  finally:
    if session is not None:
      try:
        session.detach()
      except frida.TransportError:
        pass
    try:
      device.kill(pid)
    except (frida.ProcessNotFoundError, frida.InvalidOperationError):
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
  completed = subprocess.run(
      [str(args.cxx_probe.resolve()), str(args.vectors.resolve())],
      check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_by_name = {line.split(' ', 1)[0]: line
                 for line in completed.stdout.splitlines() if line}

  native_by_name = {}
  ordinary = [vector for vector in vectors
              if not vector['operations'].startswith('security:')]
  terminating = [vector for vector in vectors
                 if vector['operations'].startswith('security:')]
  for row in run_native(ordinary, args.host.resolve(), dll):
    native_by_name[row.split(' ', 1)[0]] = row
  for vector in terminating:
    rows = run_native([vector], args.host.resolve(), dll)
    if len(rows) != 1:
      raise RuntimeError('terminating native vector returned no row: ' +
                         vector['name'])
    native_by_name[vector['name']] = rows[0]

  cxx_rows = [cxx_by_name[vector['name']] for vector in vectors]
  native_rows = [native_by_name[vector['name']] for vector in vectors]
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
      'suite': 'autodll-runtime-diagnostics',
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
  print('PASS: %d AutoDLL diagnostics snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
