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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'position_records.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const imageBase = 0x400000;
const keepAlive = [];
let randomValues = [];
let validationValues = [];
let randomCount = 0;
let validationCount = 0;
let callbackError = 0;

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = ntHeaders.add(20).add(0x60 + 8);
  for (let descriptor = moduleBase.add(importDirectory.readU32()); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      if (lookup.add(index * 4).readU32() === 0) break;
      iat.add(index * 4).writePointer(
          dll === 'winmm.dll' ? noSound : noMci);
    }
  }
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

muteNativeAudioImports();
const randomCallback = new NativeCallback(limit => {
  if (limit !== 100 || randomCount >= randomValues.length) {
    callbackError = 1;
    return 0;
  }
  return randomValues[randomCount++];
}, 'uint', ['uint'], 'mscdecl');
const validationCallback = new NativeCallback((_x, _y, width, height, direction) => {
  if (width !== 3 || height !== 3 || direction !== 4 ||
      validationCount >= validationValues.length) {
    callbackError = 1;
    return 0;
  }
  return validationValues[validationCount++];
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(randomCallback, validationCallback);
Interceptor.replace(moduleBase.add(0x47FB13 - imageBase), randomCallback);
Interceptor.replace(moduleBase.add(0x42830A - imageBase), validationCallback);

const choosePosition = new NativeFunction(
    moduleBase.add(0x428DAB - imageBase), 'void',
    ['pointer', 'pointer', 'uint'], 'mscdecl');
keepAlive.push(choosePosition);
const records = moduleBase.add(0x49CF68 - imageBase);
const xBuffer = Memory.alloc(4);
const yBuffer = Memory.alloc(4);

function seedRecord(record) {
  if (record.index >= 0x80) return;
  const address = records.add(record.index * 0x40);
  address.add(0x28).writeU16(record.active);
  address.add(0x04).writeU16(record.x);
  address.add(0x06).writeU16(record.y);
}

function seedState(vector) {
  for (let index = 0; index < 0x2000; index++) {
    records.add(index).writeU8((index * 13 + 5) & 0xFF);
  }
  vector.records.forEach(seedRecord);
  randomValues = vector.random_values;
  validationValues = vector.validation_values;
  randomCount = 0;
  validationCount = 0;
  callbackError = 0;
  xBuffer.writeU16(0xFFFF);
  yBuffer.writeU16(0xFFFF);
}

function recordsHash() {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < 0x2000; index++) {
    hash = Math.imul(hash ^ records.add(index).readU8(), 16777619) >>> 0;
  }
  return hex32(hash);
}

function run(vector) {
  seedState(vector);
  if (vector.function !== 0x00428DAB) throw new Error('unsupported function');
  choosePosition(xBuffer, yBuffer, vector.mode);
  return 'case=' + vector.name + ' result=00000000' +
      ' x=' + hex32(xBuffer.readU16()) +
      ' y=' + hex32(yBuffer.readU16()) +
      ' rng=' + randomCount +
      ' validation=' + validationCount +
      ' callbacks=' + callbackError +
      ' records=' + recordsHash();
}

setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def parse_list(text):
    if not text or text == '-':
        return []
    return [int(value, 0) for value in text.split('|')]


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in rows:
        records = []
        for prefix in ('r0', 'r1'):
            records.append({
                'index': int(row[prefix + 'index'], 0),
                'active': int(row[prefix + 'active'], 0),
                'x': int(row[prefix + 'x'], 0),
                'y': int(row[prefix + 'y'], 0),
            })
        vectors.append({
            'name': row['name'],
            'function': int(row['function'], 0),
            'mode': int(row['mode'], 0),
            'random_values': parse_list(row['random_values']),
            'validation_values': parse_list(row['validation_values']),
            'records': records,
        })
    return vectors


def reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in modules['modules']
                if module['file'] == 'Ekd5.exe')


def run_native(vectors, executable, cwd):
    finished = threading.Event()
    result = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                result.extend(payload.get('rows', []))
                finished.set()

    source = FRIDA_SOURCE.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(30):
            raise RuntimeError('position record worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return result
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
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
                break
        if len(cxx_rows) != len(native_rows):
            print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'position-records',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00428DAB'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} free-position traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
