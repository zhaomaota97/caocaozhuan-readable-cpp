#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'candidate_expansion.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let currentDirection = 0;
let directionCalls = 0;

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(bytes, length) {
  const parts = [];
  for (let index = 0; index < length; ++index) {
    parts.push(bytes.add(index).readU8().toString(16).padStart(2, '0'));
  }
  return parts.join('');
}

function event(text) {
  events += text + '/';
}

muteNativeAudioImports();

const object = Memory.alloc(8);
const output = Memory.alloc(0x40);
const neighbor = Memory.alloc(2);
const offsets = [[1, 0], [0, 1], [-1, 0], [0, -1],
                 [1, 1], [-1, 1], [-1, -1], [1, -1]];

const neighborCallback = new NativeCallback((position, direction) => {
  currentDirection = direction & 0xff;
  neighbor.writeU8((position.readU8() + offsets[currentDirection][0]) & 0xff);
  neighbor.add(1).writeU8(
      (position.add(1).readU8() + offsets[currentDirection][1]) & 0xff);
  const packed = neighbor.readU8() | (neighbor.add(1).readU8() << 8);
  event('neighbor:' + hex8(currentDirection) + ':' + hex8(packed));
  return neighbor;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(neighborCallback);
Interceptor.replace(address(0x4359f5), neighborCallback);

const occupantCallback = new NativeCallback(position => {
  const packed = position.readU8() | (position.add(1).readU8() << 8);
  event('occupant:' + hex8(packed));
  return currentDirection === current.blockedDirection
      ? 0xff : (currentDirection + 1) & 0xff;
}, 'int', ['pointer'], 'mscdecl');
keepAlive.push(occupantCallback);
Interceptor.replace(address(0x435884), occupantCallback);

const groupCallback = new NativeCallback(record => {
  if (record.equals(object)) {
    const group = current.objectGroup & 0xff;
    event('group:object:' + hex8(group));
    return group;
  }
  const value = record.toUInt32();
  const index = value < 0x4b2c50
      ? 0xffffffff : Math.floor((value - 0x4b2c50) / 0x24);
  const group = current.targetGroup & 0xff;
  event('group:target:' + hex8(index) + ':' + hex8(group));
  return group;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(groupCallback);
Interceptor.replace(address(0x406710), groupCallback);

const directionCallback = new NativeCallback(
    (ignored, first, second, destination, filter) => {
  const offset = destination.sub(output).toUInt32();
  event('direction:' + hex8(first & 0xff) + ':' +
        hex8(second & 0xff) + ':' + hex8(filter & 0xff) + ':' +
        hex8(offset));
  destination.writeU8((0xa0 + directionCalls) & 0xff);
  directionCalls += 1;
  return destination.add(1);
}, 'pointer',
   ['pointer', 'uint', 'uint', 'pointer', 'uint'], 'thiscall');
keepAlive.push(directionCallback);
Interceptor.replace(address(0x435bf2), directionCallback);

const expand = new NativeFunction(
    address(0x435d06), 'pointer',
    ['pointer', 'uint', 'uint', 'pointer', 'uint', 'uint', 'uint'],
    'thiscall');
keepAlive.push(expand);

function snapshot(vector) {
  current = vector;
  events = '';
  currentDirection = 0;
  directionCalls = 0;
  object.add(6).writeU8(vector.objectFirst & 0xff);
  object.add(7).writeU8(vector.objectSecond & 0xff);
  for (let index = 0; index < 0x40; ++index) output.add(index).writeU8(0xcc);
  const result = expand(
      object, vector.position, vector.shape, output, vector.filter,
      vector.firstLimit, vector.secondLimit);
  const offset = result.sub(output).toUInt32();
  return 'name=' + vector.name + ' result=' + hex8(offset) +
      ' bytes=' + hexBytes(output, 0x40) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def parse_number(text):
  return int(text, 16)


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'position': parse_number(row['position']),
          'shape': parse_number(row['shape']),
          'filter': parse_number(row['filter']),
          'firstLimit': parse_number(row['first_limit']),
          'secondLimit': parse_number(row['second_limit']),
          'objectFirst': parse_number(row['object_first']),
          'objectSecond': parse_number(row['object_second']),
          'objectGroup': parse_number(row['object_group']),
          'targetGroup': parse_number(row['target_group']),
          'blockedDirection': parse_number(row['blocked_direction']),
      })
  if not rows:
    raise ValueError('candidate expansion vector file is empty')
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, working_directory):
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
      raise RuntimeError('candidate expansion worker produced no snapshot')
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
  parser.add_argument('--case')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows
                if line.startswith('name=' + args.case + ' ')]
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
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'candidate-expansion',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00435D06'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' candidate-expansion snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
