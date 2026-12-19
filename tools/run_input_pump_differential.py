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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'input_pump.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let messageIndex = 0;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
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

const peekReplacement = new NativeCallback(
    (message, _window, _first, _last, _remove) => {
      if (currentVector !== null &&
          messageIndex < currentVector.messageCount) {
        const selected = Math.min(
            messageIndex, currentVector.messages.length - 1);
        const value = currentVector.messages[selected] >>> 0;
        message.writePointer(ptr(0x10000000 + messageIndex * 0x10));
        message.add(4).writeU32(value);
        message.add(8).writeU32(0x20000000 + messageIndex);
        message.add(12).writeU32(0x30000000 + messageIndex);
        message.add(16).writeU32(0x40000000 + messageIndex);
        message.add(20).writeS32(messageIndex + 1);
        message.add(24).writeS32(messageIndex + 2);
        messageIndex += 1;
        events += 'p' + hex8(value) + '/';
        return 1;
      }
      if (!message.isNull()) message.writeByteArray(new Array(28).fill(0));
      events += 'p00000000/';
      if (currentVector !== null && currentVector.injectAfterEmpty !== 0 &&
          readWord(0x4bc01c) === 0) {
        const readIndex = readWord(0x4bc024) & 0xf;
        setWord(0x4bc01c, 1);
        address(0x4ba3c0 + readIndex * 2)
            .writeU16(currentVector.injectAfterEmpty & 0xffff);
      }
      return 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'stdcall');
const translateReplacement = new NativeCallback((message) => {
  events += 't' + hex8(message.add(4).readU32()) + '/';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const dispatchReplacement = new NativeCallback((message) => {
  events += 'd' + hex8(message.add(4).readU32()) + '/';
  return 0;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(peekReplacement, translateReplacement, dispatchReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('PeekMessageA', peekReplacement);
replaceIat('TranslateMessage', translateReplacement);
replaceIat('DispatchMessageA', dispatchReplacement);

const pumpMessage = new NativeFunction(
    address(0x47eac4), 'void', [], 'mscdecl');
const pumpAndCheck = new NativeFunction(
    address(0x47ea6a), 'uchar', [], 'mscdecl');
const waitForInput = new NativeFunction(
    address(0x47ea7b), 'void', ['pointer', 'pointer'], 'mscdecl');
const processInput = new NativeFunction(
    address(0x47eaf5), 'void', ['int'], 'mscdecl');
const valueOutput = Memory.alloc(4);
const sourceOutput = Memory.alloc(4);
keepAlive.push(pumpMessage, pumpAndCheck, waitForInput, processInput,
               valueOutput, sourceOutput);

function snapshot(vector) {
  currentVector = vector;
  messageIndex = 0;
  events = '';
  for (let index = 0; index < 16; index += 1) {
    address(0x4ba3c0 + index * 2).writeU16(
        (vector.queueSeed + index * 0x0107) & 0xffff);
  }
  setWord(0x4bc01c, vector.queueCount);
  setWord(0x4bc020, vector.queueWrite);
  setWord(0x4bc024, vector.queueRead);
  setWord(0x4ba3b8, vector.state);
  valueOutput.writeU32(0);
  sourceOutput.writeU32(0);

  let result = 0;
  if (vector.function === 0x0047ea6a) {
    result = pumpAndCheck() & 0xff;
  } else if (vector.function === 0x0047ea7b) {
    waitForInput(valueOutput, sourceOutput);
  } else if (vector.function === 0x0047eac4) {
    pumpMessage();
  } else if (vector.function === 0x0047eaf5) {
    processInput(vector.operation | 0);
  } else {
    throw new Error('unsupported function: ' + hex8(vector.function));
  }

  let queue = '';
  for (let index = 0; index < 16; index += 1) {
    queue += address(0x4ba3c0 + index * 2).readU16()
        .toString(16).padStart(4, '0');
  }
  return 'name=' + vector.name +
      ' result=' + result +
      ' value=' + hex8(valueOutput.readU32()) +
      ' source=' + hex8(sourceOutput.readU32()) +
      ' count=' + hex8(readWord(0x4bc01c)) +
      ' write=' + hex8(readWord(0x4bc020)) +
      ' read=' + hex8(readWord(0x4bc024)) +
      ' state=' + hex8(readWord(0x4ba3b8)) +
      ' queue=' + queue +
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
                'operation': parse_hex(row['operation']),
                'queueCount': parse_hex(row['queue_count']),
                'queueWrite': parse_hex(row['queue_write']),
                'queueRead': parse_hex(row['queue_read']),
                'state': parse_hex(row['state']),
                'queueSeed': parse_hex(row['queue_seed']),
                'injectAfterEmpty': parse_hex(row['inject_after_empty']),
                'messageCount': parse_hex(row['message_count']),
                'messages': [parse_hex(row['message0']),
                             parse_hex(row['message1']),
                             parse_hex(row['message2']),
                             parse_hex(row['message3'])],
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

    import_names = ('PeekMessageA', 'TranslateMessage', 'DispatchMessageA')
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
            raise RuntimeError('input pump worker produced no snapshot')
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
            'suite': 'input-pump',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': [
                '0x0047EA6A', '0x0047EA7B', '0x0047EAC4', '0x0047EAF5',
            ],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} input-pump snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
