#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import multiprocessing
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'complete_action_unit_update.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'complete_action_unit_update_native.js'
REFERENCE = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def digest(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{
      'name': row['case'],
      'unitFlags': int(row['unit_flags'], 16),
      'byte4': int(row['byte4'], 16),
      'index8': int(row['index8'], 16),
      'unitConfiguration': int(row['unit_config'], 16),
      'unitStatus': int(row['unit_status'], 16),
      'statusMask': int(row['mask1e'], 16),
      'score': int(row['score'], 16),
      'actionFlag': int(row['action_flag'], 16),
      'selectedStatus': int(row['selected_status'], 16),
      'selectedConfiguration': int(row['selected_config'], 16),
      'unitX': int(row['unit_x'], 16),
      'unitY': int(row['unit_y'], 16),
      'savedX': int(row['saved_x'], 16),
      'savedY': int(row['saved_y'], 16),
      'identity': int(row['identity'], 16),
      'alternateConfiguration': int(row['alt_config'], 16),
      'rangeReturns': [int(value, 16) for value in
                       row['range_returns'].split(':') if value],
      'chosen': int(row['chosen'], 16),
      'matched': int(row['matched'], 16),
      'boundaryX': int(row['boundary_x'], 16),
      'boundaryY': 0x55,
  } for row in rows]


def reference_digest():
  data = json.loads(REFERENCE.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def native_child(source, executable, working_directory, result_path, pid_path):
  import frida
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  pid_path.write_text(str(pid), encoding='ascii')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.load()
  except Exception as error:  # pragma: no cover - Frida failure path
    if not result_path.exists():
      result_path.write_text(json.dumps({'error': str(error)}),
                             encoding='utf-8')
  finally:
    if session is not None:
      session.detach()


def run_native(vectors, executable, working_directory):
  source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  result_path = ROOT / 'build-win32' / 'complete-action-native-results.json'
  source = source.replace('__RESULT_PATH__', json.dumps(str(result_path)))
  pid_path = ROOT / 'build-win32' / 'complete-action-native.pid'
  result_path.unlink(missing_ok=True)
  pid_path.unlink(missing_ok=True)
  context = multiprocessing.get_context('spawn')
  worker = context.Process(
      target=native_child,
      args=(source, executable, working_directory, result_path, pid_path))
  worker.start()
  try:
    deadline = time.monotonic() + 90
    while time.monotonic() < deadline:
      if result_path.exists() and result_path.stat().st_size > 0:
        break
      if not worker.is_alive():
        break
      time.sleep(0.1)
    if not result_path.exists() or result_path.stat().st_size == 0:
      raise TimeoutError('complete action worker produced no snapshot')
    rows = json.loads(result_path.read_text(encoding='utf-8'))
    if isinstance(rows, dict) and 'error' in rows:
      raise RuntimeError(rows['error'])
    return rows
  finally:
    if pid_path.exists():
      try:
        import frida
        frida.get_local_device().kill(int(pid_path.read_text(encoding='ascii')))
      except Exception:
        pass
    worker.join(5)
    if worker.is_alive():
      worker.terminate()
      worker.join(5)


def run_cxx(probe, vectors_path):
  process = subprocess.run(
      [str(probe), str(vectors_path)], check=False, text=True,
      stdout=subprocess.PIPE, stderr=subprocess.PIPE)
  if process.returncode != 0:
    raise RuntimeError(process.stderr or process.stdout or 'C++ probe failed')
  return process.stdout.splitlines()


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if len(vectors) != 12:
    raise ValueError('complete action update vector count is not twelve')
  image_digest = digest(executable)
  if image_digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f'row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}')
  for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows)):
    if native != cxx:
      print('FAIL:', vectors[index]['name'])
      print('C++:   ', cxx)
      print('native:', native)
      raise RuntimeError('native and C++ complete action rows differ')

  output_digest = hashlib.sha256(
      ('\n'.join(native_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'complete-action-unit-update',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': image_digest,
      'cxxProbeSha256': digest(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0043AD1C'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(native_rows)) +
        ' complete action unit update snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
