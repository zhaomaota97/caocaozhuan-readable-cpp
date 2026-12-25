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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'file_open.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const temporaryAllocations = [];
let current = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function replaceIat(rva, replacement) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function resetGlobalPath() {
  address(0x496e28).writeU8(0);
}

const getCurrentDirectory = new NativeCallback((capacity, buffer) => {
  buffer.writeUtf8String(current.cwd);
  return current.cwd.length;
}, 'uint', ['uint', 'pointer'], 'stdcall');
keepAlive.push(getCurrentDirectory);
replaceIat(__IAT__['GetCurrentDirectoryA'], getCurrentDirectory);

const appendString = new NativeFunction(
    address(0x4811a0), 'pointer', ['pointer', 'pointer'], 'mscdecl');
const joinPath = new NativeFunction(
    address(0x418e90), 'pointer', ['pointer', 'pointer'], 'mscdecl');
const currentPath = new NativeFunction(
    address(0x418ed4), 'pointer', ['pointer'], 'mscdecl');
const relativePath = new NativeFunction(
    address(0x418f06), 'pointer', ['pointer'], 'mscdecl');
keepAlive.push(appendString, joinPath, currentPath, relativePath);

function helperSnapshot(vector) {
  current = vector;
  trace = '';
  const filename = Memory.allocUtf8String(vector.filename);
  if (vector.kind === 'strcat') {
    const destination = Memory.allocUtf8String(vector.prefix === '-' ? '' : vector.prefix);
    const source = Memory.allocUtf8String(vector.filename);
    const result = appendString(destination, source);
    return 'kind=strcat name=' + vector.name + ' result=' +
        destination.readUtf8String() + ' returned=' +
        (result.equals(destination) ? 'dest' : 'other');
  }
  resetGlobalPath();
  if (vector.kind === 'join') {
    const prefix = vector.prefix === '-' ? ptr(0) : Memory.allocUtf8String(vector.prefix);
    const result = joinPath(prefix, filename);
    return 'kind=join name=' + vector.name + ' result=' + result.readUtf8String();
  }
  if (vector.kind === 'cwd') {
    const result = currentPath(filename);
    return 'kind=cwd name=' + vector.name + ' result=' + result.readUtf8String();
  }
  const result = relativePath(filename);
  return 'kind=relative name=' + vector.name + ' result=' + result.readUtf8String();
}

const currentPathReplacement = new NativeCallback(filenamePointer => {
  const filename = filenamePointer.readUtf8String();
  trace += 'current:' + filename + ';';
  const result = Memory.allocUtf8String('CUR/' + filename);
  temporaryAllocations.push(result);
  return result;
}, 'pointer', ['pointer'], 'mscdecl');
const relativePathReplacement = new NativeCallback(filenamePointer => {
  const filename = filenamePointer.readUtf8String();
  trace += 'relative:' + filename + ';';
  const result = Memory.allocUtf8String('./' + filename);
  temporaryAllocations.push(result);
  return result;
}, 'pointer', ['pointer'], 'mscdecl');
const createFile = new NativeCallback(
    (pathPointer, desired, share, security, creation, flags, templateFile) => {
  let result = 0xffffffff;
  if (current.nextHandle < current.handles.length) {
    result = current.handles[current.nextHandle++];
  }
  let pathText = 'bad@' + hex8(pathPointer.toUInt32());
  try {
    pathText = pathPointer.readUtf8String();
  } catch (error) {
  }
  trace += 'create:' + pathText + ':' + hex8(desired) + ':' +
      hex8(share) + ':' + hex8(creation) + ':' + hex8(flags) + ';';
  return ptr(result);
}, 'pointer', ['pointer', 'uint', 'uint', 'pointer', 'uint', 'uint', 'pointer'],
   'stdcall');
keepAlive.push(currentPathReplacement, relativePathReplacement, createFile);

const openFile = new NativeFunction(
    address(0x418f5c), 'uint', ['pointer', 'pointer', 'uint'], 'thiscall');
const openOrCreateFile = new NativeFunction(
    address(0x4190bb), 'uint', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(openFile, openOrCreateFile);

function openSnapshot(vector) {
  current = vector;
  current.nextHandle = 0;
  current.handles = vector.handles;
  trace = '';
  const holder = Memory.alloc(4);
  holder.writeU32(vector.initial_handle);
  const filename = Memory.allocUtf8String(vector.filename);
  const result = openFile(holder, filename, vector.mode);
  return 'kind=open name=' + vector.name + ' result=' + hex8(result) +
      ' final=' + hex8(holder.readU32()) + ' trace=' + trace;
}

function openOrCreateSnapshot(vector) {
  current = vector;
  current.nextHandle = 0;
  current.handles = vector.handles;
  trace = '';
  const holder = Memory.alloc(4);
  holder.writeU32(vector.initial_handle);
  const filename = Memory.allocUtf8String(vector.filename);
  const result = openOrCreateFile(holder, filename);
  return 'kind=open-or-create name=' + vector.name + ' result=' + hex8(result) +
      ' final=' + hex8(holder.readU32()) + ' trace=' + trace;
}

try {
  const rows = new Array(vectors.length);
  for (let index = 0; index < vectors.length; index += 1) {
    const vector = vectors[index];
    if (vector.kind !== 'open' && vector.kind !== 'open-or-create') {
      rows[index] = helperSnapshot(vector);
    }
  }
  Interceptor.replace(address(0x418ed4), currentPathReplacement);
  Interceptor.replace(address(0x418f06), relativePathReplacement);
  replaceIat(__IAT__['CreateFileA'], createFile);
  for (let index = 0; index < vectors.length; index += 1) {
    const vector = vectors[index];
    if (vector.kind === 'open') rows[index] = openSnapshot(vector);
    else if (vector.kind === 'open-or-create') {
      rows[index] = openOrCreateSnapshot(vector);
    }
  }
  send({rows: rows, done: true});
} catch (error) {
  send({error: error.stack || String(error), done: true});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'kind': row['kind'],
          'name': row['case'],
          'prefix': row['prefix'],
          'filename': row['filename'],
          'initial_handle': int(row['initial_handle'], 16),
          'mode': int(row['mode'], 16),
          'handles': [] if row['handles'] == '-' else
                     [int(value, 16) for value in row['handles'].split(',')],
          'cwd': row['cwd'],
      })
  if not vectors:
    raise ValueError('file-open vector file is empty')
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

  names = ('GetCurrentDirectoryA', 'CreateFileA')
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
      raise RuntimeError('file-open worker produced no snapshot')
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
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(vectors_path)]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'file-open',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [
          '0x004811A0', '0x00418E90', '0x00418ED4', '0x00418F06',
          '0x00418F5C', '0x004190BB'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' file-open snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
