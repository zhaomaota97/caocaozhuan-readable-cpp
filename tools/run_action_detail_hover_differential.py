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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_detail_hover.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function controlIndex(id) {
  if (id >= 0x56f && id <= 0x575 && (id - 0x56f) % 3 === 0) {
    return (id - 0x56f) / 3;
  }
  if (id === 0x579) return 0;
  if (id === 0x578) return 1;
  if (id === 0x57a) return 2;
  return -1;
}
function controlPointer(id) {
  return ptr((0x700000 + id * 4) >>> 0);
}
function controlId(control) {
  return ((control.toUInt32() - 0x700000) / 4) | 0;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getCursorPos = new NativeCallback(point => {
  point.writeU32(current.cursor_x >>> 0);
  point.add(4).writeU32(current.cursor_y >>> 0);
  event('cursor=' + hex32(current.cursor_x) + ':' +
        hex32(current.cursor_y));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const windowFromPoint = new NativeCallback((x, y) => {
  event('window-from-point=' + hex32(x) + ':' + hex32(y));
  return ptr(current.window >>> 0);
}, 'pointer', ['int', 'int'], 'stdcall');
const getParent = new NativeCallback(window => {
  event('parent=' + hex32(window.toUInt32()));
  return ptr(current.window_parent >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const getItem = new NativeCallback((_parent, id) => {
  event('get=' + hex32(id));
  return controlPointer(id);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const getWindowRect = new NativeCallback((control, rectangle) => {
  const id = controlId(control);
  const row = controlIndex(id);
  const cursorX = current.cursor_x | 0;
  const cursorY = current.cursor_y | 0;
  let values;
  if (row >= 0 && row === current.hover_index) {
    values = [cursorX - 10, cursorY - 10, cursorX + 10, cursorY + 10];
  } else {
    values = [1000 + row * 20, 1000 + row * 20,
              1010 + row * 20, 1010 + row * 20];
  }
  for (let index = 0; index < 4; index += 1) {
    rectangle.add(index * 4).writeS32(values[index]);
  }
  event('rect=' + hex32(id) + ':' + hex32(values[0]) + ':' +
        hex32(values[1]) + ':' + hex32(values[2]) + ':' +
        hex32(values[3]));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const pointInRectangle = new NativeCallback((rectangle, x, y) => {
  const left = rectangle.readS32();
  const top = rectangle.add(4).readS32();
  const right = rectangle.add(8).readS32();
  const bottom = rectangle.add(12).readS32();
  const result = x >= left && y >= top && x < right && y < bottom;
  event('point-in-rect=' + hex32(x) + ':' + hex32(y) + ':' +
        (result ? '1' : '0'));
  return result ? 1 : 0;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');
const setCapture = new NativeCallback(window => {
  event('capture=' + hex32(window.toUInt32()));
  return ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const redraw = new NativeCallback((window, rectangle, region, flags) => {
  event('redraw=' + hex32(controlId(window)) + ':' +
        hex32(rectangle.toUInt32()) + ':' + hex32(region.toUInt32()) + ':' +
        hex32(flags));
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
const getCapture = new NativeCallback(() => {
  event('get-capture');
  return ptr(current.capture >>> 0);
}, 'pointer', [], 'stdcall');
const releaseCapture = new NativeCallback(() => {
  event('release-capture');
  return 1;
}, 'int', [], 'stdcall');
const constructDialogStack = new NativeCallback(receiver => {
  event('construct-dialog-stack');
  return receiver;
}, 'pointer', ['pointer'], 'thiscall');
const openStackDialog = new NativeCallback(
    (receiver, parent, index, value28, value29) => {
      event('dialog-stack-open=' + hex32(parent.toUInt32()) + ':' +
            hex32(index) + ':' + hex32(value28 & 0xff) + ':' +
            hex32(value29 & 0xff));
      return 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'thiscall');
const destroyDialogStack = new NativeCallback(receiver => {
  event('destroy-dialog-stack');
  return 0;
}, 'uint', ['pointer'], 'thiscall');

keepAlive.push(getCursorPos, windowFromPoint, getParent, getItem,
               getWindowRect, pointInRectangle, setCapture, redraw,
               getCapture, releaseCapture, constructDialogStack,
               openStackDialog, destroyDialogStack);
for (const name of ['GetCursorPos', 'WindowFromPoint', 'GetParent',
                    'GetDlgItem', 'GetWindowRect', 'PtInRect', 'SetCapture',
                    'RedrawWindow', 'GetCapture', 'ReleaseCapture']) {
  const callbacks = {GetCursorPos: getCursorPos,
                     WindowFromPoint: windowFromPoint,
                     GetParent: getParent, GetDlgItem: getItem,
                     GetWindowRect: getWindowRect, PtInRect: pointInRectangle,
                     SetCapture: setCapture, RedrawWindow: redraw,
                     GetCapture: getCapture, ReleaseCapture: releaseCapture};
  replaceIat(name, callbacks[name]);
}
Interceptor.replace(address(0x40dec0), constructDialogStack);
Interceptor.replace(address(0x4700c4), openStackDialog);
Interceptor.replace(address(0x40df20), destroyDialogStack);
Interceptor.attach(address(0x40bef7), {
  onEnter(args) {
    event('open-row=' + hex32(args[0].toUInt32()) + ':' +
          hex32(args[1].toUInt32()) + ':' + hex32(args[2].toUInt32()) + ':' +
          hex32(args[3].toUInt32()));
  }
});

function snapshot(vector) {
  current = vector;
  events = '';
  const state = Memory.alloc(1);
  state.writeU8(vector.state & 0xff);
  let result = 0;
  if (vector.operation === 0x47733c) {
    result = new NativeFunction(address(0x47733c), 'uint', ['pointer'],
                                'mscdecl')(ptr(vector.parent >>> 0));
    result &= 0xff;
  } else if (vector.operation === 0x477442) {
    result = new NativeFunction(address(0x477442), 'int',
                                ['pointer', 'uint'], 'mscdecl')(
        ptr(vector.parent >>> 0), vector.parameter >>> 0) >>> 0;
  } else if (vector.operation === 0x47748b) {
    new NativeFunction(address(0x47748b), 'void', ['pointer', 'pointer'],
                       'mscdecl')(ptr(vector.parent >>> 0), state);
  } else if (vector.operation === 0x47753d) {
    const selected = vector.cursor_x >>> 0;
    const actionIndex = vector.cursor_y >>> 0;
    address(0x4b7504).writeU32(selected);
    address(0x4b6cf0).add(selected * 4).writeU32(actionIndex);
    const record = address(0x4a1b68).add(actionIndex * 0x48);
    record.writeByteArray(new Uint8Array(0x48));
    const row = vector.hover_index;
    if (row < 3) {
      record.add(0x2e + row * 3).writeU8(vector.capture & 0xff);
      record.add(0x2f + row * 3).writeU8(vector.state & 0xff);
      record.add(0x30 + row * 3).writeU8(vector.parameter & 0xff);
    }
    new NativeFunction(address(0x47753d), 'void',
                       ['pointer', 'pointer', 'uint'], 'thiscall')(
        ptr(0), ptr(vector.window >>> 0), row);
  } else if (vector.operation === 0x40bef7) {
    new NativeFunction(address(0x40bef7), 'void',
                       ['pointer', 'uint', 'uint', 'uint'], 'mscdecl')(
        ptr(vector.parent >>> 0), vector.parameter >>> 0,
        vector.cursor_x >>> 0, vector.cursor_y >>> 0);
  } else {
    throw new Error('unknown action detail hover operation');
  }
  return 'name=' + vector.case + ' events=' + events +
      ' result=' + hex32(result) + ' state=' + hex32(state.readU8());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'cursor_x', 'cursor_y', 'parent', 'window',
          'window_parent', 'hover_index', 'parameter', 'state', 'capture')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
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
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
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
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      else:
        payloads.append(payload)
      finished.set()

  names = ('GetCursorPos', 'WindowFromPoint', 'GetParent', 'GetDlgItem',
           'GetWindowRect', 'PtInRect', 'SetCapture', 'RedrawWindow',
           'GetCapture', 'ReleaseCapture')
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
    if not finished.wait(30):
      raise RuntimeError('action-detail hover worker produced no snapshot')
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + expected)
        print('native: ' + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-detail-hover',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0040BEF7', '0x0047733C', '0x00477442',
                    '0x0047748B', '0x0047753D'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-detail hover snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
