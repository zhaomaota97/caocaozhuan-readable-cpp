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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_object_state.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const showWindowIat = __SHOW_WINDOW_IAT__;
const setCaptureIat = __SET_CAPTURE_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function crc32(source, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= source.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}
function hexBytes(source, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += source.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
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
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window.toUInt32()) + ':' + hex32(command) + ';';
  return current.show_result | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
keepAlive.push(showWindow);
const showSlot = moduleBase.add(showWindowIat);
Memory.protect(showSlot, Process.pointerSize, 'rw-');
showSlot.writePointer(showWindow);

const captureWindow = new NativeCallback((window) => {
  trace += 'capture=' + hex32(window.toUInt32()) + ';';
  return ptr(current.capture_result >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(captureWindow);
const captureSlot = moduleBase.add(setCaptureIat);
Memory.protect(captureSlot, Process.pointerSize, 'rw-');
captureSlot.writePointer(captureWindow);

const selectSurface = new NativeCallback((surfaceIndex) => {
  trace += 'select=' + hex32(surfaceIndex >>> 0) + ';';
}, 'void', ['int'], 'mscdecl');
const fillRectangle = new NativeCallback(
    (left, top, width, height, mode, color) => {
      trace += 'fill=' + hex32(left >>> 0) + ':' + hex32(top >>> 0) + ':' +
          hex32(width >>> 0) + ':' + hex32(height >>> 0) + ':' +
          hex32(mode >>> 0) + ':' + hex32(color >>> 0) + ';';
    }, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');
keepAlive.push(selectSurface, fillRectangle);
Interceptor.replace(address(0x47cae3), selectSurface);
Interceptor.replace(address(0x41e6a3), fillRectangle);

const hide = new NativeFunction(address(0x460b9e), 'void', ['pointer'],
                                'thiscall');
const resetDistance = new NativeFunction(address(0x460d59), 'void',
                                         ['pointer'], 'thiscall');
const initializeDistance = new NativeFunction(
    address(0x461c20), 'pointer', ['pointer'], 'thiscall');
const resetFlags = new NativeFunction(address(0x461c40), 'pointer',
                                      ['pointer'], 'thiscall');
const condition508 = new NativeFunction(address(0x461c70), 'pointer', ['uint'],
                                        'thiscall');
const condition50c = new NativeFunction(address(0x461c90), 'pointer', ['uint'],
                                        'thiscall');
const word34 = new NativeFunction(address(0x455f7c), 'uint', ['pointer'],
                                  'thiscall');
const word38 = new NativeFunction(address(0x455fa3), 'uint', ['pointer'],
                                  'thiscall');
const drawFrame = new NativeFunction(address(0x460c6c), 'void', ['pointer'],
                                     'thiscall');
const captureAtPoint = new NativeFunction(
    address(0x460cb1), 'void', ['pointer', 'pointer', 'uint'], 'thiscall');
keepAlive.push(hide, resetDistance, initializeDistance, resetFlags,
               condition508, condition50c, word34, word38, drawFrame,
               captureAtPoint);

function snapshot(vector) {
  current = vector;
  trace = '';
  const object = Memory.alloc(0x60);
  const condition = address(0x4b3d08);
  const geometry = address(0x4b4250);
  for (let index = 0; index < 0x60; index += 1) {
    object.add(index).writeU8((vector.object_seed + index * 7 + 3) & 0xff);
  }
  for (let index = 0; index < 0x520; index += 1) {
    condition.add(index).writeU8((vector.object_seed * 3) & 0xff);
  }
  for (let index = 0; index < 0x40; index += 1) {
    geometry.add(index).writeU8((vector.object_seed * 5) & 0xff);
  }
  object.add(0x08).writeU32(vector.object_marker >>> 0);
  object.add(0x34).writeU32(vector.map_width >>> 0);
  object.add(0x38).writeU32(vector.map_height >>> 0);
  condition.add(0x50c).writeU32(vector.rect_left >>> 0);
  condition.add(0x510).writeU32(vector.rect_top >>> 0);
  condition.add(0x514).writeU32(vector.rect_right >>> 0);
  condition.add(0x518).writeU32(vector.rect_bottom >>> 0);
  condition.add(0x508).writeU8(vector.packed_column & 0xff);
  condition.add(0x509).writeU8(vector.packed_row & 0xff);
  geometry.add(0x34).writeU32(vector.map_width >>> 0);
  geometry.add(0x38).writeU32(vector.map_height >>> 0);
  address(0x4b5ff0).writePointer(ptr(vector.main_window >>> 0));
  address(0x486870).writeU32(vector.frame_x >>> 0);
  address(0x486874).writeU32(vector.frame_y >>> 0);
  address(0x486878).writeU32(vector.frame_width >>> 0);
  address(0x48687c).writeU32(vector.frame_height >>> 0);

  let result = 0;
  let pointerResult = '';
  if (vector.operation === 0x460b9e) {
    hide(object);
  } else if (vector.operation === 0x460d59) {
    resetDistance(object);
  } else if (vector.operation === 0x461c20) {
    const returned = initializeDistance(object);
    pointerResult = returned.equals(object) ? 'self' : hex32(returned.toUInt32());
  } else if (vector.operation === 0x461c40) {
    const returned = resetFlags(object);
    pointerResult = returned.equals(object) ? 'self' : hex32(returned.toUInt32());
  } else if (vector.operation === 0x460c6c) {
    drawFrame(object);
  } else if (vector.operation === 0x460cb1) {
    captureAtPoint(object, ptr(vector.main_window >>> 0),
                   vector.packed_point >>> 0);
  } else if (vector.operation === 0x461c70) {
    const returned = condition508(0x4b3d08);
    pointerResult = returned.equals(address(0x4b3d08).add(0x508)) ?
        'global+00000508' : hex32(returned.toUInt32());
  } else if (vector.operation === 0x461c90) {
    const returned = condition50c(0x4b3d08);
    pointerResult = returned.equals(address(0x4b3d08).add(0x50c)) ?
        'global+0000050c' : hex32(returned.toUInt32());
  } else if (vector.operation === 0x455f7c) {
    result = word34(object) >>> 0;
  } else if (vector.operation === 0x455fa3) {
    result = word38(object) >>> 0;
  } else {
    throw new Error('unknown window object state operation');
  }
  return 'name=' + vector.case + ' ret=' +
      (pointerResult || hex32(result)) + ' trace=' + trace + ' object=' +
      hex32(crc32(object, 0x60)) + ' bytes=' + hexBytes(object, 0x60);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'object_seed', 'object_marker', 'packed_column',
          'packed_row', 'map_width', 'map_height', 'rect_left', 'rect_top',
          'rect_right', 'rect_bottom', 'main_window', 'show_result',
          'packed_point', 'frame_x', 'frame_y', 'frame_width',
          'frame_height', 'capture_result')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, symbol):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for entry in image.DIRECTORY_ENTRY_IMPORT:
    for imported in entry.imports:
      if imported.name and imported.name.decode('ascii') == symbol:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError('missing import: ' + symbol)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{'case': row['case'], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('stacktrace') or
                    repr(message))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__SHOW_WINDOW_IAT__', str(
                find_import_iat(executable, 'ShowWindow')))
            .replace('__SET_CAPTURE_IAT__', str(
                find_import_iat(executable, 'SetCapture'))))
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
      raise RuntimeError('window object state worker produced no snapshot')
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print(f'mismatch at row {index}: C++={actual!r} native={expected!r}')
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
        'suite': 'window-object-state',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00460B9E', '0x00460D59', '0x00461C20',
                      '0x00461C40', '0x00461C70', '0x00461C90',
                      '0x00455F7C', '0x00455FA3', '0x00460C6C',
                      '0x00460CB1'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window object state snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
