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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_owner_chain.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let lastObject = null;
let ownerReplaced = false;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getWindowLong = new NativeCallback((window, index) => {
  if (index !== -0x10 || window.toUInt32() !== current.window) return 0;
  return current.style | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const getParent = new NativeCallback(window => {
  if (window.toUInt32() !== current.window) return ptr(0);
  return ptr(current.parent >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(getWindowLong, getParent);
replaceIat('GetWindowLongA', getWindowLong);
replaceIat('GetParent', getParent);

function makeClassNameStub(value) {
  const stub = Memory.alloc(8);
  const className = value >>> 0;
  const code = [0xb8, className & 0xff, (className >>> 8) & 0xff,
                (className >>> 16) & 0xff, (className >>> 24) & 0xff,
                0xc3];
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

const resolveOwner = new NativeCallback(window => {
  for (let index = 0; index < current.node_count; index += 1) {
    if (current.node_ids[index] === (window >>> 0)) return lastObject;
  }
  return ptr(0);
}, 'pointer', ['int'], 'stdcall');
const lookupOwner = new NativeCallback((map, key, output) => {
  for (let index = 0; index < current.node_count; index += 1) {
    if (current.node_ids[index] === (key >>> 0)) {
      let value = current.node_values[index] >>> 0;
      if ((current.operation === 0x46e7e6 ||
           current.operation === 0x47774e) && value === 0xc0000001) {
        value = lastObject.toUInt32();
      }
      output.writeU32(value);
      return 1;
    }
  }
  return 0;
}, 'uint', ['pointer', 'uint', 'pointer'], 'thiscall');
keepAlive.push(resolveOwner, lookupOwner);
Interceptor.replace(address(0x462650), lookupOwner);

function prepare(vector) {
  const map = Memory.alloc(4);
  const nodes = [Memory.alloc(12), Memory.alloc(12), Memory.alloc(12)];
  const object = Memory.alloc(16);
  lastObject = object;
  const vtable = Memory.alloc(16);
  vtable.add(0x0c).writePointer(makeClassNameStub(vector.class_name));
  object.writePointer(vtable);

  for (let index = 0; index < nodes.length; index += 1) {
    const node = nodes[index];
    node.writePointer(index + 1 < vector.node_count ? nodes[index + 1] : ptr(0));
    node.add(4).writeS32(vector.node_ids[index] | 0);
    let value = vector.node_values[index] >>> 0;
    if ((vector.operation === 0x46e7e6 ||
         vector.operation === 0x47774e) && value === 0xc0000001) {
      value = object.toUInt32();
    }
    node.add(8).writeU32(value);
  }
  map.writePointer(vector.node_count === 0 ? ptr(0) : nodes[0]);
  address(0x4b68cc).writePointer(map);
  return map;
}

function snapshot(vector) {
  current = vector;
  const map = prepare(vector);
  let result = 0;
  let value = 0;
  if (vector.operation === 0x462904) {
    result = new NativeFunction(address(0x462904), 'uint', ['int'],
                                'mscdecl')(vector.key | 0) >>> 0;
    value = result;
  } else if (vector.operation === 0x46e7e6) {
    const owner = new NativeFunction(address(0x46e7e6), 'pointer', ['int'],
                                     'mscdecl')(vector.key | 0);
    result = owner.isNull() ? 0 : 1;
    value = result;
  } else if (vector.operation === 0x47774e) {
    if (!ownerReplaced) {
      Interceptor.replace(address(0x46e7e6), resolveOwner);
      ownerReplaced = true;
    }
    result = new NativeFunction(address(0x47774e), 'uint', ['pointer'],
                                'mscdecl')(
        ptr(vector.window >>> 0)) >>> 0;
    value = result;
  } else {
    throw new Error('unknown dialog-owner operation');
  }
  return 'name=' + vector.case + ' result=' + hex32(result) +
      ' value=' + hex32(value);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'window', 'key', 'style', 'parent', 'node_count',
          'node0_id', 'node1_id', 'node2_id', 'node0_value', 'node1_value',
          'node2_value', 'object', 'class_name', 'unused')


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
    vector['node_ids'] = [vector['node0_id'], vector['node1_id'],
                          vector['node2_id']]
    vector['node_values'] = [vector['node0_value'], vector['node1_value'],
                             vector['node2_value']]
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

  names = ('GetWindowLongA', 'GetParent')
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
      raise RuntimeError('dialog-owner worker produced no snapshot')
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
      'suite': 'dialog-owner-chain',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00462904', '0x0046E7E6', '0x0047774E'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' dialog-owner snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
