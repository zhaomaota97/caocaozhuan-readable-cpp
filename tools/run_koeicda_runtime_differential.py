#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import tempfile
import threading
import sys
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'koeicda_runtime.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'koeicda_runtime_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = [
    '0x10002041', '0x100020C9', '0x10002AF2', '0x100028DF',
    '0x10002ABA', '0x10002F7E', '0x100028E5', '0x10003AC8',
    '0x10003C66', '0x10003C92', '0x100046E5', '0x10005EDE',
    '0x10003AF0', '0x10003CB0', '0x10003CC0', '0x10003DB0',
    '0x10003E40', '0x10004590', '0x10005390', '0x100027CB',
    '0x10002361', '0x10002F87',
    '0x10004F50', '0x10004BF0', '0x10004F90', '0x10004180',
    '0x10002648', '0x10002FED', '0x100028AD', '0x10004256',
    '0x100013EB', '0x1000141E', '0x10002A88', '0x10002FA5',
    '0x10001927', '0x100019EF', '0x10001478', '0x100015CE',
    '0x100017B6', '0x10001BFE', '0x100020E3', '0x10002134',
    '0x100015FE', '0x10002681', '0x10002734', '0x100027D4',
    '0x100015C5', '0x100024B6', '0x100026CA', '0x10003B50',
    '0x10003B60', '0x10005880', '0x10005D00',
    '0x100018D4', '0x10001945', '0x10003BEB',
    '0x100048A9', '0x10004AAF', '0x10005A39',
    '0x10004B0E', '0x10002805', '0x10001C4A', '0x10003330',
    '0x1000491F', '0x100028F7', '0x100029C7', '0x10005C45',
    '0x100059B1', '0x10002B1B', '0x10002CA7', '0x10002E37',
    '0x10003018', '0x100033E7', '0x100034ED', '0x100037CC',
    '0x100041C2', '0x1000237C', '0x100023B7', '0x1000426E',
]


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = []
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['name'],
          'operations': row['operations'],
          'allocationResults': [
              int(value, 16) for value in row['allocation_results'].split(',')
              if value != '-'],
          'newHandlerResult': int(row['new_handler_result'], 16),
          'newHandlerPresent': int(row['new_handler_present'], 16),
          'newHandlerMode': int(row['new_handler_mode'], 16),
          'expectedCookie': int(row['expected_cookie'], 16),
          'onexitNonnull': int(row['onexit_nonnull'], 16),
          'heapType': int(row['heap_type'], 16),
          'heapVersion': int(row['heap_version'], 16),
      })
    return rows


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Koeicda.dll':
      return module['sha256']
  raise RuntimeError('Koeicda.dll is absent from the reference manifest')


def run_native_batch(vectors, host, dll, detour_onexit, trace=False):
  finished = threading.Event()
  payloads = []
  errors = []
  progress = []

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
      elif 'progress' in payload:
        progress.append(payload['progress'])
        if trace:
          print('NATIVE:', payload['progress'], file=sys.stderr, flush=True)
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
      '__DLL_PATH__', json.dumps(str(dll))).replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
      '__DETOUR_ONEXIT__', 'true' if detour_onexit else 'false')
  device = frida.get_local_device()
  pid = device.spawn([str(host)], stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    try:
      script.load()
    except frida.TransportError as error:
      raise RuntimeError('native worker crashed after vector: %s (%s)' %
                         (progress[-1] if progress else '<none>', error))
    if not finished.wait(30):
      raise RuntimeError('Koeicda runtime differential worker timed out')
    if errors:
      raise RuntimeError('%s (after vector: %s)' %
                         (errors[0], progress[-1] if progress else '<none>'))
    if not payloads:
      raise RuntimeError('native worker stopped after vector: %s' %
                         (progress[-1] if progress else '<none>'))
    return payloads[0]['rows']
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


def run_native(vectors, host, dll, trace=False):
  rows_by_name = {}
  for detour_onexit in (True, False):
    batch = [vector for vector in vectors
             if ('onexitActual' not in vector['operations']) ==
             detour_onexit]
    if not batch:
      continue
    rows = run_native_batch(batch, host, dll, detour_onexit, trace)
    if len(rows) != len(batch):
      raise RuntimeError('Koeicda runtime differential row count mismatch')
    rows_by_name.update(zip((vector['name'] for vector in batch), rows))
  return [rows_by_name[vector['name']] for vector in vectors]


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--dll', type=Path, required=True)
  parser.add_argument('--host', type=Path, required=True)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument(
      '--only', help='comma-separated vector names to execute')
  parser.add_argument('--output', type=Path)
  parser.add_argument(
      '--suite', default='koeicda-runtime-wrappers',
      help='suite name written to the evidence manifest')
  parser.add_argument(
      '--functions', help='comma-separated native addresses for a focused run')
  parser.add_argument('--trace', action='store_true')
  args = parser.parse_args()

  dll = args.dll.resolve()
  host = args.host.resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.only:
    selected = set(args.only.split(','))
    vectors = [vector for vector in vectors if vector['name'] in selected]
    missing = selected - {vector['name'] for vector in vectors}
    if missing:
      raise ValueError('unknown vector names: %s' % ', '.join(sorted(missing)))
  digest = hashlib.sha256(dll.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('Koeicda.dll digest does not match the reference manifest')

  native_rows = run_native(vectors, host, dll, args.trace)
  with tempfile.TemporaryDirectory(prefix='koeicda-runtime-') as temp_dir:
    probe_vectors_path = vectors_path
    if args.only:
      probe_vectors_path = Path(temp_dir) / 'selected.tsv'
      selected_names = {vector['name'] for vector in vectors}
      with vectors_path.open(newline='', encoding='utf-8') as source:
        reader = csv.DictReader(source, delimiter='\t')
        with probe_vectors_path.open(
            'w', newline='', encoding='utf-8') as target:
          writer = csv.DictWriter(
              target, fieldnames=reader.fieldnames, delimiter='\t',
              lineterminator='\n')
          writer.writeheader()
          for row in reader:
            if row['name'] in selected_names:
              writer.writerow(row)
    completed = subprocess.run(
        [str(probe), str(probe_vectors_path)], check=True,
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
    if len(cxx_rows) != len(native_rows):
      print('row count:', len(cxx_rows), len(native_rows))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  evidence = {
      'schemaVersion': 1,
      'suite': args.suite,
      'nativeImage': 'Koeicda.dll',
      'nativeImageSha256': digest,
      'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': args.functions.split(',') if args.functions else FUNCTIONS,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(
        json.dumps(evidence, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d Koeicda runtime snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
