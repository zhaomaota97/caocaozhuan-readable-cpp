#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'status_record_lifecycle.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let callbackBase = NULL;
let callbackEvents = '';
let registeredCallback = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = headers.add(20).add(0x60 + 8);
  for (let descriptor = moduleBase.add(importDirectory.readU32()); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      if (lookup.add(index * 4).readU32() === 0) break;
      iat.add(index * 4).writePointer(dll === 'winmm.dll' ? noSound : noMci);
    }
  }
}

muteNativeAudioImports();

const constructorCallback = new NativeCallback(object => {
  const offset = object.sub(callbackBase).toUInt32();
  callbackEvents += (callbackEvents.length === 0 ? '' : ',') + hex32(offset);
  const value = (0xA5A50000 + callbackEvents.split(',').length) >>> 0;
  object.writeU32(value);
  return object;
}, 'pointer', ['pointer'], 'thiscall');

const destructorCallback = new NativeCallback(object => {
  const offset = object.sub(callbackBase).toUInt32();
  callbackEvents += (callbackEvents.length === 0 ? '' : ',') + hex32(offset);
  const value = (0x5A5A0000 + callbackEvents.split(',').length) >>> 0;
  object.writeU32(value);
}, 'void', ['pointer'], 'thiscall');

const registerCallback = new NativeCallback(callback => {
  registeredCallback = callback >>> 0;
  return 1;
}, 'int', ['uint'], 'mscdecl');

keepAlive.push(constructorCallback, destructorCallback, registerCallback);
Interceptor.replace(address(0x481100), registerCallback);

const constructor = new NativeFunction(
    address(0x42AAF0), 'pointer', ['pointer'], 'thiscall');
const constructForward = new NativeFunction(
    address(0x481440), 'void',
    ['pointer', 'uint', 'int', 'pointer', 'pointer'], 'mscdecl');
const destroyReverse = new NativeFunction(
    address(0x4814E0), 'void',
    ['pointer', 'uint', 'int', 'pointer'], 'mscdecl');
const destroyRange = new NativeFunction(
    address(0x481590), 'void',
    ['pointer', 'uint', 'int', 'pointer'], 'mscdecl');
const initializeObjects = new NativeFunction(
    address(0x426824), 'void', [], 'mscdecl');
const destroyObjects = new NativeFunction(
    address(0x426856), 'void', [], 'mscdecl');
const initializeAndRegister = new NativeFunction(
    address(0x426815), 'void', [], 'mscdecl');
keepAlive.push(constructor, constructForward, destroyReverse,
               destroyRange, initializeObjects, destroyObjects,
               initializeAndRegister);

const objects = address(0x49CF68);

function seedRange(pointer, size, variant) {
  for (let index = 0; index < size; index += 1) {
    pointer.add(index).writeU8((index * 13 + 5 + variant * 37) & 0xff);
  }
}

function fnv1a(pointer, size) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < size; index += 1) {
    hash = Math.imul(hash ^ pointer.add(index).readU8(), 16777619) >>> 0;
  }
  return hash;
}

function seedObjects(variant) {
  for (let index = 0; index < 0x2040; index += 1) {
    objects.add(index).writeU8((index * 29 + 11 + variant * 41) & 0xff);
  }
}

function run(vector) {
  callbackEvents = '';
  registeredCallback = 0;
  let result = 0;
  let hash = 0;
  let mainHash = 0;
  let sentinelHash = 0;

  if (vector.function === 0x0042AAF0) {
    const storage = Memory.alloc(0x40);
    seedRange(storage, 0x40, vector.variant);
    callbackBase = storage;
    result = constructor(storage).sub(storage).toUInt32();
    hash = fnv1a(storage, 0x40);
  } else if (vector.function === 0x00481440 ||
             vector.function === 0x004814E0 ||
             vector.function === 0x00481590) {
    const storage = Memory.alloc(0x200);
    seedRange(storage, 0x200, vector.variant);
    callbackBase = storage;
    if (vector.function === 0x00481440) {
      constructForward(storage, vector.stride, vector.count,
                       constructorCallback, destructorCallback);
    } else if (vector.function === 0x004814E0) {
      destroyReverse(storage, vector.stride, vector.count,
                     destructorCallback);
    } else {
      destroyRange(storage.add(vector.count * vector.stride),
                   vector.stride, vector.count, destructorCallback);
    }
    hash = fnv1a(storage, 0x200);
  } else {
    seedObjects(vector.variant);
    if (vector.function === 0x00426824) {
      initializeObjects();
    } else if (vector.function === 0x00426856) {
      destroyObjects();
    } else if (vector.function === 0x00426815) {
      initializeAndRegister();
    }
    mainHash = fnv1a(objects, 0x2000);
    sentinelHash = fnv1a(objects.add(0x2000), 0x40);
  }

  return 'case=' + vector.name +
      ' result=' + hex32(result) +
      ' hash=' + hex32(hash) +
      ' main=' + hex32(mainHash) +
      ' sentinel=' + hex32(sentinelHash) +
      ' events=' + callbackEvents +
      ' registration=' + hex32(registeredCallback);
}

setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''


def load_vectors(path):
  with path.open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{
      'name': row['name'],
      'function': int(row['function'], 0),
      'variant': int(row['variant'], 0),
      'count': int(row['count'], 0),
      'stride': int(row['stride'], 0),
  } for row in rows]


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return next(module['sha256'] for module in modules['modules']
              if module['file'] == 'Ekd5.exe')


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def sha256_bytes(data):
  return hashlib.sha256(data).hexdigest()


def run_native(vectors, executable, cwd):
  finished = threading.Event()
  result = []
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
        finished.set()
      elif payload.get('done'):
        result.extend(payload.get('rows', []))
        finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('status record lifecycle worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return result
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, cwd)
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

  output_digest = sha256_bytes(('\n'.join(cxx_rows) + '\n').encode('utf-8'))
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'status-record-lifecycle',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x0042AAF0', '0x00481440', '0x004814E0',
                      '0x00481590',
                      '0x00426824', '0x00426856', '0x00426815'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} status record lifecycle traces match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
