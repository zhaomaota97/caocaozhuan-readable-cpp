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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_runtime.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}

function crc32(target, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= target.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function objectLabel(object) {
  const value = object.toUInt32();
  const local = currentObject.toUInt32();
  if (value >= local && value < local + 0x110) {
    return 'local+' + hex32(value - local);
  }
  if (value === address(0x4b6a98).toUInt32()) return '004B6A98';
  if (value === address(0x4b6bc0).toUInt32()) return '004B6BC0';
  if (value === address(0x4b6cd8).toUInt32()) return '004B6CD8';
  if (value === address(0x4b6a78).toUInt32()) return '004B6A78';
  if (value === address(0x4b74f0).toUInt32()) return '004B74F0';
  return hex32(value);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function fillObject(target, size, seed) {
  for (let index = 0; index < size; index += 1) {
    target.add(index).writeU8((seed + index * 11 + 5) & 0xff);
  }
}

const isWindow = new NativeCallback(window => {
  trace += 'iswindow=' + hex32(window.toUInt32()) + ';';
  return currentVector.window_valid ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const lockWindow = new NativeCallback(window => {
  trace += 'lock=' + hex32(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window.toUInt32()) + ':' + hex32(command) + ';';
  return currentVector.show_result | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const destroyWindow = new NativeCallback(window => {
  trace += 'destroy=' + hex32(window.toUInt32()) + ';';
  return currentVector.destroy_result | 0;
}, 'int', ['pointer'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  trace += 'send=' + hex32(window.toUInt32()) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(lparam) + ';';
  return currentVector.send_result | 0;
}, 'int', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const renderImage = new NativeCallback((object, mode) => {
  trace += 'render=' + objectLabel(object) + ':' + hex32(mode) + ';';
}, 'void', ['pointer', 'int'], 'thiscall');
const activateContent = new NativeCallback((object, selector) => {
  trace += 'activate=' + objectLabel(object) + ':' + hex32(selector) + ';';
}, 'void', ['pointer', 'int'], 'thiscall');
const constructTitle = new NativeCallback((object, parent) => {
  trace += 'construct-title=' + objectLabel(object) + ':' +
      hex32(parent.toUInt32()) + ';';
  return ptr(currentVector.constructor_result >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'thiscall');
const constructSession = new NativeCallback((object, parent) => {
  trace += 'construct-session=' + objectLabel(object) + ':' +
      hex32(parent.toUInt32()) + ';';
  return ptr(currentVector.constructor_result >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'thiscall');
const destroyAction = new NativeCallback(object => {
  trace += 'destroy-action=' + objectLabel(object) + ';';
}, 'void', ['pointer'], 'thiscall');
const enableMenu = new NativeCallback(value => {
  trace += 'menu=' + hex32(value) + ';';
}, 'void', ['uint'], 'mscdecl');
const initCommonControls = new NativeCallback(() => {
  trace += 'common-controls;';
}, 'void', [], 'stdcall');
const getDlgItem = new NativeCallback((parent, id) => {
  const item = id & 0xffff;
  trace += 'getdlg=' + hex32(parent.toUInt32()) + ':' + hex32(id) + ';';
  return ptr((0x22220000 + item) >>> 0);
}, 'pointer', ['pointer', 'uint'], 'stdcall');
const initializeWindowImage = new NativeCallback(object => {
  trace += 'init-image=' + objectLabel(object) + ';';
  return object;
}, 'pointer', ['pointer'], 'thiscall');
const destroyWindowImage = new NativeCallback(object => {
  trace += 'destroy-image=' + objectLabel(object) + ';';
}, 'void', ['pointer'], 'thiscall');

keepAlive.push(isWindow, lockWindow, showWindow, destroyWindow, sendMessage,
               renderImage, activateContent, constructTitle,
               constructSession, destroyAction, enableMenu, initCommonControls,
               getDlgItem, initializeWindowImage, destroyWindowImage);

function snapshot(vector) {
  currentVector = vector;
  trace = '';
  currentObject = Memory.alloc(0x110);
  fillObject(currentObject, 0x110, vector.object_seed);
  currentObject.add(8).writeU32(vector.window_handle >>> 0);

  const session = address(0x4b6a98);
  const title = address(0x4b6bc0);
  fillObject(session, 0x110, (vector.object_seed + 0x20) >>> 0);
  fillObject(title, 0xb4, (vector.object_seed + 0x40) >>> 0);
  session.add(8).writeU32(vector.session_window >>> 0);
  title.add(8).writeU32(vector.title_window >>> 0);
  address(0x4b6a8c).writeU32(vector.initial_active >>> 0);
  address(0x4b6a68).writeU32(vector.game_window >>> 0);

  let result = 0;
  if (vector.operation === 0x476029) {
    new NativeFunction(address(0x476029), 'void', ['pointer', 'int', 'int'],
                       'thiscall')(
        currentObject, vector.first | 0, vector.second | 0);
  } else if (vector.operation === 0x476176) {
    new NativeFunction(address(0x476176), 'void', ['pointer', 'int'],
                       'thiscall')(currentObject, vector.first | 0);
  } else if (vector.operation === 0x4761d9) {
    result = new NativeFunction(address(0x4761d9), 'int', ['pointer'],
                                'mscdecl')(ptr(vector.first >>> 0)) ? 1 : 0;
  } else if (vector.operation === 0x476203) {
    result = new NativeFunction(address(0x476203), 'int', ['pointer'],
                                'mscdecl')(ptr(vector.first >>> 0)) ? 1 : 0;
  } else if (vector.operation === 0x47645e) {
    new NativeFunction(address(0x47645e), 'void', [], 'mscdecl')();
  } else if (vector.operation === 0x4764b8) {
    new NativeFunction(address(0x4764b8), 'void', [], 'mscdecl')();
  } else if (vector.operation === 0x476894) {
    result = new NativeFunction(address(0x476894), 'int', ['pointer'],
                                'mscdecl')(ptr(vector.first >>> 0)) >>> 0;
  } else if (vector.operation === 0x476930) {
    new NativeFunction(address(0x476930), 'void',
                       ['pointer', 'uint', 'uint', 'int'], 'mscdecl')(
        ptr(vector.window_handle >>> 0), vector.first >>> 0,
        vector.second >>> 0, vector.object_seed | 0);
  } else if (vector.operation === 0x476e53) {
    new NativeFunction(address(0x476e53), 'void', [], 'mscdecl')();
  } else if (vector.operation === 0x476e88) {
    new NativeFunction(address(0x476e88), 'void', [], 'mscdecl')();
  } else {
    throw new Error('unknown window runtime operation');
  }

  return 'name=' + vector.case + ' trace=' + trace +
      ' result=' + hex32(result) +
      ' active=' + hex32(address(0x4b6a8c).readU32()) +
      ' session=' + hex32(session.add(8).readU32()) +
      ' title=' + hex32(title.add(8).readU32()) +
      ' object=' + hex32(crc32(currentObject, 0x110));
}

muteNativeAudioImports();
replaceIat('IsWindow', isWindow);
replaceIat('LockWindowUpdate', lockWindow);
replaceIat('ShowWindow', showWindow);
replaceIat('DestroyWindow', destroyWindow);
replaceIat('SendMessageA', sendMessage);
replaceIat('CommonControls', initCommonControls);
replaceIat('GetDlgItem', getDlgItem);
Interceptor.replace(address(0x463183), renderImage);
Interceptor.replace(address(0x462b2c), activateContent);
Interceptor.replace(address(0x476063), constructTitle);
Interceptor.replace(address(0x475d21), constructSession);
Interceptor.replace(address(0x46364f), destroyAction);
Interceptor.replace(address(0x4759bc), enableMenu);
Interceptor.replace(address(0x463322), initializeWindowImage);
Interceptor.replace(address(0x40e1f0), destroyWindowImage);

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
}
'''

FIELDS = ('operation', 'object_seed', 'first', 'second', 'window_valid',
          'window_handle', 'initial_active', 'game_window',
          'constructor_result', 'show_result', 'destroy_result',
          'send_result', 'session_window', 'title_window')

def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in rows:
    vector = {'case': row['case']}
    for field in FIELDS:
      vector[field] = int(row[field], 16)
    vectors.append(vector)
  return vectors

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

def find_ordinal_iat(executable, module_name, ordinal):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          'IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    if module.dll.decode('ascii').lower() != module_name.lower():
      continue
    for imported in module.imports:
      if imported.name is None and imported.ordinal == ordinal:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(f'{module_name} ordinal {ordinal} import is absent')

def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []
  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      else:
        payloads.append(payload)
      finished.set()
  names = ('IsWindow', 'LockWindowUpdate', 'ShowWindow', 'DestroyWindow',
           'SendMessageA', 'GetDlgItem')
  iat = {name: find_import_iat(executable, name) for name in names}
  iat['CommonControls'] = find_ordinal_iat(
      executable, 'COMCTL32.dll', 17)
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
      raise RuntimeError('window runtime worker produced no snapshot')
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
    vectors = [vector for vector in vectors if vector['case'] == args.case]
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  native_rows = run_native(vectors, executable, working_directory)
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
        'suite': 'window-runtime',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00476029', '0x00476176', '0x004761D9',
                      '0x00476203', '0x0047645E', '0x004764B8',
                      '0x00476894', '0x00476930', '0x00476E53',
                      '0x00476E88'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window runtime snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
