#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'session_detail_background.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0045D42E,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const getClientRectIat = __GET_CLIENT_RECT_IAT__;
const getControlIdIat = __GET_CONTROL_ID_IAT__;
const keepAlive = [];
const object = Memory.alloc(0x214);
const fakeControl = ptr('0x11110000');
let active = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function signed32(value) {
  value = u32(value);
  return value >= 0x80000000 ? value - 0x100000000 : value;
}
const getClientRect = new NativeCallback((_control, rectangle) => {
  const bytes = [];
  for (const value of [active.left, active.top,
                       active.right, active.bottom]) {
    const word = u32(value);
    bytes.push(word & 0xff, (word >>> 8) & 0xff,
               (word >>> 16) & 0xff, (word >>> 24) & 0xff);
  }
  rectangle.writeByteArray(bytes);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getControlId = new NativeCallback(
    _control => active.controlId, 'int', ['pointer'], 'stdcall');
const render = new NativeCallback(
    (renderBlock, deviceContext, rectangle, text, mode) => {
      const offset = (u32(renderBlock) - u32(object)) >>> 0;
      const known = [0x114, 0x134, 0x154, 0x174,
                     0x194, 0x1b4, 0x1d4, 0x1f4];
      const index = known.indexOf(offset);
      if (index < 0) {
        events = 'z';
        return;
      }
      events = 'o' + offset + ':' + hex32(deviceContext) + ':' +
          signed32(rectangle.readS32()) + ',' +
          signed32(rectangle.add(4).readS32()) + ',' +
          signed32(rectangle.add(8).readS32()) + ',' +
          signed32(rectangle.add(12).readS32()) + ':T' + index + ':' +
          hex32(mode);
    }, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'],
    'thiscall');
keepAlive.push(getClientRect, getControlId, render);

for (const [offset, callback] of [
    [getClientRectIat, getClientRect], [getControlIdIat, getControlId]]) {
  const slot = moduleBase.add(offset);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
Interceptor.replace(address(0x46146f), render);
Interceptor.flush();

const paint = new NativeFunction(
    address(0x45d42e), 'uint', ['pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(paint);
const rows = [];
for (const vector of vectors) {
  active = vector;
  events = 'z';
  paint(object, vector.deviceContext, u32(fakeControl));
  rows.push(vector.name + '|' + events);
}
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
    raise ValueError('session detail background vector file is empty')
  result = []
  for row in rows:
    def signed(value):
      value = int(value, 16) & 0xFFFFFFFF
      return value - 0x100000000 if value >= 0x80000000 else value
    result.append({
        'name': row['name'],
        'controlId': int(row['control_id'], 16),
        'left': signed(row['left']),
        'top': signed(row['top']),
        'right': signed(row['right']),
        'bottom': signed(row['bottom']),
        'deviceContext': int(row['device_context'], 16),
    })
  return result


def find_import_iat(executable, imported_name):
  import pefile
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  wanted = imported_name.encode('ascii')
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == wanted:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory, get_client_rect_iat,
               get_control_id_iat):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', ''))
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
            .replace('__GET_CLIENT_RECT_IAT__', str(get_client_rect_iat))
            .replace('__GET_CONTROL_ID_IAT__', str(get_control_id_iat)))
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
      raise RuntimeError('session detail background worker produced no snapshot')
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
  native_rows = run_native(
      vectors, executable, working_directory,
      find_import_iat(executable, 'GetClientRect'),
      find_import_iat(executable, 'GetDlgCtrlID'))
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        case_name = vectors[index]['name'] if index < len(vectors) else '<extra>'
        print(f'mismatch at row {index}: {case_name}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'session-detail-background',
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
  print(f'PASS: {len(vectors)} session detail background snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
