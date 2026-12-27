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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'rich_edit_navigation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let nextLine = 0;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function read32(pointer, offset) {
  return pointer.add(offset).readU32() >>> 0;
}

function write32(pointer, offset, value) {
  pointer.add(offset).writeU32(value >>> 0);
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

const sendMessageReplacement = new NativeCallback(
    (window, message, wParam, lParam) => {
      events += 'send:' + hex8(window.toUInt32()) + ':' + hex8(message) + ':';
      if (message === 0x1206) {
        events += hex8(lParam.readU32()) + ':' +
                  hex8(lParam.add(4).readU32()) + '/';
        write32(lParam, 8, current.flags);
        return ptr(0);
      }
      if (message === 0x1200) {
        events += hex8(current.lineCount) + '/';
        return ptr(current.lineCount | 0);
      }
      if (message === 0x1203) {
        const height = nextLine < current.lineHeights.length
            ? current.lineHeights[nextLine] : 0;
        const hasText = lParam.readU32() === 6;
        const text = hasText ? lParam.add(8).readPointer() : ptr(0);
        if (hasText) text.writeUtf8String('native rich edit line\u0000');
        write32(lParam, 20, current.flags);
        events += hex8(wParam.toUInt32()) + ':' +
                  hex8(lParam.readU32()) + ':' +
                  hex8(lParam.add(20).readU32());
        if (hasText) {
          events += ':' + hex8(lParam.add(16).readU32()) + ':' +
                    text.readUtf8String();
        }
        events += '/';
        write32(lParam, 4, height);
        nextLine += 1;
        return ptr(0);
      }
      if (message === 0x1204) {
        const hasText = lParam.readU32() === 6;
        const text = hasText ? lParam.add(8).readPointer() : ptr(0);
        events += hex8(wParam.toUInt32()) + ':' +
                  hex8(lParam.readU32()) + ':' +
                  hex8(lParam.add(20).readU32());
        if (hasText) {
          events += ':' + hex8(lParam.add(16).readU32()) + ':' +
                    text.readUtf8String();
        }
        events += '/';
        return ptr(0);
      }
      events += 'unexpected/';
      return ptr(0);
    }, 'pointer', ['pointer', 'uint', 'pointer', 'pointer'], 'stdcall');

const specialVtable = new NativeCallback((object, argument) => {
  write32(object, 0x10, (read32(object, 0x10) + 1) >>> 0);
  write32(object, 0x14, argument);
  return read32(object, 0x18) | 0;
}, 'int', ['pointer', 'uint'], 'thiscall');

const baseVtable = new NativeCallback((object, message, wParam, lParam) => {
  write32(object, 0x1c, (read32(object, 0x1c) + 1) >>> 0);
  write32(object, 0x20, message);
  write32(object, 0x24, wParam);
  write32(object, 0x28, lParam);
  return read32(object, 0x2c) | 0;
}, 'int', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');

const playForcedSound = new NativeCallback((_state, sound) => {
  events += 'sound:' + hex8(sound) + '/';
}, 'void', ['pointer', 'int'], 'thiscall');

const drawFrame = new NativeCallback((deviceContext, window, rectangle) => {
  events += 'frame:' + hex8(deviceContext.toUInt32()) + ':' +
            hex8(window.toUInt32()) + ':' +
            hex8(rectangle.readU32()) + ':' +
            hex8(rectangle.add(4).readU32()) + ':' +
            hex8(rectangle.add(8).readU32()) + ':' +
            hex8(rectangle.add(12).readU32()) + ':00000001:00000000/';
}, 'void', ['pointer', 'pointer', 'pointer', 'uint', 'pointer'], 'mscdecl');

const alternateMode = new NativeCallback(object => {
  const value = object.readU32();
  const result = value === 1 ? 1 : 0;
  events += 'mode:' + hex8(result) + '/';
  return result;
}, 'int', ['pointer'], 'thiscall');

const getSystemColor = new NativeCallback(index => {
  events += 'color:' + hex8(index) + ':' + hex8(current.lParam) + '/';
  return current.lParam >>> 0;
}, 'uint', ['int'], 'stdcall');

const drawText = new NativeCallback(
    (deviceContext, text, count, flags, color, rectangle, parameters, shadow) => {
      events += 'text:' + hex8(deviceContext.toUInt32()) + ':' +
                text.readUtf8String() + ':' + hex8(count) + ':' +
                hex8(flags) + ':' + hex8(color) + ':' +
                hex8(rectangle.readU32()) + ':' +
                hex8(rectangle.add(4).readU32()) + ':' +
                hex8(rectangle.add(8).readU32()) + ':' +
                hex8(rectangle.add(12).readU32()) + ':' +
                hex8(parameters.readU32()) + ':' +
                hex8(parameters.add(4).readU32()) + ':' +
                hex8(parameters.add(8).readU32()) + ':' +
                hex8(parameters.add(12).readU32()) + ':' +
                hex8(shadow) + '/';
      return current.baseResult >>> 0;
    }, 'uint', ['pointer', 'pointer', 'int', 'uint', 'uint', 'pointer',
                'pointer', 'int'], 'mscdecl');

keepAlive.push(sendMessageReplacement, specialVtable, baseVtable,
               playForcedSound, drawFrame, alternateMode, getSystemColor,
               drawText);
muteNativeAudioImports();

const sendSlot = moduleBase.add(iat.SendMessageA);
Memory.protect(sendSlot, Process.pointerSize, 'rw-');
sendSlot.writePointer(sendMessageReplacement);
const colorSlot = moduleBase.add(iat.GetSysColor);
Memory.protect(colorSlot, Process.pointerSize, 'rw-');
colorSlot.writePointer(getSystemColor);
Interceptor.replace(address(0x4746ad), playForcedSound);
Interceptor.replace(address(0x47109e), drawFrame);
Interceptor.replace(address(0x471411), drawText);
Interceptor.replace(address(0x40b0b8), alternateMode);

const fakeVtable = Memory.alloc(0x20);
fakeVtable.add(0x04).writePointer(baseVtable);
fakeVtable.add(0x08).writePointer(specialVtable);
const helper = new NativeFunction(
    address(0x4638f9), 'int', ['pointer', 'pointer'], 'thiscall');
const formatLines = new NativeFunction(
    address(0x4639d7), 'void', ['pointer'], 'thiscall');
const drawControlLine = new NativeFunction(
    address(0x463a66), 'int', ['pointer', 'pointer'], 'thiscall');
const dispatch = new NativeFunction(
    address(0x463811), 'int', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');

function snapshot(vector) {
  current = vector;
  events = '';
  nextLine = 0;
  const object = Memory.alloc(0x60);
  object.writeByteArray(new Uint8Array(0x60));
  object.writePointer(fakeVtable);
  write32(object, 0x08, 0x44444444);
  write32(object, 0x18, vector.specialResult);
  write32(object, 0x2c, vector.baseResult);
  const point = Memory.alloc(0x0c);
  write32(point, 0, vector.pointFirst);
  write32(point, 4, vector.pointSecond);
  write32(point, 8, 0);
  let result = 0;
  if (vector.function === 0x4638f9) {
    result = helper(object, point);
  } else if (vector.function === 0x4639d7) {
    formatLines(object);
  } else if (vector.function === 0x463a66) {
    const drawItem = Memory.alloc(0x40);
    drawItem.writeByteArray(new Uint8Array(0x40));
    write32(drawItem, 0x00, vector.message);
    write32(drawItem, 0x08, 3);
    write32(drawItem, 0x18, vector.wParam);
    write32(drawItem, 0x1c, vector.pointFirst);
    write32(drawItem, 0x20, vector.pointSecond);
    write32(drawItem, 0x24, vector.lineCount);
    write32(drawItem, 0x28,
            vector.lineHeights.length ? vector.lineHeights[0] : 0);
    write32(address(0x492e20), 0, vector.specialResult);
    result = drawControlLine(object, drawItem);
  } else if (vector.function === 0x463811) {
    write32(point, 0, vector.lparam & 0xffff);
    write32(point, 4, (vector.lparam >>> 16) & 0xffff);
    result = dispatch(object, vector.message, vector.wParam, vector.lParam);
  } else {
    throw new Error('unknown rich-edit navigation function');
  }
  const displayedFirst = vector.function === 0x4638f9
      ? point.readU32() : vector.pointFirst;
  const displayedSecond = vector.function === 0x4638f9
      ? point.add(4).readU32() : vector.pointSecond;
  return 'name=' + vector.name + ' function=' + hex8(vector.function) +
      ' result=' + hex8(result) +
      ' first=' + hex8(displayedFirst) +
      ' second=' + hex8(displayedSecond) +
      ' calls=' + read32(object, 0x10) + ',' + hex8(read32(object, 0x14)) +
      ',' + read32(object, 0x1c) + ',' + hex8(read32(object, 0x20)) + ',' +
      hex8(read32(object, 0x24)) + ',' + hex8(read32(object, 0x28)) +
      ' events=' + events;
}

send({done: true, rows: vectors.map(snapshot)});
'''


def parse_hex(text):
  return int(text, 16)


def load_vectors(path):
  rows = []
  with path.open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      heights = [] if not row['line_heights'] else [
          parse_hex(value) for value in row['line_heights'].split(';')]
      rows.append({
          'name': row['case'],
          'function': parse_hex(row['function']),
          'message': parse_hex(row['message']),
          'wParam': parse_hex(row['wparam']),
          'lParam': parse_hex(row['lparam']),
          'pointFirst': parse_hex(row['point_first']),
          'pointSecond': parse_hex(row['point_second']),
          'lineCount': parse_hex(row['line_count']),
          'lineHeights': heights,
          'flags': parse_hex(row['flags']),
          'specialResult': parse_hex(row['special_result']),
          'baseResult': parse_hex(row['base_result']),
      })
  if not rows:
    raise ValueError('rich-edit navigation vector file is empty')
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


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


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  iat = {
      'SendMessageA': find_import_iat(executable, 'SendMessageA'),
      'GetSysColor': find_import_iat(executable, 'GetSysColor'),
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
    if not finished.wait(30):
      raise RuntimeError('rich-edit navigation worker produced no snapshot')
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['name'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows
                if line.startswith('name=' + args.case + ' ')]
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
      'suite': 'rich-edit-navigation',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00463811', '0x004638F9', '0x004639D7',
                    '0x00463A66'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' rich-edit navigation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
