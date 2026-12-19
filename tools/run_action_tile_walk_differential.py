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

const unitBase = 0x4b2c50;
const unitStride = 0x24;
const candidateCursorAddress = address(0x4b2c34);

const containerEntry = new NativeCallback((object, offset, first, count) => {
  offset >>>= 0;
  if (object.equals(address(0x4aeb38)))
    return current.rangeMap;
  return current.blockMap.add(offset);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const groupEntry = new NativeCallback(object => {
  const marker = address(unitBase + current.marker * unitStride);
  return object.equals(marker) ? current.markerGroup : current.occupantGroup;
}, 'uint', ['pointer'], 'mscdecl');

const valueEntry = new NativeCallback(object => {
  event('value');
  return current.occupantValue;
}, 'uint', ['pointer'], 'mscdecl');

function flushMap(buffer, prefix, length) {
  for (let index = 0; index < length; index++) {
    const value = buffer.add(index).readU8();
    if (value !== 0xff) event(prefix + ':' + index + ':' + value);
  }
}

function flushRange() {
  if (!current.rangePending) return;
  flushMap(current.rangeMap.add(0x12c0), 'range', 0xc80);
  flushMap(current.blockMap, 'visibility', 0xc80);
  current.rangePending = false;
}

function flushBlocked() {
  if (!current.blockPending) return;
  flushMap(current.blockMap.add(0xc80), 'blocked', 0xc80);
  current.blockPending = false;
}

const occupantEntry = new NativeCallback(position => {
  if (current !== null && current.function === 'range') {
    flushRange();
    event('occupant:' + position.readU8() + ':' + position.add(1).readU8());
  }
  return current.occupant;
}, 'uint', ['pointer'], 'mscdecl');

const neighborEntry = new NativeCallback((position, direction) => {
  direction &= 0xff;
  event('neighbor:' + direction);
  const output = current.neighbor;
  if (!current.validNeighbors) {
    output.writeU8(0xff);
    output.add(1).writeU8(0xff);
    return output;
  }
  const x = position.readU8();
  const y = position.add(1).readU8();
  const offsets = [[0, -1], [1, 0], [0, 1], [-1, 0]];
  if (direction >= offsets.length) {
    output.writeU8(0xff);
    output.add(1).writeU8(0xff);
    return output;
  }
  output.writeU8((x + offsets[direction][0]) & 0xff);
  output.add(1).writeU8((y + offsets[direction][1]) & 0xff);
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const replacements = [
  [0x47fa40, makeReplacement(containerEntry, 3, true, true)],
  [0x406710, makeReplacement(groupEntry, 0, true, true)],
  [0x472c90, makeReplacement(valueEntry, 0, true, true)],
  [0x435884, makeReplacement(occupantEntry, 1, false, false)],
  [0x4359f5, makeReplacement(neighborEntry, 2, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

Interceptor.attach(address(0x437a04), {
  onEnter(args) {
    if (current === null || current.function === 'range')
      return;
    const x = args[0].toUInt32() & 0xff;
    const y = args[1].toUInt32() & 0xff;
    const marker = args[2].toUInt32() & 0xff;
    const flags = args[3].toUInt32() & 0xff;
    const blocked = args[4].toUInt32() & 0xff;
    event('range-call:' + x + ':' + y + ':' + marker + ':' + flags + ':' + blocked);
  }
});
const rangeFunction = new NativeFunction(
    address(0x437a04), 'uint', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const directFunction = new NativeFunction(
    address(0x437bfa), 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const diagonalFunction = new NativeFunction(
    address(0x437c7a), 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const sweepFunction = new NativeFunction(
    address(0x437ce9), 'void', ['uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(rangeFunction, directFunction, diagonalFunction, sweepFunction);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    rangeMap: Memory.alloc(0x3000),
    blockMap: Memory.alloc(0x3000),
    neighbor: Memory.alloc(2),
    cursor: Memory.alloc(256),
    rangePending: false,
    blockPending: false
  });
  current.rangeMap.writeByteArray(new Array(0x3000).fill(0xff));
  current.blockMap.writeByteArray(new Array(0x3000).fill(0xff));
  current.cursor.writeByteArray(new Array(256).fill(0xff));
  const savedCursor = candidateCursorAddress.readPointer();
  const dimensions = address(0x4b422c);
  const savedWidth = dimensions.readU8();
  const savedHeight = dimensions.add(1).readU8();
  dimensions.writeU8(current.width === undefined ? 4 : current.width);
  dimensions.add(1).writeU8(current.height === undefined ? 3 : current.height);
  candidateCursorAddress.writePointer(current.cursor);
  events = '';
  try {
    let result = 0;
    if (current.function === 'range') {
      current.rangePending = (current.flags & 0x80) === 0;
      current.blockPending = current.blocked !== 0;
      result = rangeFunction(current.x, current.y, current.marker,
                             current.flags, current.blocked) & 0xff;
      flushRange();
      flushBlocked();
    } else if (current.function === 'sweep') {
      sweepFunction(current.marker, current.flags, current.blocked);
    } else {
      const origin = Memory.alloc(2);
      origin.writeU8(current.x);
      origin.add(1).writeU8(current.y);
      if (current.function === 'direct') {
        directFunction(origin, current.flags, current.blocked, current.marker);
      } else {
        diagonalFunction(origin, current.flags, current.blocked, current.marker);
      }
    }
    const appended = current.cursor.readU8() !== 0xff;
    if (appended) event('append:' + current.occupant);
    if (appended || current.blocked !== 0) result = 1;
    if (current.function !== 'range') result = 0;
    return 'name=' + current.name + ' result=' + hex8(result) +
        ' events=' + events;
  } catch (error) {
    return 'ERROR:' + current.name + ':' + error.stack + ':' + events;
  } finally {
    candidateCursorAddress.writePointer(savedCursor);
    dimensions.writeU8(savedWidth);
    dimensions.add(1).writeU8(savedHeight);
  }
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
    {'name': 'x_bounds', 'function': 'range', 'x': 4, 'y': 0, 'marker': 7, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'y_bounds', 'function': 'range', 'x': 1, 'y': 3, 'marker': 7, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'empty', 'function': 'range', 'x': 2, 'y': 1, 'marker': 0x21, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'candidate', 'function': 'range', 'x': 2, 'y': 1, 'marker': 3, 'flags': 0, 'blocked': 0, 'occupant': 5, 'markerGroup': 0, 'occupantGroup': 1, 'occupantValue': 9, 'validNeighbors': 1},
    {'name': 'same', 'function': 'range', 'x': 2, 'y': 1, 'marker': 3, 'flags': 1, 'blocked': 0, 'occupant': 5, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 9, 'validNeighbors': 1},
    {'name': 'reject', 'function': 'range', 'x': 2, 'y': 1, 'marker': 3, 'flags': 1, 'blocked': 0, 'occupant': 5, 'markerGroup': 0, 'occupantGroup': 1, 'occupantValue': 9, 'validNeighbors': 1},
    {'name': 'hidden', 'function': 'range', 'x': 2, 'y': 1, 'marker': 3, 'flags': 0x80, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'blocked', 'function': 'range', 'x': 2, 'y': 1, 'marker': 3, 'flags': 0, 'blocked': 1, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'direct', 'function': 'direct', 'x': 2, 'y': 2, 'marker': 6, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'direct_invalid', 'function': 'direct', 'x': 2, 'y': 2, 'marker': 6, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 0},
    {'name': 'diagonal', 'function': 'diagonal', 'x': 2, 'y': 2, 'marker': 6, 'flags': 0, 'blocked': 0, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'sweep', 'function': 'sweep', 'width': 3, 'height': 2, 'marker': 7, 'flags': 0x101, 'blocked': 0x100, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1},
    {'name': 'sweep_empty', 'function': 'sweep', 'width': 0, 'height': 0, 'marker': 7, 'flags': 0x101, 'blocked': 0x100, 'occupant': 0xff, 'markerGroup': 0, 'occupantGroup': 0, 'occupantValue': 1, 'validNeighbors': 1}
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
      raise RuntimeError('action-tile-walk worker produced no snapshot')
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
    'suite': 'action-tile-walk',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x00437A04', '0x00437BFA', '0x00437C7A', '0x00437CE9'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action-tile-walk snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
