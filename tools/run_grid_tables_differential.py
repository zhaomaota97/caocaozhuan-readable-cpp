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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'grid_tables.tsv'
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
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function fillMemory(pointer, count, expression) {
  for (let index = 0; index < count; index += 1) {
    pointer.add(index * 2).writeU16(expression(index));
  }
}

function gridText(pointer) {
  let result = '';
  for (let index = 0; index < 0x32 * 0x50; index += 1) {
    result += pointer.add(index * 2).readU16().toString(16).padStart(4, '0');
  }
  return result;
}

function wordBytesText(pointer, byteCount) {
  let result = '';
  for (let index = 0; index < byteCount / 2; index += 1) {
    result += pointer.add(index * 2).readU16().toString(16).padStart(4, '0');
  }
  return result;
}

function stateText(storage) {
  const addresses = [
    0x498050, 0x498054, 0x49CEF0, 0x49CEB0, 0x49CEB2, 0x49CEB4,
    0x49CEB6, 0x49CEB8, 0x49CEBA,
  ];
  let result = '';
  for (const address of addresses) {
    result += moduleBase.add(address - 0x400000).readU16()
        .toString(16).padStart(4, '0');
  }
  for (const address of [0x49CEA0, 0x49CEA4, 0x49CEA8, 0x49CEAC]) {
    const pointer = moduleBase.add(address - 0x400000).readPointer();
    result += (pointer.sub(storage).toUInt32() / 2)
        .toString(16).padStart(4, '0');
  }
  return result;
}

function snapshot(vector) {
  let grid;
  let suffix = '';
  if (vector.function === 0x004276F3) {
    grid = moduleBase.add(0x4A0000 - 0x400000)
        .add(vector.pointerOffset * 2);
    fillMemory(grid, 0x32 * 0x50, index => (index * 7 + 3) & 0xFFFF);
    moduleBase.add(0x49CEA4 - 0x400000).writePointer(grid);
    const initialize = new NativeFunction(
        moduleBase.add(0x4276F3 - 0x400000), 'void', [], 'mscdecl');
    keepAlive.push(initialize);
    initialize();
  } else if (vector.function === 0x00427789) {
    grid = moduleBase.add(0x49F1C0 - 0x400000);
    fillMemory(grid, 0x32 * 0x50, index => (index * 13 + 7) & 0xFFFF);
    const applyRectangle = new NativeFunction(
        moduleBase.add(0x427789 - 0x400000), 'void',
        ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
    keepAlive.push(applyRectangle);
    applyRectangle(
        vector.argument0, vector.argument1, vector.argument2,
        vector.argument3, vector.argument4);
  } else if (vector.function === 0x004297CA) {
    grid = moduleBase.add(0x49F1C0 - 0x400000);
    fillMemory(grid, 0x32 * 0x50, index => (index * 13 + 7) & 0xFFFF);

    const containerData = Memory.alloc(
        0x9C50 + 0x4E28 * 2, {lifeTime: 'script'});
    const storage = containerData.add(0x9C50);
    for (let offset = 0; offset < 0x9C50; offset += 1) {
      storage.add(offset).writeU8((offset * 29 + 11) & 0xFF);
    }
    const container = moduleBase.add(0x4AEB38 - 0x400000);
    container.add(0x04).writeU32(0x9C50 + 0x4E28 * 2);
    container.add(0x0C).writePointer(containerData);
    container.add(0x10).writeU8(4);

    const seeds = [
      [0x498050, 0x1111], [0x498054, 0x2222], [0x49CEF0, 0x3333],
      [0x49CEB0, 0x4444], [0x49CEB2, 0x5555], [0x49CEB4, 0x6666],
      [0x49CEB6, 0x7777], [0x49CEB8, 0x8888], [0x49CEBA, 0x9999],
    ];
    for (const [address, value] of seeds) {
      moduleBase.add(address - 0x400000).writeU16(value);
    }
    for (const address of [0x49CEA0, 0x49CEA4, 0x49CEA8, 0x49CEAC]) {
      moduleBase.add(address - 0x400000).writePointer(moduleBase.add(0x20));
    }

    const resetMap = new NativeFunction(
        moduleBase.add(0x4297CA - 0x400000), 'void', [], 'mscdecl');
    keepAlive.push(resetMap);
    resetMap();
    suffix = ` storage=${wordBytesText(storage, 0x9C50)}` +
        ` state=${stateText(containerData)}`;
  } else {
    throw new Error('unknown grid function: ' + vector.name);
  }
  return `case=${vector.name} grid=${gridText(grid)}${suffix}`;
}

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
# removed duplicate source terminator

def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        return [{
            'name': row['case'],
            'function': int(row['function'], 16),
            'argument0': int(row['argument0'], 16),
            'argument1': int(row['argument1'], 16),
            'argument2': int(row['argument2'], 16),
            'argument3': int(row['argument3'], 16),
            'argument4': int(row['argument4'], 16),
            'pointerOffset': int(row['pointer_offset'], 16),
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
            raise RuntimeError('grid worker produced no snapshot')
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
                limit = min(len(expected), len(actual))
                difference = next(
                    (offset for offset in range(limit)
                     if expected[offset] != actual[offset]),
                    limit)
                start = max(0, difference - 40)
                end = difference + 80
                print(f'mismatch at row {index}, character {difference}')
                print(f'lengths: C++={len(expected)} native={len(actual)}')
                print(f'C++:    ...{expected[start:end]}...')
                print(f'native: ...{actual[start:end]}...')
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
            'suite': 'grid-tables',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x004276F3', '0x00427789', '0x004297CA'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} grid table snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
