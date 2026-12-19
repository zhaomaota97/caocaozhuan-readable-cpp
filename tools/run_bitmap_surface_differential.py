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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'bitmap_surface.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentSurface = null;
let currentHeader = null;
let currentBits = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function raw(pointer) {
  return pointer.toUInt32();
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

const createDisplayDc = new NativeCallback(
    (_driver, _device, _output, _initialization) => {
      trace += 'createdc;';
      return ptr(currentVector.display_dc >>> 0);
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const deleteDisplayDc = new NativeCallback(dc => {
  trace += 'deletedc=' + hex32(raw(dc)) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getDeviceCaps = new NativeCallback((dc, index) => {
  trace += currentVector.operation === 0x40a51c
      ? 'depth4096a0=' + hex32(raw(dc)) + ';'
      : 'caps=' + hex32(raw(dc)) + ':' + index + ';';
  return currentVector.depth | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const deleteObject = new NativeCallback(object => {
  trace += 'delete=' + hex32(raw(object)) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const createDibBitmap = new NativeCallback(
    (dc, header, init, bits, info, usage) => {
      trace += 'createdib=' + hex32(raw(dc)) + ':' + init + ':' +
          (header.equals(currentHeader) ? 1 : 0) + ':' +
          (bits.isNull() ? 0 : 1) + ':' +
          (info.equals(currentHeader) ? 1 : 0) + ':' + usage + ';';
      return ptr(currentVector.create_result >>> 0);
    }, 'pointer',
    ['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall');

keepAlive.push(createDisplayDc, deleteDisplayDc, getDeviceCaps, deleteObject,
               createDibBitmap);
muteNativeAudioImports();
replaceIat('CreateDCA', createDisplayDc);
replaceIat('DeleteDC', deleteDisplayDc);
replaceIat('GetDeviceCaps', getDeviceCaps);
replaceIat('DeleteObject', deleteObject);
replaceIat('CreateDIBitmap', createDibBitmap);

const displayDepth = new NativeFunction(
    address(0x4096a0), 'int', ['pointer']);
const initializeBitmap = new NativeFunction(
    address(0x409b08), 'int', ['pointer', 'pointer'], 'thiscall');
const refreshBitmap = new NativeFunction(
    address(0x40a51c), 'int', ['pointer'], 'thiscall');
keepAlive.push(displayDepth, initializeBitmap, refreshBitmap);

function initializeState(vector) {
  currentVector = vector;
  trace = '';
  currentHeader = null;
  currentBits = null;
  if (vector.header_present !== 0) {
    currentHeader = Memory.alloc(0x40);
    for (let index = 0; index < 0x40; index += 1) {
      currentHeader.add(index).writeU8(
          (vector.object_seed + index * 7 + 3) & 0xff);
    }
    currentHeader.add(0x0e).writeU16(vector.header_depth & 0xffff);
  }
  if (vector.bits_present !== 0) currentBits = ptr(0x65000000);
  currentSurface = Memory.alloc(0x20);
  for (let index = 0; index < 0x20; index += 1) {
    currentSurface.add(index).writeU8(
        (vector.object_seed + index * 13 + 7) & 0xff);
  }
  currentSurface.add(0).writePointer(currentHeader || ptr(0));
  currentSurface.add(4).writePointer(currentBits || ptr(0));
  currentSurface.add(0x10).writePointer(ptr(vector.old_bitmap >>> 0));
}

function surfaceCrc() {
  let crc = 0xffffffff;
  for (let index = 0; index < 0x20; index += 1) {
    let byte = currentSurface.add(index).readU8();
    if (index === 0) byte = currentSurface.add(0).readPointer().isNull() ? 0 : 1;
    if (index === 4) byte = currentSurface.add(4).readPointer().isNull() ? 0 : 1;
    if (index > 0 && index < 4) byte = 0;
    if (index > 4 && index < 8) byte = 0;
    crc ^= byte;
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function snapshot(vector) {
  initializeState(vector);
  let result = 0;
  if (vector.operation === 0x4096a0) {
    result = displayDepth(ptr(vector.input_dc >>> 0)) >>> 0;
  } else if (vector.operation === 0x409b08) {
    result = initializeBitmap(
        currentSurface, ptr(vector.input_dc >>> 0)) >>> 0;
  } else {
    throw new Error('direct bitmap snapshot received unsupported operation');
  }
  return 'name=' + vector.case + ' trace=' + trace +
      ' result=' + hex32(result) + ' object=' + hex32(surfaceCrc());
}

const rows = {};
for (const vector of vectors) {
  if (vector.operation === 0x4096a0 || vector.operation === 0x409b08) {
    rows[vector.case] = snapshot(vector);
  }
}

const rebuildBoundary = new NativeCallback(surface => {
  trace += 'rebuild=' + hex32(surface.add(0x10).readU32()) + ';';
  surface.add(0x10).writePointer(ptr(currentVector.rebuild_result >>> 0));
  return currentVector.rebuild_result | 0;
}, 'int', ['pointer'], 'thiscall');
const initializeBoundary = new NativeCallback(surface => {
  trace += 'init=' + hex32(surface.add(0x10).readU32()) + ';';
  surface.add(0x10).writePointer(ptr(currentVector.create_result >>> 0));
  return currentVector.create_result | 0;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(rebuildBoundary, initializeBoundary);
Interceptor.replace(address(0x409b6d), rebuildBoundary);
Interceptor.replace(address(0x409b08), initializeBoundary);

for (const vector of vectors) {
  if (vector.operation !== 0x40a51c) continue;
  initializeState(vector);
  const result = refreshBitmap(currentSurface) >>> 0;
  rows[vector.case] = 'name=' + vector.case + ' trace=' + trace +
      ' result=' + hex32(result) + ' object=' + hex32(surfaceCrc());
}

send({rows: vectors.map(vector => rows[vector.case]), done: true});
'''

FIELDS = ('operation', 'input_dc', 'header_present', 'bits_present',
          'old_bitmap', 'display_dc', 'depth', 'header_depth',
          'create_result', 'rebuild_result', 'object_seed')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('differential vector file is empty')
  vectors = []
  for row in source:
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

  names = ('CreateDCA', 'DeleteDC', 'GetDeviceCaps', 'DeleteObject',
           'CreateDIBitmap')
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
      raise RuntimeError('bitmap surface worker produced no snapshot')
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
        'suite': 'bitmap-surface',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004096A0', '0x00409B08', '0x0040A51C'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} bitmap surface snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
