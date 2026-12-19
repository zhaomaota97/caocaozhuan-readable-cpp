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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'map_queries.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const optionalHeader = ntHeaders.add(20);
  const importDirectory = optionalHeader.add(0x60 + 8);
  const importRva = importDirectory.readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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
      iat.add(index * 4).writePointer(
          dllName === 'winmm.dll' ? noSound : noMci);
    }
  }
}

function hex16(value) {
  return (value & 0xffff).toString(16).padStart(4, '0');
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function gridDigest() {
  const grid = moduleBase.add(0x49F1C0 - 0x400000);
  let hash = 2166136261;
  for (let index = 0; index < 0x32 * 0x50; index += 1) {
    const value = grid.add(index * 2).readU16();
    for (const byte of [value & 0xff, value >>> 8]) {
      hash = Math.imul(hash ^ byte, 16777619) >>> 0;
    }
  }
  return hash;
}

function fillMemory(pointer, count, expression) {
  for (let index = 0; index < count; index += 1) {
    pointer.add(index).writeU8(expression(index) & 0xff);
  }
}

function snapshot(vector) {
  const map = moduleBase.add(0x4A0000 - 0x400000);
  const object = moduleBase.add(0x4AEB38 - 0x400000);
  fillMemory(map, 0x9c50, index => index * 7 + 3);
  object.add(4).writeU32(0x9c50);
  object.add(0xc).writePointer(map);
  object.add(0x10).writeU8(1);
  map.add(2).writeU16(vector.metaWidth);
  map.add(4).writeU16(vector.metaHeight);
  map.add(6).writeU16(vector.metaLayers);
  map.add(vector.mapOffset & 0xffff).writeU16(vector.mapValue);
  moduleBase.add(0x49CEB4 - 0x400000).writeU16(vector.cameraX);
  moduleBase.add(0x49CEB6 - 0x400000).writeU16(vector.cameraY);

  const address = moduleBase.add(vector.function - 0x400000);
  if (vector.function === 0x0042789D) {
    const grid = moduleBase.add(0x49F1C0 - 0x400000);
    for (let index = 0; index < 0x32 * 0x50; index += 1) {
      grid.add(index * 2).writeU16((index * 13 + 7) & 0xffff);
    }
    const clip = new NativeFunction(
        address, 'uint16', ['uint', 'uint', 'uint', 'uint'], 'mscdecl');
    keepAlive.push(clip);
    const result = clip(
        vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3]);
    return `case=${vector.name} result=${hex16(result)}`
        + ` grid=${hex32(gridDigest())}`;
  }
  if (vector.function === 0x004272C5) {
    const transform = new NativeFunction(
        address, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
    keepAlive.push(transform);
    const pair = Memory.alloc(4);
    pair.writeU16(vector.arguments[0]);
    pair.add(2).writeU16(vector.arguments[1]);
    transform(pair, pair.add(2), vector.arguments[2]);
    return `case=${vector.name} x=${hex16(pair.readU16())}`
        + ` y=${hex16(pair.add(2).readU16())}`;
  }
  if (vector.function === 0x004281C7 || vector.function === 0x0042830A) {
    const place = new NativeFunction(
        address, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'],
        'mscdecl');
    keepAlive.push(place);
    const pair = Memory.alloc(4);
    pair.writeU16(vector.arguments[0]);
    pair.add(2).writeU16(vector.arguments[1]);
    const result = place(
        pair, pair.add(2), vector.arguments[2], vector.arguments[3],
        vector.arguments[4]);
    return `case=${vector.name} x=${hex16(pair.readU16())}`
        + ` y=${hex16(pair.add(2).readU16())}`
        + ` result=${hex16(result)}`;
  }

  let width = 1;
  if (vector.function === 0x004271C7) width = 6;
  else if (vector.function === 0x004270D3) width = 3;
  const types = new Array(width).fill('uint');
  const query = new NativeFunction(address, 'uint16', types, 'mscdecl');
  keepAlive.push(query);
  const result = query(...vector.arguments.slice(0, width));
  return `case=${vector.name} result=${hex16(result)}`;
}

muteNativeAudioImports();

Interceptor.attach(moduleBase.add(0x483BC0 - 0x400000), {
  onLeave() {
    try {
      send({rows: vectors.map(vector => {
        try {
          return snapshot(vector);
        } catch (error) {
          throw new Error(vector.name + ': ' + String(error && error.stack || error));
        }
      }), done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        return [{
            'name': row['case'],
            'function': int(row['function'], 16),
            'arguments': [int(row['arg' + str(index)], 16)
                          for index in range(6)],
            'mapOffset': int(row['map_offset'], 16),
            'mapValue': int(row['map_value'], 16),
            'metaWidth': int(row['meta_width'], 16),
            'metaHeight': int(row['meta_height'], 16),
            'metaLayers': int(row['meta_layers'], 16),
            'cameraX': int(row['camera_x'], 16),
            'cameraY': int(row['camera_y'], 16),
        } for row in csv.DictReader(stream, delimiter='\t')]


def load_reference_digest():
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
            errors.append(message.get('description', 'native worker failed'))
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
        if not finished.wait(30):
            raise RuntimeError('map query worker produced no snapshot')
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
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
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
            'suite': 'map-queries',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': [
                '0x00426BB6', '0x004270D3', '0x004271C7', '0x004272C5',
                '0x0042789D'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} map query snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
