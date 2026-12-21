#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FRIDA_PATH = Path(__file__).with_name('startup_credits_splash_native.js')
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_credits_splash.tsv'
PROCEDURES = (0x00432385, 0x00432546)


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def vector_name(path):
  lines = Path(path).read_text(encoding='utf-8').splitlines()
  if len(lines) < 2:
    raise ValueError('splash vector file is empty')
  return lines[1].split('\t', 1)[0]


def run_native(executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(FRIDA_PATH.read_text(encoding='utf-8'))
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('startup splash worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = args.vectors.resolve()
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native = run_native(executable, working_directory)
  name = vector_name(vectors)
  native_rows = [
      f"name={name} kind=title trace={native['title']}",
      f"name={name} kind=credits trace={native['credits']}",
  ]
  completed = subprocess.run(
      [str(probe), str(vectors)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        difference = next(
            (position for position, (left, right) in
             enumerate(zip(actual, expected)) if left != right),
            min(len(actual), len(expected)))
        print(f'mismatch at row {index}, first difference {difference}')
        print('C++:    ' + actual[max(0, difference - 100):difference + 220])
        print('native: ' + expected[max(0, difference - 100):difference + 220])
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-credits-splash',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': 1,
      'outputSha256': output_digest,
      'functions': [f'0x{address:08X}' for address in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: startup title and credits snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
