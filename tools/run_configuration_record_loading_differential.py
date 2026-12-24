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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'configuration_record_loading.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function redirect(rva, replacement) {
  const target = address(rva);
  Memory.patchCode(target, 5, cursor => {
    cursor.writeByteArray([0xe9, 0, 0, 0, 0]);
    cursor.add(1).writeS32(
        replacement.sub(target.add(5)).toInt32());
  });
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; --index) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

let activeReads = [];
let activeReadIndex = 0;
let trimmedValue = 0;
const observedSelectors = [];
const observedBases = [];
const observedIndices = [];
const recordStorage = Memory.alloc(0x80 * 0x40);

const readCallback = new NativeCallback((_receiver, selector) => {
  const normalized = selector >>> 0;
  observedSelectors.push(normalized);
  if (activeReadIndex >= activeReads.length) return 0x8000;
  return activeReads[activeReadIndex++] >>> 0;
}, 'uint32', ['pointer', 'uint'], 'mscdecl');
const trimmedCallback = new NativeCallback(
    () => trimmedValue >>> 0, 'uint32', [], 'mscdecl');
const recordCallback = new NativeCallback((base, index) => {
  const normalizedBase = base.toUInt32();
  const normalizedIndex = index >>> 0;
  observedBases.push(normalizedBase);
  observedIndices.push(normalizedIndex);
  return recordStorage.add((normalizedIndex & 0x7f) * 0x40);
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(readCallback, trimmedCallback, recordCallback);

redirect(0x4183f7, makeThiscallCallbackWrapper(readCallback, 1));
redirect(0x41885a, trimmedCallback);
redirect(0x418dd0, makeThiscallCallbackWrapper(recordCallback, 1));
Interceptor.flush();

const stream = Memory.alloc(4);
const classRecords = new NativeFunction(
    address(0x4125c5), 'uint32', ['pointer'], 'mscdecl');
const unitRecords = new NativeFunction(
    address(0x4129a4), 'uint32', ['pointer'], 'mscdecl');
keepAlive.push(stream, classRecords, unitRecords);

function recordHash() {
  const data = new Uint8Array(recordStorage.readByteArray(0x80 * 0x40));
  let hash = 2166136261;
  for (const byte of data) {
    hash = Math.imul(hash ^ byte, 16777619) >>> 0;
  }
  return hash;
}

function joinedReads(count) {
  return observedSelectors.slice(0, count).map(hex32).join(',');
}

function joinedLookups(count) {
  return observedIndices.slice(0, count).map((index, position) =>
      hex32(observedBases[position]) + ':' + hex32(index)).join(',');
}

function run(vector) {
  activeReads = vector.reads;
  activeReadIndex = 0;
  trimmedValue = vector.trimmedStatistic;
  observedSelectors.length = 0;
  observedBases.length = 0;
  observedIndices.length = 0;
  address(0x496e23).writeU8(vector.classBias);
  const recordBytes = new Uint8Array(0x80 * 0x40);
  for (let index = 0; index < recordBytes.length; ++index) {
    recordBytes[index] =
        (vector.seed ^ ((index * 0x3d) & 0xff) ^
         (Math.floor(index / 0x40) * 0x9b)) & 0xff;
  }
  recordStorage.writeByteArray(recordBytes);
  const result = (vector.unit ? unitRecords(stream) : classRecords(stream)) >>> 0;
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' reads=' + joinedReads(observedSelectors.length) +
      ' lookups=' +
      joinedLookups(observedIndices.length) +
      ' records=' + hex32(recordHash());
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def selectors_for(unit):
  if unit:
    return [2, 0x26, 0x26, 4, 4, 0x2B, 0x3E, 0x45, 7, 2, 4, 4]
  return [2, 0x26, 4, 4, 0x2B, 0x3E, 0x45, 7, 2, 4, 4]


def generate_reads(vector):
  selectors = selectors_for(vector['unit'])
  modes = [0, 2, 3, 4, 5, 6, 0xFFFF]
  kinds = [0, 1, 2, 3, 4, 0xFF]
  trims = [0, 1, 0x32, 0x33, 0x34, 0xFF, 0xFFFF, 0x100]
  switches = [0, 1, 2, 0xFFFF, 0x100]
  records = 0x50 if vector['unit'] else 0x14
  reads = []
  for record in range(records):
    for position, selector in enumerate(selectors):
      if selector == 2:
        value = 0xFFFF if vector['pattern'] == 4 else 0x100 + record
      elif selector == 0x26:
        if vector['pattern'] == 1:
          value = 0xFFFF
        elif vector['pattern'] == 3:
          offsets = [0, 1, 0xFFFF] if vector['unit'] else [0, 2, 0xFFFF]
          value = offsets[(record + position) % len(offsets)]
        else:
          value = 1 + record % 3
      elif selector == 4:
        value = 0x11000000 + record * 0x101 + position
      elif selector == 0x2B:
        value = kinds[record % len(kinds)] if vector['pattern'] == 3 \
            else record % 6
      elif selector == 0x3E:
        if vector['pattern'] == 1:
          value = 0xFFFF
        elif vector['pattern'] == 3:
          value = trims[record % len(trims)]
        else:
          value = 0x2C + record % 0x10
      elif selector == 0x45:
        if vector['pattern'] == 1:
          value = 0xFFFF
        elif vector['pattern'] == 3:
          value = switches[record % len(switches)]
        else:
          value = record % 8
      elif selector == 7:
        if vector['pattern'] == 1:
          value = 0xFFFF
        elif vector['pattern'] in (2, 3):
          value = modes[record % len(modes)]
        else:
          value = record % 7
      else:
        value = 0xA000 + record * 0x10 + position
      reads.append(value)

  abort = vector['abortPosition']
  if abort != 0xFFFFFFFF:
    reads[abort] = 0x80000000 if selectors[abort % len(selectors)] == 4 \
        else 0x8000
  return reads


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vector = {
          'name': row['case'],
          'unit': row['operation'] == 'unit',
          'trimmedStatistic': int(row['trimmed_statistic'], 16),
          'classBias': int(row['class_bias'], 16),
          'seed': int(row['seed'], 16),
          'pattern': int(row['pattern'], 16),
          'abortPosition': int(row['abort_position'], 16),
      }
      vector['reads'] = generate_reads(vector)
      vectors.append(vector)
  return vectors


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
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(90):
      raise RuntimeError('configuration record loader worker timed out')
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

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('FAIL:', vectors[index]['name'])
        print('cxx:   ', actual)
        print('native:', expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: cxx=%d native=%d' %
            (len(cxx_rows), len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'configuration-record-loading',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': ['0x004125C5', '0x004129A4'],
    }, indent=2) + '\n', encoding='utf-8')
  print('PASS: %d configuration record loader snapshots match' %
        len(cxx_rows))
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
