#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'settings_window_position.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0045B9BB,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
let currentVector = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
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
  const optionalHeader = ntHeaders.add(20);
  const importDirectory = optionalHeader.add(0x60 + 8);
  const importRva = importDirectory.readU32();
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
        if ((thunk & 0x80000000) !== 0) {
          throw new Error('unexpected WINMM ordinal import');
        }
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function writeRectangle(pointer, vector) {
  pointer.writeS32(vector.left | 0);
  pointer.add(4).writeS32(vector.top | 0);
  pointer.add(8).writeS32(vector.right | 0);
  pointer.add(12).writeS32(vector.bottom | 0);
}

const getRectangle = new NativeCallback((window, rectangle) => {
  event('get-rect:window=' + hex32(window));
  writeRectangle(rectangle, currentVector);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const getParent = new NativeCallback(window => {
  event('get-parent:window=' + hex32(window));
  return ptr(currentVector.parent);
}, 'pointer', ['pointer'], 'stdcall');
const clientToScreen = new NativeCallback((window, point) => {
  event('client-to-screen:window=' + hex32(window) + ':x=' +
        hex32(point.readS32()) + ':y=' + hex32(point.add(4).readS32()));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const setWindowPosition = new NativeCallback(
    (window, _insertAfter, x, y, width, height, flags) => {
      event('set-pos:window=' + hex32(window) + ':x=' + hex32(x) + ':y=' +
            hex32(y) + ':width=' + hex32(width) + ':height=' + hex32(height) +
            ':flags=' + hex32(flags));
      return 1;
    }, 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');
keepAlive.push(getRectangle, getParent, clientToScreen, setWindowPosition);
replaceIat('GetWindowRect', getRectangle);
replaceIat('GetParent', getParent);
replaceIat('ClientToScreen', clientToScreen);
replaceIat('SetWindowPos', setWindowPosition);

const positionSettingsWindow = new NativeFunction(
    address(0x45b9bb), 'void', ['pointer'], 'thiscall');
keepAlive.push(positionSettingsWindow);
function snapshot(vector) {
  currentVector = vector;
  events = '';
  moduleBase.add(0xb4250 + 0x14).writeU32(vector.screen_width >>> 0);
  moduleBase.add(0xb4250 + 0x18).writeU32(vector.screen_height >>> 0);
  const receiver = Memory.alloc(0x10);
  receiver.writeByteArray(new Array(0x10).fill(0xa5));
  receiver.writePointer(ptr(vector.window));
  receiver.add(8).writeU32(vector.desired_x >>> 0);
  receiver.add(12).writeU32(vector.desired_y >>> 0);
  positionSettingsWindow(receiver);
  return vector.name + '\t' + events + 'state=' +
      hex32(fnv1a(receiver, 0x10));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter=chr(9)))
  if not rows:
    raise ValueError('settings window position vector file is empty')
  return [{
      'name': row['name'],
      **{key: int(value, 16) for key, value in row.items() if key != 'name'},
  } for row in rows]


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
  import frida
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', ''))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  iat = {
      name: find_import_iat(executable, name)
      for name in ('GetWindowRect', 'GetParent', 'ClientToScreen',
                   'SetWindowPos')
  }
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
    if not finished.wait(45):
      raise RuntimeError('settings window position worker produced no snapshot')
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
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["name"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'settings-window-position',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'procedures': [f'0x{value:08X}' for value in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print(f'PASS: {len(vectors)} settings window position snapshots match')


if __name__ == '__main__':
  raise SystemExit(main())
