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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_source.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const imageBase = 0x400000;
const keepAlive = [];

function at(address) {
  return moduleBase.add(address - imageBase);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, count) {
  let text = '';
  for (let index = 0; index < count; index++)
    text += pointer.add(index).readU8().toString(16).padStart(2, '0');
  return text;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const sourceObject = new NativeFunction(
    at(0x4268CC), 'pointer', ['uint'], 'mscdecl');
const releaseSource = new NativeFunction(
    at(0x426923), 'void', ['uint'], 'mscdecl');
keepAlive.push(sourceObject, releaseSource);

function sourceRecord(vector) {
  const index = vector.identifier & 0xfff;
  const record = at(0x4a1b68).add(index * 0x48);
  for (let offset = 0; offset < 0x48; offset++)
    record.add(offset).writeU8((vector.seed + offset) & 0xff);
  if (vector.text === '0') {
    record.add(8).writeU8(0);
  } else {
    record.add(8).writeUtf8String(vector.text);
    record.add(8 + vector.text.length).writeU8(0);
  }
  return record;
}

function selectedRecord(vector) {
  const index = vector.identifier & 0xfff;
  return at(0x4a1b68).add((index < 0x200 ? index : 0) * 0x48);
}

function run(vector) {
  const prepared = sourceRecord(vector);
  let pointer;
  if (vector.function === 0x004268CC)
    pointer = sourceObject(vector.identifier);
  else if (vector.function === 0x00426923) {
    releaseSource(vector.identifier);
    pointer = sourceObject(vector.identifier);
  } else
    throw new Error('unsupported function ' + hex8(vector.function));
  const record = vector.function === 0x00426923
      ? selectedRecord(vector) : prepared;
  return 'case=' + vector.name + ' pointer=' + hex8(pointer.toUInt32()) +
      ' record=' + hexBytes(record, 0x48);
}

muteNativeAudioImports();
setImmediate(() => {
  try {
    send({done: true, rows: vectors.map(run)});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def parse_hex(text):
    return int(text, 16) if text.lower().startswith('0x') else int(text, 10)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': parse_hex(row['function']),
                'identifier': parse_hex(row['identifier']),
                'text': row['text'],
                'seed': parse_hex(row['seed']),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in modules['modules']
                if module['file'] == 'Ekd5.exe')


def run_native(vectors, executable, working_directory):
    finished = threading.Event()
    rows = []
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
                rows.extend(payload.get('rows', []))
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
        if not finished.wait(45):
            raise RuntimeError('status source worker timed out')
        if errors:
            raise RuntimeError(errors[0])
        return rows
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
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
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
            'suite': 'status-source',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x004268CC', '0x00426923'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status source traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
