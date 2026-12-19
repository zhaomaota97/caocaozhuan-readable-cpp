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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'surface_bitmap.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex8(value) {
  return asU32(value).toString(16).padStart(8, '0');
}

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
}

function crc32(bytes) {
  let crc = 0xffffffff;
  for (let index = 0; index < bytes.length; index += 1) {
    crc ^= bytes[index];
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function fillPattern(pointer, seed) {
  for (let offset = 0; offset < 0x6000; offset += 1) {
    pointer.add(offset).writeU8((seed + offset * 37 + 11) & 0xff);
  }
}

function bytesHex(pointer, count) {
  const bytes = new Uint8Array(pointer.readByteArray(count));
  let text = '';
  for (let index = 0; index < bytes.length; index += 1) {
    text += bytes[index].toString(16).padStart(2, '0');
  }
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();
const framebuffer = Memory.alloc(0x6000);
const bitmap = Memory.alloc(0x6000);
keepAlive.push(framebuffer, bitmap);
const drawBitmap = new NativeFunction(
    address(0x47e09b), 'void',
    ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const captureBitmap = new NativeFunction(
    address(0x47e251), 'void',
    ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
keepAlive.push(drawBitmap, captureBitmap);

function snapshot(vector) {
  const index = asU32(vector.selected_index);
  const wordOffset = index * 4;
  const surfaceOffset = index * 8;
  const clipOffset = index * 16;
  const draw = vector.operation === 0;
  fillPattern(framebuffer, draw ? vector.output_seed : vector.seed);
  fillPattern(bitmap, draw ? vector.seed : vector.output_seed);
  setWord(0x4bd044, index);
  setWord(0x4bc018, 1);
  setWord(0x4b9220 + wordOffset, vector.surface_width);
  setWord(0x4b9ae0 + wordOffset, vector.surface_height);
  setWord(0x4ba570 + wordOffset, vector.stride);
  setWord(0x4b8598 + surfaceOffset, vector.offset_x);
  setWord(0x4b859c + surfaceOffset, vector.offset_y);
  setWord(0x4b8a48 + wordOffset, vector.orientation);
  setWord(0x4ba3e0 + wordOffset, vector.state);
  setWord(0x4b88b8 + wordOffset, vector.mode);
  setWord(0x4ba21c, asU32(framebuffer));
  setWord(0x4bd120 + clipOffset, vector.draw_clip_left);
  setWord(0x4bd124 + clipOffset, vector.draw_clip_top);
  setWord(0x4bd128 + clipOffset, vector.draw_clip_right);
  setWord(0x4bd12c + clipOffset, vector.draw_clip_bottom);
  setWord(0x4b8be0 + clipOffset, vector.capture_clip_left);
  setWord(0x4b8be4 + clipOffset, vector.capture_clip_top);
  setWord(0x4b8be8 + clipOffset, vector.capture_clip_right);
  setWord(0x4b8bec + clipOffset, vector.capture_clip_bottom);
  setWord(0x4b7dc8 + wordOffset, 0);
  setWord(0x4b7f58 + wordOffset, 0);
  setWord(0x4b7a90 + wordOffset, 0);
  setWord(0x4b7c20 + wordOffset, 0);
  if (draw) {
    drawBitmap(vector.x | 0, vector.y | 0, vector.width,
        vector.height | 0, bitmap);
  } else {
    captureBitmap(vector.x | 0, vector.y | 0, vector.width,
        vector.height | 0, bitmap);
  }
  return 'name=' + vector.name +
      ' input=' + hex8(vector.x) + ',' + hex8(vector.y) + ',' +
      hex8(vector.width) + ',' + hex8(vector.height) +
      ' rect=' +
      hex8(readWord(0x4b7dc8 + wordOffset)) + ',' +
      hex8(readWord(0x4b7f58 + wordOffset)) + ',' +
      hex8(readWord(0x4b7a90 + wordOffset)) + ',' +
      hex8(readWord(0x4b7c20 + wordOffset)) +
      ' framebuffer=' + hex8(crc32(new Uint8Array(
          framebuffer.readByteArray(0x6000)))) +
      ' bitmap=' + hex8(crc32(new Uint8Array(
          bitmap.readByteArray(0x6000)))) +
      ' sample=' + bytesHex(bitmap, 64);
}

send({rows: vectors.map(snapshot), done: true});
'''

INTEGER_FIELDS = (
    'operation', 'selected_index', 'surface_width', 'surface_height',
    'stride', 'offset_x', 'offset_y', 'orientation',
    'draw_clip_left', 'draw_clip_top', 'draw_clip_right', 'draw_clip_bottom',
    'capture_clip_left', 'capture_clip_top', 'capture_clip_right',
    'capture_clip_bottom', 'state', 'mode', 'x', 'y', 'width', 'height',
    'seed', 'output_seed',
)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            loaded = {'name': row['case']}
            for field in INTEGER_FIELDS:
                loaded[field] = int(row[field], 16)
            rows.append(loaded)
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
        if not finished.wait(45):
            raise RuntimeError('surface bitmap worker produced no snapshot')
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
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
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
            'suite': 'surface-bitmap',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047E09B', '0x0047E251'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} surface bitmap snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
