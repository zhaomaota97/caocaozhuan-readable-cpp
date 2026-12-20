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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_window.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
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

const subtract = new NativeCallback((first, second) => {
  const result = first > second ? first - second : 0;
  trace.push('subtract=' + hex32(first) + ':' + hex32(second) + ':' +
      hex32(result));
  return result;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const container = new NativeCallback((_object, offset, first, count) => {
  trace.push('container=' + hex32(offset) + ':' + hex32(first) + ':' +
      hex32(count) + ':12345678');
  return ptr(0x12345678);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const bitmap = new NativeCallback((x, y, width, height, pointer) => {
  trace.push('bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
      ':' + hex32(height) + ':' + hex32(pointer));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const prepareBitmap = new NativeCallback((x, y, width, height, pointer) => {
  trace.push('mode=' + hex32(7));
  trace.push('bitmap=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
      ':' + hex32(height) + ':' + hex32(pointer));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const retain = new NativeCallback(() => { trace.push('retain'); },
    'void', [], 'mscdecl');
const release = new NativeCallback(() => { trace.push('release'); },
    'void', [], 'mscdecl');
const select = new NativeCallback(value => {
  trace.push('select=' + hex32(value));
}, 'void', ['int'], 'mscdecl');
const mode = new NativeCallback(value => {
  trace.push('mode=' + hex32(value));
}, 'void', ['uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  trace.push('configure=' + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const line = new NativeCallback((x1, y1, x2, y2, pattern) => {
  trace.push('line=' + hex32(x1) + ':' + hex32(y1) + ':' + hex32(x2) +
      ':' + hex32(y2) + ':' + hex32(pattern));
}, 'void', ['int', 'int', 'int', 'int', 'uint'], 'mscdecl');
keepAlive.push(subtract, container, bitmap, prepareBitmap, retain, release,
    select, mode, configure, line);

Interceptor.replace(address(0x47fa9e), subtract);
Interceptor.replace(address(0x47fa40), container);
Interceptor.replace(address(0x47e09b), bitmap);
Interceptor.replace(address(0x41e61f), prepareBitmap);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
Interceptor.replace(address(0x47cae3), select);
Interceptor.replace(address(0x47d1ca), mode);
Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x47d4be), line);

const prepareWindow = new NativeFunction(
    address(0x47349c), 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
const drawBackground = new NativeFunction(
    address(0x473202), 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const drawWindow = new NativeFunction(
    address(0x4735bb), 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const drawTopLayer = new NativeFunction(
    address(0x473623), 'void', ['pointer'], 'thiscall');
keepAlive.push(prepareWindow, drawBackground, drawWindow, drawTopLayer);

function snapshot(vector) {
  currentVector = vector;
  trace = [];
  const object = Memory.alloc(0x7c);
  applySparseObject(vector.data, object, 0x7c);
  if (vector.operation === 0x47349c) {
    prepareWindow(object, vector.x, vector.y, vector.width, vector.height);
  } else if (vector.operation === 0x473202) {
    drawBackground(ptr(0), vector.x, vector.y, vector.width, vector.height,
        vector.style, vector.action06);
  } else if (vector.operation === 0x4735bb) {
    drawWindow(object, vector.x, vector.y, vector.width, vector.height,
        vector.style);
  } else if (vector.operation === 0x473623) {
    drawTopLayer(object);
  } else {
    throw new Error('unknown dialog window operation');
  }
  return 'name=' + vector.case + ' trace=' + trace.join(',') +
      ' object=' + hexBytes(object, 0x7c);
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
            vector = {'case': row['case']}
            for field in ('operation', 'x', 'y', 'width', 'height', 'style'):
                vector[field] = int(row[field], 16)
            vector['data'] = row['data'].strip()
            vector['action11'] = int(row['action11'], 16)
            vector['action06'] = int(row['action06'], 16)
            vectors.append(vector)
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
            raise RuntimeError('dialog window worker produced no snapshot')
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
            'suite': 'dialog-window',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00473202', '0x0047349C', '0x004735BB',
                          '0x00473623'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} dialog window snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
