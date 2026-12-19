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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_map_frames.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let trace = '';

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
      iat.add(index * 4).writePointer(dll === 'winmm.dll' ? noSound : noMci);
    }
  }
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

muteNativeAudioImports();
Interceptor.replace(moduleBase.add(0x427F8E - 0x400000), new NativeCallback(
    () => { trace += 'reduce;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x427FF2 - 0x400000), new NativeCallback(
    () => { trace += 'draw-map;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x41E5DB - 0x400000), new NativeCallback(
    () => { trace += 'retain;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x41E5F6 - 0x400000), new NativeCallback(
    () => { trace += 'release;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x41E405 - 0x400000), new NativeCallback(
    () => { trace += 'restore-palette;'; }, 'void', [], 'mscdecl'));

const redraw = new NativeFunction(
    moduleBase.add(0x428160 - 0x400000), 'void', [], 'mscdecl');
const renderFrame = new NativeFunction(
    moduleBase.add(0x4281B3 - 0x400000), 'void', [], 'mscdecl');
const returnFrame = new NativeFunction(
    moduleBase.add(0x428B05 - 0x400000), 'uint', [], 'mscdecl');
const returnFramePalette = new NativeFunction(
    moduleBase.add(0x428B11 - 0x400000), 'uint', [], 'mscdecl');
keepAlive.push(redraw, renderFrame, returnFrame, returnFramePalette);
const flags = moduleBase.add(0x49F1C0 - 0x400000);

function seedFlags(seed) {
  for (let index = 0; index < 4000; index++) {
    flags.add(index * 2).writeU16(
        (0xa500 ^ Math.imul(index, 73) ^ seed) & 0xffff);
  }
}

function flagsHash() {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < 4000; index++) {
    const value = flags.add(index * 2).readU16();
    hash = Math.imul(hash ^ (value & 0xff), 16777619) >>> 0;
    hash = Math.imul(hash ^ (value >>> 8), 16777619) >>> 0;
  }
  return hex32(hash);
}

function run(vector) {
  trace = '';
  seedFlags(vector.seed);
  let result = 0;
  if (vector.function === 0x00428160) {
    redraw();
  } else if (vector.function === 0x004281B3) {
    renderFrame();
  } else if (vector.function === 0x00428B05) {
    result = returnFrame();
  } else if (vector.function === 0x00428B11) {
    result = returnFramePalette();
  } else {
    throw new Error('unsupported function');
  }
  let output = `case=${vector.name} trace=${trace} flags=${flagsHash()}`;
  if (vector.function === 0x00428B05 || vector.function === 0x00428B11) {
    output += ' result=' + hex32(result);
  }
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
    return [{
        'name': row['name'],
        'function': int(row['function'], 0),
        'seed': int(row['seed'], 0),
    } for row in rows]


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
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('status map frame worker produced no snapshot')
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
            'suite': 'status-map-frames',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00428160', '0x004281B3',
                          '0x00428B05', '0x00428B11'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status map frame traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
