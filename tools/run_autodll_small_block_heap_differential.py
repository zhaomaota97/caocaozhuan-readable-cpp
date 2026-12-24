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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'autodll_small_block_heap.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'autodll_small_block_heap_native.js'
FUNCTIONS = ['0x100031d8', '0x100034f0', '0x100035a7', '0x100036ad',
             '0x1000398c']


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [dict(row) for row in csv.DictReader(stream, delimiter='\t')]


def run_native(host, dll, vectors):
  finished = threading.Event()
  rows, errors = [], []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', 'error'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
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
    script.load()
    if not finished.wait(30):
      raise TimeoutError('native small-block worker timed out')
    if errors:
      raise RuntimeError('\n'.join(errors))
    return rows
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--dll', required=True, type=Path)
  parser.add_argument('--host', required=True, type=Path)
  parser.add_argument('--cxx-probe', required=True, type=Path)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  vectors = load_vectors(args.vectors)
  native = run_native(args.host.resolve(), args.dll.resolve(), vectors)
  cxx = subprocess.run([str(args.cxx_probe), str(args.vectors)], check=True,
                       capture_output=True, text=True).stdout.splitlines()
  if native != cxx:
    for index, (left, right) in enumerate(zip(native, cxx)):
      if left != right:
        print(f'mismatch at row {index}:\nnative: {left}\ncxx:    {right}')
    raise SystemExit(1)

  snapshot = '\n'.join(cxx) + '\n'
  if args.output:
    args.output.write_text(snapshot, encoding='utf-8')
  digest = hashlib.sha256(snapshot.encode()).hexdigest()
  evidence = {
      'schemaVersion': 1,
      'suite': 'autodll-small-block-heap',
      'nativeImage': 'AutoDLL.dll',
      'nativeImageSha256': hashlib.sha256(args.dll.read_bytes()).hexdigest(),
      'cxxProbeSha256': hashlib.sha256(args.cxx_probe.read_bytes()).hexdigest(),
      'vectorCount': len(cxx),
      'outputSha256': digest,
      'functions': FUNCTIONS,
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(evidence, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(cxx)} AutoDLL small-block snapshots match')
  print('output sha256:', digest)


if __name__ == '__main__':
  main()
