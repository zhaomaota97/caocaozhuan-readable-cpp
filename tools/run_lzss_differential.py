#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'lzss.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let filePosition = 0;
let chunkIndex = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, size) {
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
}

const openReplacement = new NativeCallback((state, path, mode) => {
  events += 'open:' + mode + ':' + path.readUtf8String() + ':' +
            hex8(current.open_result) + '/';
  return current.open_result;
}, 'int', ['pointer', 'pointer', 'int'], 'thiscall');

function performRead(buffer, size) {
  const available = filePosition < current.payloadBytes.length
      ? current.payloadBytes.length - filePosition : 0;
  let count = Math.min(available, size >>> 0);
  if (chunkIndex < current.chunks.length) {
    const requested = current.chunks[chunkIndex++];
    count = Math.min(count, Math.max(requested, 0));
  }
  if (count > 0) {
    buffer.writeByteArray(current.payloadBytes.slice(
        filePosition, filePosition + count));
  }
  filePosition += count;
  events += 'read:' + (size >>> 0) + ':' + hex8(count) + '/';
  return count;
}

const readReplacement = new NativeCallback((state, buffer, size) =>
    performRead(buffer, size),
    'uint', ['pointer', 'pointer', 'uint'], 'thiscall');

const seekReplacement = new NativeCallback((state, offset, origin) => {
  const base = origin === 0 ? 0 : (origin === 1
      ? filePosition : current.payloadBytes.length);
  filePosition = (base + offset) >>> 0;
  events += 'seek:' + hex8(offset) + ':' + origin + '/';
}, 'void', ['pointer', 'int', 'int'], 'thiscall');

const readAtReplacement = new NativeCallback((state, offset, buffer, size) => {
  filePosition = offset >>> 0;
  events += 'seek:' + hex8(offset) + ':0/';
  performRead(buffer, size);
}, 'void', ['pointer', 'int', 'pointer', 'uint'], 'thiscall');

const diagnosticReplacement = new NativeCallback((level, format, path) => {
  events += 'diag:' + level + ':' + format.readUtf8String() + ':' +
            path.readUtf8String() + '/';
  return 0;
}, 'int', ['int', 'pointer', 'pointer'], 'mscdecl');

keepAlive.push(openReplacement, readReplacement, seekReplacement,
               readAtReplacement,
               diagnosticReplacement);
Interceptor.replace(address(0x418f5c), openReplacement);
Interceptor.replace(address(0x419167), readReplacement);
Interceptor.replace(address(0x41921f), seekReplacement);
Interceptor.replace(address(0x419184), readAtReplacement);
Interceptor.replace(address(0x42f699), diagnosticReplacement);

const readByte = new NativeFunction(
    address(0x41f9b0), 'uint', ['pointer'], 'thiscall');
const readBits = new NativeFunction(
    address(0x41fa24), 'int', ['pointer', 'int'], 'thiscall');
const readCode = new NativeFunction(
    address(0x41faba), 'int', ['pointer'], 'thiscall');
const decode = new NativeFunction(
    address(0x41fbd7), 'void', ['pointer', 'pointer', 'int'], 'thiscall');
const openPrimary = new NativeFunction(
    address(0x41fb35), 'int', ['pointer', 'pointer'], 'thiscall');
const openSecondary = new NativeFunction(
    address(0x41fb86), 'int', ['pointer', 'pointer'], 'thiscall');
const decompress = new NativeFunction(
    address(0x41fc89), 'uint', ['pointer', 'int', 'pointer'], 'thiscall');
const wrapperThiscall = new NativeFunction(
    address(0x41c350), 'uint', ['pointer', 'int', 'pointer'], 'thiscall');
const wrapperUnit = new NativeFunction(
    address(0x40bc1a), 'void', ['uint', 'pointer'], 'mscdecl');
const wrapperUi = new NativeFunction(
    address(0x41e6e2), 'void', ['uint', 'pointer'], 'mscdecl');
keepAlive.push(readByte, readBits, readCode, decode, openPrimary,
               openSecondary, decompress, wrapperThiscall, wrapperUnit,
               wrapperUi);

function resetInput() {
  const buffer = Memory.alloc(0x400);
  buffer.writeByteArray(new Array(0x400).fill(0));
  address(0x497af0).writePointer(buffer);
  address(0x497af4).writeU32(0);
  address(0x497aec).writePointer(buffer);
  address(0x497ae8).writeU8(0);
  address(0x497ae4).writeU8(0);
}

function stateText() {
  const base = address(0x497af0).readPointer();
  const cursor = address(0x497aec).readPointer();
  return 'remaining=' + hex8(address(0x497af4).readU32()) +
      ' cursor=' + hex8(cursor.sub(base).toUInt32()) +
      ' bit_count=' + hex8(address(0x497ae8).readU8()) +
      ' bit_cache=' + hex8(address(0x497ae4).readU8());
}

function decodeStateText() {
  return 'remaining=' + hex8(address(0x497af4).readU32()) +
      ' bit_count=' + hex8(address(0x497ae8).readU8()) +
      ' bit_cache=' + hex8(address(0x497ae4).readU8());
}

function snapshot(vector) {
  current = vector;
  events = '';
  filePosition = 0;
  chunkIndex = 0;
  resetInput();
  const resource = Memory.alloc(0x120);
  resource.writeByteArray(new Array(0x120).fill(0xcc));
  if (vector.dictionary.length > 0) {
    resource.add(4).writeByteArray(vector.dictionary);
  }
  let output = 'name=' + vector.name;
  if (vector.operation === 'fill') {
    const calls = vector.arguments.length > 0 ? vector.arguments[0] : 0;
    output += ' results=';
    for (let index = 0; index < calls; index += 1) {
      if (index !== 0) output += ',';
      output += hex8(readByte(resource));
    }
    output += ' ' + stateText();
  } else if (vector.operation === 'bits') {
    output += ' results=';
    for (let index = 0; index < vector.arguments.length; index += 1) {
      if (index !== 0) output += ',';
      output += hex8(readBits(resource, vector.arguments[index]));
    }
    output += ' ' + stateText();
  } else if (vector.operation === 'code') {
    const calls = vector.arguments.length > 0 ? vector.arguments[0] : 0;
    output += ' results=';
    for (let index = 0; index < calls; index += 1) {
      if (index !== 0) output += ',';
      output += hex8(readCode(resource));
    }
    output += ' ' + stateText();
  } else if (vector.operation === 'decode') {
    const decoded = Memory.alloc(Math.max(vector.output_size, 1));
    decoded.writeByteArray(new Array(Math.max(vector.output_size, 1)).fill(0xcc));
    decode(resource, decoded, vector.output_size);
    output += ' output=' + hexBytes(decoded, vector.output_size) +
        ' ' + stateText();
  } else if (vector.operation === 'open35' ||
             vector.operation === 'open86') {
    const path = Memory.allocUtf8String(vector.path);
    const result = vector.operation === 'open35'
        ? openPrimary(resource, path) : openSecondary(resource, path);
    output += ' result=' + hex8(result) +
        ' dictionary=' + hexBytes(resource.add(4), 0x100);
  } else if (vector.operation === 'decompress' ||
             vector.operation === 'decompress_null') {
    const decoded = Memory.alloc(7);
    decoded.writeByteArray(new Array(7).fill(0xcc));
    const destination = vector.operation === 'decompress_null'
        ? ptr(0) : decoded;
    const result = decompress(resource, vector.index, destination);
    output += ' result=' + hex8(result) +
        ' output=' + hexBytes(decoded, 7) + ' ' + decodeStateText();
  } else if (vector.operation === 'wrapper_thiscall') {
    const decoded = Memory.alloc(7);
    decoded.writeByteArray(new Array(7).fill(0xcc));
    const result = wrapperThiscall(resource, vector.index, decoded);
    output += ' result=' + hex8(result) +
        ' output=' + hexBytes(decoded, 7) + ' ' + decodeStateText();
  } else if (vector.operation === 'wrapper_unit' ||
             vector.operation === 'wrapper_ui') {
    const decoded = Memory.alloc(7);
    decoded.writeByteArray(new Array(7).fill(0xcc));
    if (vector.operation === 'wrapper_unit') {
      wrapperUnit(vector.index, decoded);
    } else {
      wrapperUi(vector.index, decoded);
    }
    output += ' output=' + hexBytes(decoded, 7) +
        ' ' + decodeStateText();
  } else {
    throw new Error('unknown operation: ' + vector.operation);
  }
  output += ' events=' + events;
  return output;
}

const rows = vectors.map(snapshot);
send({done: true, rows: rows});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
        'name': row['case'],
        'operation': row['operation'],
        'payloadBytes': bytes.fromhex(row['payload'])
        if row['payload'] != '-' else b'',
        'chunks': [] if row['chunks'] == '-'
        else [int(value) for value in row['chunks'].split(',')],
        'arguments': [] if row['arguments'] == '-'
        else [int(value) for value in row['arguments'].split(',')],
        'path': row['path'],
        'open_result': int(row['open_result'], 16),
        'output_size': int(row['output_size'], 0),
        'index': int(row['index'], 0),
        'dictionary': list(bytes.fromhex(row['dictionary']))
        if row['dictionary'] != '-' else [],
      })
  if not rows:
    raise ValueError('LZSS vector file is empty')
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error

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
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  encoded = []
  for vector in vectors:
    item = dict(vector)
    item['payload'] = len(vector['payloadBytes'])
    item['payloadBytes'] = list(vector['payloadBytes'])
    encoded.append(item)
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(encoded, separators=(',', ':')))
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
      raise RuntimeError('LZSS worker produced no snapshot')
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows
                if line.startswith('name=' + args.case + ' ')]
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
    'suite': 'lzss',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(vectors),
    'outputSha256': output_digest,
    'functions': [
      '0x0041F9B0', '0x0041FA24', '0x0041FABA', '0x0041FB35',
      '0x0041FB86', '0x0041FBD7', '0x0041FC89',
      '0x0040BC1A', '0x0041C350', '0x0041E6E2',
    ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' LZSS snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
