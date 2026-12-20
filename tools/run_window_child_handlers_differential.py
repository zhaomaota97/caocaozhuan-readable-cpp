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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_child_handlers.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let objectBase = null;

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

const callWindowProc = new NativeCallback(
    (previous, window, message, wparam, lparam) => {
      trace += 'call-proc=' + hex32(previous.toUInt32()) + ':' +
          hex32(window.toUInt32()) + ':' + hex32(message) + ':' +
          hex32(wparam) + ':' + hex32(lparam.toUInt32()) + ';';
      return current.provided_result | 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const paintChild = new NativeCallback(
    (deviceContext, window, rectangle, flags, extra) => {
      trace += 'paint=' + hex32(deviceContext.toUInt32()) + ':' +
          hex32(window.toUInt32()) + ':' +
          (rectangle.isNull() ? 'null' : 'rect') + ':' + hex32(flags) + ':' +
          (extra.isNull() ? 'null' : 'extra') + ';';
    }, 'void', ['pointer', 'pointer', 'pointer', 'uint', 'pointer'], 'mscdecl');
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window.toUInt32()) + ':' + hex32(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setParent = new NativeCallback((child, parent) => {
  trace += 'parent=' + hex32(child.toUInt32()) + ':' +
      (parent.isNull() ? 'null' : 'parent') + ';';
  return ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const dispatchVirtual = new NativeCallback(
    (object, message, wparam, lparam) => {
      trace += 'virtual=' + hex32(message) + ':' + hex32(wparam) + ':' +
          hex32(lparam.toUInt32()) + ':' +
          hex32(object.add(0x0c).readU32()) + ';';
      return current.provided_result >>> 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'pointer'], 'thiscall');
keepAlive.push(callWindowProc, paintChild, showWindow, setParent,
               dispatchVirtual);
muteNativeAudioImports();
Interceptor.replace(address(0x47109e), paintChild);
replaceIat('CallWindowProcA', callWindowProc);
replaceIat('ShowWindow', showWindow);
replaceIat('SetParent', setParent);

const forwardMessage = new NativeFunction(
    address(0x4629df), 'int', ['pointer', 'uint', 'uint', 'pointer'],
    'thiscall');
const paintChildWindow = new NativeFunction(
    address(0x462a0c), 'void', ['pointer', 'pointer'], 'thiscall');
const detachChild = new NativeFunction(
    address(0x462af9), 'void', ['pointer'], 'thiscall');
const handleMessage = new NativeFunction(
    address(0x462f3d), 'uint', ['pointer', 'uint', 'uint', 'pointer'],
    'thiscall');
keepAlive.push(forwardMessage, paintChildWindow, detachChild, handleMessage);

function snapshot(vector) {
  current = vector;
  trace = '';
  objectBase = Memory.alloc(0x20);
  for (let index = 0; index < 0x20; index += 1) {
    objectBase.add(index).writeU8(
        (vector.object_seed + index * 7 + 3) & 0xff);
  }
  objectBase.add(0x04).writeU32(vector.old_procedure >>> 0);
  objectBase.add(0x08).writeU32(vector.window >>> 0);
  objectBase.add(0x0c).writeU32(vector.child >>> 0);
  if (vector.operation === 0x462f3d) {
    const vtable = Memory.alloc(8);
    vtable.add(0x04).writePointer(dispatchVirtual);
    objectBase.writePointer(vtable);
  }

  let result = 0;
  if (vector.operation === 0x4629df) {
    result = forwardMessage(objectBase, vector.message >>> 0,
                            vector.wparam >>> 0,
                            ptr(vector.lparam >>> 0));
  } else if (vector.operation === 0x462a0c) {
    paintChildWindow(objectBase, ptr(vector.device_context >>> 0));
  } else if (vector.operation === 0x462af9) {
    detachChild(objectBase);
  } else if (vector.operation === 0x462f3d) {
    result = handleMessage(objectBase, vector.message >>> 0,
                           vector.wparam >>> 0,
                           ptr(vector.lparam >>> 0));
  } else {
    throw new Error('unknown child handler operation');
  }
  return 'name=' + vector.case + ' ret=' + hex32(result) + ' trace=' + trace +
      ' object=' + hex32(crc32Masked(objectBase, 0x20, 0, 4));
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'message', 'wparam', 'lparam', 'old_procedure',
          'window', 'child', 'device_context', 'provided_result',
          'object_seed')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, symbol):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for entry in image.DIRECTORY_ENTRY_IMPORT:
    for imported in entry.imports:
      if imported.name and imported.name.decode('ascii') == symbol:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError('missing import: ' + symbol)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{'case': row['case'], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('stacktrace') or
                    repr(message))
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
      for name in ('CallWindowProcA', 'ShowWindow', 'SetParent')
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
      raise RuntimeError('child handler worker produced no snapshot')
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
        'suite': 'window-child-handlers',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004629DF', '0x00462A0C', '0x00462AF9',
                      '0x00462F3D'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window child handler snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
