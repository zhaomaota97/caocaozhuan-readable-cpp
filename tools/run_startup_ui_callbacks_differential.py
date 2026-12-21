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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_ui_callbacks.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = 0x4a1b68;
const recordStride = 0x48;
let current = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

const recordNames = [];
for (let index = 0; index < 0x200; index += 1) {
  recordNames.push(Memory.allocUtf8String(
      'record' + index.toString(10).padStart(3, '0')));
}

function compare(left, right) {
  let offset = 0;
  let leftByte = left.add(offset).readU8();
  while (leftByte !== 0) {
    const rightByte = right.add(offset).readU8();
    if (rightByte > leftByte) return -1;
    if (rightByte < leftByte) return 1;
    offset += 1;
    leftByte = left.add(offset).readU8();
  }
  return right.add(offset).readU8() === 0 ? 0 : 1;
}

function replaceIat(rva, replacement) {
  const slot = address(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const recordNameReplacement = new NativeCallback(record => {
  const index = ((record.toUInt32() - recordBase) / recordStride) >>> 0;
  trace += 'record:' + hex8(index) + ';';
  return recordNames[index];
}, 'pointer', ['pointer'], 'thiscall');
const compareReplacement = new NativeCallback((left, right) =>
    compare(left, right), 'int', ['pointer', 'pointer'], 'mscdecl');
const mciReplacement = new NativeCallback((device, message, flags, parameters) => {
  trace += 'mci:' + hex8(device) + ':' + hex8(message) + ':' + hex8(flags) +
           ':' + hex8(parameters.readU32()) + ':' +
           hex8(parameters.add(4).readU32()) + ':' +
           hex8(parameters.add(8).readU32()) + ';';
  return 0;
}, 'int', ['uint', 'uint', 'uint', 'pointer'], 'stdcall');
const nextHookReplacement = new NativeCallback((hook, code, wparam, info) => {
  trace += 'next:' + hex8(hook.toUInt32()) + ':' + hex8(code) + ':' +
           hex8(wparam) + ';';
  return current.next_result;
}, 'int', ['pointer', 'int', 'uint', 'pointer'], 'stdcall');
keepAlive.push(recordNameReplacement, compareReplacement, mciReplacement,
               nextHookReplacement);

Interceptor.replace(address(0x41ef20), recordNameReplacement);
Interceptor.replace(address(0x47fcc3), compareReplacement);
replaceIat(0x4863cc, mciReplacement);
replaceIat(0x486290, nextHookReplacement);

const findRecord = new NativeFunction(
    address(0x41eec0), 'uint', ['pointer'], 'mscdecl');
const mouseHook = new NativeFunction(
    address(0x41efbe), 'int', ['int', 'uint', 'pointer'], 'stdcall');
keepAlive.push(findRecord, mouseHook);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x4b6a68).writeU32(vector.window);
  address(0x497a90).writeU32(0);
  address(0x497a94).writeU32(vector.continue);
  address(0x497a98).writeU32(vector.hook);
  address(0x497a9c).writeU32(vector.overlay);
  address(0x497ae0).writeU16(vector.device);
  let result = 0;
  if (vector.function === 0x41eec0) {
    const text = Memory.allocUtf8String(vector.text);
    result = findRecord(text) >>> 0;
  } else if (vector.function === 0x41efbe) {
    const info = Memory.alloc(20);
    info.writeS32(vector.code_x);
    info.add(4).writeU32(vector.message);
    info.add(8).writeU32(vector.window);
    info.add(12).writeU32(0);
    info.add(16).writeU32(0);
    result = mouseHook(vector.code, vector.code, info) >>> 0;
  } else {
    throw new Error('unknown startup UI function');
  }
  return 'name=' + vector.case + ' result=' + hex8(result) +
      ' completion=' + hex8(address(0x497a90).readU32()) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), done: true});
}
'''

FIELDS = (
    'code', 'message', 'mouse_x', 'continue', 'overlay', 'hook', 'device',
    'window', 'next_result',
)
SIGNED_FIELDS = {'code', 'mouse_x', 'next_result'}


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {
          'case': row['case'],
          'function': int(row['function'], 16),
          'text': row['text'],
      }
      for field in FIELDS:
        value = int(row[field], 16)
        if field in SIGNED_FIELDS and value & 0x80000000:
          value -= 1 << 32
        vector[field] = value
      vector['code_x'] = vector['mouse_x']
      vectors.append(vector)
  if not vectors:
    raise ValueError('startup UI vector file is empty')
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
    if not finished.wait(30):
      raise RuntimeError('startup UI worker produced no snapshot')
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
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-ui-callbacks',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0041EEC0', '0x0041EFBE'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' startup UI snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
