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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_object_drag.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x00460EC2,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const getCaptureIat = __GET_CAPTURE_IAT__;
const releaseCaptureIat = __RELEASE_CAPTURE_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function replaceIat(slotRva, replacement) {
  const slot = moduleBase.add(slotRva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const selectSurface = new NativeCallback(surface => {
  trace += 'select=' + hex32(surface) + ';';
}, 'void', ['int'], 'mscdecl');
const drawBorder = new NativeCallback((left, top, right, bottom, restore) => {
  trace += 'border=' + hex32(left) + ':' + hex32(top) + ':' + hex32(right) +
           ':' + hex32(bottom) + ':' + hex32(restore) + ';';
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');
const resetDistance = new NativeCallback(object => {
  trace += 'reset;';
  object.add(0x38).writeU32(object.add(0x18).readU32());
  object.add(0x3c).writeU32(object.add(0x1c).readU32());
  object.add(0x40).writeU32(object.add(0x20).readU32());
  object.add(0x44).writeU32(object.add(0x24).readU32());
}, 'void', ['pointer'], 'thiscall');
const getCapture = new NativeCallback(() => {
  trace += 'getcapture;';
  return ptr(current.capture_result >>> 0);
}, 'pointer', [], 'stdcall');
const releaseCapture = new NativeCallback(() => {
  trace += 'release;';
  return 1;
}, 'int', [], 'stdcall');
keepAlive.push(selectSurface, drawBorder, resetDistance, getCapture,
               releaseCapture);
Interceptor.replace(address(0x47CAE3), selectSurface);
Interceptor.replace(address(0x4611FA), drawBorder);
Interceptor.replace(address(0x460D59), resetDistance);
replaceIat(getCaptureIat, getCapture);
replaceIat(releaseCaptureIat, releaseCapture);

const drag = new NativeFunction(
    address(0x460EC2), 'void', ['pointer', 'pointer', 'uint'], 'thiscall');
keepAlive.push(drag);

function snapshot(vector) {
  current = vector;
  trace = '';
  const object = Memory.alloc(0x60);
  for (let index = 0; index < 0x60; index += 1) {
    object.add(index).writeU8((vector.seed + index * 7 + 3) & 0xff);
  }
  object.add(0x00).writeU32(vector.active >>> 0);
  object.add(0x08).writeU32(vector.old_x >>> 0);
  object.add(0x0c).writeU32(vector.old_y >>> 0);
  object.add(0x18).writeU32(vector.min_left >>> 0);
  object.add(0x1c).writeU32(vector.min_top >>> 0);
  object.add(0x20).writeU32(vector.max_right >>> 0);
  object.add(0x24).writeU32(vector.max_bottom >>> 0);
  object.add(0x28).writeU32(vector.current_left >>> 0);
  object.add(0x2c).writeU32(vector.current_top >>> 0);
  object.add(0x30).writeU32(vector.current_right >>> 0);
  object.add(0x34).writeU32(vector.current_bottom >>> 0);
  object.add(0x38).writeU32(vector.current_left >>> 0);
  object.add(0x3c).writeU32(vector.current_top >>> 0);
  object.add(0x40).writeU32(vector.current_right >>> 0);
  object.add(0x44).writeU32(vector.current_bottom >>> 0);
  object.add(0x48).writeU32(vector.width >>> 0);
  object.add(0x4c).writeU32(vector.height >>> 0);
  drag(object, ptr(vector.window >>> 0),
       ((vector.new_y << 16) | vector.new_x) >>> 0);
  let fields = '';
  for (let offset = 0; offset < 0x60; offset += 4) {
    if (offset !== 0) fields += ':';
    fields += hex32(object.add(offset).readU32());
  }
  return 'name=' + vector.case + ' trace=' + trace + ' fields=' + fields;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('seed', 'active', 'new_x', 'new_y', 'old_x', 'old_y',
          'current_left', 'current_top', 'current_right', 'current_bottom',
          'min_left', 'min_top', 'max_right', 'max_bottom', 'width', 'height',
          'window', 'capture_result')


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
  for entry in image.DIRECTORY_ENTRY_IMPORT:
    for imported in entry.imports:
      if imported.name and imported.name.decode('ascii') == symbol:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError('missing import: ' + symbol)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in rows:
    vector = {'case': row['case']}
    for field in FIELDS:
      source = 'object_seed' if field == 'seed' else field
      vector[field] = int(row[source], 16)
    vectors.append(vector)
  return vectors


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
            .replace('__GET_CAPTURE_IAT__', str(
                find_import_iat(executable, 'GetCapture')))
            .replace('__RELEASE_CAPTURE_IAT__', str(
                find_import_iat(executable, 'ReleaseCapture'))))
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
      raise RuntimeError('window object drag worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["case"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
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
        'suite': 'window-object-drag',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [f'0x{procedure:08X}' for procedure in PROCEDURES],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window object drag snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
