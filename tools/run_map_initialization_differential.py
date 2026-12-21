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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_initialization.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0044A88A,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const activeWindowIat = __ACTIVE_WINDOW_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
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
const retainFrame = new NativeCallback(() => { trace += 'retain;'; },
                                        'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => { trace += 'release;'; },
                                         'void', [], 'mscdecl');
const lookup = new NativeCallback(() => {
  trace += 'lookup;';
  return ptr(current.canvas >>> 0);
}, 'pointer', [], 'thiscall');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
           ':' + hex32(height) + ':' + hex32(bitmap) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const drawReachable = new NativeCallback(() => { trace += 'reachable;'; },
                                          'void', [], 'thiscall');
const refreshViewport = new NativeCallback(() => { trace += 'viewport;'; },
                                            'void', [], 'thiscall');
const setActiveWindow = new NativeCallback(window => {
  trace += 'active=' + hex32(window) + ';';
  return window;
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(selectSurface, setMode, configure, retainFrame, releaseFrame,
               lookup, drawBitmap, drawReachable, refreshViewport,
               setActiveWindow);
Interceptor.replace(address(0x47CAE3),
                    makeCdeclCallbackWrapper(selectSurface, 1));
Interceptor.replace(address(0x47D1CA),
                    makeCdeclCallbackWrapper(setMode, 1));
Interceptor.replace(address(0x47D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x41E5DB),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x41E5F6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));
Interceptor.replace(address(0x40E090),
                    makeThiscallCallbackWrapper(lookup, 0));
Interceptor.replace(address(0x47E09B),
                    makeCdeclCallbackWrapper(drawBitmap, 5));
Interceptor.replace(address(0x44A436),
                    makeThiscallCallbackWrapper(drawReachable, 0));
Interceptor.replace(address(0x44A6DB),
                    makeThiscallCallbackWrapper(refreshViewport, 0));
const activeSlot = moduleBase.add(activeWindowIat);
Memory.protect(activeSlot, Process.pointerSize, 'rw-');
activeSlot.writePointer(setActiveWindow);

const initializeMap = new NativeFunction(
    address(0x44A88A), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(initializeMap);
const camera = address(0x4B4250);

function snapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x54));
  camera.add(0x34).writeU32(vector.camera_width >>> 0);
  camera.add(0x38).writeU32(vector.camera_height >>> 0);
  address(0x4B6A68).writeU32(vector.active_window >>> 0);
  const state = Memory.alloc(0x520);
  state.writeByteArray(new Uint8Array(0x520));
  state.add(0x508).writeU8(vector.state_x & 0xff);
  state.add(0x509).writeU8(vector.state_y & 0xff);
  state.add(0x51c).writeU32(vector.saved_flag >>> 0);
  initializeMap(state, ptr(0));
  return 'name=' + vector.name + ' trace=' + trace + ' fields=' +
         hex32(state.add(0x51c).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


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
        'state_x': int(row['state_x'], 16),
        'state_y': int(row['state_y'], 16),
        'camera_width': int(row['camera_width'], 16),
        'camera_height': int(row['camera_height'], 16),
        'canvas': int(row['canvas'], 16),
        'active_window': int(row['active_window'], 16),
        'saved_flag': int(row['saved_flag'], 16),
    })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def run_native(vectors, executable, working_directory, active_window_iat):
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

  source = (FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__ACTIVE_WINDOW_IAT__', hex(active_window_iat)))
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
      raise RuntimeError('map-initialization worker produced no snapshot')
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
  active_window_iat = find_import_iat(executable, 'SetActiveWindow')

  native_rows = run_native(
      vectors, executable, working_directory, active_window_iat)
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
      'suite': 'map-initialization',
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
  print('PASS: ' + str(len(vectors)) + ' map-initialization snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
