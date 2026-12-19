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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_session.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const listeners = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const objectSlotAddress = moduleBase.add(0xB5E84);
const valuesAddress = moduleBase.add(0xB5E08);
const secondaryAddress = moduleBase.add(0xB5E44);
const instanceAddress = moduleBase.add(0xB6A60);
const parentAddress = moduleBase.add(0xB6A68);
const fakeObject = Memory.alloc(0x214);
const fakeUnits = Memory.alloc(64);
let currentVector = null;
let running = false;
let order = '';
let exchangeValue = 0;
let allocationSize = 0;
let objectMatches = false;
let getters = 0;
let resolvers = 0;
let getterObjectsMatch = true;
let resolverObjectsMatch = true;
let messageState = [0, 0, 0, 0, 0];
let dialogState = [0, 0, 0, 0, 0, 0];
let initState = [0, 0, 0, 0, 0];
let destroyState = [0, 0, 0];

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

function append(value) { if (running) order += value; }

function messageCallback(parent, text, caption, type) {
  if (running) {
    append('e');
    messageState = [1,
      parent.toUInt32() === 0x45670000 ? 1 : 0,
      text.toUInt32() === 0x0048E498 ? 1 : 0,
      caption.toUInt32() === 0x0048E488 ? 1 : 0,
      type === 0x30 ? 1 : 0];
  }
  return 1;
}

function dialogCallback(instance, templateName, parent, procedure, parameter) {
  if (running) {
    append('d');
    dialogState = [1,
      instance.toUInt32() === 0x00400000 ? 1 : 0,
      parent.toUInt32() === 0x45670000 ? 1 : 0,
      templateName.toUInt32() === 0xEC ? 1 : 0,
      procedure.toUInt32() === 0x0045E87D ? 1 : 0,
      parameter.toUInt32() === 0 ? 1 : 0];
  }
  return 0x12345678;
}

muteNativeAudioImports();
const messageReplacement = new NativeCallback(
    messageCallback, 'int',
    ['pointer', 'pointer', 'pointer', 'uint'], 'stdcall');
const dialogReplacement = new NativeCallback(
    dialogCallback, 'int',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(messageReplacement, dialogReplacement);
const messageIat = moduleBase.add(__MESSAGE_IAT_RVA__);
Memory.protect(messageIat, Process.pointerSize, 'rw-');
messageIat.writePointer(messageReplacement);
const dialogIat = moduleBase.add(__DIALOG_IAT_RVA__);
Memory.protect(dialogIat, Process.pointerSize, 'rw-');
dialogIat.writePointer(dialogReplacement);

function attachSkipped(address, stackBytes, handler) {
  listeners.push({address: address, stackBytes: stackBytes, handler: handler});
}

attachSkipped(0x5E6D7, 4, function(context) {
  append('x');
  const previous = exchangeValue;
  exchangeValue = arg(context.context, 0);
  return previous;
});
attachSkipped(0x5E6E7, 4, function(context) {
  append('a');
  allocationSize = arg(context.context, 0);
  return currentVector.allocation_succeeds ? fakeObject.toUInt32() : 0;
});
attachSkipped(0x5E702, 0, function(context) {
  append('n');
  return (context.context.ecx >>> 0) === fakeObject.toUInt32() ? fakeObject : NULL;
});
attachSkipped(0x5E72D, 4, function(context) {
  append('x');
  const previous = exchangeValue;
  exchangeValue = arg(context.context, 0);
  return previous;
});
attachSkipped(0x5E797, 12, function(context) {
  append('s');
  const object = context.context.ecx >>> 0;
  const rawArgs = context.context.args.map(
      value => typeof value === 'number' ? value >>> 0 : value.toUInt32());
  initState = [1,
    object === fakeObject.toUInt32() ? 1 : 0,
    rawArgs.includes(fakeUnits.toUInt32()) ? 1 : 0,
    rawArgs.includes(currentVector.active_count >>> 0) ? 1 : 0,
    rawArgs.includes(currentVector.limit >>> 0) ? 1 : 0];
  return 0;
});
attachSkipped(0x5E7E1, 4, function(context) {
  append('g');
  getters += 1;
  getterObjectsMatch = getterObjectsMatch &&
      (context.context.ecx >>> 0) === fakeObject.toUInt32();
  const index = arg(context.context, 0) & 0xFF;
  return currentVector.selected[index];
});
attachSkipped(0x5E809, 4, function(context) {
  append('r');
  resolvers += 1;
  resolverObjectsMatch = resolverObjectsMatch &&
      (context.context.ecx >>> 0) === fakeObject.toUInt32();
  return (0x60000000 + (arg(context.context, 0) & 0xFF)) >>> 0;
});
attachSkipped(0x5E859, 4, function(context) {
  append('k');
  const object = context.context.ecx >>> 0;
  const flags = arg(context.context, 0);
  destroyState = [1,
    object === fakeObject.toUInt32() ? 1 : 0,
    flags === 1 ? 1 : 0];
  return ptr(object);
});

const replacementSpecs = [
  [0x5E6D7, 'uint32', ['uint'], 'mscdecl'],
  [0x5E6E7, 'uint32', ['uint'], 'mscdecl'],
  [0x5E702, 'pointer', ['pointer'], 'thiscall'],
  [0x5E72D, 'uint32', ['uint'], 'mscdecl'],
  [0x5E797, 'void', ['pointer', 'pointer', 'uint', 'uint'], 'thiscall'],
  [0x5E7E1, 'uint8', ['pointer', 'uint'], 'thiscall'],
  [0x5E809, 'uint32', ['pointer', 'uint'], 'thiscall'],
  [0x5E859, 'pointer', ['pointer', 'uint'], 'thiscall'],
];
const replacements = [];
let replacementsInstalled = false;

function installReplacements() {
  if (replacementsInstalled) return;
  for (const spec of replacementSpecs) {
    const entry = listeners.find(item => item.address === spec[0]);
    if (!entry) throw new Error('missing dialog session dependency: ' + spec[0]);
    const thiscall = spec[3] === 'thiscall';
    const callback = new NativeCallback(function() {
      const values = Array.prototype.slice.call(arguments);
      const context = {
        ecx: thiscall ? values[0].toUInt32() : 0,
        args: values,
        argOffset: thiscall ? 1 : 0,
      };
      const result = entry.handler({context: context});
      return spec[1] === 'void' ? undefined : result;
    }, spec[1], spec[2], spec[3]);
    keepAlive.push(callback);
    const callSite = moduleBase.add(spec[0]);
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
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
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
      trampoline, 'uint32', ['pointer', 'uint', 'uint']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const runSession = makeWrapper(0x45E6B3, 3, 0);
keepAlive.push(runSession);

function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }

function tableText() {
  const result = [];
  for (let index = 0; index < 31; index++) {
    result.push(hex8(valuesAddress.add(index * 4).readU32()));
  }
  return result.join(',');
}

function snapshot(vector) {
  currentVector = vector;
  order = '';
  exchangeValue = 0xE3A5C17B;
  allocationSize = 0;
  objectMatches = false;
  getters = 0;
  resolvers = 0;
  getterObjectsMatch = true;
  resolverObjectsMatch = true;
  messageState = [0, 0, 0, 0, 0];
  dialogState = [0, 0, 0, 0, 0, 0];
  initState = [0, 0, 0, 0, 0];
  destroyState = [0, 0, 0];
  valuesAddress.writeByteArray(Array(31 * 4).fill(0xA5));
  secondaryAddress.writeU32(0x13572468);
  objectSlotAddress.writePointer(ptr(0x11111111));
  instanceAddress.writePointer(ptr(0x00400000));
  parentAddress.writePointer(ptr(0x45670000));
  running = true;
  const result = runSession(fakeUnits, vector.active_count >>> 0,
                            vector.limit >>> 0);
  running = false;
  let resultValue = 0;
  if (typeof result === 'number') {
    resultValue = result >>> 0;
  } else {
    resultValue = result.toUInt32();
  }
  const expectedObject = vector.allocation_succeeds ? fakeObject : NULL;
  objectMatches = objectSlotAddress.readPointer().equals(expectedObject);
  return 'name=' + vector.name +
      ' result=' + (resultValue === valuesAddress.toUInt32() ? 'table' : 'null') +
      ' order=' + order +
      ' alloc=' + hex8(allocationSize) +
      ' object=' + (objectMatches ? '1' : '0') +
      ' table=' + tableText() +
      ' secondary=' + hex8(secondaryAddress.readU32()) +
      ' exchange=' + hex8(exchangeValue) +
      ' msg=' + messageState.join(',') +
      ' dialog=' + dialogState.join(',') +
      ' init=' + initState.join(',') +
      ' destroy=' + destroyState.join(',') +
      ' gets=' + getters +
      ' resolves=' + resolvers + ',' + (getterObjectsMatch ? '1' : '0') +
      ',' + (resolverObjectsMatch ? '1' : '0');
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
                'allocation_succeeds': int(row['allocation_succeeds'], 0) != 0,
                'active_count': int(row['active_count'], 0),
                'limit': int(row['limit'], 0),
                'selected': [int(value, 16)
                             for value in row['selected'].split(',')],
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


def find_import_iat(executable, import_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == import_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(f'{import_name} import is absent')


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
              .replace('__MESSAGE_IAT_RVA__',
                       hex(find_import_iat(executable, 'MessageBoxA')))
              .replace('__DIALOG_IAT_RVA__',
                       hex(find_import_iat(executable, 'DialogBoxParamA'))))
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
            raise RuntimeError('dialog session worker produced no snapshot')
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
            'suite': 'dialog-session',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0045E6B3'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} dialog session snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
