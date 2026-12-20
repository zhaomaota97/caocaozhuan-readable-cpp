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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'menu_state.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const imageBase = 0x400000;
const keepAlive = [];
const gameWindow = ptr(0x44444444);
const sizeWindow = ptr(0x55555555);
const menu = ptr(0x11223344);
const subMenuOne = ptr(0x22334455);
const subMenuTwo = ptr(0x33445566);
const otherSubMenu = ptr(0x44556677);
const loadedMenu = ptr(0x55667788);
const programInstance = ptr(0x66666666);
let current = null;
let events = [];

function at(address) {
  return moduleBase.add(address - imageBase);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, count) {
  let text = '';
  for (let index = 0; index < count; index++)
    text += pointer.add(index).readU8().toString(16).padStart(2, '0');
  return text;
}

function event(value) {
  events.push(value);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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

const getMenuReplacement = new NativeCallback(window => {
  event('get_menu:' + hex8(window.toUInt32()));
  return menu;
}, 'pointer', ['pointer'], 'stdcall');
const loadMenuReplacement = new NativeCallback((instance, name) => {
  event('load_menu:' + hex8(instance.toUInt32()) + ':' + hex8(name.toUInt32()));
  return loadedMenu;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const setMenuReplacement = new NativeCallback((window, handle) => {
  event('set_menu:' + hex8(window.toUInt32()) + ':' +
        hex8(handle.toUInt32()));
  return 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const destroyMenuReplacement = new NativeCallback(handle => {
  event('destroy_menu:' + hex8(handle.toUInt32()));
  return 0;
}, 'int', ['pointer'], 'stdcall');
const checkMenuItemReplacement = new NativeCallback((handle, item, flags) => {
  event('check_menu_item:' + hex8(handle.toUInt32()) + ':' + hex8(item) +
        ':' + hex8(flags));
  return 0;
}, 'uint', ['pointer', 'uint', 'uint'], 'stdcall');
const getMenuStateReplacement = new NativeCallback((handle, item, flags) => {
  event('get_menu_state:' + hex8(handle.toUInt32()) + ':' + hex8(item) +
        ':' + hex8(flags));
  return current.menuState;
}, 'uint', ['pointer', 'uint', 'uint'], 'stdcall');
const getMenuCountReplacement = new NativeCallback(handle => {
  event('get_menu_item_count:' + hex8(handle.toUInt32()));
  return current.menuCount;
}, 'int', ['pointer'], 'stdcall');
const enableMenuReplacement = new NativeCallback((handle, item, flags) => {
  event('enable_menu_item:' + hex8(handle.toUInt32()) + ':' +
        hex8(item) + ':' + hex8(flags));
  return 0;
}, 'int', ['pointer', 'uint', 'uint'], 'stdcall');
const getSubMenuReplacement = new NativeCallback((handle, position) => {
  event('get_sub_menu:' + hex8(handle.toUInt32()) + ':' + hex8(position));
  if (position === 1) return subMenuOne;
  if (position === 2) return subMenuTwo;
  return otherSubMenu;
}, 'pointer', ['pointer', 'int'], 'stdcall');
const drawMenuBarReplacement = new NativeCallback(window => {
  event('draw_menu_bar:' + hex8(window.toUInt32()));
  return 0;
}, 'int', ['pointer'], 'stdcall');
const updateWindowReplacement = new NativeCallback(window => {
  event('update_window:' + hex8(window.toUInt32()));
  return 0;
}, 'int', ['pointer'], 'stdcall');
const sendMessageReplacement = new NativeCallback(
    (window, message, wParam, lParam) => {
      event('send_message:' + hex8(window.toUInt32()) + ':' +
            hex8(message) + ':' + hex8(wParam.toUInt32()) + ':' +
            hex8(lParam.toUInt32()));
      return ptr(0);
    }, 'pointer', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');

keepAlive.push(getMenuReplacement, loadMenuReplacement, setMenuReplacement,
               destroyMenuReplacement, checkMenuItemReplacement,
               getMenuStateReplacement,
               getMenuCountReplacement, enableMenuReplacement,
               getSubMenuReplacement, drawMenuBarReplacement,
               updateWindowReplacement, sendMessageReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('GetMenu', getMenuReplacement);
replaceIat('LoadMenuA', loadMenuReplacement);
replaceIat('SetMenu', setMenuReplacement);
replaceIat('DestroyMenu', destroyMenuReplacement);
replaceIat('CheckMenuItem', checkMenuItemReplacement);
replaceIat('GetMenuState', getMenuStateReplacement);
replaceIat('GetMenuItemCount', getMenuCountReplacement);
replaceIat('EnableMenuItem', enableMenuReplacement);
replaceIat('GetSubMenu', getSubMenuReplacement);
replaceIat('DrawMenuBar', drawMenuBarReplacement);
replaceIat('UpdateWindow', updateWindowReplacement);
replaceIat('SendMessageA', sendMessageReplacement);

const sendCommands = new NativeFunction(
    at(0x475B17), 'void', ['uint'], 'mscdecl');
const enableMenu = new NativeFunction(
    at(0x4759BC), 'void', ['uint'], 'mscdecl');
const rebuildMenu = new NativeFunction(
    at(0x475967), 'void', [], 'mscdecl');
const clearMenuMarks = new NativeFunction(
    at(0x475CEA), 'void', ['pointer', 'uint'], 'mscdecl');
const updateCheckedMenu = new NativeFunction(
    at(0x426B35), 'void', ['uint'], 'mscdecl');
const updateSelectedMenu = new NativeFunction(
    at(0x426BA3), 'void', [], 'mscdecl');
const updateSelectedMenuWrapper = new NativeFunction(
    at(0x42979E), 'void', [], 'mscdecl');
keepAlive.push(sendCommands, enableMenu, rebuildMenu, clearMenuMarks,
               updateCheckedMenu,
               updateSelectedMenu, updateSelectedMenuWrapper);

function seed(vector) {
  current = vector;
  events = [];
  at(0x4b6a68).writeU32(gameWindow.toUInt32());
  at(0x4b6a60).writeU32(programInstance.toUInt32());
  at(0x4b6a8c).writeU32(sizeWindow.toUInt32());
  at(0x4ac63c).writeU8(vector.globalMode);
  const state = at(0x496f38);
  for (let index = 0; index < 0x11; index++)
    state.add(index).writeU8((vector.stateSeed + index) & 0xff);
  state.writeU32(vector.zeroWord);
  if (vector.function === 0x00426BA3 || vector.function === 0x0042979E)
    at(0x4b0772).writeU16(vector.parameter);
}

function run(vector) {
  seed(vector);
  if (vector.function === 0x00475B17)
    sendCommands(vector.parameter);
  else if (vector.function === 0x00475967)
    rebuildMenu();
  else if (vector.function === 0x00475CEA)
    clearMenuMarks(ptr(vector.parameter >>> 0), vector.menuCount >>> 0);
  else if (vector.function === 0x004759BC)
    enableMenu(vector.parameter);
  else if (vector.function === 0x00426B35)
    updateCheckedMenu(vector.parameter);
  else if (vector.function === 0x00426BA3)
    updateSelectedMenu();
  else if (vector.function === 0x0042979E)
    updateSelectedMenuWrapper();
  else
    throw new Error('unsupported function ' + hex8(vector.function));
  return 'case=' + vector.name +
      ' state=' + hexBytes(at(0x496f38), 0x11) +
      ' trace=' + events.join(',');
}

setImmediate(() => {
  try {
    send({done: true, rows: vectors.map(run)});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def parse_hex(text):
    return int(text, 16) if text.lower().startswith('0x') else int(text, 10)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': parse_hex(row['function']),
                'parameter': parse_hex(row['parameter']),
                'menuState': parse_hex(row['menu_state']),
                'menuCount': parse_hex(row['menu_count']),
                'globalMode': parse_hex(row['global_mode']),
                'zeroWord': parse_hex(row['zero_word']),
                'stateSeed': parse_hex(row['state_seed']),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in modules['modules']
                if module['file'] == 'Ekd5.exe')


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
    rows = []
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
                rows.extend(payload.get('rows', []))
                finished.set()

    names = ('GetMenu', 'LoadMenuA', 'SetMenu', 'DestroyMenu',
             'CheckMenuItem', 'GetMenuState', 'GetMenuItemCount',
             'EnableMenuItem', 'GetSubMenu', 'DrawMenuBar',
             'UpdateWindow', 'SendMessageA')
    iat = {name: find_import_iat(executable, name) for name in names}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__',
                       json.dumps(vectors, separators=(',', ':')))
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
        if not finished.wait(45):
            raise RuntimeError('menu state worker timed out')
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
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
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
            'suite': 'menu-state',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x00475B17', '0x004759BC', '0x00475967',
                          '0x00475CEA', '0x00426B35', '0x00426BA3',
                          '0x0042979E'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} menu state traces match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
