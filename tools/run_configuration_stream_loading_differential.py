#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'configuration_stream_loading.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function decimal(value) {
  return String(value >>> 0);
}
function event(text) {
  if (events.length !== 0) events += ';';
  events += text;
}
function recordOffset(pointer) {
  return decimal(pointer.toUInt32() - 0x4a1140);
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; --index) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

let readIndex = 0;
let actionLevelIndex = 0;
const readCallback = new NativeCallback((_receiver, selector) => {
  const selected = readIndex < current.reads.length
      ? current.reads[readIndex] >>> 0 : 0x8000;
  readIndex += 1;
  event('r=' + decimal(selector) + ':' + decimal(selected));
  return selected;
}, 'uint32', ['pointer', 'uint'], 'mscdecl');
const averageLevelCallback = new NativeCallback(() => {
  const selected = current.average_level & 0xff;
  event('n=' + decimal(selected));
  return selected;
}, 'uint8', [], 'mscdecl');
const availableCallback = new NativeCallback(record => {
  event('a=' + recordOffset(record) + ':' +
        decimal(current.record_available));
  return current.record_available;
}, 'uint32', ['pointer'], 'mscdecl');
const readyCallback = new NativeCallback(record => {
  event('e=' + recordOffset(record) + ':' + decimal(current.record_ready));
  return current.record_ready;
}, 'uint32', ['pointer'], 'mscdecl');
const editorCallback = new NativeCallback(() => {
  event('m=' + decimal(current.editor_mode));
  return current.editor_mode;
}, 'uint32', [], 'mscdecl');
const textCallback = new NativeCallback(identity => {
  event('t=' + decimal(identity) + ':' + decimal(current.text_value));
  return current.text_value;
}, 'uint32', ['uint'], 'mscdecl');
const messageCallback = new NativeCallback((mode, text, value) => {
  event('s=' + decimal(mode) + ':' + decimal(text.toUInt32()) + ':' +
        decimal(value));
}, 'void', ['uint', 'pointer', 'uint'], 'mscdecl');
const bandCallback = new NativeCallback(record => {
  event('b=' + recordOffset(record) + ':' + decimal(current.band));
  return current.band & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const adjustCallback = new NativeCallback((_receiver, identity) => {
  event('j=' + decimal(identity));
  return 0;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');
const insertCallback = new NativeCallback(
    (_receiver, identity, selectionX, selectionY) => {
  event('i=' + decimal(identity) + ':' + decimal(selectionX) + ':' +
        decimal(selectionY));
  return 0;
}, 'uint8', ['pointer', 'uint8', 'uint8', 'uint8'], 'mscdecl');
const commitCallback = new NativeCallback((_receiver, identity, amount,
                                            showItem, target, secondary) => {
  event('c=' + decimal(identity) + ':' + decimal(amount) + ':' +
        decimal(showItem) + ':' + decimal(target) + ':' + decimal(secondary));
}, 'void', ['pointer', 'uint', 'uint8', 'uint', 'uint', 'uint'], 'mscdecl');
const byteCallback = new NativeCallback(record => {
  event('h=' + recordOffset(record) + ':' + decimal(current.record_byte_18));
  return current.record_byte_18 & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const writeCallback = new NativeCallback((selector, selected) => {
  event('w=' + decimal(selector) + ':' + decimal(selected));
}, 'void', ['uint', 'uint8'], 'mscdecl');
const actionLevelCallback = new NativeCallback(record => {
  const selected = (actionLevelIndex === 0
      ? current.action_level_first : current.action_level_second) & 0xff;
  actionLevelIndex += 1;
  event('o=' + decimal(record.toUInt32()) + ':' + decimal(selected));
  return selected;
}, 'uint8', ['pointer'], 'mscdecl');
const renderCallback = new NativeCallback(
    (_receiver, reward, slots, alternate) => {
  event('p=' + decimal(reward) + ':' + decimal(slots.readU8()) + ',' +
        decimal(slots.add(1).readU8()) + ',' +
        decimal(slots.add(2).readU8()) + ':' + decimal(alternate));
}, 'void', ['pointer', 'uint', 'pointer', 'int'], 'mscdecl');
const setTransitionCallback = new NativeCallback((_receiver, reward) => {
  event('u=' + decimal(reward));
}, 'void', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(readCallback, averageLevelCallback, availableCallback,
               readyCallback,
               editorCallback, textCallback, messageCallback, bandCallback,
               adjustCallback, insertCallback, commitCallback, byteCallback,
               writeCallback, actionLevelCallback, renderCallback,
               setTransitionCallback);

Interceptor.replace(address(0x4183f7),
                    makeThiscallCallbackWrapper(readCallback, 1));
Interceptor.replace(address(0x40c14f), averageLevelCallback);
Interceptor.replace(address(0x40c74c),
                    makeThiscallCallbackWrapper(availableCallback, 0));
Interceptor.replace(address(0x40c76e),
                    makeThiscallCallbackWrapper(readyCallback, 0));
Interceptor.replace(address(0x40b922), editorCallback);
Interceptor.replace(address(0x40beb8), textCallback);
Interceptor.replace(address(0x42f699), messageCallback);
Interceptor.replace(address(0x40c6ea),
                    makeThiscallCallbackWrapper(bandCallback, 0));
Interceptor.replace(address(0x40da45),
                    makeThiscallCallbackWrapper(adjustCallback, 1));
Interceptor.replace(address(0x40d79c),
                    makeThiscallCallbackWrapper(insertCallback, 3));
Interceptor.replace(address(0x45991b),
                    makeThiscallCallbackWrapper(commitCallback, 5));
Interceptor.replace(address(0x409600),
                    makeThiscallCallbackWrapper(byteCallback, 0));
Interceptor.replace(address(0x41a1b0), writeCallback);
Interceptor.replace(address(0x4065d0),
                    makeThiscallCallbackWrapper(actionLevelCallback, 0));
Interceptor.replace(address(0x44b5a8),
                    makeThiscallCallbackWrapper(renderCallback, 3));
Interceptor.replace(address(0x40dbed),
                    makeThiscallCallbackWrapper(setTransitionCallback, 1));
Interceptor.flush();

const stream = Memory.alloc(4);
const configureSingle = new NativeFunction(
    address(0x4143c2), 'uint32', ['pointer'], 'mscdecl');
const configureGroup = new NativeFunction(
    address(0x41688b), 'uint32', ['pointer'], 'mscdecl');
keepAlive.push(stream, configureSingle, configureGroup);

function run(vector) {
  current = vector;
  readIndex = 0;
  actionLevelIndex = 0;
  events = '';
  const result = (vector.group ? configureGroup(stream)
                               : configureSingle(stream)) >>> 0;
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + events;
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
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
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {
          'name': row['case'],
          'group': row['operation'] == 'group',
          'seed': int(row['seed'], 0),
          'pattern': int(row['pattern'], 0),
          'abortPosition': int(row['abort_position'], 0),
          'average_level': int(row['average_level'], 0),
          'record_available': int(row['record_available'], 0),
          'record_ready': int(row['record_ready'], 0),
          'editor_mode': int(row['editor_mode'], 0),
          'band': int(row['band'], 0),
          'record_byte_18': int(row['record_byte_18'], 0),
          'action_level_first': int(row['action_level_first'], 0),
          'action_level_second': int(row['action_level_second'], 0),
          'text_value': int(row['text_value'], 0),
      }
      vector['reads'] = generate_reads(vector)
      vectors.append(vector)
  return vectors


def generate_reads(vector):
  if not vector['group']:
    identity = 0x10 + vector['seed'] % 0x30
    secondary = 0
    condition = 1
    tail = 2
    if vector['pattern'] == 1:
      secondary = 0xFFFF
      condition = 0xFFFF
    elif vector['pattern'] == 2:
      identity = 0xFFFF
    elif vector['pattern'] == 3:
      identity = 0x68
    elif vector['pattern'] == 4:
      identity = 0x67
      secondary = 2
      condition = 0xFFFF
      tail = 0xFFFF
    reads = [identity, secondary, condition, tail]
    abort = vector['abortPosition']
    if abort < len(reads):
      reads[abort] = 0x8000
    return reads

  identities = [
      0x10 + vector['seed'] % 0x20,
      0x30 + vector['seed'] % 0x20,
      0x50 + vector['seed'] % 0x10,
  ]
  parameters = [0, 3, 0xFFFF]
  condition = 1
  if vector['pattern'] == 1:
    identities = [0xFFFF, 0xFFFF, 0xFFFF]
  elif vector['pattern'] == 2:
    parameters = [0xFFFF, 0xFFFF, 0xFFFF]
  elif vector['pattern'] == 3:
    condition = 0xFFFF
  elif vector['pattern'] == 4:
    identities = [0xABCD0010, 0x12340020, 0xFFFF0067]
  elif vector['pattern'] == 5:
    identities[2] = 0xFFFF
  reads = [
      0x11000000 + vector['seed'],
      identities[0], parameters[0], identities[1], parameters[1],
      identities[2], parameters[2], condition,
  ]
  abort = vector['abortPosition']
  if abort < len(reads):
    reads[abort] = 0x80000000 if abort == 0 else 0x8000
  return reads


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
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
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
    if not finished.wait(90):
      raise RuntimeError('configuration stream loader worker timed out')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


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
        print('FAIL:', vectors[index]['name'])
        print('cxx:   ', actual)
        print('native:', expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: cxx=%d native=%d' %
            (len(cxx_rows), len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'configuration-stream-loading',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': ['0x004143C2', '0x0041688B'],
    }, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d configuration stream loader snapshots match' %
        len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
