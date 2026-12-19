#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_priority.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  events += text + '/';
}

function makeThiscallReplacement(callback, passThis, externalArguments) {
  if (externalArguments < 0 || externalArguments > 3) {
    throw new Error('unsupported thiscall replacement arity');
  }
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  if (passThis) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const cleanup = (externalArguments + (passThis ? 1 : 0)) * 4;
  if (cleanup !== 0) code.push(0x83, 0xc4, cleanup);
  code.push(0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const basicReplacement = new NativeCallback(action => {
  action &= 0xff;
  event('basic:' + hex8(action));
  return current.basic & 0xff;
}, 'int', ['uint'], 'mscdecl');

const specialReplacement = new NativeCallback(action => {
  action &= 0xff;
  event('special:' + hex8(action));
  return current.special & 0xff;
}, 'int', ['uint'], 'mscdecl');

const relationCallback = new NativeCallback(
    (acting, target, mode, action) => {
      mode &= 0xff;
      action &= 0xff;
      event('relation:' + hex8(acting.toUInt32() === current.actingRecord ? 1 : 0) +
            ':' + hex8(target.toUInt32() === current.targetRecord ? 1 : 0) +
            ':' + hex8(mode) + ':' + hex8(action));
      return current.relation & 0xff;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');

const validationReplacement = new NativeCallback(
    (action, unit, target, showMessage) => {
      action &= 0xff;
      unit &= 0xff;
      target &= 0xff;
      showMessage >>>= 0;
      event('validate:' + hex8(action) + ':' + hex8(unit) + ':' +
            hex8(target) + ':' + hex8(showMessage));
      return current.validation >>> 0;
    }, 'uint', ['uint', 'uint', 'uint', 'int'], 'mscdecl');

const friendlyReplacement = new NativeCallback(pointer => {
  event('friendly:' + hex8(
      pointer.toUInt32() === current.targetRecord ? 1 : 0));
  return current.targetFriendly & 0xff;
}, 'int', ['pointer'], 'thiscall');

const stat2Replacement = new NativeCallback(pointer => {
  const source = pointer.toUInt32() === current.actingRecord;
  event('stat2:' + (source ? 'source' : 'target'));
  return (source ? current.sourceStat2 : current.targetStat2) >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const conditionReplacement = new NativeCallback(pointer => {
  event('condition:' + hex8(
      pointer.toUInt32() === current.actingRecord ? 1 : 0));
  return current.condition >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const targetTypeReplacement = new NativeCallback(pointer => {
  event('type:' + hex8(
      pointer.toUInt32() === current.targetActionRecord ? 1 : 0));
  return current.targetActionType & 0xff;
}, 'int', ['pointer'], 'thiscall');

const classReplacement = new NativeCallback(pointer => {
  event('class:' + hex8(
      pointer.toUInt32() === current.actingRecord ? 1 : 0));
  return current.classValue & 0xff;
}, 'int', ['pointer'], 'thiscall');

const stateReplacement = new NativeCallback(pointer => {
  const action = Math.floor((pointer.toUInt32() - 0x4af4c0) / 0x46);
  const value = current.stateCalls++ === 0
      ? current.stateFirst : current.stateSecond;
  event('state:' + hex8(action) + ':' + hex8(value));
  return value & 0xff;
}, 'int', ['pointer'], 'thiscall');

function markerSide(record) {
  if (record.toUInt32() === current.targetActionRecord) return 'target';
  if (record.toUInt32() === current.sourceActionPointer) return 'source';
  return 'unknown';
}

const markerPresentCallback = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('present:' + markerSide(record) + ':' + hex8(marker));
  if (marker === 0x2f) return current.source2fPresent;
  if (marker === 0x30) return current.source30Present;
  return current.target3bPresent;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const markerValueCallback = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('value:' + markerSide(record) + ':' + hex8(marker));
  if (marker === 0x2f) return current.source2fValue & 0xff;
  if (marker === 0x30) return current.source30Value & 0xff;
  return current.target3bValue & 0xff;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const randomReplacement = new NativeCallback(limit => {
  event('random:' + hex8(limit));
  return current.random7 >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const field10Replacement = new NativeCallback(pointer => {
  event('field10:' + hex8(
      pointer.toUInt32() === current.targetRecord ? 1 : 0));
  return current.limit10 >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const field14Replacement = new NativeCallback(pointer => {
  event('field14:' + hex8(
      pointer.toUInt32() === current.targetRecord ? 1 : 0));
  return current.limit14 >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const replacements = [
  [0x449bac, basicReplacement],
  [0x449c36, specialReplacement],
  [0x43b4b0, makeThiscallReplacement(relationCallback, true, 3)],
  [0x420422, validationReplacement],
  [0x41c2b0, friendlyReplacement],
  [0x43f5e3, stat2Replacement],
  [0x43e3f0, conditionReplacement],
  [0x406610, targetTypeReplacement],
  [0x43b470, classReplacement],
  [0x43e320, stateReplacement],
  [0x407a09, makeThiscallReplacement(markerPresentCallback, true, 1)],
  [0x407af2, makeThiscallReplacement(markerValueCallback, true, 1)],
  [0x47fb13, randomReplacement],
  [0x472c90, field10Replacement],
  [0x472840, field14Replacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const priorityFunction = new NativeFunction(
    address(0x43bfaa), 'uint',
    ['pointer', 'pointer', 'pointer', 'uint', 'int'], 'thiscall');
keepAlive.push(priorityFunction);

function snapshot(vector) {
  current = vector;
  events = '';
  current.stateCalls = 0;
  const acting = Memory.alloc(0x24);
  const target = Memory.alloc(0x24);
  const targetAction = Memory.alloc(0x48);
  acting.writeByteArray(Array(0x24).fill(0));
  target.writeByteArray(Array(0x24).fill(0));
  targetAction.writeByteArray(Array(0x48).fill(0));
  acting.add(0).writeU32(vector.sourceActionIndex >>> 0);
  acting.add(4).writeU8(vector.actingIndex & 0xff);
  target.add(4).writeU8(vector.targetIndex & 0xff);
  current.actingRecord = acting.toUInt32();
  current.targetRecord = target.toUInt32();
  current.targetActionRecord = targetAction.toUInt32();
  current.sourceActionPointer =
      (0x4a1b68 + vector.sourceActionIndex * 0x48) >>> 0;
  const result = priorityFunction(
      acting, target, targetAction, vector.action, vector.deterministic) >>> 0;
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


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'expected': int(row['expected'], 16),
          'action': int(row['action'], 16),
          'deterministic': int(row['deterministic'], 16),
          'basic': int(row['basic'], 16),
          'special': int(row['special'], 16),
          'relation': int(row['relation'], 16),
          'validation': int(row['validation'], 16),
          'targetFriendly': int(row['target_friendly'], 16),
          'condition': int(row['condition'], 16),
          'sourceStat2': int(row['source_stat2'], 16),
          'targetStat2': int(row['target_stat2'], 16),
          'targetActionType': int(row['target_action_type'], 16),
          'classValue': int(row['class_value'], 16),
          'stateFirst': int(row['state_first'], 16),
          'stateSecond': int(row['state_second'], 16),
          'source2fPresent': int(row['source_2f_present'], 16),
          'source2fValue': int(row['source_2f_value'], 16),
          'source30Present': int(row['source_30_present'], 16),
          'source30Value': int(row['source_30_value'], 16),
          'target3bPresent': int(row['target_3b_present'], 16),
          'target3bValue': int(row['target_3b_value'], 16),
          'random7': int(row['random7'], 16),
          'limit10': int(row['limit10'], 16),
          'limit14': int(row['limit14'], 16),
          'sourceActionIndex': int(row['source_action_index'], 16),
          'actingIndex': int(row['acting_index'], 16),
          'targetIndex': int(row['target_index'], 16),
      })
  if not rows:
    raise ValueError('action-priority vector file is empty')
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
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('action-priority worker produced no snapshot')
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
      'suite': 'action-priority',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0043BFAA'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-priority snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
