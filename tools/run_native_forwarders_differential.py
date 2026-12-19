#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

VECTORS = [
    {'name': 'audio', 'operation': 'audio', 'holder': 0x1234,
     'index': 0, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0x90A0B0C0},
    {'name': 'audio-zero', 'operation': 'audio', 'holder': 0,
     'index': 0, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'audio-high', 'operation': 'audio', 'holder': 0xDEADBEEF,
     'index': 0, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0xFFFFFFFF},
    {'name': 'classify-12', 'operation': 'classify', 'holder': 0,
     'index': 0, 'coordinate': 0x0203, 'action': 0x12,
     'range_result': 1, 'audio_result': 0},
    {'name': 'classify-15', 'operation': 'classify', 'holder': 0,
     'index': 0, 'coordinate': 0x0708, 'action': 0x15,
     'range_result': 0, 'audio_result': 0},
    {'name': 'classify-11', 'operation': 'classify', 'holder': 0,
     'index': 0, 'coordinate': 0x0101, 'action': 0x11,
     'range_result': 1, 'audio_result': 0},
    {'name': 'classify-ff', 'operation': 'classify', 'holder': 0,
     'index': 0, 'coordinate': 0xFFFE, 'action': 0xFF,
     'range_result': 0, 'audio_result': 0},
    {'name': 'selected-0', 'operation': 'selected_copy', 'holder': 0,
     'index': 0, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'selected-1', 'operation': 'selected_copy', 'holder': 0,
     'index': 1, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'selected-1ff', 'operation': 'selected_copy', 'holder': 0,
     'index': 0x1FF, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'selected-max', 'operation': 'selected_copy', 'holder': 0,
     'index': 0xFFFFFFFF, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'bounded-1ff', 'operation': 'bounded_copy', 'holder': 0,
     'index': 0x1FF, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'bounded-200', 'operation': 'bounded_copy', 'holder': 0,
     'index': 0x200, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'bounded-max', 'operation': 'bounded_copy', 'holder': 0,
     'index': 0xFFFFFFFF, 'coordinate': 0, 'action': 0, 'range_result': 0,
     'audio_result': 0},
    {'name': 'initialize-473010', 'operation': 'initialize_473010',
     'holder': 0, 'index': 0, 'coordinate': 0, 'action': 0,
     'range_result': 0, 'audio_result': 0},
    {'name': 'initialize-4730b0', 'operation': 'initialize_4730b0',
     'holder': 0, 'index': 0, 'coordinate': 0, 'action': 0,
     'range_result': 0, 'audio_result': 0},
    {'name': 'audio-zero-secondary', 'operation': 'audio',
     'holder': 0xCAFEBABE, 'index': 0, 'coordinate': 0, 'action': 0,
     'range_result': 0, 'audio_result': 7},
]

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex2(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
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
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const storage = Memory.alloc(16);
const audioEntry = new NativeCallback(holder => {
  event('audio:' + hex8(asU32(holder)) + ':');
  return current.audio_result >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const actionEntry = new NativeCallback(coordinate => {
  event('action:' + hex2(coordinate.readU8()) +
        hex2(coordinate.add(1).readU8()) + ':');
  return current.action & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const rangeEntry = new NativeCallback(action => {
  event('range:' + (action >>> 0) + ':');
  return current.range_result >>> 0;
}, 'uint', ['uint'], 'mscdecl');
const copyEntry = new NativeCallback(object => {
  event('object:' + hex8(asU32(object)) + ':');
  return storage;
}, 'pointer', ['pointer'], 'mscdecl');
const initializeEntry = new NativeCallback(object => {
  event('initialize:' + (asU32(object) === asU32(storage)
      ? 'self' : 'foreign') + ':');
  object.writeU32(0x11111111);
  object.add(4).writeU32(0x22222222);
  return object;
}, 'pointer', ['pointer'], 'mscdecl');

const replacements = [
  [0x474531, makeReplacement(audioEntry, 0, true, false)],
  [0x435991, makeReplacement(actionEntry, 1, false, false)],
  [0x435182, makeReplacement(rangeEntry, 1, false, false)],
  [0x407757, makeReplacement(copyEntry, 0, true, false)],
  [0x473030, makeReplacement(initializeEntry, 0, true, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}
keepAlive.push(audioEntry, actionEntry, rangeEntry, copyEntry,
               initializeEntry);

const audio = new NativeFunction(
    address(0x47462c), 'uint', ['pointer'], 'thiscall');
const classify = new NativeFunction(
    address(0x4351c0), 'uint', ['pointer'], 'mscdecl');
const selectedCopy = new NativeFunction(
    address(0x4430e0), 'pointer', ['pointer'], 'thiscall');
const boundedCopy = new NativeFunction(
    address(0x406760), 'pointer', ['uint'], 'mscdecl');
const initialize473010 = new NativeFunction(
    address(0x473010), 'pointer', ['pointer'], 'thiscall');
const initialize4730b0 = new NativeFunction(
    address(0x4730b0), 'pointer', ['pointer'], 'thiscall');
keepAlive.push(audio, classify, selectedCopy, boundedCopy,
               initialize473010, initialize4730b0);

function snapshot(vector) {
  current = vector;
  events = '';
  storage.writeByteArray(new Uint8Array(16));
  let result = 0;
  switch (vector.operation) {
    case 'audio':
      result = audio(ptr(vector.holder)) >>> 0;
      break;
    case 'classify': {
      const coordinate = Memory.alloc(2);
      coordinate.writeU8(vector.coordinate & 0xff);
      coordinate.add(1).writeU8((vector.coordinate >>> 8) & 0xff);
      result = classify(coordinate) >>> 0;
      break;
    }
    case 'selected_copy': {
      const selector = Memory.alloc(4);
      selector.writeU32(vector.index >>> 0);
      result = asU32(selectedCopy(selector)) === asU32(storage) ? 1 : 0;
      break;
    }
    case 'bounded_copy': {
      const returned = boundedCopy(vector.index >>> 0);
      if (vector.index >= 0x200) event('copy:none:');
      result = asU32(returned) === asU32(storage) ? 1 : 0;
      break;
    }
    case 'initialize_473010':
    case 'initialize_4730b0': {
      storage.writeU32(0xA5A5A5A5);
      const returned = vector.operation === 'initialize_473010'
          ? initialize473010(storage) : initialize4730b0(storage);
      event('vtable:' + hex8(storage.readU32()) + ':tail:' +
            hex8(storage.add(4).readU32()) + ':');
      result = asU32(returned) === asU32(storage) ? 1 : 0;
      break;
    }
    default:
      throw new Error('unsupported operation: ' + vector.operation);
  }
  return 'name=' + vector.name + ' result=' + hex8(result) +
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
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('native forwarder worker produced no snapshot')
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

  native_rows = run_native(VECTORS, executable, working_directory)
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
      'suite': 'native-forwarders',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(VECTORS),
      'outputSha256': output_digest,
      'functions': [
          '0x00406760',
          '0x004351C0',
          '0x004430E0',
          '0x00473010',
          '0x004730B0',
          '0x0047462C',
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(VECTORS)) + ' native forwarder snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
