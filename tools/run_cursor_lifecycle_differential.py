#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def cursors(start, step):
  return [(start + index * step) & 0xFFFFFFFF for index in range(24)]


VECTORS = [
    {'name': 'array', 'operation': 0, 'destroy_result': 1,
     'cursors': cursors(0x1000, 4)},
    {'name': 'table', 'operation': 1, 'destroy_result': 0x13572468,
     'cursors': cursors(0x2000, 8)},
    {'name': 'fixed-425ba0', 'operation': 2, 'destroy_result': 0,
     'cursors': cursors(0x3000, 12)},
    {'name': 'fixed-41efaf', 'operation': 3, 'destroy_result': 0xFFFFFFFF,
     'cursors': cursors(0x4000, 16)},
    {'name': 'array-zero', 'operation': 0, 'destroy_result': 0,
     'cursors': [0] * 24},
    {'name': 'fixed-425ba0-max', 'operation': 2,
     'destroy_result': 0x89ABCDEF,
     'cursors': cursors(0xFFFFFF00, 1)},
]

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const object = Memory.alloc(8);
const cursorTable = moduleBase.add(0x497ff0 - 0x400000);
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function event(text) { events += text; }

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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

Interceptor.attach(
    Process.getModuleByName('user32.dll').getExportByName('DestroyCursor'), {
  onEnter(args) {
    event('destroy:' + hex8(asU32(args[0])) + ':');
  },
  onLeave(retval) {
    retval.replace(current.destroy_result >>> 0);
  }
});

Interceptor.attach(address(0x425fa8), {
  onEnter() {
    const holder = asU32(this.context.ecx);
    if (current.operation <= 1) {
      event(holder === asU32(object) ? 'table:self:' : 'table:foreign:');
    } else if (holder === 0x497fb0) {
      event('table:fixed-497fb0:');
    } else if (holder === 0x497aa0) {
      event('table:fixed-497aa0:');
    } else {
      event('table:foreign:');
    }
  }
});

const destroyArray = new NativeFunction(
    address(0x425fa8), 'uint', ['pointer'], 'thiscall');
const destroyTable = new NativeFunction(
    address(0x425baf), 'uint', ['pointer'], 'thiscall');
const destroyFixed425ba0 = new NativeFunction(
    address(0x425ba0), 'uint', [], 'mscdecl');
const destroyFixed41efaf = new NativeFunction(
    address(0x41efaf), 'uint', [], 'mscdecl');
keepAlive.push(destroyArray, destroyTable, destroyFixed425ba0,
               destroyFixed41efaf);

function snapshot(vector) {
  current = vector;
  events = '';
  object.writeByteArray(new Uint8Array(8));
  for (let index = 0; index < 24; index += 1)
    cursorTable.add(index * 4).writeU32(vector.cursors[index] >>> 0);

  let result = 0;
  if (vector.operation === 0) result = destroyArray(object) >>> 0;
  else if (vector.operation === 1) result = destroyTable(object) >>> 0;
  else if (vector.operation === 2) result = destroyFixed425ba0() >>> 0;
  else if (vector.operation === 3) result = destroyFixed41efaf() >>> 0;
  else throw new Error('unsupported cursor operation');

  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def run_native(items, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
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
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(items, separators=(',', ':')))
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
      raise RuntimeError('cursor lifecycle worker produced no snapshot')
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()
  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(VECTORS, executable, working_directory)
  completed = subprocess.run([str(probe), '--probe'], check=True,
                             capture_output=True, text=True, encoding='utf-8')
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
      'suite': 'cursor-lifecycle',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(VECTORS),
      'outputSha256': output_digest,
      'functions': [
          '0x0041EFAF',
          '0x00425BA0',
          '0x00425BAF',
          '0x00425FA8',
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(VECTORS)) + ' cursor lifecycle snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
