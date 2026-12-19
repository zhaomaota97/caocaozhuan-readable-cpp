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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_records.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let renderCalls = 0;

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
Interceptor.replace(moduleBase.add(0x28B05), new NativeCallback(() => {
  renderCalls++;
  return 0;
}, 'uint', [], 'mscdecl'));

const lookupRecord = new NativeFunction(
    moduleBase.add(0x2896A), 'uint', ['int'], 'mscdecl');
const recordCoordinates = new NativeFunction(
    moduleBase.add(0x289F8), 'pointer', ['pointer'], 'mscdecl');
const recordCategory = new NativeFunction(
    moduleBase.add(0x28A69), 'uint', ['pointer'], 'mscdecl');
const clearRecord = new NativeFunction(
    moduleBase.add(0x28B22), 'uint', ['int'], 'mscdecl');
const configureRecord = new NativeFunction(
    moduleBase.add(0x28B87), 'uint', ['int', 'int', 'int'], 'mscdecl');
const initializeRecord = new NativeFunction(
    moduleBase.add(0x28C1E), 'uint',
    ['uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint',
     'uint', 'pointer'], 'mscdecl');
keepAlive.push(lookupRecord, recordCoordinates, recordCategory,
               clearRecord, configureRecord, initializeRecord);

const records = moduleBase.add(0x49CF68 - 0x400000);
const coordinates = moduleBase.add(0x49CED8 - 0x400000);
const selectedWord = moduleBase.add(0x49CEE4 - 0x400000);
const byteTable = moduleBase.add(0x48B920 - 0x400000);
const identifierBuffer = Memory.alloc(4);

function seedRecord(index, identifier, active, state, x, y) {
  if (index >= 0x80) return;
  const record = records.add(index * 0x40);
  record.add(0x28).writeU16(active);
  record.add(0x3A).writeU16(identifier);
  record.add(0x2E).writeU16(state);
  record.add(0x1E).writeU16(x);
  record.add(0x20).writeU16(y);
}

function seedState(vector) {
  for (let index = 0; index < 0x2000; index++) {
    records.add(index).writeU8((index * 13 + 5) & 0xFF);
  }
  if (vector.function === 0x00428C1E) {
    if (vector.match_index < 0x80) {
      records.add(vector.match_index * 0x40 + 0x28)
          .writeU16(vector.active_value);
    }
  } else {
    seedRecord(vector.inactive_index, vector.identifier, 0x0001, 0, 0, 0);
    seedRecord(vector.match_index, vector.identifier, vector.active_value,
               vector.record_state, vector.x, vector.y);
  }
  coordinates.writeU16(0);
  coordinates.add(4).writeU16(0);
  selectedWord.writeU16(
      vector.function === 0x00428C1E ? 0x1234 : vector.selected_word);
  byteTable.add(vector.table_encoded * 9 + 1).writeU8(vector.table_byte);
  identifierBuffer.writeU16(vector.identifier);
  renderCalls = 0;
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
  const preHash = recordsHash();
  let result = 0;
  let returnKind = 'value';
  if (vector.function === 0x0042896A) {
    result = lookupRecord(vector.identifier) & 0xffff;
  } else if (vector.function === 0x004289F8) {
    const pointer = recordCoordinates(identifierBuffer);
    returnKind = pointer.isNull()
        ? 'null'
        : (pointer.equals(coordinates) ? 'coordinates' : 'other');
  } else if (vector.function === 0x00428A69) {
    result = recordCategory(identifierBuffer);
  } else if (vector.function === 0x00428B22) {
    result = clearRecord(vector.identifier) & 0xffff;
  } else if (vector.function === 0x00428B87) {
    result = configureRecord(vector.identifier, vector.first_value,
                             vector.second_value);
  } else if (vector.function === 0x00428C1E) {
    result = initializeRecord(
        vector.identifier, vector.record_state, vector.x, vector.y,
        vector.first_value, vector.second_value, vector.selected_word,
        vector.inactive_index, vector.table_encoded,
        records.add(vector.match_index * 0x40)) & 0xffff;
  } else {
    throw new Error('unsupported function');
  }
  let output = 'case=' + vector.name + ' result=' + hex32(result);
  output += ' return=' + returnKind + ' records=' + recordsHash();
  output += ' pre=' + preHash;
  output += ' x=' + hex32(coordinates.readU16());
  output += ' y=' + hex32(coordinates.add(4).readU16());
  output += ' selected=' + hex32(selectedWord.readU16());
  output += ' render=' + renderCalls;
  return output;
}

setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    fields = ('identifier', 'match_index', 'inactive_index', 'active_value',
              'record_state', 'x', 'y', 'first_value', 'second_value',
              'selected_word', 'table_encoded', 'table_byte')
    vectors = []
    for row in rows:
        vector = {
            'name': row['name'],
            'function': int(row['function'], 0),
        }
        vector.update({field: int(row[field], 0) for field in fields})
        vectors.append(vector)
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
            raise RuntimeError('status record worker produced no snapshot')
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
            'suite': 'status-records',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0042896A', '0x004289F8', '0x00428A69',
                          '0x00428B22', '0x00428B87', '0x0042A4B0',
                          '0x00428C1E'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status record traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
