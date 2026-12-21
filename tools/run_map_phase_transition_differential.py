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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_phase_transition.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x0044AC28
IMPORTS = ('GetClientRect',)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function textHex(pointer) {
  if (pointer.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 64; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function hashBytes(bytes) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; index++) {
    hash = Math.imul((hash ^ bytes[index]) >>> 0, 16777619) >>> 0;
  }
  return hash;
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
function makeFastcallThree(rva) {
  const code = [0x55, 0x89, 0xE5,
                0xFF, 0x75, 0x14,
                0xFF, 0x75, 0x10,
                0xFF, 0x75, 0x0C,
                0x8B, 0x4D, 0x08,
                0xE8, 0, 0, 0, 0,
                0x5D, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(16).writeS32(target.sub(trampoline.add(20)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(trampoline, 'void',
                            ['pointer', 'uint32', 'uint32', 'uint32']);
}

const initializeCheckerboard = new NativeCallback((object, value) => {
  trace += 'checkerboard=' + hex32(value) + ';';
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const pumpMessages = new NativeCallback(() => {
  trace += 'pump;';
}, 'void', [], 'mscdecl');
const refreshColumn = new NativeCallback((object, x, y, width, height) => {
  trace += 'refresh=' + hex32(x & 0xFF) + ':' + hex32(y & 0xFF) + ':' +
      hex32(width & 0xFF) + ':' + hex32(height & 0xFF) + ';';
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(current.top);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(current.bottom);
  trace += 'client=' + hex32(window) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const retainFrame = new NativeCallback(() => {
  trace += 'retain;';
}, 'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  trace += 'release;';
}, 'void', [], 'mscdecl');
const offsetText = new NativeCallback(
    (left, top, right, bottom, width, offset, mode, text, flag) => {
  trace += 'offset=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
      ':' + hex32(bottom) + ':' + hex32(width) + ':' + hex32(offset) + ':' +
      hex32(mode) + ':' + textHex(text) + ':' + hex32(flag) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'pointer',
            'uint'], 'mscdecl');
const configureSurface = new NativeCallback((state, color, tail) => {
  trace += 'configure=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawText = new NativeCallback(
    (rectangle, halfWidth, height, text, center, topLeft, length) => {
  trace += 'draw=' + hex32(rectangle.readS32()) + ':' +
      hex32(rectangle.add(4).readS32()) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(halfWidth) + ':' +
      hex32(height) + ':' + textHex(text) + ':' + hex32(center) + ':' +
      hex32(topLeft) + ':' + hex32(length) + ';';
}, 'void', ['pointer', 'int', 'int', 'pointer', 'uint', 'uint', 'uint'],
   'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  trace += 'deadline=' + hex32(amount) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitForDeadline = new NativeCallback(() => {
  trace += 'wait;';
}, 'void', [], 'mscdecl');
const clearUnitAction = new NativeCallback((record, mask) => {
  record.add(0x0D).writeU8(record.add(0x0D).readU8() & (~mask & 0xFF));
  trace += 'clear;';
}, 'void', ['pointer', 'uint'], 'mscdecl');
const renderMap = new NativeCallback(() => {
  trace += 'map;';
}, 'void', [], 'mscdecl');
const restoreCamera = new NativeCallback(object => {
  object.add(0x6D).writeU8(0xFF);
  trace += 'camera=ff;';
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(initializeCheckerboard, pumpMessages, refreshColumn,
               getClientRect, retainFrame, releaseFrame, offsetText,
               configureSurface, drawText, setDeadline, waitForDeadline,
               clearUnitAction, renderMap, restoreCamera);
Interceptor.replace(address(0x451CEA),
                    makeThiscallCallbackWrapper(initializeCheckerboard, 1));
Interceptor.replace(address(0x47EAC4),
                    makeCdeclCallbackWrapper(pumpMessages, 0));
Interceptor.replace(address(0x453B48),
                    makeThiscallCallbackWrapper(refreshColumn, 4));
Interceptor.replace(address(0x41E5DB),
                    makeCdeclCallbackWrapper(retainFrame, 0));
Interceptor.replace(address(0x41ECF8),
                    makeCdeclCallbackWrapper(offsetText, 9));
Interceptor.replace(address(0x47D239),
                    makeCdeclCallbackWrapper(configureSurface, 3));
Interceptor.replace(address(0x41E9B4),
                    makeCdeclCallbackWrapper(drawText, 7));
Interceptor.replace(address(0x41E5F6),
                    makeCdeclCallbackWrapper(releaseFrame, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0),
                    makeCdeclCallbackWrapper(waitForDeadline, 0));
Interceptor.replace(address(0x406690),
                    makeThiscallCallbackWrapper(clearUnitAction, 1));
Interceptor.replace(address(0x44A88A),
                    makeThiscallCallbackWrapper(renderMap, 0));
Interceptor.replace(address(0x451DAB),
                    makeThiscallCallbackWrapper(restoreCamera, 0));
const clientSlot = moduleBase.add(iat.GetClientRect);
Memory.protect(clientSlot, Process.pointerSize, 'rw-');
clientSlot.writePointer(getClientRect);

const renderPhase = makeFastcallThree(0x44AC28);
const camera = address(0x4B4250);
const units = address(0x4B2C50);

function snapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x1B90));
  camera.add(0x14).writeU32(vector.camera_x >>> 0);
  camera.add(0x18).writeU32(vector.camera_y >>> 0);
  address(0x4B6A68).writeU32(0x60000000);

  const unitBytes = new Uint8Array(0x73 * 0x24);
  for (let index = 0; index < unitBytes.length; index++) {
    unitBytes[index] = (index * 37 + Math.floor(index / 0x24)) & 0xFF;
  }
  units.writeByteArray(unitBytes);

  const state = Memory.alloc(0x520);
  state.writeByteArray(new Uint8Array(0x520).fill(0xA5));
  state.add(3).writeU8(vector.maximum_stage);
  renderPhase(state, vector.stage, vector.enemy_phase,
              vector.preserve_units);

  const stateBytes = new Uint8Array(state.readByteArray(0x520));
  const cameraBytes = new Uint8Array(camera.readByteArray(0x54));
  const finalUnitBytes = new Uint8Array(units.readByteArray(unitBytes.length));
  return 'name=' + vector.name + ' trace=' + trace +
      ' state=' + hex32(hashBytes(stateBytes)) +
      ' camera=' + hex32(hashBytes(cameraBytes)) + ':' +
      hex32(camera.add(0x6D).readU8()) + ' units=' +
      hex32(hashBytes(finalUnitBytes));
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


def find_import_iat(executable, symbols):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  found = {}
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name and imported.name.decode('ascii') in symbols:
        name = imported.name.decode('ascii')
        found[name] = imported.address - image.OPTIONAL_HEADER.ImageBase
  missing = set(symbols) - set(found)
  if missing:
    raise RuntimeError('missing imports: ' + ', '.join(sorted(missing)))
  return found


def signed32(value):
  return value - (1 << 32) if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in source:
    number = lambda name: int(row[name], 16)
    vectors.append({
        'name': row['case'],
        'maximum_stage': number('max_stage'),
        'stage': number('stage'),
        'enemy_phase': signed32(number('enemy_phase')),
        'preserve_units': signed32(number('preserve_units')),
        'camera_x': signed32(number('camera_x')),
        'camera_y': signed32(number('camera_y')),
        'left': signed32(number('client_left')),
        'top': signed32(number('client_top')),
        'right': signed32(number('client_right')),
        'bottom': signed32(number('client_bottom')),
    })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def run_native(vectors, executable, working_directory, iat):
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
    if not finished.wait(60):
      raise RuntimeError('map-phase-transition worker produced no snapshot')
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
  iat = find_import_iat(executable, IMPORTS)

  native_rows = run_native(vectors, executable, working_directory, iat)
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
      'suite': 'map-phase-transition',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{PROCEDURE:08X}'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' map-phase-transition snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
