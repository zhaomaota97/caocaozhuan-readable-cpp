#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_initialization.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046AEB8,)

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
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const center = new NativeCallback((window, anchor) => {
  event('center=' + hex32(window) + ':' + hex32(anchor));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const query = new NativeCallback(object => {
  event('query=' + hex32(object));
  return current.value >>> 0;
}, 'uint32', ['pointer'], 'thiscall');
const setInt = new NativeCallback((dialog, id, value, signedValue) => {
  event('set=' + hex32(dialog) + ':' + hex32(id) + ':' + hex32(value) + ':' + hex32(signedValue));
  return 1;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const getItem = new NativeCallback((dialog, id) => {
  event('get=' + hex32(id));
  return ptr((0x50000000 + u32(id)) >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const attach = new NativeCallback((subobject, window) => {
  event('attachsub=' + hex32(offset(subobject)) + ':' + hex32(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const configure = new NativeCallback((window, table, handles) => {
  event('configure=' + hex32(window) + ':' + hex32(table) + ':' +
        hex32(handles.readPointer()) + ':' + hex32(handles.add(Process.pointerSize).readPointer()));
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send=' + hex32(window) + ':' + hex32(message) + ':' + hex32(wparam) + ':' + hex32(lparam));
  return 1;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
keepAlive.push(center, query, setInt, getItem, attach, configure, sendMessage);
Interceptor.replace(address(0x4623a6), center);
Interceptor.replace(address(0x40e1d0), query);
Interceptor.replace(address(0x46280a), attach);
Interceptor.replace(address(0x472281), configure);
replaceIat('SetDlgItemInt', setInt);
replaceIat('GetDlgItem', getItem);
replaceIat('SendMessageA', sendMessage);
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x46aeb8), 'void', ['pointer'], 'thiscall');
keepAlive.push(initialize);
function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x800);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x800).fill(0xa5));
  object.add(0x00).writeU32(vector.first >>> 0);
  object.add(0x04).writeU32(vector.second >>> 0);
  initialize(object);
  return events;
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
    raise ValueError('action dialog initialization vector file is empty')
  return [{
      'name': row['name'],
      'first': int(row['first'], 16),
      'second': int(row['second'], 16),
      'value': int(row['value'], 16),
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
      raise RuntimeError('action dialog initialization worker produced no snapshot')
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
  iat = {name: find_import_iat(executable, name)
         for name in ('SetDlgItemInt', 'GetDlgItem', 'SendMessageA')}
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
      'suite': 'action-dialog-initialization',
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
  print(f'PASS: {len(vectors)} action dialog initialization snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
