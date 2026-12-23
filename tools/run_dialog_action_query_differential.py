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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_action_query.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'dialog_action_query_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def load_vectors(path):
  with path.open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['case'],
        'map_width': int(row['map_width'], 16),
        'map_height': int(row['map_height'], 16),
        'action_index': int(row['action_index'], 16),
        'record_width': int(row['record_width'], 16),
        'row_count': int(row['row_count'], 16),
        'advance': int(row['advance'], 16),
        'select_row': int(row['select_row'], 16),
        'interaction': int(row['interaction'], 16),
        'top_layer': int(row['top_layer'], 16),
    } for row in csv.DictReader(stream, delimiter='\t')]


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, working_directory):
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
      if 'debug' in payload:
        print(payload['debug'], flush=True)
      elif 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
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
    if not finished.wait(45):
      raise RuntimeError('dialog action query worker produced no snapshot')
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
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--case')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError(f'unknown differential case: {args.case}')
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, directory)
  probe_command = [str(probe), str(vectors_path)]
  if args.case:
    probe_command.append(args.case)
  completed = subprocess.run(
      probe_command, check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for vector, cxx, native in zip(vectors, cxx_rows, native_rows):
      if cxx == native:
        continue
      print('FAIL:', vector['name'])
      cxx_events = cxx.split(';')
      native_events = native.split(';')
      mismatch = next((index for index,
                       (left, right) in enumerate(zip(cxx_events, native_events))
                       if left != right), min(len(cxx_events), len(native_events)))
      print('first differing event:', mismatch)
      for index in range(max(0, mismatch - 3), min(mismatch + 4,
                                                   max(len(cxx_events),
                                                       len(native_events)))):
        left = cxx_events[index] if index < len(cxx_events) else '<missing>'
        right = native_events[index] if index < len(native_events) else '<missing>'
        print(f'{index:4} cxx={left!r} native={right!r}')
      break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: cxx={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'dialog-action-query',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x0042DE12'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} dialog action query snapshots match')
  print(f'output sha256: {output_digest}')
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
