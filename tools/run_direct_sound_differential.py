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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'direct_sound.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function pointerValue(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() >>> 0);
}
function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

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
    const targetIat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      targetIat.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const playSound = new NativeCallback((sound, flags) => {
  const name = sound.isNull() ? '0' : sound.readUtf8String();
  event('S=' + name + ':' + hex8(flags));
  return current.play_result;
}, 'int', ['pointer', 'uint'], 'stdcall');
const getDirectory = new NativeCallback((size, buffer) => {
  event('D=' + hex8(size) + ':' + current.current_directory);
  buffer.writeUtf8String(current.current_directory);
  return current.current_directory.length;
}, 'uint', ['uint', 'pointer'], 'stdcall');
const waitTicks = new NativeCallback(ticks => {
  event('W=' + hex8(ticks));
}, 'void', ['int'], 'mscdecl');
keepAlive.push(playSound, getDirectory, waitTicks);
replaceIat('sndPlaySoundA', playSound);
replaceIat('GetCurrentDirectoryA', getDirectory);
Interceptor.replace(address(0x42C522), waitTicks);

const stopSound = new NativeFunction(
    address(0x474652), 'void', ['pointer'], 'thiscall');
const playSoundReset = new NativeFunction(
    address(0x47467A), 'void', ['pointer', 'int', 'int'], 'thiscall');
const playDirect = new NativeFunction(
    address(0x474777), 'int', ['pointer', 'int', 'int', 'int'], 'thiscall');
const stopSoundWrapper = new NativeFunction(
    address(0x47463F), 'void', ['pointer'], 'thiscall');
const playForced = new NativeFunction(
    address(0x4746AD), 'void', ['pointer', 'int'], 'thiscall');
const startLoop = new NativeFunction(
    address(0x4746CA), 'int', ['pointer', 'int'], 'thiscall');
const playMode = new NativeFunction(
    address(0x4746FF), 'void', ['pointer', 'int', 'int'], 'thiscall');
const stopActive = new NativeFunction(
    address(0x47471E), 'void', ['pointer'], 'thiscall');
const resumeSound = new NativeFunction(
    address(0x47473C), 'int', ['pointer'], 'thiscall');
const playSelector = new NativeFunction(
    address(0x474A07), 'void', ['pointer', 'int', 'int'], 'thiscall');
keepAlive.push(stopSound, playSoundReset, playDirect, stopSoundWrapper,
               playForced, startLoop, playMode, stopActive, resumeSound,
               playSelector);

const state = Memory.alloc(8);
function snapshot(vector) {
  current = vector;
  events = '';
  address(0x4b0770).writeU16(vector.enabled);
  state.writeS32(vector.object_sound);
  state.add(4).writeU32(vector.object_auxiliary);
  let result = 'void';
  if (vector.operation === 0) {
    stopSound(state);
  } else if (vector.operation === 1) {
    playSoundReset(state, vector.sound, vector.mode);
  } else if (vector.operation === 2) {
    result = hex8(playDirect(state, vector.sound, vector.mode,
                             vector.force));
  } else if (vector.operation === 3) {
    stopSoundWrapper(state);
  } else if (vector.operation === 4) {
    playForced(state, vector.sound);
  } else if (vector.operation === 5) {
    result = hex8(startLoop(state, vector.sound));
  } else if (vector.operation === 6) {
    playMode(state, vector.sound, vector.mode);
  } else if (vector.operation === 7) {
    stopActive(state);
  } else if (vector.operation === 8) {
    result = hex8(resumeSound(state));
  } else if (vector.operation === 9) {
    playSelector(state, vector.sound, vector.mode);
  } else {
    throw new Error('unsupported direct-sound operation');
  }
  return 'name=' + vector.name + ' result=' + result + ' state=' +
         hex8(state.readU32()) + ':' + hex8(state.add(4).readU32()) +
         ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def signed32(value):
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('direct-sound vector file is empty')
  vectors = []
  for row in source:
    number = lambda key: int(row[key], 16)
    vectors.append({
        'name': row['case'],
        'operation': number('operation'),
        'sound': signed32(number('sound')),
        'mode': signed32(number('mode')),
        'force': signed32(number('force')),
        'enabled': number('enabled') & 0xffff,
        'object_sound': signed32(number('object_sound')),
        'object_auxiliary': number('object_auxiliary'),
        'play_result': signed32(number('play_result')),
        'current_directory': row['current_directory'],
    })
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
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
      errors.append(message.get('stack') or json.dumps(message))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  names = ('sndPlaySoundA', 'GetCurrentDirectoryA')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__IAT__', json.dumps(iat, separators=(',', ':')))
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
      raise RuntimeError('direct-sound worker produced no snapshot')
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
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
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
      'suite': 'direct-sound',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [
          '0x0047463F', '0x00474652', '0x0047467A', '0x004746AD',
          '0x004746CA', '0x004746FF', '0x0047471E', '0x0047473C',
          '0x00474777', '0x00474A07',
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' direct-sound snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
