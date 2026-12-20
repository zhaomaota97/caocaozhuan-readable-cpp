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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'complete_action_layout.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function event(text) { events += text + '/'; }
function pointerValue(pointer) { return pointer.toUInt32() >>> 0; }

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
    const targetIat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      targetIat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const getItem = new NativeCallback((_dialog, id) => {
  event('g=' + (id | 0));
  return ptr(0x700000 + (id | 0));
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setParent = new NativeCallback((child, parent) => {
  event('N=' + pointerValue(child) + ':' + pointerValue(parent));
  return parent;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const setWindowPos = new NativeCallback((window, _after, x, y, width,
                                         height, flags) => {
  event('W=' + pointerValue(window) + ':' + (x | 0) + ':' + (y | 0) +
        ':' + (width | 0) + ':' + (height | 0) + ':' + (flags >>> 0));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');
const moveWindow = new NativeCallback((window, x, y, width, height,
                                       repaint) => {
  event('Q=' + pointerValue(window) + ':' + (x | 0) + ':' + (y | 0) +
        ':' + (width | 0) + ':' + (height | 0) + ':' + (repaint | 0));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  event('H=' + pointerValue(window) + ':' + (command | 0));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const clientRect = new NativeCallback((window, rectangle) => {
  event('L=' + pointerValue(window));
  rectangle.writeS32(current.rectangle[0]);
  rectangle.add(4).writeS32(current.rectangle[1]);
  rectangle.add(8).writeS32(current.rectangle[2]);
  rectangle.add(12).writeS32(current.rectangle[3]);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(getItem, setParent, setWindowPos, moveWindow, showWindow,
               clientRect);
replaceIat('GetDlgItem', getItem);
replaceIat('SetParent', setParent);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('MoveWindow', moveWindow);
replaceIat('ShowWindow', showWindow);
Interceptor.replace(address(0x461B6A), clientRect);

const completeLayout = new NativeFunction(address(0x460863), 'void', [],
                                           'mscdecl');
keepAlive.push(completeLayout);

function snapshot(vector) {
  current = vector;
  events = '';
  moduleBase.add(0x4B7508 - 0x400000).writePointer(ptr(0x600000));
  moduleBase.add(0x4B5FD0 - 0x400000).writePointer(ptr(0x810000));
  moduleBase.add(0x4867F8 - 0x400000).writeU32(vector.width);
  moduleBase.add(0x4867FC - 0x400000).writeU32(vector.height);
  completeLayout();
  return 'name=' + vector.case + ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('complete-action-layout vector file is empty')
  vectors = []
  for row in source:
    vector = {
        'case': row['case'],
        'width': int(row['width'], 16),
        'height': int(row['height'], 16),
        'rectangle': [],
    }
    for name in ('rect_left', 'rect_top', 'rect_right', 'rect_bottom'):
      value = int(row[name], 16)
      vector['rectangle'].append(value - 0x100000000 if value & 0x80000000
                                 else value)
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
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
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
      errors.append(message.get('stack') or json.dumps(message))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
        finished.set()
      elif payload.get('done'):
        payloads.append(payload)
        finished.set()

  names = ('GetDlgItem', 'SetParent', 'SetWindowPos', 'MoveWindow',
           'ShowWindow')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__IAT__', json.dumps(iat, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('complete-layout worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + expected)
        print('native: ' + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'complete-action-layout',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00460863'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' complete-layout snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
