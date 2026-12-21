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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_unit_gallery.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let frames = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function replaceIat(rva, replacement) {
  const slot = address(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const retainReplacement = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseReplacement = new NativeCallback(() => {
  trace += 'release;';
}, 'void', [], 'mscdecl');
const fillReplacement = new NativeCallback((x, y, width, height, mode, color) => {
  trace += 'fill:' + hex8(x) + ':' + hex8(y) + ':' + hex8(width) + ':' +
           hex8(height) + ':' + hex8(mode) + ':' + hex8(color) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const configureReplacement = new NativeCallback((state, color, tail) => {
  trace += 'configure:' + hex8(state) + ':' + hex8(color) + ':' +
           hex8(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const decodeReplacement = new NativeCallback((index, output) => {
  trace += 'decode:' + hex8(index) + ':' + hex8(output.toUInt32()) + ';';
  frames += 1;
}, 'void', ['uint', 'pointer'], 'mscdecl');
const drawReplacement = new NativeCallback((x, y, bitmap) => {
  trace += 'draw:' + hex8(x) + ':' + hex8(y) + ':' +
           hex8(bitmap.toUInt32()) + ';';
}, 'void', ['int', 'int', 'pointer'], 'mscdecl');
const moveReplacement = new NativeCallback((object, x, y) => {
  trace += 'move:' + hex8(x) + ':' + hex8(y) + ';';
}, 'void', ['pointer', 'int', 'int'], 'thiscall');
const shadowReplacement = new NativeCallback((object, value) => {
  trace += 'shadow:' + hex8(value) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const colorReplacement = new NativeCallback((object, value) => {
  trace += 'color:' + hex8(value) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const tailReplacement = new NativeCallback((object, value) => {
  trace += 'tail:' + hex8(value) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
const formattedReplacement = new NativeCallback((ignored, format, index) => {
  const formatAddress = format.toUInt32();
  if (formatAddress === 0x48b6c0) trace += 'early:' + hex8(index) + ';';
  else if (formatAddress === 0x48b6c8) trace += 'late:' + hex8(index) + ';';
  else trace += 'format:' + hex8(formatAddress) + ':' + hex8(index) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const waitReplacement = new NativeCallback(() => {
  trace += 'wait:' + hex8(current.wait_result) + ';';
  return current.wait_result;
}, 'int', [], 'mscdecl');
const setCursorReplacement = new NativeCallback(cursor => {
  trace += 'cursor;';
  return ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(retainReplacement, releaseReplacement, fillReplacement,
    configureReplacement, decodeReplacement, drawReplacement,
    moveReplacement, shadowReplacement, colorReplacement, tailReplacement,
    formattedReplacement, waitReplacement, setCursorReplacement);

for (const [target, replacement] of [
  [0x41e5db, retainReplacement], [0x41e5f6, releaseReplacement],
  [0x41e6a3, fillReplacement], [0x47d1f1, configureReplacement],
  [0x41e6e2, decodeReplacement], [0x41e8ba, drawReplacement],
  [0x40ebd7, moveReplacement], [0x40ed0a, shadowReplacement],
  [0x40ec84, colorReplacement], [0x40ecf4, tailReplacement],
  [0x40faa0, formattedReplacement], [0x42c615, waitReplacement],
]) {
  Interceptor.replace(address(target), replacement);
}
replaceIat(0x486294, setCursorReplacement);

const gallery = new NativeFunction(address(0x41e6f9), 'void', [], 'mscdecl');
keepAlive.push(gallery);

function snapshot(vector) {
  current = vector;
  trace = '';
  frames = 0;
  gallery();
  return 'name=' + vector.case + ' frames=' + frames + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), done: true});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      value = int(row['wait_result'], 16)
      if value & 0x80000000:
        value -= 1 << 32
      vectors.append({'case': row['case'], 'wait_result': value})
  if not vectors:
    raise ValueError('startup gallery vector file is empty')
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
        errors.append(payload['error'])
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
    if not finished.wait(45):
      raise RuntimeError('startup gallery worker produced no snapshot')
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
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['case'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(vectors_path)]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + actual[:1000])
        print('native: ' + expected[:1000])
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-unit-gallery',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0041E6F9'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' startup gallery snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
