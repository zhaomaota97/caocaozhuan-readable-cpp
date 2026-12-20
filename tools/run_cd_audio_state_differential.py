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
const initializeIatRva = __INITIALIZE_IAT_RVA__;
const driveCountIatRva = __DRIVE_COUNT_IAT_RVA__;
const openIatRva = __OPEN_IAT_RVA__;
const letterIatRva = __LETTER_IAT_RVA__;
const playingIatRva = __PLAYING_IAT_RVA__;
const playIatRva = __PLAY_IAT_RVA__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let events = '';
let openCalls = 0;
let retryCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function sequenceValue(values, index, fallback) {
  if (!values.length) return fallback >>> 0;
  return (index < values.length ? values[index] : values[values.length - 1]) >>> 0;
}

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

const initializeReplacement = new NativeCallback(() => {
  events += 'initialize=' + hex32(currentVector.initializeResult) + ';';
  return currentVector.initializeResult >>> 0;
}, 'uint', [], 'mscdecl');
keepAlive.push(initializeReplacement);

const driveCountReplacement = new NativeCallback(() => {
  events += 'drives=' + hex32(currentVector.driveCount) + ';';
  return currentVector.driveCount >>> 0;
}, 'uint', [], 'mscdecl');
keepAlive.push(driveCountReplacement);

const openReplacement = new NativeCallback(name => {
  const index = openCalls++;
  const result = sequenceValue(currentVector.openResults, index, 0xffffffff);
  events += 'open=' + hex32(index) + ':name=' + hex32(name.toUInt32()) +
      ':return=' + hex32(result) + ';';
  return result;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(openReplacement);

const retryReplacement = new NativeCallback(format => {
  const index = retryCalls++;
  const result = sequenceValue(currentVector.retryResults, index, 0);
  events += 'retry=' + hex32(index) + ':format=' + hex32(format.toUInt32()) +
      ':return=' + hex32(result) + ';';
  return result;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(retryReplacement);

const letterReplacement = new NativeCallback(device => {
  events += 'letter=device=' + hex32(device.toUInt32()) + ':return=' +
      hex32(currentVector.driveLetter) + ';';
  return currentVector.driveLetter & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
keepAlive.push(letterReplacement);

const playingReplacement = new NativeCallback(device => {
  events += 'playing=device=' + hex32(device.toUInt32()) + ':return=' +
      hex32(currentVector.isPlaying) + ';';
  return currentVector.isPlaying >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(playingReplacement);

const playReplacement = new NativeCallback((device, track, parameter) => {
  events += 'play=device=' + hex32(device.toUInt32()) + ':track=' +
      hex32(track) + ':parameter=' + hex32(parameter) + ':return=' +
      hex32(currentVector.playResult) + ';';
  return currentVector.playResult >>> 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(playReplacement);

for (const [rva, replacement] of [
  [stopIatRva, stopReplacement],
  [positionIatRva, positionReplacement],
  [initializeIatRva, initializeReplacement],
  [driveCountIatRva, driveCountReplacement],
  [openIatRva, openReplacement],
  [letterIatRva, letterReplacement],
  [playingIatRva, playingReplacement],
  [playIatRva, playReplacement],
]) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const setStatusReplacement = new NativeCallback((_state, value) => {
  events += 'setstatus=' + hex32(value & 0xff) + ';';
}, 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(setStatusReplacement);
const statusWordReplacement = new NativeCallback(_state => {
  events += 'status=' + hex32(currentVector.statusWord) + ';';
  return currentVector.statusWord & 0xffff;
}, 'uint', ['pointer'], 'thiscall');
keepAlive.push(statusWordReplacement);
Interceptor.replace(address(0x418D20), setStatusReplacement);
Interceptor.replace(address(0x42A910), statusWordReplacement);
const retryTarget = address(0x474C11);
Interceptor.replace(retryTarget, retryReplacement);

function makeThiscallWrapper(rva, stackArguments) {
  const code = [0x55, 0x89, 0xe5, 0x51, 0x8b, 0x4d, 0x08];
  if (stackArguments === 2) code.push(0xff, 0x75, 0x10);
  if (stackArguments >= 1) code.push(0xff, 0x75, 0x0c);
  const callOffset = code.length + 1;
  code.push(0xe8, 0, 0, 0, 0, 0x59, 0xc9, 0xc3);
  const trampoline = Memory.alloc(code.length);
  keepAlive.push(trampoline);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(callOffset).writeS32(
      target.sub(trampoline.add(callOffset + 4)).toInt32());
  const argumentTypes = ['pointer'];
  for (let index = 0; index < stackArguments; ++index)
    argumentTypes.push('uint');
  const wrapper = new NativeFunction(trampoline, 'uint', argumentTypes);
  keepAlive.push(wrapper);
  return wrapper;
}

const stop = makeThiscallWrapper(0x4744D4, 0);
const getPosition = makeThiscallWrapper(0x47454C, 0);
const initialize = makeThiscallWrapper(0x4743E1, 0);
const play = makeThiscallWrapper(0x474458, 2);
const select = makeThiscallWrapper(0x4745B1, 2);

function snapshot(vector) {
  currentVector = vector;
  currentObject = Memory.alloc(0x20);
  events = '';
  openCalls = 0;
  retryCalls = 0;
  for (let index = 0; index < 0x20; ++index)
    currentObject.add(index).writeU8(0xA0 + index);
  currentObject.add(4).writeU32(vector.device >>> 0);
  currentObject.add(0x0C).writeU32(vector.track >>> 0);
  if (vector.operation === 0x474458 || vector.operation === 0x4745B1)
    currentObject.add(0x0C).writeU32(vector.initialPosition >>> 0);
  currentObject.add(0x1C).writeU32(vector.initialPosition >>> 0);
  let result = 0;
  if (vector.operation === 0x4744D4) {
    result = stop(currentObject) >>> 0;
  } else if (vector.operation === 0x47454C) {
    result = getPosition(currentObject) >>> 0;
  } else if (vector.operation === 0x4743E1) {
    result = initialize(currentObject) >>> 0;
  } else if (vector.operation === 0x474458) {
    result = play(currentObject, vector.track, vector.parameter) >>> 0;
  } else if (vector.operation === 0x4745B1) {
    select(currentObject, vector.track, vector.parameter);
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


def parse_sequence(value):
  return [int(item, 16) for item in value.split('>') if item]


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
          'initializeResult': int(row['initialize_result'], 16),
          'driveCount': int(row['drive_count'], 16),
          'openResults': parse_sequence(row['open_results']),
          'retryResults': parse_sequence(row['retry_results']),
          'driveLetter': int(row['drive_letter'], 16),
          'isPlaying': int(row['is_playing'], 16),
          'playResult': int(row['play_result'], 16),
          'parameter': int(row['parameter'], 16),
          'statusWord': int(row['status_word'], 16),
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

  imports = {
      '__STOP_IAT_RVA__': find_import_iat(executable, 'CDAudioStop'),
      '__POSITION_IAT_RVA__': find_import_iat(
          executable, 'CDAudioGetPlayingPos'),
      '__INITIALIZE_IAT_RVA__': find_import_iat(
          executable, 'CDAudioInitialize'),
      '__DRIVE_COUNT_IAT_RVA__': find_import_iat(
          executable, 'CDAudioGetNumDrives'),
      '__OPEN_IAT_RVA__': find_import_iat(executable, 'CDAudioOpen'),
      '__LETTER_IAT_RVA__': find_import_iat(
          executable, 'CDAudioGetDriveLetter'),
      '__PLAYING_IAT_RVA__': find_import_iat(
          executable, 'CDAudioIsPlaying'),
      '__PLAY_IAT_RVA__': find_import_iat(executable, 'CDAudioPlayTrack'),
  }
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  for placeholder, rva in imports.items():
    source = source.replace(placeholder, hex(rva))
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
      'functions': [
          '0x004743E1', '0x00474458', '0x004744D4', '0x0047454C',
          '0x004745B1',
      ],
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
