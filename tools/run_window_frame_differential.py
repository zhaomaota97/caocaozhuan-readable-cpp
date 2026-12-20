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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_frame.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let trace = [];

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, count) {
  let value = '';
  for (let index = 0; index < count; index += 1) {
    value += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return value;
}

function applySparseObject(specification, pointer, size) {
  pointer.writeByteArray(new Array(size).fill(0));
  if (!specification) return;
  for (const item of specification.split(';')) {
    const [offsetText, value] = item.split('=');
    const offset = parseInt(offsetText, 16);
    const bytes = [];
    for (let index = 0; index < value.length; index += 2) {
      bytes.push(parseInt(value.slice(index, index + 2), 16));
    }
    pointer.add(offset).writeByteArray(bytes);
  }
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const select = new NativeCallback(value => {
  trace.push('select=' + hex32(value));
}, 'void', ['int'], 'mscdecl');
const retain = new NativeCallback(() => { trace.push('retain'); },
    'void', [], 'mscdecl');
const release = new NativeCallback(() => { trace.push('release'); },
    'void', [], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace.push('configure=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const rectangle = new NativeCallback((left, top, right, bottom, mode) => {
  trace.push('rectangle=' + hex32(left) + ':' + hex32(top) + ':' +
      hex32(right) + ':' + hex32(bottom) + ':' + hex32(mode));
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');
keepAlive.push(select, retain, release, configure, rectangle);

Interceptor.replace(address(0x47cae3), select);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x47dbc3), rectangle);

const tint = new NativeFunction(
    address(0x473ae5), 'void', ['pointer', 'uint'], 'thiscall');
const edge = new NativeFunction(
    address(0x473bef), 'void', ['pointer'], 'thiscall');
const thumb = new NativeFunction(
    address(0x473a5b), 'void', ['pointer', 'int'], 'thiscall');
const span = new NativeFunction(
    address(0x473a30), 'void', ['pointer', 'int'], 'thiscall');
const sequence = new NativeFunction(
    address(0x4736ec), 'void', ['pointer'], 'thiscall');
keepAlive.push(tint, edge, thumb, span, sequence);

function snapshot(vector) {
  trace = [];
  const object = Memory.alloc(0x20);
  applySparseObject(vector.data, object, 0x20);
  if (vector.operation === 0x473ae5) {
    tint(object, vector.value >>> 0);
  } else if (vector.operation === 0x473bef) {
    edge(object);
  } else if (vector.operation === 0x473a5b) {
    thumb(object, vector.value | 0);
  } else if (vector.operation === 0x473a30) {
    span(object, vector.value | 0);
  } else if (vector.operation === 0x4736ec) {
    sequence(object);
  } else {
    throw new Error('unknown window frame operation');
  }
  return 'name=' + vector.case + ' trace=' + trace.join(',') +
      ' object=' + hexBytes(object, 0x20);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || error.toString()});
}
'''


def load_vectors(path):
    vectors = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vectors.append({
                'case': row['case'],
                'operation': int(row['operation'], 16),
                'value': int(row['value'], 16),
                'data': row['data'].strip(),
            })
    if not vectors:
        raise ValueError('differential vector file is empty')
    return vectors


def reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, cwd):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get(
                'stack', message.get('description', 'native worker failed')))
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
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(45):
            raise RuntimeError('window frame worker produced no snapshot')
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
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['case'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    command = [str(probe), str(args.vectors.resolve())]
    if args.case:
        command.append(args.case)
    completed = subprocess.run(
        command, check=True, capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f'mismatch at row {index}: C++={actual!r} native={expected!r}')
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
            'suite': 'window-frame',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x004736EC', '0x00473A30', '0x00473A5B',
                          '0x00473AE5', '0x00473BEF'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window frame snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
