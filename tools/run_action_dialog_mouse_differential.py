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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_mouse.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046A77F, 0x0046A7E8, 0x0046A852)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
let current = null;
let receiverBase = null;
let events = '';
let vtable = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function pointerAt(value) {
  return value === 0 ? ptr(0) : receiverBase.add(value);
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getWindowLong = new NativeCallback((window, index) => {
  const value = offset(window);
  let style = 0;
  if (value === current.window) style = current.style;
  else if (value === current.parent) style = current.parentStyle;
  event('style=' + hex32(value) + ':' + hex32(index) + ':' + hex32(style));
  return style | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const getParent = new NativeCallback(window => {
  const value = offset(window);
  const parent = value === current.window ? current.parent : 0;
  event('parent=' + hex32(value) + ':' + hex32(parent));
  return pointerAt(parent);
}, 'pointer', ['pointer'], 'stdcall');
const findOwner = new NativeCallback(window => {
  const windowPointer = ptr(u32(window));
  const owner = current.ownerResult === 0 ? 0 : 0x2000;
  event('owner=' + hex32(offset(windowPointer)) + ':' + hex32(owner));
  return pointerAt(owner);
}, 'pointer', ['int'], 'mscdecl');
const hitTest = new NativeCallback(_receiver => {
  event('hit=' + hex32(current.hitResult));
  return current.hitResult & 0xff;
}, 'uint8', ['pointer'], 'thiscall');
const invokeSelection = new NativeCallback((receiver, selection) => {
  event('virtual=' + hex32(offset(receiver)) + ':' + hex32(selection));
}, 'void', ['pointer', 'uint8'], 'thiscall');
const getCapture = new NativeCallback(() => {
  const captured = current.captureMatches ? current.window : 0x1800;
  event('get-capture=' + hex32(captured));
  return pointerAt(captured);
}, 'pointer', [], 'stdcall');
const setCapture = new NativeCallback(window => {
  event('set-capture=' + hex32(offset(window)));
  return window;
}, 'pointer', ['pointer'], 'stdcall');
const releaseCapture = new NativeCallback(() => {
  event('release-capture');
  return 1;
}, 'int', [], 'stdcall');

keepAlive.push(getWindowLong, getParent, findOwner, hitTest, invokeSelection,
               getCapture, setCapture, releaseCapture);
replaceIat('GetWindowLongA', getWindowLong);
replaceIat('GetParent', getParent);
replaceIat('GetCapture', getCapture);
replaceIat('SetCapture', setCapture);
replaceIat('ReleaseCapture', releaseCapture);
Interceptor.replace(address(0x46e7e6), findOwner);
Interceptor.replace(address(0x469b7e), hitTest);
Interceptor.flush();

function invoke(vector, object) {
  if (vector.operation === 0) {
    return new NativeFunction(
        address(0x46a77f), 'uint32', ['pointer'], 'thiscall')(object);
  }
  if (vector.operation === 1) {
    return new NativeFunction(
        address(0x46a7e8), 'uint32', ['pointer', 'uint32', 'uint32'],
        'thiscall')(object, 0xdeadbeef, vector.parameter >>> 0);
  }
  return new NativeFunction(
      address(0x46a852), 'uint32', ['pointer', 'uint32', 'uint32'],
      'thiscall')(object, 0xdeadbeef, vector.parameter >>> 0);
}

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x4000);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x4000).fill(0xa5));
  vtable = Memory.alloc(8);
  vtable.add(0x04).writePointer(invokeSelection);
  object.writePointer(vtable);
  object.add(0x04).writePointer(object.add(vector.window));
  object.add(0x2c).writeU32(vector.receiver28);
  const result = invoke(vector, object);
  return events + 'result=' + hex32(result);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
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


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError('action dialog mouse vector file is empty')
  vectors = []
  for row in rows:
    vectors.append({
        'name': row['name'],
        'operation': int(row['operation'], 16),
        'parameter': int(row['parameter'], 16),
        'receiver28': int(row['receiver28'], 16),
        'window': int(row['window'], 16),
        'style': int(row['style'], 16),
        'parent': int(row['parent'], 16),
        'parentStyle': int(row['parentStyle'], 16),
        'ownerResult': int(row['ownerResult'], 16),
        'hitResult': int(row['hitResult'], 16),
        'captureMatches': int(row['captureMatches'], 16),
    })
  return vectors


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  wanted = imported_name.encode('ascii')
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == wanted:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
  names = ('GetWindowLongA', 'GetParent', 'GetCapture', 'SetCapture',
           'ReleaseCapture')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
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
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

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
      raise RuntimeError('action dialog mouse worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        name = vectors[index]['name'] if index < len(vectors) else '<extra>'
        print('mismatch at row ' + str(index) + ': ' + name)
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-mouse',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'procedures': [f'0x{value:08X}' for value in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-dialog mouse snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
