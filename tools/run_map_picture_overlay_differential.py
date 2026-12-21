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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_picture_overlay.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0044A2FC, 0x0044A3F6, 0x0044A421)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const showWindowIat = __SHOW_WINDOW_IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}
function makeFastcall0(rva) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [
    0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08,
    0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3,
  ];
  Memory.patchCode(trampoline, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  const target = address(rva);
  trampoline.add(8).writeS32(target.sub(trampoline.add(12)).toInt32());
  return new NativeFunction(trampoline, 'void', ['pointer']);
}

const construct = new NativeCallback(() => { trace += 'construct;'; },
                                     'void', [], 'thiscall');
const destroy = new NativeCallback(() => { trace += 'destroy;'; },
                                   'void', [], 'thiscall');
const pump = new NativeCallback(() => { trace += 'pump;'; },
                                'void', [], 'mscdecl');
const selectSurface = new NativeCallback(surface => {
  trace += 'select=' + hex32(surface) + ';';
}, 'void', ['int'], 'mscdecl');
const setMode = new NativeCallback(mode => {
  trace += 'mode=' + hex32(mode) + ';';
}, 'void', ['uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace += 'configure=' + hex32(state) + ':' + hex32(color) + ':' +
           hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const lookup = new NativeCallback((object, offset, firstIndex, count) => {
  trace += 'lookup=' + hex32(offset) + ':' + hex32(firstIndex) + ':' +
           hex32(count) + ';';
  return current.lookup_result >>> 0;
}, 'uint32', ['pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
           ':' + hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window) + ':' + hex32(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
keepAlive.push(construct, destroy, pump, selectSurface, setMode, configure,
               lookup, drawBitmap, showWindow);

Interceptor.replace(address(0x4032B0),
                    makeThiscallCallbackWrapper(construct, 0));
Interceptor.replace(address(0x4032D0),
                    makeThiscallCallbackWrapper(destroy, 0));
Interceptor.replace(address(0x47EAC4),
                    makeCdeclCallbackWrapper(pump, 0));
Interceptor.replace(address(0x47CAE3),
                    makeCdeclCallbackWrapper(selectSurface, 1));
Interceptor.replace(address(0x47D1CA),
                    makeCdeclCallbackWrapper(setMode, 1));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x47FA40), lookup);
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
const showSlot = moduleBase.add(showWindowIat);
Memory.protect(showSlot, Process.pointerSize, 'rw-');
showSlot.writePointer(showWindow);

const drawOverlay = makeFastcall0(0x44A2FC);
const enableOverlay = makeFastcall0(0x44A3F6);
const disableOverlay = makeFastcall0(0x44A421);

function stateHex(state) {
  const bytes = new Uint8Array(state.readByteArray(0x20));
  let result = '';
  for (const byte of bytes) result += byte.toString(16).padStart(2, '0');
  return result;
}

function snapshot(vector) {
  current = vector;
  trace = '';
  const state = Memory.alloc(0x20);
  state.writeByteArray(new Array(0x20).fill(0xA5));
  state.add(0x14).writeU32(vector.active >>> 0);
  state.add(0x18).writeU8(vector.frame & 0xff);
  const auxiliary = moduleBase.add(0x4B5FDC - 0x400000);
  auxiliary.writePointer(ptr(vector.auxiliary_window >>> 0));

  if (vector.operation === 'draw') drawOverlay(state);
  else if (vector.operation === 'enable') enableOverlay(state);
  else if (vector.operation === 'disable') disableOverlay(state);
  else throw new Error('unknown map picture overlay operation');

  return 'name=' + vector.name + ' trace=' + trace + ' state=' +
      stateHex(state);
}

send({rows: vectors.map(snapshot)});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for chunk in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(chunk)
  return digest.hexdigest()


def reference_digest():
  manifest = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return manifest['modules'][0]['sha256']


def find_import_iat(executable, symbol):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == symbol.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(symbol + ' import is absent')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in source:
    vectors.append({
        'name': row['case'],
        'operation': row['operation'],
        'active': int(row['active'], 16),
        'frame': int(row['frame'], 16),
        'auxiliary_window': int(row['aux_window'], 16),
        'lookup_result': int(row['lookup_result'], 16),
    })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def run_native(vectors, executable, working_directory, show_window_iat):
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
      elif 'rows' in payload:
        payloads.append(payload)
        finished.set()

  source = (FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__SHOW_WINDOW_IAT__', hex(show_window_iat)))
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
      raise RuntimeError('map-picture-overlay worker produced no snapshot')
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
  show_window_iat = find_import_iat(executable, 'ShowWindow')

  native_rows = run_native(
      vectors, executable, working_directory, show_window_iat)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index) + ': ' + vectors[index]['name'])
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'map-picture-overlay',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{procedure:08X}' for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' map-picture-overlay snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
