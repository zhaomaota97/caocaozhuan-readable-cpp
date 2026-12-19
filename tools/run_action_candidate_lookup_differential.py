#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let neighborStorage = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex2(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(() => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeReplacement(callback, externalArguments, passEcx, calleeCleans) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  if (passEcx) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + (passEcx ? 1 : 0)) * 4, 0xc9);
  if (calleeCleans && externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (calleeCleans && externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function contains(coordinate) {
  const x = coordinate[0];
  const y = coordinate[1];
  return current.empty.some(item => item[0] === x && item[1] === y);
}

muteNativeAudioImports();

const initializeOutputEntry = new NativeCallback((coordinate, first, second) => {
  event('initout:' + first + ':' + second + ':');
  coordinate.writeU8(first & 0xff);
  coordinate.add(1).writeU8(second & 0xff);
  return coordinate;
}, 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');

const initializeScratchEntry = new NativeCallback(coordinate => {
  event('scratch:');
  return coordinate;
}, 'pointer', ['pointer'], 'mscdecl');

const neighborEntry = new NativeCallback((coordinate, direction) => {
  direction &= 0xff;
  let x = coordinate.readU8();
  let y = coordinate.add(1).readU8();
  event('neighbor:' + hex2(x) + hex2(y) + ':' + direction + ':');
  if (x === 0xff) {
    x = 0xff;
    y = 0xff;
  } else if (direction === 0) {
    x = (x + 1) & 0xff;
  } else if (direction === 1) {
    x = (x - 1) & 0xff;
  } else if (direction === 2) {
    y = (y + 1) & 0xff;
  } else {
    y = (y - 1) & 0xff;
  }
  if (x >= current.width || y >= current.height) {
    x = 0xff;
    y = 0xff;
  }
  neighborStorage.writeU8(x);
  neighborStorage.add(1).writeU8(y);
  return neighborStorage;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:' + hex2(source.readU8()) + hex2(source.add(1).readU8()) + ':');
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const occupantEntry = new NativeCallback(coordinate => {
  const x = coordinate.readU8();
  const y = coordinate.add(1).readU8();
  event('occupant:' + hex2(x) + hex2(y) + ':');
  if (x === 0xff || x >= current.width || y >= current.height) return 0xff;
  const listed = contains([x, y]);
  return current.blockedAll ? (listed ? 0xff : 1) : (listed ? 1 : 0xff);
}, 'uint', ['pointer'], 'mscdecl');

const actionEntry = new NativeCallback(coordinate => {
  const x = coordinate.readU8();
  const y = coordinate.add(1).readU8();
  const targetX = current.target & 0xff;
  const targetY = (current.target >>> 8) & 0xff;
  const value = current.targetBlocked && x === targetX && y === targetY ? 0x77 : 1;
  event('action:' + hex2(x) + hex2(y) + ':' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const classEntry = new NativeCallback((classRow, index) => {
  const row = Math.floor((u32(classRow) - u32(address(0x4ae4e0))) / 0x3c) >>> 0;
  const result = (index & 0xff) === 0x77 ? 0xff : 1;
  event('class:' + row + ':' + (index & 0xff) + ':' + result + ':');
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const widthEntry = new NativeCallback(() => {
  event('width:' + current.width + ':');
  return current.width;
}, 'uint', [], 'mscdecl');

const heightEntry = new NativeCallback(() => {
  event('height:' + current.height + ':');
  return current.height;
}, 'uint', [], 'mscdecl');

const replacements = [
  [0x418cd0, makeReplacement(initializeOutputEntry, 2, true, true)],
  [0x45f710, makeReplacement(initializeScratchEntry, 0, true, false)],
  [0x4359f5, makeReplacement(neighborEntry, 2, false, false)],
  [0x4065a0, makeReplacement(copyEntry, 1, true, true)],
  [0x435884, makeReplacement(occupantEntry, 1, false, false)],
  [0x435991, makeReplacement(actionEntry, 1, false, false)],
  [0x443070, makeReplacement(classEntry, 1, true, true)],
];
for (const replacement of replacements)
  Interceptor.replace(address(replacement[0]), replacement[1]);

const nearestCandidate = new NativeFunction(
    address(0x43f040), 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');

function snapshot(vector) {
  current = vector;
  events = '';
  neighborStorage = Memory.alloc(8);
  address(0x4b422c).writeU8(vector.width);
  address(0x4b422d).writeU8(vector.height);
  const output = Memory.alloc(4);
  output.writeU32(0xa5a5a5a5);
  const returned = nearestCandidate(output, vector.target, 3);
  const result = u32(output.readU16()) & 0xffff;
  event('return:' + (returned.equals(output) ? 'output:' : 'mismatch:'));
  return 'name=' + vector.name + ' result=' + hex2(result >> 8) + hex2(result) +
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


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def vectors():
  return [
      {'name': 'target', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': False, 'empty': []},
      {'name': 'class-block', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': True, 'blockedAll': False, 'empty': []},
      {'name': 'neighbor', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': False, 'empty': [[2, 2]]},
      {'name': 'chain', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': False,
       'empty': [[2, 2], [3, 2], [1, 2], [2, 3], [2, 1]]},
      {'name': 'full-search', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': True, 'empty': [[6, 5]]},
      {'name': 'distance-tie', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': True,
       'empty': [[6, 5], [5, 6]]},
      {'name': 'none', 'width': 8, 'height': 6, 'target': 0x0202,
       'targetBlocked': False, 'blockedAll': True, 'empty': []},
      {'name': 'invalid-target', 'width': 8, 'height': 6, 'target': 0xffff,
       'targetBlocked': False, 'blockedAll': True, 'empty': [[1, 1]]},
  ]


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
    if not finished.wait(45):
      raise RuntimeError('action candidate lookup worker produced no snapshot')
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

  items = vectors()
  native_rows = run_native(items, executable, working_directory)
  completed = subprocess.run([str(probe), '--probe'], check=True,
                             capture_output=True, text=True, encoding='utf-8')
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
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-candidate-lookup',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(items),
      'outputSha256': output_digest,
      'functions': ['0x0043F040'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(items)) +
        ' action candidate lookup snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
