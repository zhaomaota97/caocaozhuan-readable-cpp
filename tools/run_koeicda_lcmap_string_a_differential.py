#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import re
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'koeicda_lcmap_string_a.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'koeicda_lcmap_string_a_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FUNCTIONS = ['0x10004FD0']


def signed32(text):
  value = int(text, 16)
  return value - 0x100000000 if value >= 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    return [{
        'name': row['name'],
        'mode': int(row['mode'], 16),
        'probeResult': int(row['probe_result'], 16),
        'lastError': int(row['last_error'], 16),
        'locale': int(row['locale'], 16),
        'defaultLocale': int(row['default_locale'], 16),
        'defaultCodePage': int(row['default_code_page'], 16),
        'flags': int(row['flags'], 16),
        'source': list(bytes.fromhex(row['source_hex'])),
        'sourceLength': signed32(row['source_length']),
        'destinationCapacity': signed32(row['destination_capacity']),
        'codePage': int(row['code_page'], 16),
        'invalidError': int(row['invalid_error'], 16),
        'ansiCodePage': signed32(row['ansi_code_page']),
        'wideQuery': int(row['wide_query']),
        'wideConvert': int(row['wide_convert']),
        'mapWideQuery': int(row['map_wide_query']),
        'mapWideOutput': int(row['map_wide_output']),
        'wideByteOutput': int(row['wide_byte_output']),
        'mapAnsiQuery': int(row['map_ansi_query']),
        'mapAnsiOutput': int(row['map_ansi_output']),
        'convertedAllocationFailure': int(
            row['converted_allocation_failure'], 16) != 0,
        'convertedOutputFailure': int(
            row['converted_output_failure'], 16) != 0,
        'resultDefined': int(row['result_defined'], 16) != 0,
    } for row in csv.DictReader(stream, delimiter='\t')]


def comparison_row(row, vector):
  if vector['resultDefined']:
    return row
  return re.sub(r'(^| )result=[^ ]+', r'\1result=<undefined>', row, count=1)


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
      raise RuntimeError('Koeicda LCMapStringA worker timed out')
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
  compared_cxx = [
      comparison_row(row, vector) for row, vector in zip(cxx_rows, vectors)]
  compared_native = [
      comparison_row(row, vector) for row, vector in zip(native_rows, vectors)]
  if compared_cxx != compared_native:
    for vector, cxx, native in zip(vectors, compared_cxx, compared_native):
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
      ('\n'.join(compared_cxx) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'koeicda-lcmap-string-a',
        'nativeImage': 'Koeicda.dll',
        'nativeImageSha256': digest,
        'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
        'vectorCount': len(vectors),
        'undefinedReturnVectors': [
            vector['name'] for vector in vectors
            if not vector['resultDefined']],
        'outputSha256': output_digest,
        'functions': FUNCTIONS,
    }, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d Koeicda LCMapStringA snapshots match' % len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
