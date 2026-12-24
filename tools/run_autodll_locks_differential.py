#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import tempfile
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_locks.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_locks_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = [
    '0x10001613', '0x10002841', '0x1000288A',
    '0x100028DF', '0x1000161C', '0x10001966', '0x10001972',
    '0x10001AEC', '0x10001BB4', '0x1000298B', '0x10002A9F',
    '0x10002C7A', '0x1000313E', '0x10003E1D', '0x10004A24',
    '0x10004AD6', '0x100012A0', '0x1000609E',
    '0x10001793', '0x10004340', '0x100028F4', '0x10002994',
    '0x10003D20',
]
EXCEPTION_VECTOR = 'initialize_spin_no_memory'


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['name'],
        'operations': row['operations'],
    } for row in csv.DictReader(stream, delimiter='\t')]


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'AutoDLL.dll':
      return module['sha256']
  raise RuntimeError('AutoDLL.dll is absent from the reference manifest')


def run_native(vectors, host, dll, trace=False):
  finished = threading.Event()
  payloads = []
  errors = []
  progress = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get(
          'description', 'native AutoDLL worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif 'progress' in payload:
        progress.append(payload['progress'])
        if trace:
          print('NATIVE:', payload['progress'], flush=True)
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
      raise RuntimeError('AutoDLL lock differential worker timed out')
    if errors:
      raise RuntimeError('%s (after vector: %s)' % (
          errors[0], progress[-1] if progress else '<none>'))
    if not payloads:
      raise RuntimeError('AutoDLL lock native worker returned no rows')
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
  parser.add_argument('--native-exception-probe', type=Path)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--only')
  parser.add_argument('--output', type=Path)
  parser.add_argument('--trace', action='store_true')
  args = parser.parse_args()

  dll = args.dll.resolve()
  digest = hashlib.sha256(dll.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('AutoDLL.dll digest does not match the reference manifest')
  vectors = load_vectors(args.vectors.resolve())
  if args.only:
    selected = set(args.only.split(','))
    vectors = [vector for vector in vectors if vector['name'] in selected]
    missing = selected - {vector['name'] for vector in vectors}
    if missing:
      raise ValueError('unknown vector names: %s' % ', '.join(sorted(missing)))

  frida_vectors = [vector for vector in vectors
                   if vector['name'] != EXCEPTION_VECTOR]
  exception_vectors = [vector for vector in vectors
                       if vector['name'] == EXCEPTION_VECTOR]
  native_by_name = {}
  if frida_vectors:
    for vector, row in zip(
        frida_vectors,
        run_native(frida_vectors, args.host.resolve(), dll, args.trace)):
      native_by_name[vector['name']] = row
  if exception_vectors:
    if args.native_exception_probe is None:
      raise ValueError('--native-exception-probe is required for %s' %
                       EXCEPTION_VECTOR)
    completed = subprocess.run(
        [str(args.native_exception_probe.resolve()), str(dll)], check=True,
        capture_output=True, text=True, encoding='utf-8')
    native_by_name[EXCEPTION_VECTOR] = completed.stdout.strip()
  native_rows = [native_by_name[vector['name']] for vector in vectors]
  with tempfile.TemporaryDirectory(prefix='autodll-locks-') as temp_dir:
    probe_vectors = args.vectors.resolve()
    if args.only:
      probe_vectors = Path(temp_dir) / 'selected.tsv'
      selected_names = {vector['name'] for vector in vectors}
      with args.vectors.resolve().open(
          newline='', encoding='utf-8') as source:
        reader = csv.DictReader(source, delimiter='\t')
        with probe_vectors.open('w', newline='', encoding='utf-8') as target:
          writer = csv.DictWriter(
              target, fieldnames=reader.fieldnames, delimiter='\t',
              lineterminator='\n')
          writer.writeheader()
          for row in reader:
            if row['name'] in selected_names:
              writer.writerow(row)
    completed = subprocess.run(
        [str(args.cxx_probe.resolve()), str(probe_vectors)], check=True,
        capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for vector, cxx, native in zip(vectors, cxx_rows, native_rows):
      if cxx == native:
        continue
      print('FAIL:', vector['name'])
      print('cxx:   ', cxx)
      print('native:', native)
      break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  evidence = {
      'schemaVersion': 1,
      'suite': 'autodll-lock-wrappers',
      'nativeImage': 'AutoDLL.dll',
      'nativeImageSha256': digest,
      'cxxProbeSha256': hashlib.sha256(
          args.cxx_probe.resolve().read_bytes()).hexdigest(),
      'nativeExceptionProbeSha256': (
          hashlib.sha256(args.native_exception_probe.resolve().read_bytes())
          .hexdigest() if args.native_exception_probe is not None else None),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': FUNCTIONS,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(
        json.dumps(evidence, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d AutoDLL lock snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
