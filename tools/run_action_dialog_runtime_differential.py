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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_runtime.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let objectBase = null;
let identityBase = null;
let drawItemBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function crc32Masked(source, size, skipStart, skipEnd) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    const value = index >= skipStart && index < skipEnd ?
        0 : source.add(index).readU8();
    crc ^= value;
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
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
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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

const getItem = new NativeCallback((dialog, itemId) => {
  trace += 'item=' + hex32(dialog.toUInt32()) + ':' + hex32(itemId) + ';';
  return ptr(current.api_result >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.rect_left | 0);
  rectangle.add(4).writeS32(current.rect_top | 0);
  rectangle.add(8).writeS32(current.rect_right | 0);
  rectangle.add(12).writeS32(current.rect_bottom | 0);
  trace += 'rect=' + hex32(window.toUInt32()) + ':' +
      hex32(current.rect_left) + ':' + hex32(current.rect_top) + ':' +
      hex32(current.rect_right) + ':' + hex32(current.rect_bottom) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const paintPanel = new NativeCallback(
    (panel, deviceContext, rectangle, text, mode) => {
      trace += 'panel=' + hex32(panel.sub(objectBase).toInt32()) + ':' +
          hex32(deviceContext.toUInt32()) + ':' +
          hex32(rectangle.readS32()) + ':' +
          hex32(rectangle.add(4).readS32()) + ':' +
          hex32(rectangle.add(8).readS32()) + ':' +
          hex32(rectangle.add(12).readS32()) + ':' +
          (text.isNull() ? 'null' : 'text') + ':' + hex32(mode) + ';';
    }, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'],
    'thiscall');
const actionReach = new NativeCallback((_object, actionIndex) => {
  trace += 'reach=' + hex32(actionIndex) + ';';
  return current.value_a >>> 0;
}, 'uint', ['pointer', 'int'], 'thiscall');
const limitField = new NativeCallback(_object => {
  trace += 'limit;';
  return current.value_b >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const processDrawItem = new NativeCallback((_object, drawItem) => {
  trace += 'process-item=' + hex32(drawItem.add(8).readU32()) + ';';
}, 'void', ['pointer', 'pointer'], 'thiscall');
const availability = new NativeCallback((_object, actionIndex) => {
  trace += 'available-check=' + hex32(actionIndex) + ';';
  return current.value_a >>> 0;
}, 'uint', ['pointer', 'int'], 'thiscall');
const lookup = new NativeCallback((_object, actionIndex) => {
  trace += 'lookup=' + hex32(actionIndex) + ';';
  return identityBase;
}, 'pointer', ['pointer', 'int'], 'thiscall');
const setTextColor = new NativeCallback((deviceContext, color) => {
  trace += 'text-color=' + hex32(deviceContext.toUInt32()) + ':' +
      hex32(color) + ';';
  return 1;
}, 'uint', ['pointer', 'uint'], 'stdcall');
const imageSource = new NativeCallback(_holder => {
  trace += 'image-source=global;';
  return ptr(current.api_result >>> 0);
}, 'pointer', ['pointer'], 'thiscall');
const refreshColumns = new NativeCallback(_object => {
  trace += 'refresh;';
}, 'void', ['pointer'], 'thiscall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  trace += 'send=' + hex32(window.toUInt32()) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(lparam) + ';';
  return current.selected_result | 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

keepAlive.push(getItem, getClientRect, paintPanel, actionReach, limitField,
               processDrawItem, availability, lookup, setTextColor,
               imageSource, refreshColumns, sendMessage);
muteNativeAudioImports();
Interceptor.replace(address(0x46146f), paintPanel);
Interceptor.replace(address(0x466446), actionReach);
Interceptor.replace(address(0x472840), limitField);
Interceptor.replace(address(0x464599), processDrawItem);
Interceptor.replace(address(0x463f9c), lookup);
Interceptor.replace(address(0x45f670), imageSource);
Interceptor.replace(address(0x466548), refreshColumns);
replaceIat('GetDlgItem', getItem);
replaceIat('GetClientRect', getClientRect);
replaceIat('SendMessageA', sendMessage);
replaceIat('SetTextColor', setTextColor);

const paintActionItem = new NativeFunction(
    address(0x4663f9), 'uint',
    ['pointer', 'pointer', 'pointer'], 'thiscall');
const canUseAction = new NativeFunction(
    address(0x4659f9), 'uint', ['pointer', 'int'], 'thiscall');
const colorDrawItem = new NativeFunction(
    address(0x4670b5), 'void', ['pointer', 'pointer'], 'thiscall');
const refreshImageList = new NativeFunction(
    address(0x4676ef), 'void', ['pointer'], 'thiscall');
keepAlive.push(paintActionItem, canUseAction, colorDrawItem,
               refreshImageList);

function snapshot(vector) {
  current = vector;
  trace = '';
  objectBase = Memory.alloc(0x60);
  for (let index = 0; index < 0x60; index += 1) {
    objectBase.add(index).writeU8(
        (vector.object_seed + index * 7 + 3) & 0xff);
  }
  objectBase.add(0x0c).writeU32(vector.window >>> 0);
  objectBase.add(0x10).writeU32((vector.window + 0x100) >>> 0);
  const limitBase = Memory.alloc(0x10);
  objectBase.add(0x50).writePointer(limitBase);

  identityBase = Memory.alloc(4);
  identityBase.writeU32((vector.value_b + 1) >>> 0);
  identityBase.add(1).writeU8(vector.record_byte1 & 0xff);

  drawItemBase = Memory.alloc(0x20);
  for (let index = 0; index < 0x20; index += 1) {
    drawItemBase.add(index).writeU8(
        (vector.object_seed + index * 3 + 5) & 0xff);
  }
  drawItemBase.add(8).writeU32(vector.item_index >>> 0);
  drawItemBase.add(0x18).writeU32(vector.hdc >>> 0);

  let previousVtable = null;
  if (vector.operation === 0x4670b5) {
    const vtable = Memory.alloc(0x24);
    vtable.add(0x20).writePointer(availability);
    previousVtable = objectBase.readPointer();
    objectBase.writePointer(vtable);
  }

  let result = 'void';
  if (vector.operation === 0x4663f9) {
    result = hex32(paintActionItem(objectBase, ptr(vector.hdc >>> 0),
                                   ptr(vector.window >>> 0)));
  } else if (vector.operation === 0x4659f9) {
    result = hex32(canUseAction(objectBase, vector.action_index | 0));
  } else if (vector.operation === 0x4670b5) {
    colorDrawItem(objectBase, drawItemBase);
  } else if (vector.operation === 0x4676ef) {
    refreshImageList(objectBase);
  } else {
    throw new Error('unknown dialog runtime operation');
  }
  if (previousVtable !== null) objectBase.writePointer(previousVtable);
  return 'name=' + vector.case + ' ret=' + result + ' trace=' + trace +
      ' object=' + hex32(crc32Masked(objectBase, 0x60, 0x50, 0x54)) +
      ' item=' + hex32(crc32Masked(drawItemBase, 0x20, 0x20, 0x20));
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'action_index', 'api_result', 'value_a', 'value_b',
          'window', 'object_seed', 'rect_left', 'rect_top', 'rect_right',
          'rect_bottom', 'item_index', 'selected_result', 'record_byte1', 'hdc')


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
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('dialog runtime vector file is empty')
  return [{'case': row['case'], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def run_native(vectors, executable, working_directory):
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
      for name in ('GetDlgItem', 'GetClientRect', 'SendMessageA',
                   'SetTextColor')
  }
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
    if not finished.wait(45):
      raise RuntimeError('dialog runtime worker produced no snapshot')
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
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
        'suite': 'action-dialog-runtime',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004659F9', '0x004663F9', '0x004670B5',
                      '0x004676EF'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} action dialog runtime snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
