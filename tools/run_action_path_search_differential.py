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
const mapStorage = Memory.alloc(0x2000);
keepAlive.push(mapStorage);
let current = null;
let events = '';
let lastDirection = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text; }
function byte(value) { return value & 0xff; }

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

function findNode(position) {
  const x = position.readU8();
  const y = position.add(1).readU8();
  for (const node of current.nodes) {
    if ((node.x & 0xff) === x && (node.y & 0xff) === y) return node;
  }
  return null;
}

function findDirectionNode(x, y, direction) {
  for (const node of current.nodes) {
    const neighbor = node.neighbors[direction];
    if ((neighbor[0] & 0xff) === x && (neighbor[1] & 0xff) === y) return node;
  }
  return null;
}

muteNativeAudioImports();

const maskEntry = new NativeCallback((object, mask) => {
  mask &= 0xff;
  event('mask:' + mask + ':');
  return current.canLeave ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const groupEntry = new NativeCallback(object => {
  event('group:' + (current.selfGroup ? 1 : 0) + ':');
  return current.selfGroup ? 1 : 0;
}, 'uint', ['pointer'], 'mscdecl');

const bufferEntry = new NativeCallback((object, offset, first, count) => {
  event('buffer:');
  return mapStorage;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const occupantEntry = new NativeCallback(position => {
  const node = findNode(position);
  const value = node === null ? 255 : (node.occupant & 0xff);
  event('occupant:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:' + source.readU8() + ':' + source.add(1).readU8() + ':');
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const equalEntry = new NativeCallback((left, right) => {
  const same = left.readU8() === right.readU8() &&
      left.add(1).readU8() === right.add(1).readU8();
  event('equal:' + left.readU8() + ':' + left.add(1).readU8() + ':' +
        right.readU8() + ':' + right.add(1).readU8() + '=' + (same ? 1 : 0) + ':');
  return same ? 1 : 0;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const neighborEntry = new NativeCallback((position, direction) => {
  direction &= 0xff;
  lastDirection = direction;
  event('neighbor:' + position.readU8() + ':' + position.add(1).readU8() +
        ':' + direction + ':');
  const node = findNode(position);
  const neighbor = node === null ? [255, 255] : node.neighbors[direction];
  const output = current.neighborStorage.add(direction * 2);
  output.writeU8(neighbor[0] & 0xff);
  output.add(1).writeU8(neighbor[1] & 0xff);
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const opponentEntry = new NativeCallback((object, position) => {
  const node = findDirectionNode(position.readU8(), position.add(1).readU8(),
                                 lastDirection);
  const value = node === null ? 0 : (node.opponents[lastDirection] & 0xff);
  event('opponent:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const tileValueEntry = new NativeCallback(position => {
  const node = findNode(position);
  const value = node === null ? 255 : (node.tileValue & 0xff);
  event('tile:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const actionCodeEntry = new NativeCallback(position => {
  const node = findNode(position);
  const value = node === null ? 255 : (node.actionCode & 0xff);
  event('action:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const costEntry = new NativeCallback((object, action) => {
  action &= 0xff;
  const raw = current.costs[action];
  const value = raw === undefined ? 255 : (raw & 0xff);
  event('cost:' + action + '=' + value + ':');
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const finalizeEntry = new NativeCallback((position, amount, unit) => {
  event('finalize:' + position.readU8() + ':' + position.add(1).readU8() + ':' +
        (amount & 0xffffffff) + ':' + (unit & 0xff) + ':');
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const replacements = [
  [0x425af0, makeReplacement(maskEntry, 1, true, true)],
  [0x406710, makeReplacement(groupEntry, 0, true, false)],
  [0x47fa40, makeReplacement(bufferEntry, 3, true, true)],
  [0x435884, makeReplacement(occupantEntry, 1, false, false)],
  [0x4065a0, makeReplacement(copyEntry, 1, true, true)],
  [0x43b420, makeReplacement(equalEntry, 2, false, false)],
  [0x4359f5, makeReplacement(neighborEntry, 2, false, false)],
  [0x437d59, makeReplacement(opponentEntry, 1, true, true)],
  [0x435991, makeReplacement(actionCodeEntry, 1, false, false)],
  [0x43f7cf, makeReplacement(costEntry, 1, true, true)],
  [0x438178, makeReplacement(finalizeEntry, 3, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const search = new NativeFunction(
    address(0x437e2e), 'pointer',
    ['pointer', 'pointer', 'pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(search);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    neighborStorage: Memory.alloc(8),
    object: Memory.alloc(16),
    start: Memory.alloc(2),
    destination: Memory.alloc(2)
  });
  current.object.writeByteArray(new Array(16).fill(0));
  current.object.add(4).writeU8(current.objectUnit & 0xff);
  current.object.add(0x0d).writeU8(current.flags & 0xff);
  current.start.writeU8(current.startX & 0xff);
  current.start.add(1).writeU8(current.startY & 0xff);
  current.destination.writeU8(current.destinationX & 0xff);
  current.destination.add(1).writeU8(current.destinationY & 0xff);
  mapStorage.writeByteArray(new Array(0x2000).fill(0xff));
  mapStorage.add(0x1900).writeByteArray(new Array(16).fill(0xaa));
  address(0x4b422c).writeU8(current.width & 0xff);
  for (const node of current.nodes) {
    const index = (node.y & 0xff) * (current.width & 0xff) + (node.x & 0xff);
    mapStorage.add(0x12c0 + index).writeU8(node.tileValue & 0xff);
  }
  events = '';
  lastDirection = 0;
  const result = search(current.object, current.destination, current.start,
                        current.budget & 0xff, current.finalizeMode & 0xff);
  const bytes = [];
  for (let index = 0; index < 16; index++) bytes.push(result.add(index).readU8());
  return 'name=' + current.name + ' result=' + hex8(bytes[0]) + ' path=' +
      bytes.map(value => value.toString(16).padStart(2, '0')).join('') +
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

def node(x, y, tile, action, occupant, neighbors, opponents):
  return {'x': x, 'y': y, 'tileValue': tile, 'actionCode': action,
          'occupant': occupant, 'neighbors': neighbors,
          'opponents': opponents}

def vectors():
  empty = [[255, 255], [255, 255], [255, 255], [255, 255]]
  no_opponents = [0, 0, 0, 0]
  items = []
  items.append({'name': 'direct', 'startX': 5, 'startY': 5,
    'destinationX': 5, 'destinationY': 4, 'budget': 4,
    'finalizeMode': 1, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {'2': 1}, 'nodes': [
      node(5, 5, 5, 0, 255, [[5, 4], [255, 255], [255, 255], [255, 255]], [1, 0, 0, 0]),
      node(5, 4, 1, 2, 7, empty, no_opponents)]})
  items.append({'name': 'cannot_leave', 'startX': 5, 'startY': 5,
    'destinationX': 9, 'destinationY': 9, 'budget': 2,
    'finalizeMode': 1, 'objectUnit': 9, 'flags': 0, 'selfGroup': 0,
    'width': 16, 'costs': {'3': 2}, 'nodes': [
      node(5, 5, 5, 0, 255, [[5, 4], [6, 5], [255, 255], [255, 255]], [1, 0, 0, 0]),
      node(5, 4, 1, 2, 7, empty, no_opponents),
      node(6, 5, 4, 3, 255, empty, no_opponents)]})
  items.append({'name': 'budget', 'startX': 5, 'startY': 5,
    'destinationX': 6, 'destinationY': 5, 'budget': 3,
    'finalizeMode': 0, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {'4': 4, '5': 2}, 'nodes': [
      node(5, 5, 8, 0, 255, [[4, 5], [6, 5], [255, 255], [255, 255]], no_opponents),
      node(4, 5, 2, 4, 255, empty, no_opponents),
      node(6, 5, 3, 5, 255, empty, no_opponents)]})
  items.append({'name': 'tie', 'startX': 5, 'startY': 5,
    'destinationX': 9, 'destinationY': 9, 'budget': 5,
    'finalizeMode': 0, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {'6': 1, '7': 0}, 'nodes': [
      node(5, 5, 8, 0, 255, [[4, 5], [6, 5], [255, 255], [255, 255]], no_opponents),
      node(4, 5, 4, 6, 255, empty, no_opponents),
      node(6, 5, 4, 7, 255, empty, no_opponents)]})
  items.append({'name': 'reverse', 'startX': 5, 'startY': 5,
    'destinationX': 6, 'destinationY': 4, 'budget': 10,
    'finalizeMode': 1, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {'8': 1, '9': 1}, 'nodes': [
      node(5, 5, 8, 0, 255, [[5, 4], [255, 255], [255, 255], [255, 255]], no_opponents),
      node(5, 4, 4, 8, 255, [[255, 255], [6, 4], [255, 255], [255, 255]], no_opponents),
      node(6, 4, 2, 9, 2, empty, no_opponents)]})
  items.append({'name': 'no_route', 'startX': 5, 'startY': 5,
    'destinationX': 9, 'destinationY': 9, 'budget': 5,
    'finalizeMode': 1, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {'10': 1, '11': 1}, 'nodes': [
      node(5, 5, 1, 0, 255, [[4, 5], [6, 5], [255, 255], [255, 255]], no_opponents),
      node(4, 5, 1, 10, 255, empty, no_opponents),
      node(6, 5, 2, 11, 255, empty, no_opponents)]})
  items.append({'name': 'mode_zero', 'startX': 5, 'startY': 5,
    'destinationX': 9, 'destinationY': 9, 'budget': 5,
    'finalizeMode': 0, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {}, 'nodes': [
      node(5, 5, 1, 0, 255, empty, no_opponents)]})
  items.append({'name': 'at_destination', 'startX': 5, 'startY': 5,
    'destinationX': 5, 'destinationY': 5, 'budget': 5,
    'finalizeMode': 1, 'objectUnit': 9, 'flags': 128, 'selfGroup': 0,
    'width': 16, 'costs': {}, 'nodes': [
      node(5, 5, 1, 0, 255, empty, no_opponents)]})
  return items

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
      raise RuntimeError('action path search worker produced no snapshot')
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
    'suite': 'action-path-search',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x00437E2E'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action path search snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
