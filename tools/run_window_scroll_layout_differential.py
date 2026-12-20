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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_scroll_layout.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function rectangleText(pointer) {
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(':');
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const isWindow = new NativeCallback(window => {
  const result = currentVector.is_window_result | 0;
  trace += 'is_window=' + pointerHex(window) + ':' + hex32(result) + ';';
  return result;
}, 'int', ['pointer'], 'stdcall');

const getWindowRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(0);
  rectangle.add(4).writeS32(0);
  rectangle.add(8).writeS32(currentVector.item_width | 0);
  rectangle.add(12).writeS32(currentVector.item_height | 0);
  trace += 'get_window_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const setWindowPos = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  trace += 'set_window_pos=' + pointerHex(window) + ':' +
      pointerHex(insertAfter) + ':' + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(flags) + ':1;';
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');

const getScrollPos = new NativeCallback((window, bar) => {
  trace += 'get_scroll_pos=' + pointerHex(window) + ':' + hex32(bar) + ':' +
      hex32(currentVector.scroll_position) + ';';
  return currentVector.scroll_position | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const setScrollPos = new NativeCallback((window, bar, position, redraw) => {
  trace += 'set_scroll_pos=' + pointerHex(window) + ':' + hex32(bar) + ':' +
      hex32(position) + ':' + hex32(redraw) + ':00000000;';
  return 0;
}, 'int', ['pointer', 'int', 'int', 'int'], 'stdcall');

const getScrollRange = new NativeCallback((window, bar, minimum, maximum) => {
  minimum.writeS32(currentVector.scroll_minimum | 0);
  maximum.writeS32(currentVector.scroll_maximum | 0);
  trace += 'get_scroll_range=' + pointerHex(window) + ':' + hex32(bar) + ':' +
      hex32(currentVector.scroll_minimum) + ':' +
      hex32(currentVector.scroll_maximum) + ';';
  return 1;
}, 'int', ['pointer', 'int', 'pointer', 'pointer'], 'stdcall');

const setScrollInfo = new NativeCallback((window, bar, information, redraw) => {
  trace += 'set_scroll_info=' + pointerHex(window) + ':' + hex32(bar) + ':' +
      hex32(information.readU32()) + ':' +
      hex32(information.add(4).readU32()) + ':' +
      hex32(information.add(8).readS32()) + ':' +
      hex32(information.add(12).readS32()) + ':' +
      hex32(information.add(16).readU32()) + ':' +
      hex32(information.add(20).readS32()) + ':' + hex32(redraw) + ':00000001;';
  return 1;
}, 'int', ['pointer', 'int', 'pointer', 'int'], 'stdcall');

const lockWindowUpdate = new NativeCallback(window => {
  trace += 'lock_update=' + pointerHex(window) + ':00000001;';
  return 1;
}, 'int', ['pointer'], 'stdcall');

const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.client_left | 0);
  rectangle.add(4).writeS32(currentVector.client_top | 0);
  rectangle.add(8).writeS32(currentVector.client_right | 0);
  rectangle.add(12).writeS32(currentVector.client_bottom | 0);
  trace += 'get_client_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const scrollWindowEx = new NativeCallback(
    (window, x, y, scrollRect, clipRect, updateRegion, updateRect, flags) => {
  trace += 'scroll_window_ex=' + pointerHex(window) + ':' + hex32(x) + ':' +
      hex32(y) + ':' + rectangleText(scrollRect) + ':' +
      rectangleText(clipRect) + ':' + pointerHex(updateRegion) + ':' +
      pointerHex(updateRect) + ':' + hex32(flags) + ':00000001;';
  return 1;
}, 'int',
   ['pointer', 'int', 'int', 'pointer', 'pointer', 'pointer', 'pointer', 'uint'],
   'stdcall');

const invalidateRect = new NativeCallback((window, rectangle, erase) => {
  trace += 'invalidate=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ':' + hex32(erase) + ':00000001;';
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');

keepAlive.push(isWindow, getWindowRect, setWindowPos, getScrollPos,
               setScrollPos, getScrollRange, setScrollInfo, lockWindowUpdate,
               getClientRect, scrollWindowEx, invalidateRect);
for (const [name, replacement] of Object.entries({
  IsWindow: isWindow,
  GetWindowRect: getWindowRect,
  SetWindowPos: setWindowPos,
  GetScrollPos: getScrollPos,
  SetScrollPos: setScrollPos,
  GetScrollRange: getScrollRange,
  SetScrollInfo: setScrollInfo,
  LockWindowUpdate: lockWindowUpdate,
  GetClientRect: getClientRect,
  ScrollWindowEx: scrollWindowEx,
  InvalidateRect: invalidateRect,
})) replaceIat(name, replacement);

function makeWrapper(rva, argc, calleeCleanup, returnType = 'uint32') {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7f) throw new Error('wrapper cleanup too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  trampoline.add(callOffset + 1).writeS32(
      address(rva).sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, returnType,
      ['pointer', 'uint32', 'uint32', 'uint32', 'uint32']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const layoutItems = makeWrapper(0x470b00, 2, 8);
const scrollItems = makeWrapper(0x470c62, 1, 4);
const dispatchAction = makeWrapper(0x470df3, 2, 8);

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = '';
  const receiver = Memory.alloc(0x1000);
  receiver.writeByteArray(Array(0x1000).fill(0xa5));
  receiver.add(4).writeU32(vector.window >>> 0);
  receiver.add(0x0c).writeS32(vector.columns | 0);
  receiver.add(0x10).writeS32(vector.pages | 0);
  for (let index = 0; index < 0x32; index += 1) {
    receiver.add(0x20 + index * 0x34).writeU32(vector.cell_window >>> 0);
  }
  keepAlive.push(receiver);

  if (vector.operation === 0x470b00) {
    layoutItems(receiver, vector.input_width | 0, vector.input_height | 0, 0, 0);
  } else if (vector.operation === 0x470c62) {
    scrollItems(receiver, vector.target_position | 0, 0, 0, 0);
  } else if (vector.operation === 0x470df3) {
    dispatchAction(receiver, vector.action | 0,
                   vector.action_position & 0xffff, 0, 0);
  } else {
    throw new Error('unknown scroll layout operation: ' + vector.operation);
  }

  let items = '';
  for (let index = 0; index < 0x32; index += 1) {
    const base = 0x1c + index * 0x34;
    items += hex32(receiver.add(base + 0x18).readU32()) + ':' +
        hex32(receiver.add(base + 0x1c).readU32());
    if (index !== 0x31) items += ',';
  }
  return 'name=' + vector.case + ' state=' +
      hex32(receiver.add(0x0c).readU32()) + ':' +
      hex32(receiver.add(0x10).readU32()) + ' items=' + items +
      ' events=' + trace;
});

send({done: true, rows: rows});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('scroll layout vector file is empty')

  def word(name, row):
    return int(row[name], 16)

  names = ['operation', 'window', 'cell_window', 'item_width', 'item_height',
           'input_width', 'input_height', 'columns', 'pages',
           'scroll_position', 'scroll_minimum', 'scroll_maximum',
           'target_position', 'action', 'action_position', 'client_left',
           'client_top', 'client_right', 'client_bottom', 'is_window_result',
           'lock_result', 'set_scroll_info_result',
           'set_scroll_position_result', 'scroll_window_result',
           'invalidate_result']
  return [dict({'case': row['case']},
               **{name: word(name, row) for name in names}) for row in rows]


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

  import_names = ('IsWindow', 'GetWindowRect', 'SetWindowPos', 'GetScrollPos',
                  'SetScrollPos', 'GetScrollRange', 'SetScrollInfo',
                  'LockWindowUpdate', 'GetClientRect', 'ScrollWindowEx',
                  'InvalidateRect')
  iat = {name: find_import_iat(executable, name) for name in import_names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('scroll layout worker produced no snapshot')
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
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        print(f'mismatch at row {index}: C++={cxx_rows[index]!r} '
              f'native={native_rows[index]!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} '
            f'native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'window-scroll-layout',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00470B00', '0x00470C62', '0x00470DF3'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window-scroll-layout snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
