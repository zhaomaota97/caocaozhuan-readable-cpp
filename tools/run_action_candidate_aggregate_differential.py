#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_candidate_aggregate.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return typeof value === 'number' ? value >>> 0 : value.toUInt32(); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }
function stateIndex(pointer) {
  return Math.floor((u32(pointer) - u32(address(0x4af4c0))) / 0x46) >>> 0;
}
function next(name) {
  const indexName = name + 'Index';
  const values = current[name + 'Results'];
  if (current[indexName] >= values.length) {
    event('missing');
    return 0;
  }
  return values[current[indexName]++] & 0xff;
}
function fillList(pointer, values, capacity) {
  pointer.writeByteArray(new Array(capacity || 0x64).fill(0xff));
  if (values.length) pointer.writeByteArray(values);
  pointer.add(values.length).writeU8(0xff);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(() => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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

function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const field0c = new NativeCallback(object => {
  const result = next('field0c');
  event('field0c:' + hex8(stateIndex(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const branch = new NativeCallback(object => {
  const result = next('branch');
  event('branch:' + hex8(stateIndex(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const group = new NativeCallback(action => {
  action &= 0xff;
  const result = next('group');
  event('group:' + hex8(action) + ':' + hex8(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

const initial = new NativeCallback(action => {
  action &= 0xff;
  const result = next('initial');
  event('initial:' + hex8(action) + ':' + hex8(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

let builtBuffer = Memory.alloc(0x100);
const build = new NativeCallback(
    (object, position, mode, flag, output, first, second) => {
  fillList(builtBuffer, current.builtCandidates);
  event('build:' + hex8(position & 0xffff) + ':' + hex8(mode & 0xff) + ':' +
        hex8(flag & 0xff) + ':' + hex8(first & 0xff) + ':' +
        hex8(second & 0xff));
  return builtBuffer;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'pointer', 'uint', 'uint'],
   'mscdecl');

const tile = new NativeCallback(coordinates => {
  const result = next('tile');
  event('tile:' + hex8(coordinates.readU8()) + ':' +
        hex8(coordinates.add(1).readU8()) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const select = new NativeCallback((object, candidate, action, coordinates, tileCode) => {
  candidate &= 0xff;
  action &= 0xff;
  if (current.selectionIndex >= current.selectionResults.length) {
    event('missing-select');
    return 0;
  }
  const result = current.selectionResults[current.selectionIndex++] >>> 0;
  event('select:' + hex8(candidate) + ':' + hex8(action) + ':' +
        hex8(coordinates) + ':' + hex8(tileCode) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const expand = new NativeCallback((object, coordinates, first, second, third) => {
  const result = current.expandResult & 0xff;
  event('expand:' + hex8(coordinates.readU8()) + ':' +
        hex8(coordinates.add(1).readU8()) + ':' + hex8(first) + ':' +
        hex8(second & 0xff) + ':' + hex8(third) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const replacements = [
  [0x418c90, makeThiscallReplacement(field0c, 0)],
  [0x425b50, makeThiscallReplacement(branch, 0)],
  [0x439576, makeCdeclReplacement(group, 1)],
  [0x439522, makeCdeclReplacement(initial, 1)],
  [0x435b3e, makeThiscallReplacement(build, 6)],
  [0x435991, makeCdeclReplacement(tile, 1)],
  [0x4395ae, makeThiscallReplacement(select, 4)],
  [0x436586, makeThiscallReplacement(expand, 4)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const aggregate = new NativeFunction(
    address(0x4391dc), 'uint', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(aggregate);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    field0cIndex: 0,
    branchIndex: 0,
    groupIndex: 0,
    initialIndex: 0,
    tileIndex: 0,
    selectionIndex: 0,
    coordinates: Memory.alloc(2),
    context: Memory.alloc(16)
  });
  current.coordinates.writeU8(current.coordinateX);
  current.coordinates.add(1).writeU8(current.coordinateY);
  current.context.writeByteArray(new Array(16).fill(0));
  current.context.add(8).writeU8(current.preferredCandidate);
  fillList(address(0x4ac7ac), current.primaryActions);
  fillList(address(0x4ac748), current.secondaryCandidates);
  address(0x4b2c2c).writeU8(0xff);
  address(0x4b2c40).writeU8(0xff);
  events = '';
  try {
    const result = aggregate(current.context, current.coordinates);
    return 'name=' + current.name + ' result=' + hex8(result & 0xff) +
        ' candidate=' + hex8(address(0x4b2c2c).readU8()) +
        ' action=' + hex8(address(0x4b2c40).readU8()) +
        ' events=' + events;
  } catch (error) {
    return 'ERROR:' + current.name + ':' + error.message + ':events=' + events;
  }
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def parse_number(text):
  return int(text, 16)


def parse_bytes(text):
  return [] if not text else [parse_number(value) for value in text.split(',')]


def parse_words(text):
  return [] if not text else [parse_number(value) for value in text.split(',')]


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'coordinateX': parse_number(row['coordinate_x']),
          'coordinateY': parse_number(row['coordinate_y']),
          'preferredCandidate': parse_number(row['preferred_candidate']),
          'primaryActions': parse_bytes(row['primary_actions']),
          'secondaryCandidates': parse_bytes(row['secondary_candidates']),
          'field0cResults': parse_bytes(row['field_0c_results']),
          'branchResults': parse_bytes(row['branch_results']),
          'groupResults': parse_bytes(row['group_results']),
          'initialResults': parse_bytes(row['initial_results']),
          'builtCandidates': parse_bytes(row['built_candidates']),
          'tileResults': parse_bytes(row['tile_results']),
          'selectionResults': parse_words(row['selection_results']),
          'expandResult': parse_number(row['expand_result']),
      })
  if not rows:
    raise ValueError('action-candidate-aggregate vector file is empty')
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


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
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('action-candidate-aggregate worker produced no snapshot')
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
  working_directory = (
      args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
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
      'suite': 'action-candidate-aggregate',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004391DC'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-candidate-aggregate snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
