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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_commands.tsv'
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

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

const lookup = new NativeCallback((object, actionIndex) => {
  trace += 'lookup=' + hex32(actionIndex) + ';';
  return identityBase;
}, 'pointer', ['pointer', 'int'], 'thiscall');
const draw = new NativeCallback((window, actionIndex, first, second) => {
  trace += 'draw=' + hex32(window.toUInt32()) + ':' + hex32(actionIndex) +
      ':' + hex32(first & 0xff) + ':' + hex32(second & 0xff) + ';';
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const sound = new NativeCallback(() => { trace += 'sound;'; },
                                  'void', [], 'mscdecl');
const availability = new NativeCallback((object, actionIndex) => {
  trace += 'available-check=' + hex32(actionIndex) + ';';
  return current.availability >>> 0;
}, 'uint', ['pointer', 'int'], 'thiscall');
const endDialog = new NativeCallback((window, result) => {
  const label = result.equals(identityBase) ? 'identity' :
      'byte=' + hex32(result.toUInt32());
  trace += 'end=' + hex32(window.toUInt32()) + ':' + label + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

keepAlive.push(lookup, draw, sound, availability, endDialog);
muteNativeAudioImports();
Interceptor.replace(address(0x463f9c), lookup);
Interceptor.replace(address(0x40bef7), draw);
Interceptor.replace(address(0x465392), sound);
replaceIat('EndDialog', endDialog);

const drawImage = new NativeFunction(
    address(0x467721), 'void', ['pointer', 'int'], 'thiscall');
const closeByIdentity = new NativeFunction(
    address(0x467ef5), 'void', ['pointer', 'int'], 'thiscall');
const closeAvailable = new NativeFunction(
    address(0x466340), 'void', ['pointer', 'int'], 'thiscall');
keepAlive.push(drawImage, closeByIdentity, closeAvailable);

function snapshot(vector) {
  current = vector;
  trace = '';
  objectBase = Memory.alloc(0x20);
  for (let index = 0; index < 0x20; index += 1) {
    objectBase.add(index).writeU8(
        (vector.object_seed + index * 7 + 3) & 0xff);
  }
  objectBase.add(0x0c).writeU32(vector.window >>> 0);
  identityBase = Memory.alloc(4);
  identityBase.writeU32(vector.identity >>> 0);

  let previousVtable = null;
  if (vector.operation === 0x466340) {
    const vtable = Memory.alloc(0x24);
    vtable.add(0x20).writePointer(availability);
    previousVtable = objectBase.readPointer();
    objectBase.writePointer(vtable);
  }

  if (vector.operation === 0x467721) {
    drawImage(objectBase, vector.action_index | 0);
  } else if (vector.operation === 0x467ef5) {
    closeByIdentity(objectBase, vector.action_index | 0);
  } else if (vector.operation === 0x466340) {
    closeAvailable(objectBase, vector.action_index | 0);
  } else {
    throw new Error('unknown dialog command operation');
  }
  if (previousVtable !== null) objectBase.writePointer(previousVtable);
  return 'name=' + vector.case + ' trace=' + trace + ' object=' +
      hex32(crc32(objectBase, 0x20));
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'action_index', 'availability', 'identity', 'window',
          'object_seed')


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
    raise ValueError('dialog command vector file is empty')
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

  iat = {'EndDialog': find_import_iat(executable, 'EndDialog')}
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
      raise RuntimeError('dialog command worker produced no snapshot')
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
        'suite': 'action-dialog-commands',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00466340', '0x00467721', '0x00467EF5'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} action dialog command snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
