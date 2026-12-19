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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'mci_audio.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';
let current = null;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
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

const mciReplacement = new NativeCallback((device, message, flags, parameters) => {
  events += 'mci:' + hex8(device) + ':' + hex8(message) + ':' + hex8(flags);
  if (!parameters.isNull()) {
    if (message === 0x806) {
      events += ':' + hex8(parameters.readU32());
    } else if (message === 0x803) {
      events += ':open=' + parameters.add(8).readPointer().readUtf8String();
    } else if (message === 0x814) {
      events += ':' + hex8(parameters.add(8).readU32());
      parameters.add(4).writeU32(current.status_result);
    } else {
      events += ':ignored';
    }
  } else {
    events += ':null';
  }
  events += '/';
  if (message === 0x806 && current.clear_after_play) {
    address(0x497ae0).writeU16(0xffff);
  }
  return current.mci_result;
}, 'int', ['uint', 'uint', 'uint', 'pointer'], 'stdcall');
keepAlive.push(mciReplacement);

muteNativeAudioImports();
replaceIat('mciSendCommandA', mciReplacement);

const queryState = new NativeFunction(
    address(0x41f707), 'int', ['pointer'], 'thiscall');
const pause = new NativeFunction(
    address(0x41f76b), 'void', ['pointer'], 'thiscall');
const play = new NativeFunction(
    address(0x41f7a1), 'int', ['pointer', 'uint'], 'thiscall');
const initializeAvi = new NativeFunction(
    address(0x41f072), 'int', ['pointer'], 'thiscall');
const initializeAviWrapper = new NativeFunction(
    address(0x41f05f), 'int', ['pointer'], 'thiscall');
const initializeAviAltWrapper = new NativeFunction(
    address(0x41f7fe), 'int', ['pointer'], 'thiscall');
const queryPaused = new NativeFunction(
    address(0x41f6b3), 'int', ['pointer'], 'thiscall');
const seekAndPlay = new NativeFunction(
    address(0x41f3e4), 'int', ['pointer', 'uint'], 'thiscall');
const pauseWrapper = new NativeFunction(
    address(0x41f8ba), 'void', [], 'mscdecl');
const resumeWrapper = new NativeFunction(
    address(0x41f8c9), 'int', [], 'mscdecl');
keepAlive.push(queryState, pause, play, pauseWrapper, resumeWrapper,
               initializeAvi, initializeAviWrapper, initializeAviAltWrapper,
               queryPaused, seekAndPlay);

const rows = [];
const player = Memory.alloc(0x20);
for (const vector of vectors) {
  current = vector;
  events = '';
  address(0x497ae0).writeU16(vector.device & 0xffff);
  setWord(0x4b6a68, vector.window);
  let result = 0;
  let object14 = 0;
  if (vector.operation === 0) result = queryState(address(0x497a78));
  else if (vector.operation === 1) pause(address(0x497a78));
  else if (vector.operation === 2) result = play(address(0x497a78), vector.window);
  else if (vector.operation === 3) pauseWrapper();
  else if (vector.operation === 4) result = resumeWrapper();
  else if (vector.operation === 5) result = initializeAvi(address(0x497a78));
  else if (vector.operation === 6) {
    result = initializeAviWrapper(address(0x497a78));
  } else if (vector.operation === 7) {
    result = initializeAviAltWrapper(address(0x497a78));
  } else if (vector.operation === 8) result = queryPaused(address(0x497a78));
  else if (vector.operation === 9) {
    player.writeByteArray(new Uint8Array(0x20));
    result = seekAndPlay(player, vector.window);
    object14 = player.add(0x14).readU32();
  }
  else throw new Error('unsupported MCI operation');
  rows.push('name=' + vector.name + ' result=' + hex8(result) +
            ' device=' + hex8(vector.device) + ' object14=' +
            hex8(object14) + ' events=' + events);
}
send({done: true, rows: rows});
'''


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('MCI vector file is empty')
    loaded = []
    for row in rows:
        vector = {'name': row['case']}
        for field, value in row.items():
            if field != 'case':
                vector[field] = int(value, 16)
        loaded.append(vector)
    return loaded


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
            errors.append(message.get('stack') or
                          message.get('description', 'native worker failed'))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                payloads.append(payload)
                finished.set()

    iat = {'mciSendCommandA': find_import_iat(executable,
                                              'mciSendCommandA')}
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
        if not finished.wait(30):
            raise RuntimeError('MCI worker produced no snapshot')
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
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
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
            'suite': 'mci-audio',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0041F05F', '0x0041F072', '0x0041F3E4',
                          '0x0041F6B3', '0x0041F707', '0x0041F76B',
                          '0x0041F7A1', '0x0041F7FE', '0x0041F8BA',
                          '0x0041F8C9'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} MCI-audio snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
