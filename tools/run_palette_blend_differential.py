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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'palette_blend.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const paletteAddress = address(0x497770);
const lookupAddress = address(0x4b1b28);

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function generatedByte(seed, index, stride, addend, mask) {
  return ((seed + index * stride + addend) & mask) & 0xff;
}

function fillPalette(target, seed) {
  for (let index = 0; index < 0x300; index += 1) {
    target.add(index).writeU8(generatedByte(seed, index, 7, 3, 0x0f));
  }
}

function fillLookup(target, seed) {
  for (let index = 0; index < 0x1000; index += 1) {
    target.add(index).writeU8(generatedByte(seed, index, 37, 11, 0xff));
  }
}

function maskByte(vector, index) {
  if (vector.mask_pattern === 0) return 0;
  if (vector.mask_pattern === 1) {
    return index % 3 === 0
        ? 0 : generatedByte(vector.mask_seed, index, 13, 0, 0xff);
  }
  if (vector.mask_pattern === 2) {
    return generatedByte(vector.mask_seed, index, 13, 0, 0xff);
  }
  if (vector.mask_pattern === 3) {
    return generatedByte(vector.mask_seed, index, 1, 0, 0x0f);
  }
  if (vector.mask_pattern === 4) return index === 0 ? 0 : 0x7f;
  throw new Error('unknown mask pattern');
}

function crc32(target, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= target.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function hexBytes(target, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += target.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

const blend = new NativeFunction(
    address(0x42fd5a), 'void',
    ['int32', 'int32', 'pointer', 'pointer', 'pointer', 'uint', 'int32',
     'pointer', 'uint'], 'mscdecl');
keepAlive.push(blend);

function snapshot(vector) {
  const count = Math.imul(vector.width, vector.height) >>> 0;
  const mask = Memory.alloc(Math.max(count, 1));
  const source = Memory.alloc(Math.max(count, 1));
  const destination = Memory.alloc(Math.max(count, 1));
  const optional = Memory.alloc(0x300);

  for (let index = 0; index < count; index += 1) {
    mask.add(index).writeU8(maskByte(vector, index));
    source.add(index).writeU8(
        generatedByte(vector.source_seed, index, 29, 3, 0xff));
    destination.add(index).writeU8(
        (vector.palette_seed ^ vector.lookup_seed ^ index ^ 0xa5) & 0xff);
  }
  fillPalette(paletteAddress, vector.palette_seed);
  fillLookup(lookupAddress, vector.lookup_seed);
  fillPalette(optional, (vector.palette_seed ^ 0x5a) & 0xff);

  blend(vector.width, vector.height, mask, source, destination,
        vector.blend_amount, vector.mode,
        vector.use_optional_palette ? optional : ptr(0), vector.factor);

  return 'name=' + vector.case +
      ' destination=' + hexBytes(destination, count) +
      ' palette=' + hex32(crc32(paletteAddress, 0x300)) +
      ' lookup=' + hex32(crc32(lookupAddress, 0x1000));
}

send({rows: vectors.map(snapshot), done: true});
'''

FIELDS = (
    'width', 'height', 'blend_amount', 'mode', 'factor',
    'use_optional_palette', 'palette_seed', 'lookup_seed', 'mask_seed',
    'mask_pattern', 'source_seed',
)


def load_vectors(path):
    vectors = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vector = {'case': row['case']}
            for field in FIELDS:
                vector[field] = int(row[field], 16)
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
            raise RuntimeError('palette blend worker produced no snapshot')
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
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    if args.case:
        vectors = [vector for vector in vectors if vector['case'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    command = [str(probe), str(vectors_path)]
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
            'suite': 'palette-blend',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0042FD5A'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} palette blend snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
