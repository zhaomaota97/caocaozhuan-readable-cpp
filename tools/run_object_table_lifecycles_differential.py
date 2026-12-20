#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

VECTORS = [
    0x0042B0AF, 0x0042B0BE, 0x0042B0F0,
    0x0042B10B, 0x0042B11A, 0x0042B149,
    0x0042B161, 0x0042B170, 0x0042B19F,
    0x0042B1B7, 0x0042B1C6, 0x0042B1F5,
    0x0042B20D, 0x0042B21C, 0x0042B24B,
    0x0042B263, 0x0042B272, 0x0042B2A1,
]

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const storageBase = address(0x004A1140);
const storageSize = 0x0000F618;
const keepAlive = [];
let events = '';

function address(rva) {
  return Process.getModuleByName('Ekd5.exe').base.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  events += text;
}

const exitRegistration = new NativeCallback(callback => {
  event('register:' + hex8(callback) + ':');
  return 0;
}, 'int', ['uint'], 'mscdecl');
keepAlive.push(exitRegistration);
Interceptor.replace(address(0x00481100), exitRegistration);

const callbacks = [
  0x0042B4B0, 0x0042B4D0, 0x0042B4F0, 0x0042B510, 0x0045F710,
];
for (const callback of callbacks) {
  Interceptor.attach(address(callback), {
    onEnter() {
      const object = this.context.ecx >>> 0;
      event(hex8(callback) + ':' +
            hex8((object - storageBase.toUInt32()) >>> 0) + ':');
    }
  });
}

function seed(functionAddress) {
  const bytes = new Uint8Array(storageSize);
  const low = functionAddress & 0xff;
  const mix = (functionAddress >>> 8) & 0xff;
  for (let index = 0; index < bytes.length; index += 1) {
    bytes[index] = ((index * 37) ^ low ^ mix) & 0xff;
  }
  storageBase.writeByteArray(bytes);
}

function hashStorage() {
  const bytes = new Uint8Array(storageBase.readByteArray(storageSize));
  let hash = 2166136261;
  for (const byte of bytes) {
    hash = Math.imul(hash ^ byte, 16777619) >>> 0;
  }
  return hash;
}

const functions = {};
for (const functionAddress of vectors) {
  functions[functionAddress] = new NativeFunction(
      address(functionAddress), 'void', [], 'mscdecl');
}
keepAlive.push(...Object.values(functions));

function snapshot(functionAddress) {
  seed(functionAddress);
  const before = hashStorage();
  events = '';
  functions[functionAddress]();
  return 'name=' + hex8(functionAddress) + ' before=' + hex8(before) +
      ' after=' + hex8(hashStorage()) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''

def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def run_native(items, executable, working_directory):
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
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(items, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(120):
      raise RuntimeError('object table lifecycle worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()

def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(VECTORS, executable, working_directory)
  completed = subprocess.run([str(probe)], check=True,
                             capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        mismatch = next((position for position, pair in enumerate(zip(expected, actual))
                         if pair[0] != pair[1]), min(len(expected), len(actual)))
        start = max(0, mismatch - 40)
        end = min(max(len(expected), len(actual)), mismatch + 80)
        print('C++:    ' + expected[start:end])
        print('native: ' + actual[start:end])
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'object-table-lifecycles',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(VECTORS),
      'outputSha256': output_digest,
      'functions': ['0x%08X' % address for address in VECTORS],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(VECTORS)) +
        ' object table lifecycle snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
