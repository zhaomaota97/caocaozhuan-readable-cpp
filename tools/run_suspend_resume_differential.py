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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'suspend_resume.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const layoutBase = moduleBase.add(0x4b4250 - 0x400000);
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function event(text) { events += text + ';'; }

const pauseMci = new NativeCallback(() => {
  event('mci-pause');
}, 'void', [], 'mscdecl');
const pauseCd = new NativeCallback(holder => {
  event('cd-pause=' + pointerHex(holder));
}, 'void', ['pointer'], 'thiscall');
const stopDirectSound = new NativeCallback(state => {
  event('sound-stop=' + pointerHex(state));
}, 'void', ['pointer'], 'thiscall');

function makeGetter(offset, label) {
  return new NativeCallback(object => {
    event(label + '=' + pointerHex(object));
    return layoutBase.add(offset).readU32();
  }, 'uint', ['pointer'], 'thiscall');
}

function makeSetter(offset, label) {
  return new NativeCallback((object, value) => {
    event(label + '=' + pointerHex(object) + ':' + hex32(value));
    layoutBase.add(offset).writeU32(value >>> 0);
  }, 'void', ['pointer', 'uint'], 'thiscall');
}

const get14 = makeGetter(0x14, 'get14');
const set14 = makeSetter(0x14, 'set14');
const get18 = makeGetter(0x18, 'get18');
const set18 = makeSetter(0x18, 'set18');
const get1c = makeGetter(0x1c, 'get1C');
const set1c = makeSetter(0x1c, 'set1C');
const get20 = makeGetter(0x20, 'get20');
const set20 = makeSetter(0x20, 'set20');

const resumeDirectSound = new NativeCallback(state => {
  event('sound-resume=' + pointerHex(state));
  return 1;
}, 'int', ['pointer'], 'thiscall');
const resumeCd = new NativeCallback(holder => {
  event('cd-resume=' + pointerHex(holder));
  return 1;
}, 'uint', ['pointer'], 'thiscall');
const resumeMci = new NativeCallback(() => {
  event('mci-resume');
  return 1;
}, 'uint', [], 'mscdecl');

Interceptor.replace(address(0x41f8ba), pauseMci);
Interceptor.replace(address(0x4744fb), pauseCd);
Interceptor.replace(address(0x47471e), stopDirectSound);
Interceptor.replace(address(0x455e44), get14);
Interceptor.replace(address(0x455ea3), set14);
Interceptor.replace(address(0x455e6b), get18);
Interceptor.replace(address(0x455eca), set18);
Interceptor.replace(address(0x455e92), get1c);
Interceptor.replace(address(0x455e55), set1c);
Interceptor.replace(address(0x455eb9), get20);
Interceptor.replace(address(0x455e7c), set20);
Interceptor.replace(address(0x47473c), resumeDirectSound);
Interceptor.replace(address(0x474516), resumeCd);
Interceptor.replace(address(0x41f8c9), resumeMci);

const suspendFunction = new NativeFunction(
    address(0x47bd26), 'void', [], 'mscdecl');
const resumeFunction = new NativeFunction(
    address(0x47bd9d), 'void', [], 'mscdecl');
keepAlive.push(pauseMci, pauseCd, stopDirectSound, get14, set14, get18,
               set18, get1c, set1c, get20, set20, resumeDirectSound,
               resumeCd, resumeMci, suspendFunction, resumeFunction);

function snapshot(vector) {
  current = Object.assign({}, vector);
  events = '';
  layoutBase.add(0x14).writeU32(current.field_14 >>> 0);
  layoutBase.add(0x18).writeU32(current.field_18 >>> 0);
  layoutBase.add(0x1c).writeU32(current.field_1c >>> 0);
  layoutBase.add(0x20).writeU32(current.field_20 >>> 0);
  if (current.function === 0x0047bd26) {
    suspendFunction();
  } else {
    resumeFunction();
  }
  return 'name=' + current.case_name + ' trace=' + events +
         ' result=' + hex32(0);
}

try {
  const rows = vectors.map(snapshot);
  send({rows: rows, done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? '' : current.case_name});
}
'''

HEX_FIELDS = ('function', 'field_14', 'field_18', 'field_1c', 'field_20')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in rows:
    vector = {'case_name': row['case']}
    for field in HEX_FIELDS:
      vector[field] = int(row[field], 16)
    vectors.append(vector)
  return vectors


def load_reference_digest():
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
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'] + ' case=' +
                      payload.get('caseName', '') + ' trace=' +
                      payload.get('trace', ''))
      else:
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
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
    if not finished.wait(30):
      raise RuntimeError('suspend-resume worker produced no snapshot')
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
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + expected)
        print('native: ' + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'suspend-resume',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0047BD26', '0x0047BD9D'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' suspend-resume snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
