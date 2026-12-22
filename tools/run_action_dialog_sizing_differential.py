#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_sizing.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046A118,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
let current = null;
let events = '';
let receiverBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getItem = new NativeCallback((dialog, id) => {
  event('get=' + hex32(id));
  return ptr((0x50000000 + u32(id)) >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const getClientRect = new NativeCallback((window, rectangle) => {
  event('client=' + hex32(window) + ':' + hex32(current.left) + ':' +
        hex32(current.top) + ':' + hex32(current.right) + ':' +
        hex32(current.bottom));
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(current.top);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(current.bottom);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getDc = new NativeCallback(window => {
  event('dc=' + hex32(window));
  return ptr(0x60000000);
}, 'pointer', ['pointer'], 'stdcall');
const getDeviceCaps = new NativeCallback((dc, index) => {
  event('caps=' + hex32(dc) + ':' + hex32(index));
  return current.pixels | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const mulDiv = new NativeCallback((number, numerator, denominator) => {
  event('mul=' + hex32(number) + ':' + hex32(numerator) + ':' +
        hex32(denominator));
  return current.scaled | 0;
}, 'int', ['int', 'int', 'int'], 'stdcall');
const releaseDc = new NativeCallback((window, dc) => {
  event('release=' + hex32(window) + ':' + hex32(dc));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
keepAlive.push(getItem, getClientRect, getDc, getDeviceCaps, mulDiv, releaseDc);
replaceIat('GetDlgItem', getItem);
replaceIat('GetClientRect', getClientRect);
replaceIat('GetDC', getDc);
replaceIat('GetDeviceCaps', getDeviceCaps);
replaceIat('MulDiv', mulDiv);
replaceIat('ReleaseDC', releaseDc);
Interceptor.flush();

const sizeList = new NativeFunction(
    address(0x46a118), 'uint', ['pointer', 'uint', 'pointer'], 'thiscall');
keepAlive.push(sizeList);
function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x400);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x400).fill(0xa5));
  object.add(0x04).writeU32(0x11111111);
  const output = object.add(0x100);
  output.add(0x0c).writeU32(0xfeedface);
  output.add(0x10).writeU32(0xdeadbeef);
  const result = sizeList(
      object, vector.selector >>> 0, output);
  return events + 'result=' + hex32(result) + ';width=' +
      hex32(output.add(0x0c).readU32()) + ';height=' +
      hex32(output.add(0x10).readU32()) + ';';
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
    rows = list(csv.DictReader(stream, delimiter=chr(9)))
  if len(rows) == 0:
    raise ValueError('action dialog sizing vector file is empty')
  result = []
  for row in rows:
    result.append({
        'name': row['name'],
        'selector': int(row['selector'], 16),
        'left': int(row['left'], 16),
        'top': int(row['top'], 16),
        'right': int(row['right'], 16),
        'bottom': int(row['bottom'], 16),
        'pixels': int(row['pixels'], 16),
        'scaled': int(row['scaled'], 16),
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


def run_native(vectors, executable, working_directory, iat):
  import frida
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
    if not finished.wait(45):
      raise RuntimeError('action dialog sizing worker produced no snapshot')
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
  iat = {name: find_import_iat(executable, name) for name in (
      'GetDlgItem', 'GetClientRect', 'GetDC', 'GetDeviceCaps', 'MulDiv',
      'ReleaseDC')}
  native_rows = run_native(vectors, executable, working_directory, iat)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["name"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-sizing',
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
  print(f'PASS: {len(vectors)} action dialog sizing snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
