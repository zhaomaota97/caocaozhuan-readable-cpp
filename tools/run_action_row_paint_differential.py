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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_row_paint.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const dialogWindow = 0x11110000;
const parentWindow = 0x22220000;
const rootWindow = 0x44440000;
const controlWindow = 0x33330000;
const deviceContext = 0x00070000;
const brushHandle = 0x00abcdef;
const whitePen = 0x00400000;
const columnPen = 0x00500000;
const previousPen = 0x00900000;
let current = null;
let object = null;
let events = '';
let selectCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function label(pointer) {
  if (pointer === null || pointer === undefined) return 'null';
  const value = u32(pointer);
  if (value === 0) return 'null';
  if (object !== null && value === u32(object)) return 'object';
  if (value === dialogWindow) return 'dialog';
  if (value === parentWindow) return 'parent';
  if (value === rootWindow) return 'root';
  if (value === controlWindow) return 'control';
  if (value === deviceContext) return 'dc';
  if (value === brushHandle) return 'brush';
  if (value === whitePen) return 'white';
  if (value === columnPen) return 'column';
  if (value === previousPen) return 'previous';
  if (value === 0x00800000) return 'secondary';
  if (value === 0x4b6168) return 'r0';
  if (value === 0x4b6274) return 'r1';
  if (value === 0x4b6380) return 'r2';
  if (value === 0x4b648c) return 'r3';
  return hex32(value);
}
function rectangleText(pointer) {
  if (pointer.isNull()) return 'null';
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(':');
}
function event(value) { events += value; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}
function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  stub.add(code.length - 2).writeU16(argumentCount * 4);
  keepAlive.push(stub);
  return stub;
}

const initialize = new NativeCallback((_resource, width, height) => {
  event('init:r' + current.init_index + ':' + width + ':' + height + ';');
  ++current.init_index;
  return 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const cleanup = new NativeCallback(callback => {
  event('cleanup:cleanup;');
  return 0;
}, 'int', ['uint'], 'mscdecl');
const queryRectangle = new NativeCallback((_object, output) => {
  output.writeS32(current.rect_left | 0);
  output.add(4).writeS32(current.rect_top | 0);
  output.add(8).writeS32(current.rect_right | 0);
  output.add(12).writeS32(current.rect_bottom | 0);
  event('rect:object:' + rectangleText(output) + ';');
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const queryCount = new NativeCallback(_object => {
  event('count:object:' + hex32(current.item_count) + ';');
  return current.item_count | 0;
}, 'int', ['pointer'], 'mscdecl');
const drawTiled = new NativeCallback(
    (_resource, dc, color, rectangle, point, mode) => {
  event('tile:r' + current.resource_index + ':' + label(dc) + ':' +
        hex32(color) + ':' + rectangleText(rectangle) + ':' +
        (point.isNull() ? 'null' : hex32(point.readS32()) + ':' +
         hex32(point.add(4).readS32())) + ':' + hex32(mode) + ';');
  return current.tiled_result | 0;
}, 'uint',
['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'int'], 'mscdecl');

const getWindowLong = new NativeCallback((window, index) => {
  let style = 0;
  if (u32(window) === dialogWindow) style = current.dialog_style;
  if (u32(window) === parentWindow) style = current.parent_style;
  event('getlong:' + label(window) + ':' + hex32(index) + ':' +
        hex32(style) + ';');
  return style | 0;
}, 'int', ['pointer', 'int'], 'mscdecl');
const getParent = new NativeCallback(window => {
  let result = 0;
  if (u32(window) === dialogWindow) result = parentWindow;
  if (u32(window) === parentWindow) result = rootWindow;
  event('parent:' + label(window) + ':' + label(result) + ';');
  return ptr(result);
}, 'pointer', ['pointer'], 'mscdecl');
const clientToScreen = new NativeCallback((window, point) => {
  event('c2s:' + label(window) + ':' + hex32(point.readS32()) + ':' +
        hex32(point.add(4).readS32()));
  point.writeS32(current.point_x | 0);
  point.add(4).writeS32(current.point_y | 0);
  event(':' + hex32(point.readS32()) + ':' +
        hex32(point.add(4).readS32()) + ';');
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const screenToClient = new NativeCallback((window, point) => {
  event('s2c:' + label(window) + ':' + hex32(point.readS32()) + ':' +
        hex32(point.add(4).readS32()));
  point.writeS32(7);
  point.add(4).writeS32(9);
  event(':00000007:00000009;');
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const createSolidBrush = new NativeCallback(color => {
  event('brush:' + hex32(color) + ':' + label(brushHandle) + ';');
  return ptr(brushHandle);
}, 'pointer', ['uint'], 'mscdecl');
const fillRectangle = new NativeCallback((dc, rectangle, brush) => {
  event('fill:' + label(dc) + ':' + rectangleText(rectangle) + ':' +
        label(brush) + ';');
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const deleteObject = new NativeCallback(value => {
  event('delete:' + label(value) + ';');
  return 1;
}, 'int', ['pointer'], 'mscdecl');
const createPen = new NativeCallback((style, width, color) => {
  const pen = u32(color) === 0x00ffffff ? whitePen : columnPen;
  event('pen:' + hex32(style) + ':' + hex32(width) + ':' + hex32(color) +
        ':' + label(pen) + ';');
  return ptr(pen);
}, 'pointer', ['int', 'int', 'uint'], 'mscdecl');
const selectObject = new NativeCallback((dc, value) => {
  ++selectCalls;
  const result = selectCalls === 1 ? previousPen : 0x00800000;
  event('select:' + label(dc) + ':' + label(value) + ':' + label(result) + ';');
  return ptr(result);
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const moveTo = new NativeCallback((dc, x, y, previous) => {
  event('move:' + label(dc) + ':' + hex32(x) + ':' + hex32(y) + ':' +
        label(previous) + ';');
  return 1;
}, 'int', ['pointer', 'int', 'int', 'pointer'], 'mscdecl');
const lineTo = new NativeCallback((dc, x, y) => {
  event('line:' + label(dc) + ':' + hex32(x) + ':' + hex32(y) + ';');
  return 1;
}, 'int', ['pointer', 'int', 'int'], 'mscdecl');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send:' + label(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam) + ':' +
        hex32(current.column_width) + ';');
  return ptr(current.column_width >>> 0);
}, 'pointer', ['pointer', 'uint', 'pointer', 'pointer'], 'mscdecl');

keepAlive.push(initialize, cleanup, queryRectangle, queryCount, drawTiled,
               getWindowLong, getParent, clientToScreen, screenToClient,
               createSolidBrush, fillRectangle, deleteObject, createPen,
               selectObject, moveTo, lineTo, sendMessage);
Interceptor.replace(address(0x0040ac82), makeThiscallReplacement(initialize, 2));
Interceptor.replace(address(0x00481100), cleanup);
Interceptor.replace(address(0x00464239), makeThiscallReplacement(queryRectangle, 1));
Interceptor.replace(address(0x0046400e), makeThiscallReplacement(queryCount, 0));
Interceptor.replace(address(0x0040ad27), makeThiscallReplacement(drawTiled, 5));
for (const [name, callback, count] of [
    ['GetWindowLongA', getWindowLong, 2], ['GetParent', getParent, 1],
    ['ClientToScreen', clientToScreen, 2],
    ['ScreenToClient', screenToClient, 2],
    ['CreateSolidBrush', createSolidBrush, 1],
    ['FillRect', fillRectangle, 3],
    ['DeleteObject', deleteObject, 1], ['CreatePen', createPen, 3],
    ['SelectObject', selectObject, 2], ['MoveToEx', moveTo, 4],
    ['LineTo', lineTo, 3], ['SendMessageA', sendMessage, 4]]) {
  replaceIat(name, makeCdeclReplacement(callback, count));
}
Interceptor.flush();

const paint = new NativeFunction(
    address(0x004646af), 'void', ['pointer', 'pointer', 'int', 'uint'],
    'thiscall');
keepAlive.push(paint);

const rows = vectors.map(vector => {
  current = vector;
  current.init_index = 0;
  selectCalls = 0;
  events = '';
  object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  object.add(0x0c).writeU32(dialogWindow);
  object.add(0x10).writeU32(controlWindow);
  object.add(0x14).writeU8(vector.column_count & 0xff);
  object.add(0x28).writeU32(vector.first_color);
  object.add(0x2c).writeU32(vector.second_color);
  keepAlive.push(object);
  paint(object, ptr(deviceContext), vector.row_index | 0,
        vector.row_color >>> 0);
  return 'name=' + vector.name + ' events=' + events;
});
send({done: true, rows});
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
  if not rows:
    raise ValueError('action-row-paint vector file is empty')
  result = []
  for row in rows:
    first = int(row['first_color'], 16)
    second = int(row['second_color'], 16)
    color = int(row['row_color'], 16)
    if color == first:
      resource_index = 0
    elif color == second:
      resource_index = 1
    elif color == 0x010000aa:
      resource_index = 2
    else:
      resource_index = 3
    result.append({
        'name': row['name'],
        'dialog_style': int(row['dialog_style'], 16),
        'parent_style': int(row['parent_style'], 16),
        'column_count': int(row['column_count'], 16),
        'first_color': first,
        'second_color': second,
        'row_index': int(row['row_index'], 16),
        'row_color': color,
        'rect_left': int(row['rect_left'], 16),
        'rect_top': int(row['rect_top'], 16),
        'rect_right': int(row['rect_right'], 16),
        'rect_bottom': int(row['rect_bottom'], 16),
        'point_x': int(row['point_x'], 16),
        'point_y': int(row['point_y'], 16),
        'item_count': int(row['item_count'], 16),
        'tiled_result': int(row['tiled_result'], 16),
        'column_width': int(row['column_width'], 16),
        'resource_index': resource_index,
    })
  return result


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

  import_names = (
      'GetWindowLongA', 'GetParent', 'ClientToScreen', 'ScreenToClient',
      'CreateSolidBrush', 'FillRect', 'DeleteObject', 'CreatePen',
      'SelectObject', 'MoveToEx', 'LineTo', 'SendMessageA')
  iat = {name: find_import_iat(executable, name) for name in import_names}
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
      raise RuntimeError('action row paint worker produced no snapshot')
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(vectors_path)]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}')
        print('C++:    ' + actual[:4000])
        print('native: ' + expected[:4000])
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'action-row-paint',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004646AF'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} action-row-paint snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
