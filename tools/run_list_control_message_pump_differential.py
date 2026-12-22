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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'list_control_message_pump.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let messageIndex = 0;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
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

const setTimerReplacement = new NativeCallback(
    (window, identifier, milliseconds, procedure) => {
      events += 'T' + hex8(window.toUInt32()) + ':' +
          hex8(identifier.toUInt32()) + ':' + hex8(milliseconds >>> 0) + ':' +
          hex8(procedure.toUInt32()) + ';';
      return ptr(currentVector.timer);
    }, 'pointer', ['pointer', 'pointer', 'uint', 'pointer'], 'stdcall');
const setCursorReplacement = new NativeCallback((cursor) => {
  events += 'S' + hex8(cursor.toUInt32()) + ';';
  return ptr(currentVector.oldCursor);
}, 'pointer', ['pointer'], 'stdcall');
const getMessageReplacement = new NativeCallback(
    (message, _window, _first, _last) => {
      if (currentVector !== null &&
          messageIndex < currentVector.messages.length) {
        const source = currentVector.messages[messageIndex];
        message.writePointer(ptr(source.window >>> 0));
        message.add(4).writeU32(source.message >>> 0);
        message.add(8).writeU32(source.wParam >>> 0);
        message.add(12).writeU32(source.lParam >>> 0);
        message.add(16).writeU32(0x40000000 + messageIndex);
        message.add(20).writeS32(messageIndex + 1);
        message.add(24).writeS32(messageIndex + 2);
        messageIndex += 1;
        events += 'G' + hex8(currentObject.add(0x28).readU32()) + ':' +
            hex8(source.result >>> 0) + ';';
        return source.result | 0;
      }
      if (!message.isNull()) message.writeByteArray(new Array(28).fill(0));
      events += 'G' + hex8(currentObject.add(0x28).readU32()) + ':00000000;';
      return 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'stdcall');
const killTimerReplacement = new NativeCallback((window, identifier) => {
  events += 'K' + hex8(window.toUInt32()) + ':' +
      hex8(identifier.toUInt32()) + ';';
  return currentVector.killResult | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const translateReplacement = new NativeCallback((message) => {
  events += 'M' + hex8(message.add(4).readU32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const dispatchReplacement = new NativeCallback((message) => {
  events += 'D' + hex8(message.add(4).readU32()) + ';';
  return 0;
}, 'int', ['pointer'], 'stdcall');
keepAlive.push(setTimerReplacement, setCursorReplacement,
               getMessageReplacement, killTimerReplacement,
               translateReplacement, dispatchReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function makeThiscallWrapper(targetAddress) {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08];
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(targetAddress - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(callOffset + 5)).toInt32());
  const wrapper = new NativeFunction(trampoline, 'uint32', ['pointer']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

muteNativeAudioImports();
replaceIat('SetTimer', setTimerReplacement);
replaceIat('SetCursor', setCursorReplacement);
replaceIat('GetMessageA', getMessageReplacement);
replaceIat('KillTimer', killTimerReplacement);
replaceIat('TranslateMessage', translateReplacement);
replaceIat('DispatchMessageA', dispatchReplacement);
const pump = makeThiscallWrapper(0x46D4D7);

function snapshot(vector) {
  currentVector = vector;
  currentObject = Memory.alloc(0x48);
  currentObject.writeByteArray(new Array(0x48).fill(0xa5));
  currentObject.add(4).writeU32(vector.window >>> 0);
  messageIndex = 0;
  events = '';
  Memory.protect(address(0x498018), 8, 'rw-');
  address(0x498018).writeU32(vector.normalCursor >>> 0);
  address(0x49801c).writeU32(vector.pressedCursor >>> 0);
  const result = pump(currentObject) >>> 0;
  let buffer = '';
  for (let index = 0; index < 0x48; index += 1) {
    buffer += currentObject.add(index).readU8().toString(16).padStart(2, '0');
  }
  keepAlive.push(currentObject);
  return events + 'result=' + hex8(result) + ' buffer=' + buffer;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def parse_s32(text):
    value = parse_hex(text)
    return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            count = parse_hex(row['message_count'])
            messages = []
            for index in range(count):
                suffix = str(index)
                messages.append({
                    'result': parse_s32(row['result' + suffix]),
                    'window': parse_hex(row['window' + suffix]),
                    'message': parse_hex(row['message' + suffix]),
                    'wParam': parse_hex(row['wparam' + suffix]),
                    'lParam': parse_hex(row['lparam' + suffix]),
                })
            rows.append({
                'name': row['case'],
                'window': parse_hex(row['window']),
                'timer': parse_hex(row['timer']),
                'oldCursor': parse_hex(row['old_cursor']),
                'normalCursor': parse_hex(row['normal_cursor']),
                'pressedCursor': parse_hex(row['pressed_cursor']),
                'killResult': parse_hex(row['kill_result']),
                'messages': messages,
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
            errors.append(message.get('description', 'native worker failed') +
                          '\n' + message.get('stack', ''))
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
        'SetTimer', 'SetCursor', 'GetMessageA', 'KillTimer',
        'TranslateMessage', 'DispatchMessageA',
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
            raise RuntimeError('list-control message pump produced no snapshot')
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
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if args.case:
        selected = {vector['name'] for vector in vectors}
        selected_rows = []
        for name, row in zip(
                [vector['name'] for vector in load_vectors(args.vectors.resolve())],
                cxx_rows):
            if name in selected:
                selected_rows.append(row)
        cxx_rows = selected_rows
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
            'suite': 'list-control-message-pump',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0046D4D7'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} list-control message-pump snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
