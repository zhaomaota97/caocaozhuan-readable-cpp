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
const blockStorage = Memory.alloc(0x1000);
const unitCoordinates = Memory.alloc(2);
keepAlive.push(blockStorage, unitCoordinates);
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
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

function findNode(x, y) {
  for (const node of current.nodes) {
    if ((node.x & 0xff) === x && (node.y & 0xff) === y) return node;
  }
  return null;
}

muteNativeAudioImports();

const codeEntry = new NativeCallback(position => {
  const node = findNode(position.readU8(), position.add(1).readU8());
  const value = node === null ? 255 : (node.actionCode & 0xff);
  event('code:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const blockEntry = new NativeCallback((object, offset, first, count) => {
  event('block:');
  return blockStorage;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const statEntry = new NativeCallback((record, unused) => {
  event('stat:' + (current.unitStat & 0xff) + ':');
  return current.unitStat & 0xff;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const occupantEntry = new NativeCallback(position => {
  const node = findNode(position.readU8(), position.add(1).readU8());
  const value = node === null ? 255 : (node.occupant & 0xff);
  event('occupant:' + position.readU8() + ':' + position.add(1).readU8() +
        '=' + value + ':');
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const unitCoordinatesEntry = new NativeCallback(record => {
  unitCoordinates.writeU8(current.unitX & 0xff);
  unitCoordinates.add(1).writeU8(current.unitY & 0xff);
  event('unit:' + (current.unitX & 0xff) + ':' + (current.unitY & 0xff) + ':');
  return unitCoordinates;
}, 'pointer', ['pointer'], 'mscdecl');

const equalEntry = new NativeCallback((left, right) => {
  const equal = left.readU8() === right.readU8() &&
      left.add(1).readU8() === right.add(1).readU8();
  event('equal:' + left.readU8() + ':' + left.add(1).readU8() + ':' +
        right.readU8() + ':' + right.add(1).readU8() + '=' + (equal ? 1 : 0) + ':');
  return equal ? 1 : 0;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const classEntry = new NativeCallback((record, unused) => {
  event('class:' + (current.actionClass & 0xff) + ':');
  return current.actionClass & 0xff;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');

const neighborEntry = new NativeCallback((position, direction) => {
  direction &= 0xff;
  const node = findNode(position.readU8(), position.add(1).readU8());
  const neighbor = node === null ? [255, 255] : node.neighbors[direction];
  event('neighbor:' + position.readU8() + ':' + position.add(1).readU8() +
        ':' + direction + ':');
  const output = current.neighborStorage.add(direction * 2);
  output.writeU8(neighbor[0] & 0xff);
  output.add(1).writeU8(neighbor[1] & 0xff);
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const replacements = [
  [0x435991, makeReplacement(codeEntry, 1, false, false)],
  [0x47fa40, makeReplacement(blockEntry, 3, true, true)],
  [0x43f84d, makeReplacement(statEntry, 0, true, false)],
  [0x435884, makeReplacement(occupantEntry, 1, false, false)],
  [0x403360, makeReplacement(unitCoordinatesEntry, 0, true, false)],
  [0x43b420, makeReplacement(equalEntry, 2, false, false)],
  [0x41df70, makeReplacement(classEntry, 0, true, false)],
  [0x4359f5, makeReplacement(neighborEntry, 2, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const fill = new NativeFunction(
    address(0x438178), 'void', ['pointer', 'int', 'uint'], 'mscdecl');
keepAlive.push(fill);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    neighborStorage: Memory.alloc(8),
    coordinates: Memory.alloc(2)
  });
  current.coordinates.writeU8(current.startX & 0xff);
  current.coordinates.add(1).writeU8(current.startY & 0xff);
  blockStorage.writeByteArray(new Array(0x1000).fill(0));
  for (const [index, value] of Object.entries(current.initialBlock)) {
    blockStorage.add(Number(index)).writeU8(value & 0xff);
  }
  address(0x4b422c).writeU8(16);
  events = '';
  fill(current.coordinates, current.amount, current.unit & 0xff);
  const block = [];
  for (let index = 0; index < 256; index++)
    block.push(blockStorage.add(index).readU8());
  return 'name=' + current.name + ' block=' +
      block.map(value => value.toString(16).padStart(2, '0')).join('') +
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

def make_node(x, y, occupant, neighbors):
  return {'x': x, 'y': y, 'actionCode': 2, 'occupant': occupant,
          'neighbors': neighbors}

def base(name):
  empty = [[255, 255], [255, 255], [255, 255], [255, 255]]
  return {'name': name, 'startX': 2, 'startY': 2, 'amount': 10,
          'unit': 3, 'unitStat': 1, 'actionClass': 0,
          'unitX': 9, 'unitY': 9, 'initialBlock': {},
          'nodes': [make_node(2, 2, 255, empty)]}

def vectors():
  items = []
  item = base('below_threshold'); item['amount'] = 8; items.append(item)
  item = base('add_empty'); item['amount'] = 20; items.append(item)
  item = base('existing_nonzero'); item['initialBlock'] = {'34': 3}; items.append(item)
  item = base('occupied_other'); item['nodes'][0]['occupant'] = 4; items.append(item)
  item = base('occupied_same'); item['nodes'][0]['occupant'] = 4
  item['unitX'] = 2; item['unitY'] = 2; items.append(item)
  item = base('stat_ff'); item['unitStat'] = 255; items.append(item)
  item = base('class15'); item['actionClass'] = 15; items.append(item)
  item = base('class16'); item['actionClass'] = 16; items.append(item)
  item = base('recursive'); item['amount'] = 20
  item['nodes'][0]['neighbors'] = [[2, 3], [255, 255], [255, 255], [255, 255]]
  item['nodes'].append(make_node(2, 3, 255,
      [[255, 255], [255, 255], [255, 255], [255, 255]]))
  items.append(item)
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
      raise RuntimeError('action area fill worker produced no snapshot')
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
    'suite': 'action-area-fill',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x00438178'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action area fill snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
