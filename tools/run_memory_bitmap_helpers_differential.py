#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'memory_bitmap_helpers.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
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

const getDcReplacement = new NativeCallback((window) => {
  events += 'gdc:' + hex8(window) + '/';
  return ptr(currentVector.dcResult);
}, 'pointer', ['pointer'], 'stdcall');
const createCompatibleDcReplacement = new NativeCallback((source) => {
  events += 'cdc:' + hex8(source) + '/';
  return ptr(currentVector.compatibleResult);
}, 'pointer', ['pointer'], 'stdcall');
const setStretchModeReplacement = new NativeCallback((deviceContext, mode) => {
  events += 'ssbm:' + hex8(deviceContext) + ':' + hex8(mode) + '/';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const releaseDcReplacement = new NativeCallback((window, deviceContext) => {
  events += 'rdc:' + hex8(window) + ':' + hex8(deviceContext) + '/';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getCapsReplacement = new NativeCallback((deviceContext, index) => {
  events += 'caps:' + hex8(deviceContext) + ':' + hex8(index) + '/';
  return currentVector.capsResult | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const globalAllocReplacement = new NativeCallback((flags, size) => {
  events += 'ga:' + hex8(flags) + ':' + hex8(size) + '/';
  return ptr(currentVector.allocResult);
}, 'pointer', ['uint', 'uint'], 'stdcall');
const globalLockReplacement = new NativeCallback((memory) => {
  events += 'gl:' + hex8(memory) + '/';
  return ptr(currentVector.lockResult);
}, 'pointer', ['pointer'], 'stdcall');
const globalUnlockReplacement = new NativeCallback((memory) => {
  events += 'gu:' + hex8(memory) + '/';
  return currentVector.unlockResult | 0;
}, 'int', ['pointer'], 'stdcall');
const globalFreeReplacement = new NativeCallback((memory) => {
  events += 'gf:' + hex8(memory) + '/';
  return ptr(currentVector.freeResult);
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(getDcReplacement, createCompatibleDcReplacement,
               setStretchModeReplacement, releaseDcReplacement,
               getCapsReplacement, globalAllocReplacement,
               globalLockReplacement, globalUnlockReplacement,
               globalFreeReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('GetDC', getDcReplacement);
replaceIat('CreateCompatibleDC', createCompatibleDcReplacement);
replaceIat('SetStretchBltMode', setStretchModeReplacement);
replaceIat('ReleaseDC', releaseDcReplacement);
replaceIat('GetDeviceCaps', getCapsReplacement);
replaceIat('GlobalAlloc', globalAllocReplacement);
replaceIat('GlobalLock', globalLockReplacement);
replaceIat('GlobalUnlock', globalUnlockReplacement);
replaceIat('GlobalFree', globalFreeReplacement);

function makeThiscallWrapper(addressValue, stackArguments) {
  let code;
  let callOffset;
  if (stackArguments === 0) {
    code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08, 0xe8, 0, 0, 0, 0,
            0xc9, 0xc2, 0x04, 0x00];
    callOffset = 6;
  } else if (stackArguments === 1) {
    code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x0c, 0x8b, 0x4d, 0x08,
            0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x08, 0x00];
    callOffset = 9;
  } else if (stackArguments === 2) {
    code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x10, 0xff, 0x75, 0x0c,
            0x8b, 0x4d, 0x08, 0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x0c, 0x00];
    callOffset = 12;
  } else {
    throw new Error('unsupported thiscall stack argument count');
  }
  const trampoline = Memory.alloc(64);
  keepAlive.push(trampoline);
  Memory.patchCode(trampoline, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  const nextInstruction = trampoline.add(callOffset + 5);
  const target = address(addressValue);
  trampoline.add(callOffset + 1).writeS32(target.sub(nextInstruction).toInt32());
  const argumentTypes = ['pointer'];
  for (let index = 0; index < stackArguments; index += 1) {
    argumentTypes.push('uint32');
  }
  return new NativeFunction(trampoline, 'uint32', argumentTypes, 'stdcall');
}

const createDeviceContext = new NativeFunction(
    address(0x47f33e), 'pointer', [], 'mscdecl');
const initializeBitmapInfo = new NativeFunction(
    address(0x47f36e), 'uint32', ['pointer'], 'stdcall');
const allocateHolder = makeThiscallWrapper(0x47f975, 2);
const releaseHolder = makeThiscallWrapper(0x47f9b6, 0);
keepAlive.push(createDeviceContext, initializeBitmapInfo, allocateHolder,
               releaseHolder);

function fillBytes(pointer, size, seed) {
  const word = new Uint8Array(4);
  new DataView(word.buffer).setUint32(0, seed >>> 0, true);
  for (let offset = 0; offset < size; offset += 4) {
    for (let index = 0; index < 4 && offset + index < size; index += 1) {
      pointer.add(offset + index).writeU8(word[index]);
    }
  }
}

function initializeHolder(pointer, vector) {
  fillBytes(pointer, 0x20, vector.outputSeed);
  pointer.add(0x10).writeU8(vector.objectState & 0xff);
  pointer.add(4).writeU32(vector.objectSize);
  pointer.add(8).writeU32(vector.objectHandle);
  pointer.add(0x0c).writeU32(vector.objectPointer);
  pointer.add(0x14).writeU32(vector.objectTail);
}

function snapshot(vector) {
  currentVector = vector;
  events = '';
  let result = 0;
  let state = '';
  if (vector.function === 0x0047f33e) {
    result = createDeviceContext().toUInt32();
  } else if (vector.function === 0x0047f36e) {
    const bitmapInfo = Memory.alloc(0x30);
    fillBytes(bitmapInfo, 0x30, vector.outputSeed);
    result = initializeBitmapInfo(bitmapInfo);
    state = ' bitmap=' + hexBytes(bitmapInfo, 0x30);
  } else if (vector.function === 0x0047f975) {
    const holder = Memory.alloc(0x20);
    initializeHolder(holder, vector);
    result = allocateHolder(holder, vector.objectSize, vector.mode);
    state = ' holder=' + hexBytes(holder, 0x20);
  } else if (vector.function === 0x0047f9b6) {
    const holder = Memory.alloc(0x20);
    initializeHolder(holder, vector);
    releaseHolder(holder);
    state = ' holder=' + hexBytes(holder, 0x20);
  } else {
    throw new Error('unsupported function: ' + hex8(vector.function));
  }
  return 'name=' + vector.name + ' result=' + hex8(result) + state +
         ' events=' + events;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': parse_hex(row['function']),
                'objectState': parse_hex(row['object_state']),
                'objectSize': parse_hex(row['object_size']),
                'objectHandle': parse_hex(row['object_handle']),
                'objectPointer': parse_hex(row['object_pointer']),
                'objectTail': parse_hex(row['object_tail']),
                'mode': parse_hex(row['mode']),
                'dcResult': parse_hex(row['dc_result']),
                'capsResult': parse_hex(row['caps_result']),
                'compatibleResult': parse_hex(row['compatible_result']),
                'lockResult': parse_hex(row['lock_result']),
                'allocResult': parse_hex(row['alloc_result']),
                'unlockResult': parse_hex(row['unlock_result']),
                'freeResult': parse_hex(row['free_result']),
                'outputSeed': parse_hex(row['output_seed']),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY[
            'IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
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

    import_names = (
        'GetDC', 'CreateCompatibleDC', 'SetStretchBltMode', 'ReleaseDC',
        'GetDeviceCaps', 'GlobalAlloc', 'GlobalLock', 'GlobalUnlock',
        'GlobalFree',
    )
    iat = {name: find_import_iat(executable, name) for name in import_names}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(45):
            raise RuntimeError('memory bitmap worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]['rows']
    finally:
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass
        if session is not None:
            session.detach()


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
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    command = [str(probe), str(args.vectors.resolve())]
    if args.case:
        command.append(args.case)
    completed = subprocess.run(
        command, check=True, capture_output=True, text=True, encoding='utf-8')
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
            'suite': 'memory-bitmap-helpers',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': [
                '0x0047F33E', '0x0047F36E',
                '0x0047F975', '0x0047F9B6',
            ],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} memory-bitmap helper snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
