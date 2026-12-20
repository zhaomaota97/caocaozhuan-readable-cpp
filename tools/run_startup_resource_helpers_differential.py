#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_resource_helpers.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (
    0x0042BAC8, 0x0042BBC0, 0x0042BC2B,
    0x0042BF1E, 0x0042BF54, 0x0042B941,
)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let allocationIndex = 0;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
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

muteNativeAudioImports();

const allocate = new NativeCallback((object, size, mode) => {
  const result = (current.allocationMask >>> allocationIndex) & 1;
  allocationIndex += 1;
  trace += 'allocate:object=' + hex32(u32(object)) +
      ':size=' + hex32(u32(size)) + ':mode=' + hex32(u32(mode)) +
      ':result=' + hex32(result) + ';';
  return result;
}, 'int', ['pointer', 'uint', 'uint'], 'thiscall');
const fatal = new NativeCallback(message => {
  trace += 'fatal:message=' + hex32(u32(message)) + ';';
}, 'void', ['pointer'], 'mscdecl');
const loadLogo = new NativeCallback((object, name) => {
  trace += 'load-logo:object=' + hex32(u32(object)) +
      ':name=' + hex32(u32(name)) + ';';
  return 0;
}, 'uint', ['pointer', 'pointer'], 'thiscall');
const loadMessage = new NativeCallback((object, name, mode) => {
  trace += 'load-message:object=' + hex32(u32(object)) +
      ':name=' + hex32(u32(name)) + ':mode=' + hex32(u32(mode)) + ';';
  return 0;
}, 'uint', ['pointer', 'pointer', 'uint'], 'thiscall');
const statusWord = new NativeCallback(object => {
  trace += 'status:object=' + hex32(u32(object)) +
      ':value=' + hex32(current.statusWord) + ';';
  return current.statusWord;
}, 'uint', ['pointer'], 'thiscall');
const audioReset = new NativeCallback(value => {
  trace += 'audio-reset:value=' + hex32(u32(value)) + ';';
}, 'void', ['uint'], 'mscdecl');
const configureMci = new NativeCallback((first, second, third, fourth, fifth) => {
  trace += 'mci:first=' + hex32(u32(first)) +
      ':second=' + hex32(u32(second)) + ':third=' + hex32(u32(third)) +
      ':fourth=' + hex32(u32(fourth)) + ':fifth=' + hex32(u32(fifth)) + ';';
}, 'void', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const startupScene = new NativeCallback(() => {
  trace += 'startup-scene;';
  return current.calleeResult;
}, 'uint', [], 'mscdecl');
const startupAttract = new NativeCallback(() => {
  trace += 'startup-attract;';
}, 'void', [], 'mscdecl');
const shutdown = new NativeCallback(mode => {
  trace += 'shutdown:mode=' + hex32(u32(mode)) + ';';
}, 'void', ['uint'], 'mscdecl');

for (const [target, callback] of [
  [0x47f975, allocate], [0x42b540, fatal],
  [0x41fb35, loadLogo], [0x418f5c, loadMessage],
  [0x42a910, statusWord],
  [0x4759bc, audioReset], [0x41f862, configureMci],
  [0x42b95e, startupScene], [0x42bf8a, startupAttract],
  [0x42b5f0, shutdown],
]) {
  Interceptor.replace(address(target), callback);
}
keepAlive.push(allocate, fatal, loadLogo, loadMessage, audioReset,
               statusWord, configureMci, startupScene, startupAttract,
               shutdown);

const functions = {};
for (const operation of [
  0x42bac8, 0x42bbc0, 0x42bc2b,
  0x42bf1e, 0x42bf54, 0x42b941,
]) {
  functions[operation] = new NativeFunction(
      address(operation), 'uint', [], 'mscdecl');
}
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  allocationIndex = 0;
  trace = '';
  functions[vector.operation]();
  return trace;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'operation': int(row['operation'], 16),
          'statusWord': int(row['status_word'], 16),
          'calleeResult': int(row['callee_result'], 16),
          'allocationMask': int(row['allocation_mask'], 16),
      })
  return vectors


def run_native(vectors, executable, working_directory):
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
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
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
      raise RuntimeError('startup resource worker produced no snapshot')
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
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-resource-helpers',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{operation:08X}' for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' startup resource helper snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
