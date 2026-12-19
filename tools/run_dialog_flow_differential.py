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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_flow.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const listeners = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const statusAddress = moduleBase.add(0x8B4C8);
const selectedAddress = moduleBase.add(0x9773C);
const endAddress = moduleBase.add(0x8BAD8);
const extentAddress = moduleBase.add(0x96F60);
const clearAddress = moduleBase.add(0xA1128);
const instanceAddress = moduleBase.add(0xB6A60);
const parentAddress = moduleBase.add(0xB6A68);
let currentVector = null;
let running = false;
let order = '';
let dialogs = 0;
let selectionIndex = 0;
let validArgs = true;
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

function arg(context, index) {
  if (context.args) {
    const value = context.args[index + context.argOffset];
    return typeof value === 'number' ? value >>> 0 : value.toUInt32();
  }
  return context.esp.add(4 + index * 4).readU32();
}

function append(value) { order += value; }

function dialogCallback(instance, templateName, parent, procedure, parameter) {
  append('d');
  dialogs += 1;
  validArgs = validArgs && instance.toUInt32() === 0x00400000 &&
      parent.toUInt32() === 0x45670000 &&
      templateName.toUInt32() === 0xC1 &&
      procedure.toUInt32() === 0x0041C069 && parameter.toUInt32() === 0;
  let selected = 3;
  if (selectionIndex < currentVector.selections.length) {
    selected = currentVector.selections[selectionIndex++];
  } else {
    validArgs = false;
  }
  selectedAddress.writeU32(selected);
  return currentVector.dialog_return | 0;
}

muteNativeAudioImports();
const dialogReplacement = new NativeCallback(
    dialogCallback, 'int',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(dialogReplacement);
const dialogIat = moduleBase.add(__DIALOG_IAT_RVA__);
Memory.protect(dialogIat, Process.pointerSize, 'rw-');
dialogIat.writePointer(dialogReplacement);

function attachSkipped(address, stackBytes, handler) {
  listeners.push({address: address, handler: handler});
}

attachSkipped(0x47FA40, 12, function(context) {
  append('c');
  validArgs = validArgs && (context.context.ecx >>> 0) === 0x004AAB68 &&
      arg(context.context, 0) === 0 && arg(context.context, 1) === 0 &&
      arg(context.context, 2) === 4;
  return 0x22223333;
});
attachSkipped(0x47FD13, 0, function(context) {
  append('f');
  validArgs = validArgs && arg(context.context, 0) === 0x004A1128 &&
      arg(context.context, 1) === 0x16 && arg(context.context, 2) === 0;
  clearAddress.writeByteArray(Array(0x16).fill(0));
  return 0;
});
attachSkipped(0x41B639, 0, function() { append('m'); return 0; });
attachSkipped(0x40CB81, 0, function(context) {
  append('a');
  validArgs = validArgs && (context.context.ecx >>> 0) === 0x004B0770;
  return 0;
});
attachSkipped(0x4745FE, 4, function(context) {
  append('w');
  validArgs = validArgs && (context.context.ecx >>> 0) === 0x004B69B8 &&
      arg(context.context, 0) === 0x12;
  return 0;
});
attachSkipped(0x41A347, 0, function() {
  append('h');
  statusAddress.writeU32(currentVector.action_status);
  return 0;
});
attachSkipped(0x41BF43, 0, function() {
  append('k');
  statusAddress.writeU32(currentVector.action_status);
  return 0;
});
attachSkipped(0x479BBD, 0, function() {
  append('v');
  return currentVector.check_result;
});
attachSkipped(0x474BD7, 0, function(context) {
  append('e');
  validArgs = validArgs && arg(context.context, 0) === 0x0048B608;
  return 0;
});
attachSkipped(0x47C0E9, 0, function() { append('x'); return 0; });
attachSkipped(0x426C32, 0, function() { append('r'); return 0; });

const replacementSpecs = [
  [0x47FA40, 0x41BF80, 'uint32', ['pointer', 'uint', 'uint', 'uint'], 'thiscall', true],
  [0x47FD13, 0x41BF93, 'void', ['pointer', 'uint', 'uint'], 'mscdecl', false],
  [0x41B639, 0x41BF9B, 'void', [], 'mscdecl', false],
  [0x40CB81, 0x41BFA5, 'void', ['pointer'], 'thiscall', true],
  [0x4745FE, 0x41BFB1, 'void', ['pointer', 'uint'], 'thiscall', true],
  [0x41A347, 0x41BFFA, 'void', [], 'mscdecl', false],
  [0x41BF43, 0x41C001, 'void', [], 'mscdecl', false],
  [0x479BBD, 0x41C01F, 'uint32', [], 'mscdecl', false],
  [0x474BD7, 0x41C02D, 'void', ['pointer'], 'mscdecl', false],
  [0x47C0E9, 0x41C035, 'void', [], 'mscdecl', false],
  [0x426C32, 0x41C041, 'void', [], 'mscdecl', false],
];
const replacements = [];
let replacementsInstalled = false;

function installReplacements() {
  if (replacementsInstalled) return;
  for (const spec of replacementSpecs) {
    const entry = listeners.find(item => item.address === spec[0]);
    if (!entry) throw new Error('missing dialog flow dependency: ' + spec[0]);
    const callback = new NativeCallback(function() {
      const values = Array.prototype.slice.call(arguments);
      const context = {
        ecx: spec[5] ? values[0].toUInt32() : 0,
        args: values,
        argOffset: spec[5] ? 1 : 0,
      };
      const result = entry.handler({context: context});
      return spec[2] === 'void' ? undefined : result >>> 0;
    }, spec[2], spec[3], spec[4]);
    keepAlive.push(callback);
    const callSite = moduleBase.add(spec[1] - 0x400000);
    Memory.protect(callSite, 5, 'rwx');
    callSite.writeByteArray([0xE8]);
    callSite.add(1).writeS32(callback.sub(callSite.add(5)).toInt32());
    replacements.push(callSite);
  }
  replacementsInstalled = true;
}

function makeWrapper(address, argc, calleeCleanup) {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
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

const runFlow = makeWrapper(0x41BF67, 0, 0);
keepAlive.push(runFlow);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function clearBlockIsZero() {
  const bytes = clearAddress.readByteArray(0x16);
  const values = new Uint8Array(bytes);
  for (const value of values) {
    if (value !== 0) return false;
  }
  return true;
}

function snapshot(vector) {
  currentVector = vector;
  order = '';
  dialogs = 0;
  selectionIndex = 0;
  validArgs = true;
  statusAddress.writeU32(0x12345678);
  selectedAddress.writeU32(0);
  endAddress.writeU32(0xDEADBEEF);
  extentAddress.writeU32(0x13572468);
  clearAddress.writeByteArray(Array(0x16).fill(0xA5));
  instanceAddress.writePointer(ptr(0x00400000));
  parentAddress.writePointer(ptr(0x45670000));
  const dummyObject = Memory.alloc(4);
  running = true;
  const result = runFlow(dummyObject, 0, 0, 0, 0, 0, 0, 0);
  running = false;
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' order=' + order + ' dialogs=' + dialogs +
      ' status=' + hex8(statusAddress.readU32()) +
      ' selected=' + hex8(selectedAddress.readU32()) +
      ' end=' + hex8(endAddress.readU32()) +
      ' extent=' + hex8(extentAddress.readU32()) +
      ' clear=' + (clearBlockIsZero() ? '1' : '0') +
      ' args=' + (validArgs ? '1' : '0');
}

Interceptor.attach(moduleBase.add(0x483BC0 - 0x400000), {
  onLeave() {
    try {
      installReplacements();
      send({rows: vectors.map(snapshot), done: true});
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
                'selections': [
                    int(value, 16) for value in row['selections'].split(',')
                ],
                'action_status': int(row['action_status'], 16),
                'check_result': int(row['check_result'], 16),
                'dialog_return': int(row['dialog_return'], 16),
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


def find_dialog_iat(executable):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == b'DialogBoxParamA':
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError('DialogBoxParamA import is absent')


def run_native(vectors, executable, cwd):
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

    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__DIALOG_IAT_RVA__', hex(find_dialog_iat(executable))))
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
            raise RuntimeError('dialog flow worker produced no snapshot')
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
            'suite': 'dialog-flow',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0041BF67'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} dialog flow snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())


