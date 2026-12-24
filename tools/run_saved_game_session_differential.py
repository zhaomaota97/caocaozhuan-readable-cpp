#!/usr/bin/env python3
import argparse
import hashlib
import json
import os
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'saved_game_session.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'saved_game_session_native.js'
REFERENCE = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
FIELDS = [
    'state_mode', 'status_word', 'configured_count', 'selected_name',
    'session_mode_marker', 'sound_state', 'destroy_result', 'game_window',
    'rect_left', 'rect_top', 'rect_right', 'rect_bottom',
]


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  for line in Path(path).read_text(encoding='utf-8').splitlines()[1:]:
    if not line.strip():
      continue
    values = line.split(None, len(FIELDS) + 3)
    if len(values) < len(FIELDS) + 1:
      raise ValueError('malformed saved game session vector: ' + line)
    vector = {'name': values[0]}
    for name, text in zip(FIELDS, values[1:]):
      vector[name] = int(text, 16)
    vector['expected'] = ' '.join(values[-2:]).strip() if len(values) > len(FIELDS) + 1 else ''
    vectors.append(vector)
  return vectors


def find_import_iat(executable, name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(name + ' import is absent')


def run_native(vectors, executable, working_directory, timeout):
  finished = threading.Event()
  payloads = []
  errors = []
  case_events = {}
  traces = []
  import_names = ('GetClientRect', 'SetActiveWindow', 'UpdateWindow')
  imports = {name: find_import_iat(executable, name) for name in import_names}

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get(
          'description', 'native worker failed'))
      finished.set()
      return
    if message.get('type') != 'send':
      return
    payload = message.get('payload', {})
    if 'done' in payload:
      payloads.append(payload)
      finished.set()
    elif 'trace' in payload:
      trace = payload['trace']
      traces.append(trace)
      del traces[:-30]
      if trace.startswith('case-events:'):
        name, event_text = trace[12:].split('=', 1)
        case_events[name] = event_text

  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
      '__IMPORTS__', json.dumps(imports, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(timeout):
      raise TimeoutError('native worker produced no snapshot: ' + ' | '.join(traces))
    if errors:
      raise RuntimeError(errors[0] + '\ntraces: ' + ' | '.join(traces))
    if not payloads:
      raise RuntimeError('native worker returned no rows')
    return payloads[0]['rows'], payloads[0].get('states', []), case_events, traces
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      try:
        session.detach()
      except frida.InvalidOperationError:
        pass


def run_cxx(probe, vectors, case):
  command = [str(probe), str(vectors)]
  if case:
    command.append(case)
  environment = os.environ.copy()
  environment['CAOCAO_STATE'] = '1'
  environment['CAOCAO_TRACE'] = '1'
  process = subprocess.run(command, text=True, capture_output=True,
                           check=False, env=environment)
  if process.returncode != 0:
    raise RuntimeError(process.stderr or process.stdout or 'probe failed')
  states = []
  events = []
  for line in process.stderr.splitlines():
    if line.startswith('CAOCAO_STATE='):
      states.append(line.removeprefix('CAOCAO_STATE='))
    else:
      events.append(line)
  return process.stdout.splitlines(), states, events


def state_difference(native, cxx):
  differences = []
  for index, (left, right) in enumerate(zip(native, cxx)):
    if left != right:
      differences.append('0x' + format(index, '04x') + ':' + left + '/' + right)
      if len(differences) == 24:
        break
  if differences:
    return 'offsets native/cxx ' + ' '.join(differences)
  if len(native) != len(cxx):
    return 'state length differs: native=' + str(len(native)) + ' cxx=' + str(len(cxx))
  return 'no byte difference'


def text_difference(native, cxx):
  limit = min(len(native), len(cxx))
  for index in range(limit):
    if native[index] != cxx[index]:
      start = max(0, index - 80)
      return ('character ' + str(index) + '\nnative: ' + native[start:index + 160] +
              '\ncxx:    ' + cxx[start:index + 160])
  if len(native) != len(cxx):
    return 'length differs: native=' + str(len(native)) + ' cxx=' + str(len(cxx))
  return 'no character difference'


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  parser.add_argument('--timeout', type=int, default=60)
  parser.add_argument('--case')
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('unknown vector: ' + args.case)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows, native_states, native_events, native_traces = run_native(
      vectors, executable, working_directory, args.timeout)
  cxx_rows, cxx_states, cxx_events = run_cxx(probe, vectors_path, args.case)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError('row count mismatch: native=' + str(len(native_rows)) +
                       ' cxx=' + str(len(cxx_rows)))
  for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows), 1):
    if native != cxx:
      name = vectors[index - 1]['name']
      raise RuntimeError(
          'snapshot ' + str(index) + ' differs\nnative: ' + native +
          '\ncxx:    ' + cxx + '\n' + name + ' trace: ' +
          native_events.get(name, '')[:2000] + '\nlast callbacks: ' +
          ' | '.join(native_traces) + '\nevent difference: ' +
          text_difference(native_events.get(name, ''), cxx_events[index - 1]) +
          '\nstate: ' +
          state_difference(native_states[index - 1], cxx_states[index - 1]))
  for vector, row in zip(vectors, cxx_rows):
    if vector['expected'] and row != vector['expected']:
      raise RuntimeError('vector expectation mismatch: ' + vector['name'] +
                         '\nactual:   ' + row + '\nexpected: ' + vector['expected'])

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'saved-game-session',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'snapshotCount': len(cxx_rows),
      'outputSha256': output_digest,
      'functions': ['0x0044D092'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' saved game session snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
