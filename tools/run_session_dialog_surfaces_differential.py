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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'session_dialog_surfaces.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0045F0E0,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const showIat = __SHOW_IAT__;
const parentIat = __PARENT_IAT__;
const keepAlive = [];
const windows = [0x11110000, 0x22220000, 0x33330000];
let active = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function signed(value) {
  value = u32(value);
  return value >= 0x80000000 ? value - 0x100000000 : value;
}
function hex32(value) { return u32(value).toString(16); }
function windowIndex(pointer) {
  const value = u32(pointer);
  const exact = windows.indexOf(value);
  if (exact >= 0) return exact;
  return windows.indexOf(value - moduleBase.toUInt32() + 0x400000);
}
function roundGrid(value, bias) {
  const biased = signed((u32(value) + bias) >>> 0);
  const quotient = Math.trunc(biased / 48);
  return signed(Math.imul(quotient, 48));
}

const show = new NativeCallback((window, command) => {
  events += 'w' + windowIndex(window) + ':' + command + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const parent = new NativeCallback((child, owner) => {
  events += 'p' + windowIndex(child) + ':' + u32(owner) + ';';
  return owner;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const select = new NativeCallback(surface => {
  events += 's' + surface + ';';
}, 'void', ['int'], 'mscdecl');
const refresh = new NativeCallback(() => {
  events += 'r;';
}, 'void', [], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  events += 'c' + hex32(state) + ':' + hex32(color) + ':' + hex32(tail) + ';';
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const clip = new NativeCallback((_x, _y, width, height) => {
  events += 'k0:40:' + width + ':' + height + ';';
}, 'void', ['int', 'int', 'int', 'int'], 'mscdecl');
const readWidth = new NativeCallback(_object => active.width,
                                     'uint', ['pointer'], 'thiscall');
const readHeight = new NativeCallback(_object => active.height,
                                      'uint', ['pointer'], 'thiscall');
keepAlive.push(show, parent, select, refresh, configure, clip,
               readWidth, readHeight);

for (const [offset, callback] of [[showIat, show], [parentIat, parent]]) {
  const slot = moduleBase.add(offset);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
for (const [rva, callback] of [
    [0x47cae3, select], [0x47d340, refresh], [0x47d1f1, configure],
    [0x47d281, clip], [0x455e44, readWidth], [0x455e6b, readHeight]]) {
  Interceptor.replace(address(rva), callback);
}
Interceptor.flush();

const restore = new NativeFunction(
    address(0x45f0e0), 'void', [], 'mscdecl');
keepAlive.push(restore);
moduleBase.add(0xb5fe8).writeU32(windows[0]);
moduleBase.add(0xb5fec).writeU32(windows[1]);
moduleBase.add(0xb600c).writeU32(windows[2]);
moduleBase.add(0xb6a68).writeU32(0x44440000);
const rows = [];
for (const vector of vectors) {
  active = vector;
  events = '';
  restore();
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
    raise ValueError('session dialog surface vector file is empty')
  return [{
      'name': row['name'],
      'width': int(row['width'], 16),
      'height': int(row['height'], 16),
  } for row in rows]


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


def run_native(vectors, executable, working_directory, show_iat, parent_iat):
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
            .replace('__SHOW_IAT__', str(show_iat))
            .replace('__PARENT_IAT__', str(parent_iat)))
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
      raise RuntimeError('session dialog surface worker produced no snapshot')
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
      find_import_iat(executable, 'ShowWindow'),
      find_import_iat(executable, 'SetParent'))
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'session-dialog-surfaces',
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
  print(f'PASS: {len(vectors)} session dialog surface snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
