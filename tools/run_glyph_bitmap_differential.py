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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'glyph_bitmap.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const outputSize = __OUTPUT_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function hexBytes(pointer, size) {
  let output = '';
  for (let index = 0; index < size; index += 1) {
    output += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return output;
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

const patBltReplacement = new NativeCallback(
    (dc, x, y, width, height, operation) => {
      events += 'pat:' + hex8(dc.toUInt32()) + ':' + hex8(x) + ':' +
                hex8(y) + ':' + hex8(width) + ':' + hex8(height) + ':' +
                hex8(operation) + '/';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');

const setBkModeReplacement = new NativeCallback((dc, mode) => {
  events += 'bk:' + hex8(dc.toUInt32()) + ':' + hex8(mode) + '/';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const setTextColorReplacement = new NativeCallback((dc, color) => {
  events += 'color:' + hex8(dc.toUInt32()) + ':' + hex8(color) + '/';
  return ptr(0);
}, 'pointer', ['pointer', 'uint'], 'stdcall');

const textOutReplacement = new NativeCallback((dc, x, y, text, count) => {
  events += 'text:' + hex8(dc.toUInt32()) + ':' + hex8(x) + ':' +
            hex8(y) + ':' + hex8(count) + ':' + hexBytes(text, count) + '/';
  return 1;
}, 'int', ['pointer', 'int', 'int', 'pointer', 'int'], 'stdcall');

const getDiBitsReplacement = new NativeCallback(
    (dc, bitmap, start, lines, bits, bitmapInfo, usage) => {
      events += 'dib:' + hex8(dc.toUInt32()) + ':' +
                hex8(bitmap.toUInt32()) + ':' + hex8(start) + ':' +
                hex8(lines) + ':' + hex8(bitmapInfo.toUInt32()) + ':' +
                hex8(usage) + '/';
      for (let index = 0; index < 0x40; index += 1) {
        bits.add(index).writeU8((0x80 + index) & 0xff);
      }
      return lines | 0;
    }, 'int',
    ['pointer', 'pointer', 'uint', 'uint', 'pointer', 'pointer', 'uint'],
    'stdcall');

keepAlive.push(patBltReplacement, setBkModeReplacement,
               setTextColorReplacement, textOutReplacement,
               getDiBitsReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('PatBlt', patBltReplacement);
replaceIat('SetBkMode', setBkModeReplacement);
replaceIat('SetTextColor', setTextColorReplacement);
replaceIat('TextOutA', textOutReplacement);
replaceIat('GetDIBits', getDiBitsReplacement);

const buildGlyph = new NativeFunction(
    address(__FUNCTION__), 'void', ['uint', 'pointer'], 'mscdecl');
keepAlive.push(buildGlyph);

const rows = [];
for (const vector of vectors) {
  events = '';
  setWord(0x4b78e0, 0x12345678);
  setWord(0x4b9e00, 0x23456789);
  setWord(0x4bd0e0, vector.metricsStart);
  setWord(0x4bd0e8, vector.metricsEnd);
  setWord(0x4bd0f0, vector.metricsTop);
  const output = Memory.alloc(outputSize);
  output.writeByteArray(new Array(outputSize).fill(0));
  buildGlyph(vector.character, output);
  rows.push('name=' + vector.name + ' output=' + hexBytes(output, outputSize) +
            ' events=' + events);
}
send({done: true, rows: rows});
'''


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'character': int(row['character'], 16),
                'metricsEnd': int(row['metrics_end'], 16),
                'metricsTop': int(row['metrics_top'], 16),
                'metricsStart': int(row['metrics_start'], 16),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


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


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def run_native(vectors, executable, working_directory, function_address,
               output_size):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or
                          message.get('description', 'native worker failed'))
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

    import_names = ('PatBlt', 'SetBkMode', 'SetTextColor', 'TextOutA',
                    'GetDIBits')
    iat = {name: find_import_iat(executable, name) for name in import_names}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__IAT__', json.dumps(iat, separators=(',', ':')))
              .replace('__FUNCTION__', f'0x{function_address:x}')
              .replace('__OUTPUT_SIZE__', str(output_size)))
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
        if not finished.wait(30):
            raise RuntimeError('glyph bitmap worker produced no snapshot')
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
    parser.add_argument('--function', type=lambda value: int(value, 0),
                        default=0x47e6b9)
    parser.add_argument('--output-size', type=lambda value: int(value, 0),
                        default=0x20)
    parser.add_argument('--suite', default='glyph-bitmap')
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

    native_rows = run_native(
        vectors, executable, working_directory, args.function,
        args.output_size)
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
            'suite': args.suite,
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': [f'0x{args.function:08X}'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} glyph bitmap snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
