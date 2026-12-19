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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_render.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let trace = '';
let currentVectorName = '';
let mapTileOverride = false;
let mapTileCallsRemaining = 0;
const testMap = Memory.alloc(0x9c50);
const mapFlaggedTileCount = 4;
keepAlive.push(testMap);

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

function hex16(value) {
  return (value & 0xffff).toString(16).padStart(4, '0');
}

function stackU32(context, index) {
  return ptr(context.esp).add(4 + index * 4).readU32();
}

muteNativeAudioImports();
Interceptor.replace(moduleBase.add(0x47CAE3 - 0x400000), new NativeCallback(
    value => { trace += 'select=' + hex32(value) + ';'; },
    'void', ['int'], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x47D1F1 - 0x400000), new NativeCallback(
    (state, color, tail) => {
      trace += 'configure=' + hex32(state) + ',' + hex32(color) + ',' +
          hex32(tail) + ';';
    }, 'void', ['uint', 'uint', 'uint'], 'mscdecl'));
Interceptor.attach(moduleBase.add(0x42B040 - 0x400000), {
  onEnter() { trace += 'copy;'; }
});
Interceptor.attach(moduleBase.add(0x42AE60 - 0x400000), {
  onEnter() {
    trace += 'pair=' + hex32(stackU32(this.context, 0) & 0xffff) + ',' +
        hex32(stackU32(this.context, 1) & 0xffff) + ';';
  }
});
Interceptor.attach(moduleBase.add(0x42B010 - 0x400000), {
  onLeave(retval) {
    const offset = ptr(retval).sub(moduleBase).toInt32() >>> 0;
    trace += 'bitmap=' + hex32(offset) + ';';
  }
});
Interceptor.replace(moduleBase.add(0x47E09B - 0x400000), new NativeCallback(
    (x, y, width, height, bitmap) => {
      const offset = ptr(bitmap).sub(moduleBase).toInt32() >>> 0;
      trace += 'draw=' + hex32(x) + ',' + hex32(y) + ',' + hex32(width) +
          ',' + hex32(height) + ',' + hex32(offset) + ';';
    }, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x42789D - 0x400000), new NativeCallback(
    (x, y, width, height) => {
      trace += 'clip=' + hex32(x & 0xffff) + ',' + hex32(y & 0xffff) + ',' +
          hex32(width & 0xffff) + ',' + hex32(height & 0xffff) + ',;';
      return 1;
    }, 'uint16', ['uint', 'uint', 'uint', 'uint'], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x427E77 - 0x400000), new NativeCallback(
    () => { trace += 'select-objects;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x427C37 - 0x400000), new NativeCallback(
    () => { trace += 'sort-objects;'; }, 'void', [], 'mscdecl'));
Interceptor.replace(moduleBase.add(0x47D281 - 0x400000), new NativeCallback(
    (x, y, width, height) => {
      trace += 'clip-config=' + hex32(x) + ',' + hex32(y) + ',' +
          hex32(width) + ',' + hex32(height) + ',;';
    }, 'void', ['int', 'int', 'int', 'int'], 'mscdecl'));
Interceptor.attach(moduleBase.add(0x47FA40 - 0x400000), {
  onEnter(args) {
    this.mapTile = mapTileOverride && mapTileCallsRemaining > 0;
    if (!this.mapTile) return;
    mapTileCallsRemaining--;
    // 0x0047FA40 is thiscall: args[0] is the first stack parameter.
    this.offset = args[0].toUInt32();
  },
  onLeave(retval) {
    if (!this.mapTile) return;
    const address = moduleBase.add(0x1000);
    retval.replace(address);
    trace += 'tile=' + hex32(this.offset) + ',' +
        '00001000;';
  }
});

const drawObject = new NativeFunction(
    moduleBase.add(0x42A2C4 - 0x400000), 'void',
    ['pointer', 'uint', 'uint'], 'thiscall');
const drawObjects = new NativeFunction(
    moduleBase.add(0x427A94 - 0x400000), 'void', [], 'mscdecl');
const drawMapLayer = new NativeFunction(
    moduleBase.add(0x427FF2 - 0x400000), 'void', [], 'mscdecl');
keepAlive.push(drawObject, drawObjects, drawMapLayer);

function seedObject(object, index) {
  object.add(0x04).writeU16(index + 1);
  object.add(0x06).writeU16(index + 2);
  object.add(0x08).writeU16(0);
  object.add(0x10).writePointer(moduleBase.add(0x4AEB38 - 0x400000));
  object.add(0x1e).writeU16(0x1000 + index);
  object.add(0x20).writeU16(0x2000 + index);
  object.add(0x2e).writeU16(2);
  object.add(0x2a).writeU16(3);
}

function objectWords(object) {
  let output = '';
  for (const offset of [0x1e, 0x20, 0x22, 0x24]) {
    output += hex16(object.add(offset).readU16()) + ',';
  }
  return output;
}

function prepareWorld() {
  const map = moduleBase.add(0x4A0000 - 0x400000);
  const container = moduleBase.add(0x4AEB38 - 0x400000);
  container.add(4).writeU32(0x9c50);
  container.add(0xc).writePointer(map);
  container.add(0x10).writeU8(1);
  map.add(8).writeU16(0);
  moduleBase.add(0x49CEB4 - 0x400000).writeU16(0);
  moduleBase.add(0x49CEB6 - 0x400000).writeU16(0);
}

function seedMapScene(drawOriginX, rowAdvance) {
  const map = testMap;
  const flags = moduleBase.add(0x49F1C0 - 0x400000);
  const tileContainer = moduleBase.add(0x4AAB80 - 0x400000);
  tileContainer.add(4).writeU32(0xffffffff);
  tileContainer.add(0xc).writePointer(moduleBase);
  tileContainer.add(0x10).writeU8(1);
  moduleBase.add(0x49CEA4 - 0x400000).writePointer(map);
  moduleBase.add(0x49CEB0 - 0x400000).writeU16(rowAdvance & 0xffff);
  moduleBase.add(0x49CEF0 - 0x400000).writeU16(drawOriginX & 0xffff);
  for (let index = 0; index < 0x4e28; index++) {
    map.add(index * 2).writeU16((0x100 + ((index * 17) & 0x3ff)) & 0xffff);
  }
  for (let index = 0; index < 4000; index++) {
    flags.add(index * 2).writeU16(0);
  }
  flags.add(0).writeU16(1);
  flags.add(80 * 2).writeU16(1);
  flags.add(81 * 2).writeU16(3);
  flags.add(3999 * 2).writeU16(2);
}

function run(vector) {
  currentVectorName = vector.name;
  trace = '';
  prepareWorld();
  const objectBase = moduleBase.add(0x49CF68 - 0x400000);
  if (vector.function === 0x0042A2C4) {
    seedObject(objectBase, 0);
    drawObject(objectBase, vector.x, vector.y);
    return `case=${vector.name} trace=${trace} object=${objectWords(objectBase)}`;
  }
  if (vector.function === 0x00427FF2) {
    seedMapScene(vector.x, vector.y);
    moduleBase.add(0x498074 - 0x400000).writeU16(vector.count);
    for (let index = 0; index < vector.count; index++) {
      const object = objectBase.add(index * 0x40);
      seedObject(object, index);
      moduleBase.add(0x49EFC0 - 0x400000 + index * 4).writePointer(object);
    }
    mapTileOverride = true;
    mapTileCallsRemaining = mapFlaggedTileCount;
    drawMapLayer();
    mapTileOverride = false;
    let output = '';
    for (let index = 0; index < vector.count; index++) {
      output += objectWords(objectBase.add(index * 0x40));
    }
    return `case=${vector.name} trace=${trace} object=${output}`;
  }
  moduleBase.add(0x498074 - 0x400000).writeU16(vector.count);
  for (let index = 0; index < vector.count; index++) {
    const object = objectBase.add(index * 0x40);
    seedObject(object, index);
    moduleBase.add(0x49EFC0 - 0x400000 + index * 4).writePointer(object);
  }
  drawObjects();
  let output = '';
  for (let index = 0; index < vector.count; index++) {
    output += objectWords(objectBase.add(index * 0x40));
  }
  return `case=${vector.name} trace=${trace} object=${output}`;
}

setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: 'case=' + currentVectorName + ': ' +
        String(error && error.stack || error)});
  }
});
'''


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    return [{
        'name': row['name'],
        'function': int(row['function'], 0),
        'x': int(row['x'], 0),
        'y': int(row['y'], 0),
        'count': int(row['count'], 0),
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
            raise RuntimeError('status render worker produced no snapshot')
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
            'suite': 'status-render',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0042A2C4', '0x00427A94', '0x00427FF2'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} status render call traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
