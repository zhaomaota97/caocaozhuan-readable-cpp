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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_transition.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

function methodOffset(methodObject) {
  return methodObject.sub(currentObject).toUInt32();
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

const isWindow = new NativeCallback(window => {
  trace += 'iswindow=' + hex32(window.toUInt32()) + ';';
  return currentVector.window_valid ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const isWindowVisible = new NativeCallback(window => {
  trace += 'visible=' + hex32(window.toUInt32()) + ';';
  return currentVector.visible_valid ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const lockWindow = new NativeCallback(window => {
  trace += 'lock=' + hex32(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getDeviceContext = new NativeCallback(window => {
  trace += 'getdc=' + hex32(window.toUInt32()) + ';';
  return ptr(0x50000000);
}, 'pointer', ['pointer'], 'stdcall');
const releaseDeviceContext = new NativeCallback((window, deviceContext) => {
  trace += 'releasedc=' + hex32(window.toUInt32()) + ':' +
      hex32(deviceContext.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const invalidateRect = new NativeCallback((window, rectangle, erase) => {
  trace += 'invalidate=' + hex32(window.toUInt32()) + ':' + erase + ':' +
      (rectangle.isNull() ? '0' : '1') + ';';
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const updateWindow = new NativeCallback(window => {
  trace += 'update=' + hex32(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const beginVisible = new NativeCallback(() => {
  trace += 'begin462bde;';
}, 'void', [], 'thiscall');
const endVisible = new NativeCallback(() => {
  trace += 'end462cf4;';
}, 'void', [], 'thiscall');
const initializeSurface = new NativeCallback((surfaceObject, deviceContext) => {
  trace += 'init409b08=' + hex32(methodOffset(surfaceObject)) + ':' +
      hex32(deviceContext.toUInt32()) + ';';
  return 0x42424242;
}, 'int', ['pointer', 'pointer'], 'thiscall');
const refreshSurface = new NativeCallback(surfaceObject => {
  trace += 'refresh40a51c=' + hex32(methodOffset(surfaceObject)) + ';';
  return 0x43434343;
}, 'int', ['pointer'], 'thiscall');

keepAlive.push(isWindow, isWindowVisible, lockWindow, getDeviceContext,
               releaseDeviceContext, invalidateRect, updateWindow,
               beginVisible, endVisible, initializeSurface, refreshSurface);
muteNativeAudioImports();
replaceIat('IsWindow', isWindow);
replaceIat('IsWindowVisible', isWindowVisible);
replaceIat('LockWindowUpdate', lockWindow);
replaceIat('GetDC', getDeviceContext);
replaceIat('ReleaseDC', releaseDeviceContext);
replaceIat('InvalidateRect', invalidateRect);
replaceIat('UpdateWindow', updateWindow);
Interceptor.replace(address(0x462bde), beginVisible);
Interceptor.replace(address(0x462cf4), endVisible);
Interceptor.replace(address(0x409b08), initializeSurface);
Interceptor.replace(address(0x40a51c), refreshSurface);

const releaseObject = new NativeFunction(
    address(0x475efa), 'void', ['pointer'], 'thiscall');
const flushObject = new NativeFunction(
    address(0x475f45), 'void', ['pointer'], 'thiscall');
const retainActivation = new NativeFunction(
    address(0x462d7c), 'void', ['pointer'], 'thiscall');
const releaseActivation = new NativeFunction(
    address(0x462dc9), 'void', ['pointer'], 'thiscall');
const retainSurface = new NativeFunction(
    address(0x46308d), 'void', ['pointer'], 'thiscall');
const releaseSurface = new NativeFunction(
    address(0x463111), 'void', ['pointer'], 'thiscall');
keepAlive.push(releaseObject, flushObject, retainActivation, releaseActivation,
               retainSurface, releaseSurface);

function snapshot(vector) {
  currentVector = vector;
  trace = '';
  currentObject = Memory.alloc(0x10c);
  for (let index = 0; index < 0x10c; index += 1) {
    currentObject.add(index).writeU8(
        (vector.object_seed + index * 11 + 5) & 0xff);
  }
  currentObject.add(8).writeU32(vector.window_handle >>> 0);
  currentObject.add(0x14).writeU32(vector.activation_count >>> 0);
  if (vector.operation === 0x46308d || vector.operation === 0x463111) {
    currentObject.add(0x0c).writeU32(vector.surface_count >>> 0);
  } else {
    currentObject.add(0x0c).writeU32(vector.visible_handle >>> 0);
  }
  if (vector.operation === 0x475efa || vector.operation === 0x475f45) {
    for (const offset of [0x18, 0x4c, 0x80]) {
      currentObject.add(offset + 8).writeU32(vector.window_handle >>> 0);
      currentObject.add(offset + 0x0c).writeU32(vector.visible_handle >>> 0);
      currentObject.add(offset + 0x14).writeU32(
          vector.activation_count >>> 0);
    }
    for (const offset of [0xb4, 0xe0]) {
      currentObject.add(offset + 8).writeU32(vector.window_handle >>> 0);
      currentObject.add(offset + 0x0c).writeU32(vector.surface_count >>> 0);
    }
  }
  if (vector.operation === 0x475efa) {
    releaseObject(currentObject);
  } else if (vector.operation === 0x475f45) {
    flushObject(currentObject);
  } else if (vector.operation === 0x462d7c) {
    retainActivation(currentObject);
  } else if (vector.operation === 0x462dc9) {
    releaseActivation(currentObject);
  } else if (vector.operation === 0x46308d) {
    retainSurface(currentObject);
  } else if (vector.operation === 0x463111) {
    releaseSurface(currentObject);
  } else {
    throw new Error('unknown window transition operation');
  }
  return 'name=' + vector.case + ' trace=' + trace +
      ' object=' + hex32(crc32(currentObject, 0x10c));
}

send({rows: vectors.map(snapshot), done: true});
'''

FIELDS = ('operation', 'window_valid', 'visible_valid', 'window_handle',
          'visible_handle', 'activation_count', 'surface_count',
          'object_seed')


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

  names = ('IsWindow', 'IsWindowVisible', 'LockWindowUpdate', 'GetDC',
           'ReleaseDC', 'InvalidateRect', 'UpdateWindow')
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
      raise RuntimeError('window transition worker produced no snapshot')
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
        'suite': 'window-transition',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00462D7C', '0x00462DC9', '0x0046308D',
                      '0x00463111', '0x00475EFA', '0x00475F45'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window transition snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
