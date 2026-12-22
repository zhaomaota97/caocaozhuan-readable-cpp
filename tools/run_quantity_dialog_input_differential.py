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
UPDATE_VECTORS = ROOT / 'tests' / 'vectors' / 'quantity_dialog_value_update.tsv'
ROUTE_VECTORS = ROOT / 'tests' / 'vectors' / 'quantity_dialog_window_route.tsv'
SETUP_VECTORS = ROOT / 'tests' / 'vectors' / 'quantity_dialog_control_setup.tsv'
SETUP_SOURCE = ROOT / 'tools' / 'quantity_dialog_control_setup_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

COMMON_FRIDA = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const iat = __IAT__;
const keepAlive = [];
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const targetRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : targetRva);
    const target = moduleBase.add(targetRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dll === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}
function makeThiscallWrapper(targetRva, stackArguments) {
  const trampoline = Memory.alloc(48);
  const code = [0x55, 0x89, 0xe5, 0x51, 0x8b, 0x4d, 0x08];
  for (let index = stackArguments; index >= 1; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0, 0x59, 0xc9, 0xc3);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(targetRva);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(callOffset + 5)).toInt32());
  keepAlive.push(trampoline);
  return trampoline;
}
muteNativeAudioImports();
'''

UPDATE_FRIDA = COMMON_FRIDA + r'''
const vectors = __VECTORS__;
let active = null;
let events = '';
const object = Memory.alloc(0x50);

const setText = new NativeCallback((dialog, control, text) => {
  events += 'settext:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':text=' + hex8(text.toUInt32()) + ';';
  return active.setTextResult | 0;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');
const setInteger = new NativeCallback((dialog, control, value, signed) => {
  events += 'setint:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':value=' + hex8(value) + ':signed=' + hex8(signed) + ';';
  return active.setIntResult | 0;
}, 'int', ['pointer', 'int', 'uint', 'int'], 'stdcall');
const getItem = new NativeCallback((dialog, control) => {
  events += 'getitem:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ';';
  return ptr(active.itemWindow);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const enable = new NativeCallback((window, enabled) => {
  events += 'enable:window=' + hex8(window.toUInt32()) + ':enabled=' +
      hex8(enabled) + ';';
  return active.enableResult | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const sendItem = new NativeCallback((dialog, control, message, wparam, lparam) => {
  events += 'senditem:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':message=' + hex8(message) + ':wparam=' +
      hex8(wparam) + ':lparam=' + hex8(pointerValue(lparam)) + ';';
  return active.sendResult | 0;
}, 'int', ['pointer', 'int', 'uint', 'uint', 'pointer'], 'stdcall');
function pointerValue(value) { return value.isNull() ? 0 : value.toUInt32(); }
const condition = new NativeCallback((entry, modifier) => {
  events += 'condition:entry=' + hex8(entry.toUInt32()) + ':modifier=' +
      hex8(modifier) + ';';
  return active.condition >>> 0;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const scaled = new NativeCallback((entry) => {
  events += 'scaled:entry=' + hex8(entry.toUInt32()) + ';';
  return active.scaled >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const identity = new NativeCallback((entry) => {
  events += 'identity:entry=' + hex8(entry.toUInt32()) + ';';
  return ptr(active.identity);
}, 'pointer', ['pointer'], 'thiscall');
const format = new NativeCallback((receiver, text, value) => {
  events += 'format:object=51000000:format=' + hex8(text.toUInt32()) +
      ':value=' + hex8(value) + ';';
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const purchase = new NativeCallback(() => { events += 'purchase;'; },
                                    'void', [], 'thiscall');
keepAlive.push(setText, setInteger, getItem, enable, sendItem, condition,
               scaled, identity, format, purchase);
replaceIat('SetDlgItemTextA', setText);
replaceIat('SetDlgItemInt', setInteger);
replaceIat('GetDlgItem', getItem);
replaceIat('EnableWindow', enable);
replaceIat('SendDlgItemMessageA', sendItem);
Interceptor.replace(address(0x45f710), identity);
Interceptor.replace(address(0x40e070), scaled);
Interceptor.replace(address(0x40c7a9), condition);
Interceptor.replace(address(0x46dcbb), format);
Interceptor.replace(address(0x46dde0), purchase);
const callUpdate = new NativeFunction(
    makeThiscallWrapper(0x46e1ac, 2), 'int', ['pointer', 'uint', 'int'],
    'mscdecl');
keepAlive.push(callUpdate);

function snapshot(vector) {
  active = vector;
  events = '';
  object.writeByteArray(new Array(0x50).fill(0xa5));
  object.add(4).writeU32(vector.dialog >>> 0);
  object.add(0x3c).writeU32(vector.mode >>> 0);
  object.add(0x40).writeU32(vector.quantity >>> 0);
  object.add(0x41).writeU32(vector.factor >>> 0);
  object.add(0x44).writeU32(vector.action >>> 0);
  object.add(0x48).writeU32(vector.multiplier >>> 0);
  object.add(0x4c).writeU32(vector.digits >>> 0);
  callUpdate(object, vector.value, vector.translated);
  let buffer = '';
  for (let offset = 0; offset < 0x50; offset += 1) {
    buffer += object.add(offset).readU8().toString(16).padStart(2, '0');
  }
  return events + ' buffer=' + buffer;
}
send({done: true, rows: vectors.map(snapshot)});
'''

ROUTE_FRIDA = COMMON_FRIDA + r'''
const vectors = __VECTORS__;
let active = null;
let events = '';
const object = Memory.alloc(0x50);
const vtable = Memory.alloc(8);
const notification = Memory.alloc(12);
object.add(0).writePointer(vtable);

const getInteger = new NativeCallback((dialog, control, translated, signed) => {
  events += 'getint:window=' + hex8(dialog.toUInt32()) + ':control=' +
      hex8(control) + ':signed=' + hex8(signed) + ';';
  translated.writeS32(active.translated);
  return active.getValue >>> 0;
}, 'uint', ['pointer', 'int', 'pointer', 'int'], 'stdcall');
const hideCaret = new NativeCallback((window) => {
  events += 'hide:window=' + hex8(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const update = new NativeCallback((receiver, value, translated) => {
  events += 'update:object=51000000:value=' + hex8(value) +
      ':translated=' + hex8(translated) + ';';
}, 'void', ['pointer', 'uint', 'int'], 'thiscall');
const dispatch = new NativeCallback((receiver, message, wparam, lparam) => {
  events += 'dispatch:object=51000000:message=' + hex8(message) +
      ':wparam=' + hex8(wparam) + ':lparam=71000000;';
  return active.dispatchResult >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'thiscall');
keepAlive.push(getInteger, hideCaret, update, dispatch);
replaceIat('GetDlgItemInt', getInteger);
replaceIat('HideCaret', hideCaret);
Interceptor.replace(address(0x46e1ac), update);
vtable.add(4).writePointer(dispatch);
const callMessage = new NativeFunction(
    makeThiscallWrapper(0x46de9c, 3), 'uint',
    ['pointer', 'uint', 'uint', 'pointer'], 'mscdecl');
keepAlive.push(callMessage);

function snapshot(vector) {
  active = vector;
  events = '';
  object.writeByteArray(new Array(0x50).fill(0xa5));
  object.add(0).writePointer(vtable);
  object.add(4).writeU32(vector.dialog >>> 0);
  notification.writeU32(vector.notificationWindow >>> 0);
  notification.add(4).writeU32(0);
  notification.add(8).writeU32(vector.notificationCode >>> 0);
  const result = callMessage(object, vector.message, vector.wparam, notification);
  return events + 'result=' + hex8(result);
}
send({done: true, rows: vectors.map(snapshot)});
'''


def parse_hex(text):
    return int(text, 16)


def parse_s32(text):
    value = parse_hex(text)
    return value - 0x100000000 if value & 0x80000000 else value


def load_update_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'], 'dialog': parse_hex(row['dialog']),
                'mode': parse_hex(row['mode']),
                'quantity': parse_hex(row['quantity']),
                'factor': parse_hex(row['factor']),
                'action': parse_hex(row['action']),
                'multiplier': parse_hex(row['multiplier']),
                'digits': parse_hex(row['digits']), 'value': parse_hex(row['value']),
                'translated': parse_s32(row['translated']),
                'itemWindow': parse_hex(row['item_window']),
                'setTextResult': parse_s32(row['set_text_result']),
                'setIntResult': parse_s32(row['set_int_result']),
                'enableResult': parse_s32(row['enable_result']),
                'sendResult': parse_s32(row['send_result']),
                'condition': parse_hex(row['condition']),
                'scaled': parse_hex(row['scaled']),
                'identity': parse_hex(row['identity']),
            })
    return rows


def load_route_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'], 'dialog': parse_hex(row['dialog']),
                'message': parse_hex(row['message']),
                'wparam': parse_hex(row['wparam']),
                'notificationWindow': parse_hex(row['notification_window']),
                'notificationCode': parse_hex(row['notification_code']),
                'getValue': parse_hex(row['get_value']),
                'translated': parse_s32(row['translated']),
                'dispatchResult': parse_hex(row['dispatch_result']),
            })
    return rows


def load_setup_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'], 'dialog': parse_hex(row['dialog']),
                'mode': parse_hex(row['mode']),
                'quantity': parse_hex(row['quantity']),
                'factor': parse_hex(row['factor']),
                'action': parse_hex(row['action']),
                'itemWindow': parse_hex(row['item_window']),
                'setTextResult': parse_s32(row['set_text_result']),
                'sendResult': parse_s32(row['send_result']),
                'focusResult': parse_hex(row['focus_result']),
                'condition': parse_hex(row['condition']),
                'identity': parse_hex(row['identity']),
                'dispatchResult': parse_hex(row['dispatch_result']),
            })
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def import_iat(executable, names):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    base = image.OPTIONAL_HEADER.ImageBase
    result = {}
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name and imported.name.decode('ascii') in names:
                result[imported.name.decode('ascii')] = imported.address - base
    missing = [name for name in names if name not in result]
    if missing:
        raise RuntimeError('missing imports: ' + ','.join(missing))
    return result


def run_worker(source, vectors, executable, working_directory, iat):
    finished = threading.Event()
    rows = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or message.get('description', ''))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if payload.get('done'):
                rows.extend(payload.get('rows', []))
            else:
                errors.append(str(payload))
            finished.set()

    script_source = source.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
            '__IAT__', json.dumps(iat, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(script_source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(45):
            raise RuntimeError('quantity dialog worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return rows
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
    parser.add_argument('--setup-cxx-probe', type=Path, required=True)
    parser.add_argument('--update-vectors', type=Path, default=UPDATE_VECTORS)
    parser.add_argument('--route-vectors', type=Path, default=ROUTE_VECTORS)
    parser.add_argument('--setup-vectors', type=Path, default=SETUP_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    setup_probe = args.setup_cxx_probe.resolve()
    update_path = args.update_vectors.resolve()
    route_path = args.route_vectors.resolve()
    setup_path = args.setup_vectors.resolve()
    update_vectors = load_update_vectors(update_path)
    route_vectors = load_route_vectors(route_path)
    setup_vectors = load_setup_vectors(setup_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    update_iat = import_iat(executable, (
        'SetDlgItemTextA', 'SetDlgItemInt', 'GetDlgItem', 'EnableWindow',
        'SendDlgItemMessageA'))
    route_iat = import_iat(executable, ('GetDlgItemInt', 'HideCaret'))
    setup_iat = import_iat(executable, (
        'SendDlgItemMessageA', 'GetDlgItem', 'SetFocus',
        'SetDlgItemTextA', 'EnableWindow'))
    native_rows = run_worker(UPDATE_FRIDA, update_vectors, executable,
                             working_directory, update_iat)
    native_rows += run_worker(ROUTE_FRIDA, route_vectors, executable,
                              working_directory, route_iat)
    setup_native_rows = run_worker(
        SETUP_SOURCE.read_text(encoding='utf-8'), setup_vectors, executable,
        working_directory, setup_iat)
    completed = subprocess.run(
        [str(probe), str(update_path), str(route_path)], check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f'mismatch at row {index}')
                print('C++:    ' + actual)
                print('native: ' + expected)
                break
        if len(cxx_rows) != len(native_rows):
            print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
        return 1

    setup_completed = subprocess.run(
        [str(setup_probe), str(setup_path)], check=True,
        capture_output=True, text=True, encoding='utf-8')
    setup_cxx_rows = setup_completed.stdout.splitlines()
    if setup_cxx_rows != setup_native_rows:
        for index, (actual, expected) in enumerate(
                zip(setup_cxx_rows, setup_native_rows)):
            if actual != expected:
                print(f'setup mismatch at row {index}')
                print('C++:    ' + actual)
                print('native: ' + expected)
                break
        if len(setup_cxx_rows) != len(setup_native_rows):
            print('setup row count mismatch: C++=%d native=%d' %
                  (len(setup_cxx_rows), len(setup_native_rows)))
        return 1

    all_cxx_rows = cxx_rows + setup_cxx_rows

    output_digest = hashlib.sha256(
        ('\n'.join(all_cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'quantity-dialog-input',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'setupCxxProbeSha256': sha256(setup_probe),
            'vectorCount': (len(update_vectors) + len(route_vectors) +
                            len(setup_vectors)),
            'outputSha256': output_digest,
            'functions': ['0x0046E1AC', '0x0046DE9C', '0x0046DFA0'],
        }, indent=2) + '\n', encoding='utf-8')
    snapshot_count = (len(update_vectors) + len(route_vectors) +
                      len(setup_vectors))
    print(f'PASS: {snapshot_count} quantity-dialog snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
