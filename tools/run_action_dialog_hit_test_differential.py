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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_hit_test.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x00469B7E,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const controls = [0x590, 0x591, 0x592];
let current = null;
let receiverBase = null;
let events = '';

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

const getCursorPosition = new NativeCallback(point => {
  point.writeS32(current.cursorX);
  point.add(4).writeS32(current.cursorY);
  event('cursor=' + hex32(current.cursorX) + ':' + hex32(current.cursorY));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const windowFromPoint = new NativeCallback((x, y) => {
  event('top-window=' + hex32(x) + ':' + hex32(y));
  return pointerAt(current.initial);
}, 'pointer', ['int', 'int'], 'stdcall');
const getWindowLong = new NativeCallback((window, index) => {
  const value = offset(window);
  let style = 0;
  if (value === current.initial) style = current.style;
  else if (value === current.parent) style = current.parentStyle;
  else if (value === current.grandparent) style = current.grandparentStyle;
  event('style=' + hex32(value) + ':' + hex32(index) + ':' + hex32(style));
  return style | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const getParent = new NativeCallback(window => {
  const value = offset(window);
  let parent = 0;
  if (value === current.initial) parent = current.parent;
  else if (value === current.parent) parent = current.grandparent;
  event('parent=' + hex32(value) + ':' + hex32(parent));
  return pointerAt(parent);
}, 'pointer', ['pointer'], 'stdcall');
const getItem = new NativeCallback((dialog, control) => {
  event('item=' + hex32(offset(dialog)) + ':' + hex32(control));
  return pointerAt(0x1000 + u32(control) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const isWindowEnabled = new NativeCallback(window => {
  const enabled = current.enabled ? 1 : 0;
  event('enabled=' + hex32(offset(window)) + ':' + hex32(enabled));
  return enabled;
}, 'int', ['pointer'], 'stdcall');
const getWindowRect = new NativeCallback((window, rectangle) => {
  const control = (offset(window) - 0x1000 - controls[0] * 4) / 4;
  const values = current.rectangles[control];
  for (let index = 0; index < 4; index++) {
    rectangle.add(index * 4).writeS32(values[index]);
  }
  event('rectangle=' + hex32(offset(window)) + ':' + hex32(values[0]) +
        ':' + hex32(values[1]) + ':' + hex32(values[2]) + ':' +
        hex32(values[3]));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const pointInRectangle = new NativeCallback((rectangle, x, y) => {
  const left = rectangle.readS32();
  const top = rectangle.add(4).readS32();
  const right = rectangle.add(8).readS32();
  const bottom = rectangle.add(12).readS32();
  const hit = x >= left && x < right && y >= top && y < bottom;
  event('contains=' + hex32(x) + ':' + hex32(y) + ':' +
        hex32(hit ? 1 : 0));
  return hit ? 1 : 0;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');

keepAlive.push(getCursorPosition, windowFromPoint, getWindowLong, getParent,
               getItem, isWindowEnabled, getWindowRect, pointInRectangle);
replaceIat('GetCursorPos', getCursorPosition);
replaceIat('WindowFromPoint', windowFromPoint);
replaceIat('GetWindowLongA', getWindowLong);
replaceIat('GetParent', getParent);
replaceIat('GetDlgItem', getItem);
replaceIat('IsWindowEnabled', isWindowEnabled);
replaceIat('GetWindowRect', getWindowRect);
replaceIat('PtInRect', pointInRectangle);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x4000);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x4000).fill(0xa5));
  object.add(0x04).writePointer(object.add(0x300));
  const hitTest = new NativeFunction(
      address(0x469b7e), 'uint8', ['pointer', 'pointer'], 'fastcall');
  const result = hitTest(object, ptr(0));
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


def signed(value):
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError('action dialog hit-test vector file is empty')
  vectors = []
  for row in rows:
    vector = {
        'name': row['name'],
        'cursorX': signed(int(row['cursorX'], 16)),
        'cursorY': signed(int(row['cursorY'], 16)),
        'initial': int(row['initial'], 16),
        'style': int(row['style'], 16),
        'parent': int(row['parent'], 16),
        'parentStyle': int(row['parentStyle'], 16),
        'grandparent': int(row['grandparent'], 16),
        'grandparentStyle': int(row['grandparentStyle'], 16),
        'enabled': int(row['enabled'], 16),
        'rectangles': [],
    }
    for control in range(3):
      prefix = 'rect' + str(control)
      vector['rectangles'].append([
          signed(int(row[prefix + edge], 16)) for edge in
          ('Left', 'Top', 'Right', 'Bottom')
      ])
    vectors.append(vector)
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
  names = ('GetCursorPos', 'WindowFromPoint', 'GetWindowLongA', 'GetParent',
           'GetDlgItem', 'IsWindowEnabled', 'GetWindowRect', 'PtInRect')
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
      raise RuntimeError('action dialog hit-test worker produced no snapshot')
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
      'suite': 'action-dialog-hit-test',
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
  print('PASS: ' + str(len(vectors)) + ' action-dialog hit-test snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
