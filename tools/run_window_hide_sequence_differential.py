#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_hide_sequence.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function replaceIat(rva, replacement) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const sendMessageReplacement = new NativeCallback(
    (window, message, wparam, lparam) => {
      trace += 'send:' + hex8(window.toUInt32()) + ':' + hex8(message) + ':' +
               hex8(wparam) + ':' + hex8(lparam) + ';';
      return current.return_value;
    }, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const showWindowReplacement = new NativeCallback((window, command) => {
  trace += 'show:' + hex8(window.toUInt32()) + ':' + hex8(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const selectSurfaceReplacement = new NativeCallback(index => {
  trace += 'select:' + hex8(index) + ';';
}, 'void', ['int'], 'mscdecl');
keepAlive.push(sendMessageReplacement, showWindowReplacement,
               selectSurfaceReplacement);
replaceIat(__SEND_MESSAGE_IAT_RVA__, sendMessageReplacement);
replaceIat(__SHOW_WINDOW_IAT_RVA__, showWindowReplacement);
Interceptor.replace(address(0x47cae3), selectSurfaceReplacement);

const hideSequence = new NativeFunction(
    address(0x4607ff), 'void', [], 'mscdecl');
keepAlive.push(hideSequence);

function snapshot(vector) {
  current = vector;
  trace = '';
  for (let index = 0; index < 0x15; index += 1) {
    address(0x4b5fd0).add(index * 4).writeU32(
        (vector.window_base + index * 0x10) >>> 0);
  }
  hideSequence();
  return 'name=' + vector.case + ' trace=' + trace;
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
      result = int(row['return_value'], 16)
      if result & 0x80000000:
        result -= 1 << 32
      vectors.append({
          'case': row['case'],
          'window_base': int(row['window_base'], 16),
          'return_value': result,
      })
  if not vectors:
    raise ValueError('window hide vector file is empty')
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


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

  source = FRIDA_SOURCE
  source = source.replace(
      '__SEND_MESSAGE_IAT_RVA__',
      hex(find_import_iat(executable, 'SendMessageA')))
  source = source.replace(
      '__SHOW_WINDOW_IAT_RVA__',
      hex(find_import_iat(executable, 'ShowWindow')))
  source = source.replace(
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
      raise RuntimeError('window hide worker produced no snapshot')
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
      'suite': 'window-hide-sequence',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004607FF'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' window hide snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
