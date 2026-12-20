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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'cd_audio_state.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const stopIatRva = __STOP_IAT_RVA__;
const positionIatRva = __POSITION_IAT_RVA__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointer(value) { return ptr(value >>> 0); }

const stopReplacement = new NativeCallback((device, parameter) => {
  events += 'stop=device=' + hex32(device.toUInt32()) + ':parameter=' +
      hex32(parameter) + ';';
  return currentVector.dependencyResult >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(stopReplacement);

const positionReplacement = new NativeCallback(
    (device, minutes, seconds, frames, extra) => {
      const offset = minutes.sub(currentObject).toUInt32() >>> 0;
      events += 'getpos=device=' + hex32(device.toUInt32()) + ':offset=' +
          hex32(offset) + ';';
      minutes.writeU8(currentVector.outputPosition & 0xff);
      seconds.writeU8((currentVector.outputPosition >>> 8) & 0xff);
      frames.writeU8((currentVector.outputPosition >>> 16) & 0xff);
      extra.writeU8((currentVector.outputPosition >>> 24) & 0xff);
      return currentVector.dependencyResult >>> 0;
    }, 'uint', ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
    'mscdecl');
keepAlive.push(positionReplacement);

for (const [rva, replacement] of [
  [stopIatRva, stopReplacement],
  [positionIatRva, positionReplacement],
]) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function makeThiscallWrapper(rva) {
  const trampoline = Memory.alloc(64);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xe5, 0x51, 0x8b, 0x4d, 0x08,
                0xe8, 0, 0, 0, 0, 0x59, 0xc9, 0xc3];
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(8).writeS32(
      target.sub(trampoline.add(12)).toInt32());
  const wrapper = new NativeFunction(trampoline, 'uint', ['pointer']);
  keepAlive.push(wrapper);
  return wrapper;
}

const stop = makeThiscallWrapper(0x4744D4);
const getPosition = makeThiscallWrapper(0x47454C);

function snapshot(vector) {
  currentVector = vector;
  currentObject = Memory.alloc(0x20);
  events = '';
  for (let index = 0; index < 0x20; ++index)
    currentObject.add(index).writeU8(0xA0 + index);
  currentObject.add(4).writeU32(vector.device >>> 0);
  currentObject.add(0x0C).writeU32(vector.track >>> 0);
  currentObject.add(0x1C).writeU32(vector.initialPosition >>> 0);
  let result = 0;
  if (vector.operation === 0x4744D4) {
    result = stop(currentObject) >>> 0;
  } else if (vector.operation === 0x47454C) {
    result = getPosition(currentObject) >>> 0;
  } else {
    throw new Error('unknown CD audio operation');
  }
  let object = '';
  for (let index = 0; index < 0x20; ++index)
    object += currentObject.add(index).readU8().toString(16).padStart(2, '0');
  return 'name=' + vector.case + ' result=' + hex32(result) +
      ' object=' + object + ' events=' + events;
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
          'device': int(row['device'], 16),
          'track': int(row['track'], 16),
          'initialPosition': int(row['initial_position'], 16),
          'dependencyResult': int(row['dependency_result'], 16),
          'outputPosition': int(row['output_position'], 16),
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

  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__STOP_IAT_RVA__',
                     hex(find_import_iat(executable, 'CDAudioStop')))
            .replace('__POSITION_IAT_RVA__',
                     hex(find_import_iat(executable,
                                         'CDAudioGetPlayingPos'))))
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
      raise RuntimeError('CD audio worker produced no snapshot')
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
      'suite': 'cd-audio-state',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004744D4', '0x0047454C'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' CD audio snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
