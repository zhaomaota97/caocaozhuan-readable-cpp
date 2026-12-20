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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'native_message_dialog.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const wvsprintfIat = __WVSPRINTF_IAT__;
const messageBoxIat = __MESSAGE_BOX_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointer(value) { return ptr(value >>> 0); }
function bytesHex(pointerValue) {
  if (pointerValue.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 1024; ++index) {
    const value = pointerValue.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

const originalWvsprintf = new NativeFunction(
    moduleBase.add(wvsprintfIat).readPointer(), 'int',
    ['pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(originalWvsprintf);
const wvsprintfReplacement = new NativeCallback(
    (destination, format, argumentsPointer) => {
      const result = originalWvsprintf(destination, format, argumentsPointer);
      events += 'format=' + hex32(result) + ':' +
          bytesHex(destination) + ';';
      return result;
    }, 'int', ['pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(wvsprintfReplacement);
const wvsprintfSlot = moduleBase.add(wvsprintfIat);
Memory.protect(wvsprintfSlot, Process.pointerSize, 'rw-');
wvsprintfSlot.writePointer(wvsprintfReplacement);

const messageBoxReplacement = new NativeCallback(
    (window, text, caption, type) => {
      events += 'box=' + hex32(window.toUInt32()) + ':' + bytesHex(text) +
          ':' + bytesHex(caption) + ':' + hex32(type) + ';';
      return currentVector.messageBoxResult | 0;
    }, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
keepAlive.push(messageBoxReplacement);
const messageBoxSlot = moduleBase.add(messageBoxIat);
Memory.protect(messageBoxSlot, Process.pointerSize, 'rw-');
messageBoxSlot.writePointer(messageBoxReplacement);

function materializeArgument(argument) {
  if (argument.isString) {
    const value = Memory.allocUtf8String(argument.text);
    keepAlive.push(value);
    return value;
  }
  return pointer(argument.word);
}

function invoke(vector) {
  currentVector = vector;
  events = '';
  moduleBase.add(0x4b6a68 - 0x400000).writePointer(pointer(vector.window));
  const format = Memory.allocUtf8String(vector.format);
  keepAlive.push(format);
  const values = [format];
  for (const argument of vector.arguments) {
    values.push(materializeArgument(argument));
  }
  const signature = values.map(() => 'pointer');
  if (vector.operation === 0x474BD7) {
    const entry = new NativeFunction(
        address(vector.operation), 'void', signature, 'mscdecl');
    keepAlive.push(entry);
    entry(...values);
    return 0;
  }
  if (vector.operation === 0x474C11) {
    const entry = new NativeFunction(
        address(vector.operation), 'uint', signature, 'mscdecl');
    keepAlive.push(entry);
    return entry(...values) >>> 0;
  }
  throw new Error('unknown native message operation');
}

function snapshot(vector) {
  const result = invoke(vector);
  return 'name=' + vector.case + ' result=' + hex32(result) +
      ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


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


def parse_argument(field):
  if not field:
    raise ValueError('missing native message argument')
  if len(field) < 3 or field[1] != ':':
    raise ValueError('malformed native message argument')
  if field[0] == 'n':
    return {'isString': False, 'word': int(field[2:], 16), 'text': ''}
  if field[0] == 's':
    return {'isString': True, 'word': 0, 'text': field[2:]}
  raise ValueError('unknown native message argument type')


def load_vectors(path):
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      count = int(row['arg_count'], 16)
      if count > 4:
        raise ValueError('too many native message arguments')
      arguments = []
      for index in range(count):
        arguments.append(parse_argument(row['arg' + str(index)]))
      result.append({
          'case': row['case'],
          'operation': int(row['operation'], 16),
          'window': int(row['window'], 16),
          'messageBoxResult': int(row['message_box_result'], 16),
          'format': row['format'],
          'arguments': arguments,
      })
  return result


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          'IMAGE_DIRECTORY_ENTRY_IMPORT']])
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
      payloads.append(message.get('payload', {}))
      finished.set()

  wvsprintf_iat = find_import_iat(executable, 'wvsprintfA')
  message_box_iat = find_import_iat(executable, 'MessageBoxA')
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__WVSPRINTF_IAT__', str(wvsprintf_iat))
            .replace('__MESSAGE_BOX_IAT__', str(message_box_iat)))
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
      raise RuntimeError('native message worker produced no snapshot')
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
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'native-message-dialog',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00474BD7', '0x00474C11'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' native message snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
