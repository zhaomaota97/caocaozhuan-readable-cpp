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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'vtable_dispatch.tsv'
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
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');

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
        if ((thunk & 0x80000000) !== 0) {
          throw new Error('unexpected WINMM ordinal import');
        }
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function makeWrapper(address, argc, calleeCleanup, zeroEdx = false) {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  if (zeroEdx) code.push(0x31, 0xD2);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7f) throw new Error('wrapper cleanup is too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
       'uint32']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const decrement = makeWrapper(0x463E95, 0, 0);
const store = makeWrapper(0x464D2B, 2, 8);
const compare = makeWrapper(0x46CB68, 3, 12, true);

function pointerInCode(stub, position, pointer) {
  stub.add(position).writeU32(pointer.toUInt32());
}

function makeDecrementCallback(state) {
  const stub = Memory.alloc(Process.pageSize);
  stub.writeByteArray([
    0xFF, 0x05, 0, 0, 0, 0,
    0x89, 0x0D, 0, 0, 0, 0,
    0x8B, 0x41, 0x20,
    0xA3, 0, 0, 0, 0,
    0xC7, 0x41, 0x20, 0xEF, 0xBE, 0xAD, 0xDE,
    0xC3,
  ]);
  pointerInCode(stub, 2, state.add(0));
  pointerInCode(stub, 8, state.add(4));
  pointerInCode(stub, 16, state.add(8));
  Memory.protect(stub, Process.pageSize, 'rwx');
  keepAlive.push(stub);
  return stub;
}

function makeStoreCallback(state) {
  const stub = Memory.alloc(Process.pageSize);
  stub.writeByteArray([
    0xFF, 0x05, 0, 0, 0, 0,
    0x89, 0x0D, 0, 0, 0, 0,
    0x8B, 0x44, 0x24, 0x04,
    0xA3, 0, 0, 0, 0,
    0x8B, 0x41, 0x1C,
    0xA3, 0, 0, 0, 0,
    0xC7, 0x41, 0x1C, 0xBE, 0xBA, 0xFE, 0xCA,
    0xC2, 0x04, 0x00,
  ]);
  pointerInCode(stub, 2, state.add(0));
  pointerInCode(stub, 8, state.add(4));
  pointerInCode(stub, 17, state.add(12));
  pointerInCode(stub, 25, state.add(8));
  Memory.protect(stub, Process.pageSize, 'rwx');
  keepAlive.push(stub);
  return stub;
}

function makeCompareCallback(state) {
  const stub = Memory.alloc(Process.pageSize);
  stub.writeByteArray([
    0xFF, 0x05, 0, 0, 0, 0,
    0xA1, 0, 0, 0, 0,
    0x83, 0xF8, 0x01,
    0x75, 0x20,
    0x89, 0x0D, 0, 0, 0, 0,
    0x8B, 0x44, 0x24, 0x04,
    0xA3, 0, 0, 0, 0,
    0x8B, 0x44, 0x24, 0x08,
    0xA3, 0, 0, 0, 0,
    0xB8, 0x44, 0x33, 0x22, 0x11,
    0xC2, 0x08, 0x00,
    0x89, 0x0D, 0, 0, 0, 0,
    0x8B, 0x44, 0x24, 0x04,
    0xA3, 0, 0, 0, 0,
    0x8B, 0x44, 0x24, 0x08,
    0xA3, 0, 0, 0, 0,
    0xB8, 0x04, 0x03, 0x02, 0x01,
    0xC2, 0x08, 0x00,
  ]);
  pointerInCode(stub, 2, state.add(0));
  pointerInCode(stub, 7, state.add(0));
  pointerInCode(stub, 18, state.add(4));
  pointerInCode(stub, 27, state.add(8));
  pointerInCode(stub, 36, state.add(12));
  pointerInCode(stub, 50, state.add(16));
  pointerInCode(stub, 59, state.add(20));
  pointerInCode(stub, 68, state.add(24));
  Memory.protect(stub, Process.pageSize, 'rwx');
  keepAlive.push(stub);
  return stub;
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function snapshot(vector) {
  const state = Memory.alloc(32);
  state.writeByteArray([
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  ]);
  const vtable = Memory.alloc(0x58);
  const object = Memory.alloc(0x100);
  object.writeByteArray(Array(0x100).fill(0));

  let stub;
  let fieldOffset;
  let vtableOffset;
  if (vector.function === 0x00463E95) {
    stub = makeDecrementCallback(state);
    fieldOffset = 0x20;
    vtableOffset = 0x40;
  } else if (vector.function === 0x00464D2B) {
    stub = makeStoreCallback(state);
    fieldOffset = 0x1c;
    vtableOffset = 0x3c;
  } else if (vector.function === 0x0046CB68) {
    stub = makeCompareCallback(state);
    vtableOffset = 0x54;
  } else {
    throw new Error('unknown vector function: ' + vector.name);
  }

  vtable.add(vtableOffset).writePointer(stub);
  object.writePointer(vtable);
  if (fieldOffset !== undefined) object.add(fieldOffset).writeU32(vector.field);
  if (vector.function === 0x00463E95) {
    decrement(object, 0, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x00464D2B) {
    store(object, vector.argument0, vector.argument1, 0, 0, 0, 0, 0);
  } else {
    const result = compare(
        object, vector.argument0, vector.argument1, vector.field,
        0, 0, 0, 0);
    const calls = state.readU32();
    const firstEcx = state.add(4).readU32() === object.toUInt32() ? 1 : 0;
    const firstArg0 = state.add(8).readU32();
    const firstArg1 = state.add(12).readU32();
    const secondEcx = state.add(16).readU32() === object.toUInt32() ? 1 : 0;
    const secondArg0 = state.add(20).readU32();
    const secondArg1 = state.add(24).readU32();
    const secondArg0HighEcx =
        (secondArg0 & 0xffffff00) === (object.toUInt32() & 0xffffff00)
            ? 1 : 0;
    keepAlive.push(state, vtable, object);
    return `name=${vector.name} result=${hex8(result)} calls=${calls} ` +
           `first_ecx=${firstEcx} first_arg0=${hex8(firstArg0)} ` +
           `first_arg1=${hex8(firstArg1)} second_ecx=${secondEcx} ` +
           `second_arg0_low=${hex8(secondArg0 & 0xff)} ` +
           `second_arg0_high_ecx=${secondArg0HighEcx} ` +
           `second_arg1=${hex8(secondArg1)}`;
  }

  const field = object.add(fieldOffset).readU32();
  const calls = state.readU32();
  const ecxMatches = state.add(4).readU32() === object.toUInt32() ? 1 : 0;
  const seen = state.add(8).readU32();
  const argument = state.add(12).readU32();
  keepAlive.push(state, vtable, object);
  return `name=${vector.name} field=${hex8(field)} calls=${calls} ` +
         `ecx=${ecxMatches} seen=${hex8(seen)} arg=${hex8(argument)}`;
}

Interceptor.attach(moduleBase.add(0x483BC0 - 0x400000), {
  onLeave() {
    try {
      const rows = vectors.map(vector => {
        try {
          return snapshot(vector);
        } catch (error) {
          throw new Error(vector.name + ': ' + String(error && error.stack || error));
        }
      });
      send({rows, done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': int(row['function'], 16),
                'field': int(row['field'], 16),
                'argument0': int(row['argument0'], 16),
                'argument1': int(row['argument1'], 16),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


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
            return
        if message.get('type') != 'send':
            return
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
            raise RuntimeError('vtable dispatch worker produced no snapshot')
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
    vectors = load_vectors(args.vectors.resolve())
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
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
            'suite': 'vtable-dispatch',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00463E95', '0x00464D2B', '0x0046CB68'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} vtable dispatch snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
