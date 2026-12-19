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

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }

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

muteNativeAudioImports();

const actionIndexEntry = new NativeCallback(object => {
  event('index:' + (current.actionIndex >>> 0));
  return current.actionIndex;
}, 'uint', ['pointer'], 'mscdecl');

const markerEntry = new NativeCallback((record, marker) => {
  const index = current.actionIndex >>> 0;
  event('record:' + index);
  event('marker:' + (marker & 0xff));
  return current.markerPresent ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const neighborEntry = new NativeCallback((position, direction) => {
  direction &= 0xff;
  current.lastDirection = direction;
  event('neighbor:' + direction);
  const output = current.neighborStorage.add(direction * 2);
  output.writeU8(current.neighbors[direction][0]);
  output.add(1).writeU8(current.neighbors[direction][1]);
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:' + current.lastDirection);
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const occupantEntry = new NativeCallback(position => {
  event('occupant:' + position.readU8() + ':' + position.add(1).readU8());
  return current.occupants[current.lastDirection];
}, 'uint', ['pointer'], 'mscdecl');

const groupEntry = new NativeCallback(object => {
  const occupant = current.occupants[current.lastDirection] & 0xff;
  const occupantAddress = address(0x4b2c50 + occupant * 0x24);
  if (object.equals(occupantAddress)) {
    event('group:occupant');
    return current.occupantGroup ? 1 : 0;
  }
  event('group:self');
  return current.selfGroup ? 1 : 0;
}, 'uint', ['pointer'], 'mscdecl');

const replacements = [
  [0x45f670, makeReplacement(actionIndexEntry, 0, true, false)],
  [0x407a09, makeReplacement(markerEntry, 1, true, true)],
  [0x4359f5, makeReplacement(neighborEntry, 2, false, false)],
  [0x4065a0, makeReplacement(copyEntry, 1, true, true)],
  [0x435884, makeReplacement(occupantEntry, 1, false, false)],
  [0x406710, makeReplacement(groupEntry, 0, true, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const relation = new NativeFunction(
    address(0x437d59), 'uint', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(relation);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    lastDirection: -1,
    neighborStorage: Memory.alloc(8),
    object: Memory.alloc(16),
    position: Memory.alloc(2)
  });
  current.object.writeU32(current.actionIndex >>> 0);
  current.position.writeU8(10);
  current.position.add(1).writeU8(10);
  events = '';
  const result = relation(current.object, current.position) >>> 0;
  return 'name=' + current.name + ' result=' + hex8(result) +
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
  empty_neighbors = [[255, 255], [255, 255], [255, 255], [255, 255]]
  all_neighbors = [[10, 9], [11, 10], [10, 11], [9, 10]]
  return [
    {'name': 'marker', 'actionIndex': 3, 'markerPresent': 1,
     'neighbors': empty_neighbors, 'occupants': [255, 255, 255, 255],
     'selfGroup': 0, 'occupantGroup': 0},
    {'name': 'empty', 'actionIndex': 3, 'markerPresent': 0,
     'neighbors': empty_neighbors, 'occupants': [255, 255, 255, 255],
     'selfGroup': 0, 'occupantGroup': 0},
    {'name': 'first_different', 'actionIndex': 3, 'markerPresent': 0,
     'neighbors': all_neighbors, 'occupants': [4, 5, 6, 7],
     'selfGroup': 0, 'occupantGroup': 1},
    {'name': 'second_different', 'actionIndex': 3, 'markerPresent': 0,
     'neighbors': [[255, 255], [11, 10], [10, 11], [9, 10]],
     'occupants': [255, 5, 6, 7], 'selfGroup': 0, 'occupantGroup': 1},
    {'name': 'last_different', 'actionIndex': 3, 'markerPresent': 0,
     'neighbors': all_neighbors, 'occupants': [4, 5, 6, 7],
     'selfGroup': 1, 'occupantGroup': 0},
    {'name': 'same_all', 'actionIndex': 3, 'markerPresent': 0,
     'neighbors': all_neighbors, 'occupants': [4, 5, 6, 7],
     'selfGroup': 0, 'occupantGroup': 0},
    {'name': 'high_index', 'actionIndex': 0x1003, 'markerPresent': 0,
     'neighbors': all_neighbors, 'occupants': [4, 5, 6, 7],
     'selfGroup': 0, 'occupantGroup': 1}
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
      errors.append(message.get('stack') or message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace('__VECTORS__', json.dumps(items, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('action neighbor relation worker produced no snapshot')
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

  output_digest = hashlib.sha256(('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
    'schemaVersion': 1,
    'suite': 'action-neighbor-relation',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x00437D59'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action neighbor relation snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
