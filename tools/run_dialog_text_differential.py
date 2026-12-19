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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_text.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let tickIndex = 0;
let pumpCount = 0;
let interactionCount = 0;
let modeActionCount = 0;
let draws = [];

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hex16(value) {
  return (value >>> 0).toString(16).padStart(4, '0');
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

const tick = new NativeCallback(() => {
  const value = (100 + tickIndex * 17) >>> 0;
  tickIndex += 1;
  return value;
}, 'uint', [], 'mscdecl');
const pump = new NativeCallback(() => {
  pumpCount += 1;
}, 'void', [], 'mscdecl');
const interaction = new NativeCallback(() => {
  const index = interactionCount;
  interactionCount += 1;
  if (index >= currentVector.interactions.length) return 0;
  return currentVector.interactions[index] >>> 0;
}, 'uint', [], 'mscdecl');
const draw = new NativeCallback((_layout, _format, text) => {
  const x = address(0x492f3c).readU32();
  const y = address(0x492f40).readU32();
  draws.push(hex16(x) + ':' + hex16(y) + ':' + hex16(text.readU16()));
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const modeAction = new NativeCallback(() => {
  modeActionCount += 1;
}, 'void', [], 'mscdecl');
keepAlive.push(tick, pump, interaction, draw, modeAction);

Interceptor.replace(address(0x47eb97), tick);
Interceptor.replace(address(0x47eac4), pump);
Interceptor.replace(address(0x42c56b), interaction);
Interceptor.replace(address(0x40faa0), draw);
Interceptor.replace(address(0x42979e), modeAction);

const initializeFixedText = new NativeFunction(
    address(0x40e48a), 'void', [], 'mscdecl');
const setAction = new NativeFunction(
    address(0x42c858), 'uint', ['uint'], 'mscdecl');
const renderText = new NativeFunction(
    address(0x42c8b0), 'int', ['uint', 'int', 'pointer', 'int'], 'mscdecl');
keepAlive.push(initializeFixedText, setAction, renderText);

function snapshot(vector) {
  currentVector = vector;
  tickIndex = 0;
  pumpCount = 0;
  interactionCount = 0;
  modeActionCount = 0;
  draws = [];

  address(0x4b0772).writeU16(0xbeef);
  address(0x4ac63c).writeU8(vector.mode);
  let result = 0;
  if (vector.operation === 0x42c858) {
    result = setAction(vector.x) >>> 0;
  } else if (vector.operation === 0x42c8b0) {
    initializeFixedText();
    const text = Memory.alloc(1024);
    const bytes = vector.text.length === 0 ? [0] : vector.text;
    text.writeByteArray(bytes);
    text.add(bytes.length).writeU8(0);
    result = renderText(vector.x, vector.y, text, vector.interactive) >>> 0;
  } else {
    throw new Error('unknown dialog text operation');
  }

  return 'name=' + vector.case + ' result=' + hex32(result) +
      ' word=' + hex32(address(0x4b0772).readU16()) +
      ' interactions=' + interactionCount +
      ' modeActions=' + modeActionCount +
      ' ticks=' + tickIndex + ' pumps=' + pumpCount +
      ' draws=' + draws.join(',');
}

send({rows: vectors.map(snapshot), done: true});
'''

FIELDS = ('operation', 'mode', 'x', 'y', 'interactive')


def load_vectors(path):
    vectors = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vector = {'case': row['case']}
            for field in FIELDS:
                vector[field] = int(row[field], 16)
            text = row['text'].strip()
            vector['text'] = (
                [int(text[index:index + 2], 16)
                 for index in range(0, len(text), 2)] if text else [])
            interactions = row['interactions'].strip()
            vector['interactions'] = (
                [int(value, 16) for value in interactions.split(',')]
                if interactions else [])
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
            errors.append(message.get(
                'stack', message.get('description', 'native worker failed')))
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
        if not finished.wait(45):
            raise RuntimeError('dialog text worker produced no snapshot')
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
        vectors = [vector for vector in vectors if vector['case'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    command = [str(probe), str(args.vectors.resolve())]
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
            'suite': 'dialog-text',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0042C858', '0x0042C8B0'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} dialog text snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
