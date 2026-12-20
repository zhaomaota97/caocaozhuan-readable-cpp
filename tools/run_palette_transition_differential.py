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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'palette_transition.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const paletteAddress = address(0x497770);
let currentVector = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function append(text) {
  trace += text;
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function generatedByte(seed, index, stride, addend) {
  return ((seed + index * stride + addend) & 0xff);
}

function crc32(target, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= target.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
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
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getDcReplacement = new NativeCallback(() => ptr(0x50000000),
    'pointer', ['pointer'], 'stdcall');
const releaseDcReplacement = new NativeCallback(() => 1,
    'int', ['pointer', 'pointer'], 'stdcall');
const getDeviceCapsReplacement = new NativeCallback((dc, index) => {
  if (index !== 12) throw new Error('unexpected GetDeviceCaps index');
  append('depth=' + hex32(currentVector.device_depth) + ';');
  return currentVector.device_depth | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const pump = new NativeCallback(() => {
  append('pump;');
}, 'void', [], 'mscdecl');
const setSurfaceMode = new NativeCallback(mode => {
  append('mode=' + hex32(mode) + ';');
}, 'void', ['uint'], 'mscdecl');
const animate = new NativeCallback((first, count, source) => {
  append('animate=' + hex32(first) + ':' + hex32(count) + ':' +
      hex32(crc32(source, count * 3)) + ';');
}, 'void', ['int', 'uint', 'pointer'], 'mscdecl');
const setDeadline = new NativeCallback((timing, amount) => {
  append('deadline=' + hex32(amount) + ';');
}, 'void', ['pointer', 'uint'], 'thiscall');
const wait = new NativeCallback(() => {
  append('wait;');
}, 'void', [], 'mscdecl');
const releaseFixedObjects = new NativeCallback(() => {
  append('release-475efa;');
}, 'void', [], 'mscdecl');
const flushFixedObjects = new NativeCallback(() => {
  append('flush-475f45;');
}, 'void', [], 'mscdecl');

keepAlive.push(getDcReplacement, releaseDcReplacement,
               getDeviceCapsReplacement, pump, setSurfaceMode, animate,
               setDeadline, wait, releaseFixedObjects, flushFixedObjects);

muteNativeAudioImports();
replaceIat('GetDC', getDcReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);
replaceIat('GetDeviceCaps', getDeviceCapsReplacement);
Interceptor.replace(address(0x47eac4), pump);
Interceptor.replace(address(0x47d1ca), setSurfaceMode);
Interceptor.replace(address(0x47e867), animate);
Interceptor.replace(address(0x403340), setDeadline);
Interceptor.replace(address(0x42c4e0), wait);
Interceptor.replace(address(0x475efa), releaseFixedObjects);
Interceptor.replace(address(0x475f45), flushFixedObjects);

const fadeBlack = new NativeFunction(address(0x41e222), 'void', [], 'mscdecl');
const fadeLoaded = new NativeFunction(
    address(0x41e231), 'void', ['int'], 'mscdecl');
const restoreLoaded = new NativeFunction(
    address(0x41e405), 'void', [], 'mscdecl');
const releaseAndFade = new NativeFunction(
    address(0x41e5c2), 'void', [], 'mscdecl');
const releaseAndFadeReturnOne = new NativeFunction(
    address(0x413ee2), 'uint', [], 'mscdecl');
keepAlive.push(fadeBlack, fadeLoaded, restoreLoaded, releaseAndFade,
               releaseAndFadeReturnOne);

function snapshot(vector) {
  currentVector = vector;
  trace = '';
  for (let index = 0; index < 0x300; index += 1) {
    paletteAddress.add(index).writeU8(
        generatedByte(vector.palette_seed, index, 7, 3));
  }
  if (vector.operation === 0x41e222) {
    fadeBlack();
  } else if (vector.operation === 0x41e231) {
    fadeLoaded(vector.argument | 0);
  } else if (vector.operation === 0x41e405) {
    restoreLoaded();
  } else if (vector.operation === 0x41e5c2) {
    releaseAndFade();
  } else if (vector.operation === 0x413ee2) {
    releaseAndFadeReturnOne();
  } else {
    throw new Error('unknown palette transition operation');
  }
  return 'name=' + vector.case + ' trace=' + trace +
      ' palette=' + hex32(crc32(paletteAddress, 0x300));
}

send({rows: vectors.map(snapshot), done: true});
'''

FIELDS = ('operation', 'argument', 'device_depth', 'palette_seed')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('differential vector file is empty')
  vectors = []
  for row in rows:
    vector = {'case': row['case']}
    for field in FIELDS:
      vector[field] = int(row[field], 16)
    vectors.append(vector)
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
      return
    if message.get('type') != 'send':
      return
    payload = message.get('payload', {})
    if 'error' in payload:
      errors.append(payload['error'])
      finished.set()
    elif payload.get('done'):
      payloads.append(payload)
      finished.set()

  names = ('GetDC', 'ReleaseDC', 'GetDeviceCaps')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(45):
      raise RuntimeError('palette transition worker produced no snapshot')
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
  vectors = load_vectors(args.vectors.resolve())
  if args.case:
    vectors = [vector for vector in vectors if vector['case'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(args.vectors.resolve())]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'palette-transition',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00413EE2', '0x0041E222', '0x0041E231', '0x0041E405',
                      '0x0041E5C2'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} palette transition snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
