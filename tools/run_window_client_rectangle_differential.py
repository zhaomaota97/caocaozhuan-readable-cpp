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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_client_rectangle.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function rectangleText(rectangle) {
  return hex8(rectangle.readS32()) + ':' + hex8(rectangle.add(4).readS32()) +
      ':' + hex8(rectangle.add(8).readS32()) + ':' +
      hex8(rectangle.add(12).readS32());
}

const getParentReplacement = new NativeCallback(window => {
  events += 'parent:' + hex8(window.toUInt32()) + '->' +
      hex8(currentVector.parent) + '/';
  return ptr(currentVector.parent);
}, 'pointer', ['pointer'], 'stdcall');

const clientToScreenReplacement = new NativeCallback((window, point) => {
  events += 'client:' + hex8(window.toUInt32()) + ':' +
      hex8(point.readS32()) + ':' + hex8(point.add(4).readS32()) + '/';
  point.writeS32((point.readS32() + currentVector.clientToScreenX) | 0);
  point.add(4).writeS32(
      (point.add(4).readS32() + currentVector.clientToScreenY) | 0);
  return currentVector.clientToScreenResult | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const screenToClientReplacement = new NativeCallback((window, point) => {
  events += 'screen:' + hex8(window.toUInt32()) + ':' +
      hex8(point.readS32()) + ':' + hex8(point.add(4).readS32()) + '/';
  point.writeS32((point.readS32() + currentVector.screenToClientX) | 0);
  point.add(4).writeS32(
      (point.add(4).readS32() + currentVector.screenToClientY) | 0);
  return currentVector.screenToClientResult | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getClientRectReplacement = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.rectangle.left | 0);
  rectangle.add(4).writeS32(currentVector.rectangle.top | 0);
  rectangle.add(8).writeS32(currentVector.rectangle.right | 0);
  rectangle.add(12).writeS32(currentVector.rectangle.bottom | 0);
  events += 'rect:' + hex8(window.toUInt32()) + ':' +
      rectangleText(rectangle) + '/';
  return currentVector.getClientRectResult | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

keepAlive.push(getParentReplacement, clientToScreenReplacement,
               screenToClientReplacement, getClientRectReplacement);

for (const [name, replacement] of Object.entries({
  GetParent: getParentReplacement,
  ClientToScreen: clientToScreenReplacement,
  ScreenToClient: screenToClientReplacement,
  GetClientRect: getClientRectReplacement,
})) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const dispatch = new NativeFunction(
    address(0x461b6a), 'int', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(dispatch);

function snapshot(vector) {
  currentVector = vector;
  events = '';
  const rectangle = Memory.alloc(16);
  const result = dispatch(ptr(vector.window), rectangle);
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' rect=' + rectangleText(rectangle) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'window': int(row['window'], 16),
          'parent': int(row['parent'], 16),
          'clientToScreenResult': int(row['client_to_screen_result'], 16),
          'clientToScreenX': int(row['client_to_screen_x'], 16),
          'clientToScreenY': int(row['client_to_screen_y'], 16),
          'screenToClientResult': int(row['screen_to_client_result'], 16),
          'screenToClientX': int(row['screen_to_client_x'], 16),
          'screenToClientY': int(row['screen_to_client_y'], 16),
          'getClientRectResult': int(row['get_client_rect_result'], 16),
          'rectangle': {
              'left': int(row['left'], 16),
              'top': int(row['top'], 16),
              'right': int(row['right'], 16),
              'bottom': int(row['bottom'], 16),
          },
      })
  return vectors


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          'IMAGE_DIRECTORY_ENTRY_IMPORT']])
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
      payloads.append(message.get('payload', {}))
      finished.set()

  import_names = ('GetParent', 'ClientToScreen', 'ScreenToClient',
                  'GetClientRect')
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
      raise RuntimeError('window client rectangle worker produced no snapshot')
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
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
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
      'suite': 'window-client-rectangle',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00461B6A'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' client rectangle snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
