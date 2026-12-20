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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'exit_confirmation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const dialogBoxIat = __DIALOG_BOX_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointer(value) { return ptr(value >>> 0); }

const dialogBoxReplacement = new NativeCallback(
    (instance, templateName, parent, procedure, parameter) => {
      events = 'object=';
      for (let index = 0; index < 6; ++index) {
        if (index !== 0) events += ':';
        events += hex32(parameter.add(index * 4).readU32());
      }
      events += ' instance=' + hex32(instance.toUInt32()) +
          ' template=' + hex32(templateName.toUInt32()) +
          ' parent=' + hex32(parent.toUInt32()) +
          ' procedure=' + hex32(procedure.toUInt32()) + ';';
      return pointer(currentVector.dialogResult);
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    'stdcall');
keepAlive.push(dialogBoxReplacement);
const dialogBoxSlot = moduleBase.add(dialogBoxIat);
Memory.protect(dialogBoxSlot, Process.pointerSize, 'rw-');
dialogBoxSlot.writePointer(dialogBoxReplacement);

function snapshot(vector) {
  currentVector = vector;
  events = '';
  moduleBase.add(0x4b6a60 - 0x400000).writePointer(pointer(0x40000000));
  moduleBase.add(0x4b6a68 - 0x400000).writePointer(pointer(vector.gameWindow));
  let result = 0;
  if (vector.operation === 0x474B0F) {
    const entry = new NativeFunction(
        address(vector.operation), 'uint',
        ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
    keepAlive.push(entry);
    result = entry(pointer(vector.parent), vector.field10, vector.field14,
                   vector.field0c) >>> 0;
  } else if (vector.operation === 0x474AF0) {
    const entry = new NativeFunction(
        address(vector.operation), 'uint', ['uint', 'uint', 'uint'],
        'mscdecl');
    keepAlive.push(entry);
    result = entry(vector.field10, vector.field14, vector.field0c) >>> 0;
  } else {
    throw new Error('unknown exit confirmation operation');
  }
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


def load_vectors(path):
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      result.append({
          'case': row['case'],
          'operation': int(row['operation'], 16),
          'parent': int(row['parent'], 16),
          'field10': int(row['field_10'], 16),
          'field14': int(row['field_14'], 16),
          'field0c': int(row['field_0c'], 16),
          'gameWindow': int(row['game_window'], 16),
          'dialogResult': int(row['dialog_result'], 16),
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

  iat = find_import_iat(executable, 'DialogBoxParamA')
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__DIALOG_BOX_IAT__', str(iat)))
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
      raise RuntimeError('exit confirmation worker produced no snapshot')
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
      'suite': 'exit-confirmation',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00474AF0', '0x00474B0F'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' exit confirmation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
