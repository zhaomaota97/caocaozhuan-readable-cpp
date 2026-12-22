#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_list_finalize.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046C43A,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const getItemIat = __IAT__;
const keepAlive = [];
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
  return (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const attachList = new NativeCallback((subobject, parent) => {
  event('attachlist=' + hex32(offset(subobject)) + ':' + hex32(parent));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const getItem = new NativeCallback((parent, id) => {
  event('get=' + hex32(parent) + ':' + hex32(id));
  return ptr(current.item >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const attachItem = new NativeCallback((subobject, item) => {
  event('attachitem=' + hex32(offset(subobject)) + ':' + hex32(item));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const primary = new NativeCallback(thisField => {
  event('primary=' + hex32(offset(thisField)));
}, 'void', ['pointer'], 'mscdecl');
const prepare = new NativeCallback((subobject, parent) => {
  event('prepare=' + hex32(offset(subobject)) + ':' + hex32(parent));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const finish = new NativeCallback(subobject => {
  event('finish=' + hex32(offset(subobject)));
}, 'void', ['pointer'], 'mscdecl');
const attach = new NativeCallback((first, second) => {
  event('attach=' + hex32(first) + ':' + hex32(second));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(attachList, getItem, attachItem, primary, prepare, finish,
               attach);

const primaryStub = makeThiscallCallbackWrapper(primary, 0, 0);
const object = Memory.alloc(0x2c);
object.add(0x28).writePointer(primaryStub);
const getItemSlot = moduleBase.add(getItemIat);
Memory.protect(getItemSlot, Process.pointerSize, 'rw-');
getItemSlot.writePointer(getItem);
Interceptor.replace(address(0x472880),
                    makeThiscallCallbackWrapper(attachList, 1, 1));
Interceptor.replace(address(0x4728a0),
                    makeThiscallCallbackWrapper(attachItem, 1, 1));
Interceptor.replace(address(0x44f960),
                    makeThiscallCallbackWrapper(prepare, 1, 1));
Interceptor.replace(address(0x469c60),
                    makeThiscallCallbackWrapper(finish, 0, 0));
Interceptor.replace(address(0x4623a6), attach);
Interceptor.flush();

const finalizeList = new NativeFunction(
    address(0x46c43a), 'void', ['pointer'], 'thiscall');
keepAlive.push(finalizeList);
function snapshot(vector) {
  current = vector;
  events = '';
  const receiver = Memory.alloc(0x700);
  receiverBase = receiver;
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.add(0).writeU32(vector.parent >>> 0);
  receiver.add(4).writeU32(vector.second >>> 0);
  receiver.add(8).writePointer(object);
  finalizeList(receiver);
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
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError('action dialog finalize vector file is empty')
  return [{
      'name': row['name'],
      'parent': int(row['parent'], 16),
      'second': int(row['second'], 16),
      'item': int(row['item'], 16),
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


def run_native(vectors, executable, working_directory, get_item_iat):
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
            .replace('__IAT__', str(get_item_iat)))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if finished.wait(45) is False:
      raise RuntimeError('action dialog finalize worker produced no snapshot')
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
  get_item_iat = find_import_iat(executable, 'GetDlgItem')
  native_rows = run_native(
      vectors, executable, working_directory, get_item_iat)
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
      'suite': 'action-dialog-list-finalize',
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
  print(f'PASS: {len(vectors)} action dialog finalize snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
