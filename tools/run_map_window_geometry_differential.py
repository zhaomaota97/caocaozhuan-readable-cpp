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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_window_geometry.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x0044A971
IMPORTS = ('ClientToScreen', 'GetWindowLongA', 'AdjustWindowRect',
           'MoveWindow', 'GetClientRect', 'GetDC', 'GetTextMetricsA',
           'ReleaseDC')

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
function makeFastcall0(rva) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08,
                0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3];
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(8).writeS32(target.sub(trampoline.add(12)).toInt32());
  return new NativeFunction(trampoline, 'void', ['pointer']);
}
function hashBytes(bytes) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; index++) {
    hash = Math.imul((hash ^ bytes[index]) >>> 0, 16777619) >>> 0;
  }
  return hash;
}

const construct = new NativeCallback(resource => {
  trace += 'construct;';
}, 'void', ['pointer'], 'thiscall');
const destroy = new NativeCallback(resource => {
  trace += 'destroy;';
}, 'void', ['pointer'], 'thiscall');
const openResource = new NativeCallback((resource, path) => {
  const value = path.equals(address(0x48BBA8)) ? 0x0048BBA8 :
      path.toUInt32();
  trace += 'open=' + hex32(value) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'thiscall');
const lookup = new NativeCallback((container, offset, firstIndex, count) => {
  trace += 'lookup=' + hex32(offset) + ':' + hex32(firstIndex) + ':' +
      hex32(count) + ';';
  return ptr(current.lookup_result >>> 0);
}, 'pointer', ['pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');
const decode = new NativeCallback((resource, index, output) => {
  trace += 'decode=' + hex32(index) + ':' + hex32(output) + ';';
  return 1;
}, 'uint32', ['pointer', 'int32', 'pointer'], 'thiscall');
const closeResource = new NativeCallback(resource => {
  trace += 'close;';
  return 1;
}, 'uint32', ['pointer'], 'thiscall');

const queryWorkArea = new NativeCallback((width, height) => {
  width.writeS32(current.work_width);
  height.writeS32(current.work_height);
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const clientToScreen = new NativeCallback((window, point) => {
  trace += 'screen=' + hex32(window) + ':' + hex32(point.readS32()) + ':' +
      hex32(point.add(4).readS32()) + ';';
  point.writeS32(current.screen_x);
  point.add(4).writeS32(current.screen_y);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getWindowLong = new NativeCallback((window, index) => {
  trace += 'style=' + hex32(window) + ':' + hex32(index) + ';';
  return current.style;
}, 'int', ['pointer', 'int'], 'stdcall');
const adjustWindowRect = new NativeCallback((rectangle, style, menu) => {
  trace += 'adjust=' + hex32(style) + ':' +
      hex32(rectangle.add(8).readS32()) + ':' +
      hex32(rectangle.add(12).readS32()) + ':' + hex32(menu) + ';';
  const values = [current.adj_left, current.adj_top,
                  current.adj_right, current.adj_bottom];
  values.forEach((value, index) => rectangle.add(index * 4).writeS32(value));
  return 1;
}, 'int', ['pointer', 'uint32', 'int'], 'stdcall');
const moveWindow = new NativeCallback((window, x, y, width, height, repaint) => {
  trace += 'move=' + hex32(window) + ':' + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(repaint) + ';';
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const getClientRect = new NativeCallback((window, rectangle) => {
  trace += 'client=' + hex32(window) + ';';
  [current.client_left, current.client_top, current.client_right,
   current.client_bottom].forEach((value, index) =>
      rectangle.add(index * 4).writeS32(value));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getDeviceContext = new NativeCallback(window => {
  trace += 'dc=' + hex32(window) + ';';
  return ptr(0x70000000);
}, 'pointer', ['pointer'], 'stdcall');
const getTextMetrics = new NativeCallback((dc, metrics) => {
  metrics.writeByteArray(new Uint8Array(0x38));
  metrics.writeS32(current.text_height);
  metrics.add(0x10).writeS32(current.text_leading);
  trace += 'metrics=' + hex32(dc) + ':' + hex32(current.text_height) + ':' +
      hex32(current.text_leading) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const releaseDeviceContext = new NativeCallback((window, dc) => {
  trace += 'release=' + hex32(window) + ':' + hex32(dc) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

keepAlive.push(construct, destroy, openResource, lookup, decode, closeResource,
               queryWorkArea, clientToScreen, getWindowLong, adjustWindowRect,
               moveWindow, getClientRect, getDeviceContext, getTextMetrics,
               releaseDeviceContext);
Interceptor.replace(address(0x4032B0), construct);
Interceptor.replace(address(0x4032D0), destroy);
Interceptor.replace(address(0x41FB35), openResource);
Interceptor.replace(address(0x47FA40), lookup);
Interceptor.replace(address(0x41FC89), decode);
Interceptor.replace(address(0x4192C5), closeResource);
Interceptor.replace(address(0x47EC2B), queryWorkArea);
const importCallbacks = {
  ClientToScreen: clientToScreen,
  GetWindowLongA: getWindowLong,
  AdjustWindowRect: adjustWindowRect,
  MoveWindow: moveWindow,
  GetClientRect: getClientRect,
  GetDC: getDeviceContext,
  GetTextMetricsA: getTextMetrics,
  ReleaseDC: releaseDeviceContext,
};
for (const symbol of Object.keys(importCallbacks)) {
  const slot = moduleBase.add(iat[symbol]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(importCallbacks[symbol]);
}

const initializeMap = makeFastcall0(0x44A971);
const camera = address(0x4B4250);

function snapshot(vector) {
  current = vector;
  trace = '';
  camera.writeByteArray(new Uint8Array(0x54));
  camera.add(0x14).writeU32(vector.camera_x >>> 0);
  camera.add(0x34).writeU32(vector.camera_width >>> 0);
  camera.add(0x38).writeU32(vector.camera_height >>> 0);
  address(0x4B6A68).writeU32(vector.game_window >>> 0);
  address(0x4B5FD8).writeU32(vector.popup_window >>> 0);
  const state = Memory.alloc(0x520);
  state.writeByteArray(new Uint8Array(0x520).fill(0xA5));
  state.writeU32(vector.resource_index >>> 0);
  state.add(0x508).writeU8(0x5A);
  state.add(0x509).writeU8(0x5B);
  initializeMap(state);
  const bytes = new Uint8Array(state.readByteArray(0x520));
  return 'name=' + vector.name + ' trace=' + trace + ' state=' +
      hex32(hashBytes(bytes)) + ':' + hex32(state.readU8()) + ':' +
      hex32(state.add(0x508).readU8()) + ':' +
      hex32(state.add(0x509).readU8());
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
        'resource_index': number('index'),
        'camera_x': number('camera_x'),
        'camera_width': number('camera_width'),
        'camera_height': number('camera_height'),
        'work_width': signed32(number('work_width')),
        'work_height': signed32(number('work_height')),
        'game_window': number('game_window'),
        'popup_window': number('popup_window'),
        'screen_x': signed32(number('screen_x')),
        'screen_y': signed32(number('screen_y')),
        'style': signed32(number('style')),
        'adj_left': signed32(number('adj_left')),
        'adj_top': signed32(number('adj_top')),
        'adj_right': signed32(number('adj_right')),
        'adj_bottom': signed32(number('adj_bottom')),
        'client_left': signed32(number('client_left')),
        'client_top': signed32(number('client_top')),
        'client_right': signed32(number('client_right')),
        'client_bottom': signed32(number('client_bottom')),
        'text_height': signed32(number('text_height')),
        'text_leading': signed32(number('text_leading')),
        'lookup_result': number('lookup_result'),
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
    if not finished.wait(45):
      raise RuntimeError('map-window-geometry worker produced no snapshot')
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
      'suite': 'map-window-geometry',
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
        ' map-window-geometry snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
