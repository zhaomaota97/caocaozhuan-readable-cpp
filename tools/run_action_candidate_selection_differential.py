#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_candidate_selection.tsv'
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
function unitIndex(pointer) {
  return Math.floor((u32(pointer) - 0x4b2c50) / 0x24) >>> 0;
}
function unitIdentity(pointer) {
  return u32(pointer) === u32(current.sourceRecord)
      ? current.sourceIndex : unitIndex(pointer);
}
function isSource(pointer) { return u32(pointer) === u32(current.sourceRecord); }
function actionIndex(record) {
  return Math.floor((u32(record) - 0x4a1b68) / 0x48) >>> 0;
}
function stateIndex(record) {
  return Math.floor((u32(record) - 0x4af4c0) / 0x46) >>> 0;
}
function joinBytes(pointer) {
  const values = [];
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0xff) break;
    values.push(value.toString(16));
  }
  return values.join(',');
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
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const cleanup = (externalArguments + 1) * 4;
  code.push(0x83, 0xc4, cleanup, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0) stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9);
  code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const unitAction = new NativeCallback(object => {
  const source = isSource(object);
  const result = source ? current.sourceActionIndex : current.targetActionIndex;
  event('unit-action:' + hex8(unitIdentity(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const coordinates = new NativeCallback(object => {
  current.coordinates.writeU8(current.coordinateX);
  current.coordinates.add(1).writeU8(current.coordinateY);
  event('coordinates:' + hex8(unitIdentity(object)));
  return current.coordinates;
}, 'pointer', ['pointer'], 'mscdecl');

const tile = new NativeCallback(pointer => {
  event('tile:' + hex8(pointer.readU8()) + ':' + hex8(pointer.add(1).readU8()));
  return current.tileValue & 0xff;
}, 'int', ['pointer'], 'mscdecl');

const state0c = new NativeCallback(object => {
  event('field0c:' + hex8(stateIndex(object)));
  return current.state0c & 0xff;
}, 'int', ['pointer'], 'mscdecl');

const state0d = new NativeCallback(object => {
  event('field0d:' + hex8(stateIndex(object)));
  return current.state0d & 0xff;
}, 'int', ['pointer'], 'mscdecl');

const initialBranch = new NativeCallback(action => {
  event('initial-branch:' + hex8(action & 0xff));
  return current.initialBranch & 0xff;
}, 'int', ['uint'], 'mscdecl');

const capacity = new NativeCallback(object => {
  const source = isSource(object);
  const result = source ? current.sourceCapacity : current.targetCapacity;
  event('capacity:' + hex8(unitIdentity(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const limit500 = new NativeCallback(record => {
  const action = actionIndex(record);
  const result = action === current.sourceActionIndex
      ? current.sourceLimit500 : current.targetLimit500;
  event('limit500:' + hex8(action) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const seed = new NativeCallback((object, unit, branch, flag, output, first, second) => {
  unit &= 0xff;
  branch &= 0xff;
  flag &= 0xff;
  first &= 0xff;
  second &= 0xff;
  current.seedBuffer.writeByteArray(new Array(0x74).fill(0xff));
  current.seedBuffer.writeByteArray(current.seedCandidates);
  current.seedOutput.writeByteArray(new Array(0x74).fill(0xff));
  current.seedOutput.writeByteArray(current.seedCandidates);
  event('seed:' + hex8(unit) + ':' + hex8(branch) + ':' + hex8(flag) + ':' +
        hex8(first) + ':' + hex8(second) + ':' + joinBytes(current.seedBuffer));
  return current.seedBuffer;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'pointer', 'uint', 'uint'], 'mscdecl');

const canExecute = new NativeCallback((source, target, action) => {
  source &= 0xff;
  target &= 0xff;
  action &= 0xff;
  if (current.canExecuteIndex >= current.canExecuteResults.length) {
    event('missing:can-execute');
    return 0;
  }
  const result = current.canExecuteResults[current.canExecuteIndex++] >>> 0;
  event('can-execute:' + hex8(source) + ':' + hex8(target) + ':' +
        hex8(action) + ':' + hex8(result));
  return result;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');

const priority = new NativeCallback((source, target, targetAction, action, deterministic) => {
  action &= 0xff;
  event('priority:' + hex8(isSource(source)) + ':' + hex8(unitIdentity(target)) + ':' +
        hex8(actionIndex(targetAction)) + ':' + hex8(action) + ':' +
        hex8(deterministic) + ':' + hex8(current.priority));
  return current.priority;
}, 'uint', ['pointer', 'pointer', 'pointer', 'uint', 'int'], 'thiscall');

const value14 = new NativeCallback(object => {
  const result = isSource(object) ? current.sourceValue14 : current.targetValue14;
  event('value14:' + hex8(unitIdentity(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const limit250 = new NativeCallback(record => {
  event('limit250:' + hex8(actionIndex(record)) + ':' + hex8(current.targetLimit250));
  return current.targetLimit250;
}, 'uint', ['pointer'], 'mscdecl');

const search = new NativeCallback((object, first, second, direct) => {
  event('search:' + hex8(first) + ':' + hex8(second) + ':' + hex8(direct) + ':' +
        hex8(current.actionSearchResult));
  return current.actionSearchResult;
}, 'uint', ['pointer', 'uint', 'uint', 'int'], 'mscdecl');

const bonus = new NativeCallback((candidates, base, mode, source, action) => {
  mode &= 0xff;
  source &= 0xff;
  action &= 0xff;
  const result = mode === 0 ? current.bonus0 : mode === 1 ? current.bonus1 : current.bonus5;
  let candidateList = 'invalid-args';
  try {
    candidateList = joinBytes(candidates);
  } catch (_) {
    candidateList = 'invalid-list';
  }
  event('bonus:' + hex8(base) + ':' + hex8(mode) + ':' + hex8(source) + ':' +
        hex8(action) + ':' + candidateList + ':' + hex8(result));
  return result | 0;
}, 'int', ['pointer', 'int', 'uint', 'uint', 'uint'], 'mscdecl');

const actionClass = new NativeCallback(object => {
  if (current.actionClassIndex >= current.actionClassResults.length) {
    event('missing:action-class');
    return 0;
  }
  const result = current.actionClassResults[current.actionClassIndex++] & 0xff;
  event('action-class:' + hex8(unitIdentity(object)) + ':' + hex8(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const affordable = new NativeCallback(object => {
  const source = isSource(object);
  const result = source ? current.sourceAffordable : current.targetAffordable;
  event('affordable:' + hex8(source) + ':' + hex8(result));
  return result & 0xff;
}, 'int', ['pointer'], 'mscdecl');

const classFromState = new NativeCallback(record => {
  event('class-from-state:' + hex8(actionIndex(record)) + ':' + hex8(current.classFromState));
  return current.classFromState & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const actionScore = new NativeCallback((source, swapped, target, action) => {
  action &= 0xff;
  event('action-score:' + hex8(isSource(source)) + ':' + hex8(unitIdentity(target)) + ':' +
        hex8(swapped) + ':' + hex8(action) + ':' + hex8(current.actionScore));
  return current.actionScore;
}, 'uint', ['pointer', 'pointer', 'int', 'uint'], 'mscdecl');

const range = new NativeCallback(object => {
  event('range:' + hex8(unitIdentity(object)) + ':' + hex8(current.rangeBranch));
  return current.rangeBranch;
}, 'uint', ['pointer'], 'mscdecl');

const marker = new NativeCallback((record, markerValue) => {
  event('marker:' + hex8(actionIndex(record)) + ':' + hex8(markerValue) + ':' +
        hex8(current.markerResult));
  return current.markerResult;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const state0e = new NativeCallback(object => {
  if (current.state0eIndex >= current.state0eResults.length) {
    event('missing:state-0e');
    return 0;
  }
  const result = current.state0eResults[current.state0eIndex++] & 0xff;
  const pointer = u32(object);
  const identity = pointer >= 0x4af4c0 && pointer < 0x4b2c50
      ? stateIndex(object) : unitIdentity(object);
  event('field0e:' + hex8(identity) + ':' + hex8(result));
  return result;
}, 'int', ['pointer'], 'mscdecl');

const unitField1e = new NativeCallback(object => {
  event('unit-field1e:' + hex8(unitIdentity(object)) + ':' + hex8(current.unitField1e));
  return current.unitField1e & 0xff;
}, 'int', ['pointer'], 'mscdecl');

const random = new NativeCallback(limit => {
  if (current.randomIndex >= current.randomResults.length) {
    event('missing:random');
    return 0;
  }
  const result = current.randomResults[current.randomIndex++] >>> 0;
  event('random:' + hex8(limit) + ':' + hex8(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

const replacements = [
  [0x45f670, makeThiscallReplacement(unitAction, 0)],
  [0x403360, makeThiscallReplacement(coordinates, 0)],
  [0x435991, makeCdeclReplacement(tile, 1)],
  [0x418c90, makeThiscallReplacement(state0c, 0)],
  [0x425b50, makeThiscallReplacement(state0d, 0)],
  [0x439522, makeCdeclReplacement(initialBranch, 1)],
  [0x472c90, makeThiscallReplacement(capacity, 0)],
  [0x40721b, makeThiscallReplacement(limit500, 0)],
  [0x435aad, makeThiscallReplacement(seed, 6)],
  [0x4390ef, makeCdeclReplacement(canExecute, 3)],
  [0x43bfaa, priority],
  [0x472840, makeThiscallReplacement(value14, 0)],
  [0x40724a, makeThiscallReplacement(limit250, 0)],
  [0x45afca, makeThiscallReplacement(search, 3)],
  [0x438d96, makeCdeclReplacement(bonus, 5)],
  [0x43b470, makeThiscallReplacement(actionClass, 0)],
  [0x43a1f4, makeThiscallReplacement(affordable, 0)],
  [0x4077d0, makeThiscallReplacement(classFromState, 0)],
  [0x43b73f, makeThiscallReplacement(actionScore, 3)],
  [0x43ffed, makeThiscallReplacement(range, 0)],
  [0x407a09, makeThiscallReplacement(marker, 1)],
  [0x425ad0, makeThiscallReplacement(state0e, 0)],
  [0x41e030, makeThiscallReplacement(unitField1e, 0)],
  [0x47fb13, makeCdeclReplacement(random, 1)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const select = new NativeFunction(
    address(0x4395ae), 'uint',
    ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(select);

function snapshot(vector) {
  current = Object.assign({}, vector);
  current.coordinates = Memory.alloc(4);
  current.seedBuffer = Memory.alloc(0x74);
  current.seedOutput = Memory.alloc(0x74);
  current.canExecuteIndex = 0;
  current.actionClassIndex = 0;
  current.state0eIndex = 0;
  current.randomIndex = 0;
  current.sourceRecord = address(0x4b2c50 + current.sourceIndex * 0x24);
  current.targetRecord = address(0x4b2c50 + current.targetIndex * 0x24);
  current.sourceRecord.writeU32(current.sourceActionIndex);
  current.sourceRecord.add(4).writeU8(current.sourceIndex);
  events = '';
  try {
    const result = select(
        current.sourceRecord, current.targetIndex, current.action, 0, 0) >>> 0;
    return 'name=' + current.name + ' result=' + hex8(result) +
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


def parse_numbers(text):
  return [] if not text else [parse_number(item) for item in text.split(',')]


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'expected': parse_number(row['expected']),
          'sourceIndex': parse_number(row['source_index']),
          'targetIndex': parse_number(row['target_index']),
          'action': parse_number(row['action']),
          'sourceActionIndex': parse_number(row['source_action_index']),
          'targetActionIndex': parse_number(row['target_action_index']),
          'coordinateX': parse_number(row['coordinate_x']),
          'coordinateY': parse_number(row['coordinate_y']),
          'tileValue': parse_number(row['tile_value']),
          'state0c': parse_number(row['state_0c']),
          'state0d': parse_number(row['state_0d']),
          'initialBranch': parse_number(row['initial_branch']),
          'canExecuteResults': parse_numbers(row['can_execute_results']),
          'seedCandidates': parse_numbers(row['seed_candidates']),
          'targetCapacity': parse_number(row['target_capacity']),
          'targetLimit500': parse_number(row['target_limit_500']),
          'sourceCapacity': parse_number(row['source_capacity']),
          'sourceLimit500': parse_number(row['source_limit_500']),
          'sourceValue14': parse_number(row['source_value_14']),
          'targetValue14': parse_number(row['target_value_14']),
          'targetLimit250': parse_number(row['target_limit_250']),
          'priority': parse_number(row['priority']),
          'actionSearchResult': parse_number(row['action_search_result']),
          'bonus0': parse_number(row['bonus_mode_0']),
          'bonus1': parse_number(row['bonus_mode_1']),
          'bonus5': parse_number(row['bonus_mode_5']),
          'classFromState': parse_number(row['class_from_state']),
          'sourceAffordable': parse_number(row['source_affordable']),
          'targetAffordable': parse_number(row['target_affordable']),
          'actionScore': parse_number(row['action_score']),
          'actionClassResults': parse_numbers(row['action_class_results']),
          'rangeBranch': parse_number(row['range_branch'] or '0'),
          'markerResult': parse_number(row['marker_result'] or '0'),
          'state0eResults': parse_numbers(row['state_0e_results']),
          'unitField1e': parse_number(row['unit_field_1e']),
          'randomResults': parse_numbers(row['random_results']),
      })
  if not rows:
    raise ValueError('action-candidate-selection vector file is empty')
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
      raise RuntimeError('action-candidate-selection worker produced no snapshot')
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
      'suite': 'action-candidate-selection',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x004395AE'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-candidate-selection snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
