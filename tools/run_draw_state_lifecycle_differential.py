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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'draw_state_lifecycle.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let active = null;
let events = '';
let objects = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function valueOf(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() >>> 0);
}
function tag(value) {
  if (value === 0) return 'null';
  for (let index = 0; index < objects.length; ++index) {
    if (value === objects[index].toUInt32()) return index === 0
        ? 'root' : 'child' + index;
  }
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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; ++index) {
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

const enableWindow = new NativeCallback((window, enable) => {
  events += 'enable:window=' + tag(valueOf(window)) + ':value=' +
      hex32(enable) + ';';
  return 1;
}, 'int', ['pointer', 'uint'], 'stdcall');
const destroyChild = new NativeCallback((object, flags) => {
  events += 'free-child:object=' + tag(valueOf(object)) + ':flags=' +
      hex32(flags) + ';';
  return active.childDestroyResult >>> 0;
}, 'uint', ['pointer', 'uint'], 'thiscall');
const unregisterBase = new NativeCallback(object => {
  events += 'unregister:object=' + tag(valueOf(object)) + ';';
  return active.helperResult >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const destroyBase = new NativeCallback(object => {
  events += 'base:object=' + tag(valueOf(object)) + ';';
  return active.baseResult >>> 0;
}, 'uint', ['pointer'], 'thiscall');
keepAlive.push(enableWindow, destroyChild, unregisterBase, destroyBase);

Interceptor.replace(
    Process.getModuleByName('user32.dll').getExportByName('EnableWindow'),
    enableWindow);
Interceptor.replace(address(0x473110), destroyChild);
Interceptor.replace(address(0x4628be), unregisterBase);
Interceptor.replace(address(0x46279f), destroyBase);
Interceptor.flush();

const invokers = {
  0x46e377: new NativeFunction(address(0x46e377), 'uint', ['pointer'],
                               'thiscall'),
  0x46e77e: new NativeFunction(address(0x46e77e), 'uint', ['pointer'],
                               'thiscall'),
  0x46e749: new NativeFunction(address(0x46e749), 'uint', ['pointer'],
                               'thiscall'),
};
keepAlive.push(...Object.values(invokers));

function objectText(object) {
  const words = [];
  for (let offset = 0; offset < 0x18; offset += 4)
    words.push(tag(object.add(offset).readU32()));
  return words.join(',');
}

function snapshot(vector) {
  active = vector;
  events = '';
  objects = [Memory.alloc(0x18), Memory.alloc(0x18), Memory.alloc(0x18)];
  keepAlive.push(...objects);
  for (let depth = 0; depth < objects.length; ++depth) {
    const object = objects[depth];
    object.writeByteArray(Array(0x18).fill(vector.seed & 0xff));
    object.add(0x0c).writeU32(0);
    object.add(0x08).writeU32((0x10000000 + depth) >>> 0);
    object.add(0x10).writeU32((0xd0000000 + depth) >>> 0);
    object.add(0x14).writeU32(depth === 0 ? vector.rootActive :
                              vector.childActive);
  }
  if (vector.depth >= 1) objects[0].add(0x0c).writeU32(objects[1].toUInt32());
  if (vector.depth >= 2) objects[1].add(0x0c).writeU32(objects[2].toUInt32());
  invokers[vector.operation](objects[0]);
  return 'name=' + vector.name + ' result=void' +
      ' root=' + objectText(objects[0]) +
      ' child1=' + objectText(objects[1]) +
      ' child2=' + objectText(objects[2]) + ' events=' + events;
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
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      result.append({
          'name': row['case'],
          'operation': int(row['operation'], 16),
          'seed': int(row['seed'], 16),
          'depth': int(row['depth'], 16),
          'rootActive': int(row['root_active'], 16),
          'childActive': int(row['child_active'], 16),
          'childDestroyResult': int(row['child_destroy_result'], 16),
          'helperResult': int(row['helper_result'], 16),
          'baseResult': int(row['base_result'], 16),
      })
  return result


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
      payloads.append(message.get('payload', {}))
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
      raise RuntimeError('draw-state lifecycle worker produced no snapshot')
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
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'draw-state-lifecycle',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0046E377', '0x0046E77E', '0x0046E749'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' draw-state lifecycle snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
