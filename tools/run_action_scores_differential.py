#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_scores.tsv'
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

function unitIndex(pointer) {
  return ((pointer.toUInt32() - 0x4b2c50) >>> 0) / 0x24;
}

function actionIndex(pointer) {
  return ((pointer.toUInt32() - 0x4a1b68) >>> 0) / 0x48;
}

function makeThiscallReplacement(callback, passThis, externalArguments) {
  if (externalArguments !== 0 && externalArguments !== 1) {
    throw new Error('unsupported thiscall replacement arity');
  }
  const code = [0x55, 0x89, 0xe5];
  if (externalArguments === 1) code.push(0xff, 0x75, 0x08);
  if (passThis) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const cleanup = (externalArguments + (passThis ? 1 : 0)) * 4;
  if (cleanup !== 0) code.push(0x83, 0xc4, cleanup);
  code.push(0xc9, 0xc3);
  if (externalArguments === 1) code[code.length - 1] = 0xc2;
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments === 1) stub.add(code.length).writeU16(4);
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

function statValue(pointer, offset) {
  return unitIndex(pointer) === current.sourceIndex
      ? current[offset] >>> 0 : current[offset.replace('source', 'target')] >>> 0;
}

const friendlyReplacement = new NativeCallback(pointer => {
  if (pointer.toUInt32() === current.enemyRecord) {
    event('friendly:enemy');
    return current.enemyIndex & 0xff;
  }
  event('friendly:unit:' + hex8(unitIndex(pointer)));
  return current.targetFriendly & 0xff;
}, 'int', ['pointer'], 'thiscall');

const actionIndexReplacement = new NativeCallback(pointer => {
  const index = unitIndex(pointer);
  event('action-index:' + hex8(index));
  return (index === current.sourceIndex
      ? current.sourceActionIndex : current.targetActionIndex) >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const maskCallback = new NativeCallback((mask) => {
  const index = current.targetIndex;
  mask &= 0xff;
  event('mask:' + hex8(index) + ':' + hex8(mask));
  return current.unitMask & 0xff;
}, 'int', ['uint'], 'mscdecl');

const stat2Replacement = new NativeCallback(pointer => {
  const index = unitIndex(pointer);
  event('stat2:' + hex8(index));
  return statValue(pointer, 'sourceStat2');
}, 'uint', ['pointer'], 'thiscall');

const stat4Replacement = new NativeCallback(pointer => {
  const index = unitIndex(pointer);
  event('stat4:' + hex8(index));
  return statValue(pointer, 'sourceStat4');
}, 'uint', ['pointer'], 'thiscall');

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

const stateReplacement = new NativeCallback(pointer => {
  const index = Math.floor((pointer.toUInt32() - 0x4af4c0) / 0x46);
  event('state:' + hex8(index));
  return 0x7f;
}, 'int', ['pointer'], 'thiscall');

const markerPresentCallback = new NativeCallback((record, marker) => {
  const index = actionIndex(record);
  const side = index === current.sourceActionIndex ? 'source' : 'target';
  marker &= 0xff;
  event('present:' + side + ':' + hex8(marker));
  if (marker === 0x34) return current.marker4 !== 0 ? 1 : 0;
  if (marker === 0x36) return current.marker6 !== 0 ? 1 : 0;
  return current.marker7 !== 0 ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const markerValueCallback = new NativeCallback((record, marker) => {
  const index = actionIndex(record);
  const side = index === current.sourceActionIndex ? 'source' : 'target';
  marker &= 0xff;
  event('value:' + side + ':' + hex8(marker));
  if (marker === 0x34) return current.marker4 & 0xff;
  if (marker === 0x36) return current.marker6 & 0xff;
  return current.marker7 & 0xff;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const classReplacement = new NativeCallback(pointer => {
  event('class:' + hex8(unitIndex(pointer)));
  return current.actionClass & 0xff;
}, 'int', ['pointer'], 'thiscall');

const specialReplacement = new NativeCallback(pointer => {
  event('special:' + hex8(unitIndex(pointer)));
  return current.specialFlag & 0xff;
}, 'int', ['pointer'], 'thiscall');

const globalWordReplacement = new NativeCallback(() => {
  event('global-word');
  return current.globalWord & 0xffff;
}, 'uint', [], 'thiscall');

const replacements = [
  [0x41c2b0, friendlyReplacement],
  [0x45f670, actionIndexReplacement],
  [0x4066e0, makeThiscallReplacement(maskCallback, false, 1)],
  [0x43f5e3, stat2Replacement],
  [0x43f67f, stat4Replacement],
  [0x420422, validationReplacement],
  [0x43e320, stateReplacement],
  [0x407a09, makeThiscallReplacement(markerPresentCallback, true, 1)],
  [0x407af2, makeThiscallReplacement(markerValueCallback, true, 1)],
  [0x43b470, classReplacement],
  [0x41e030, specialReplacement],
  [0x406630, globalWordReplacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const scoreAction = new NativeFunction(
    address(0x43b73f), 'uint', ['pointer', 'int', 'pointer', 'uint'], 'thiscall');
keepAlive.push(scoreAction);

function snapshot(vector) {
  current = vector;
  events = '';
  current.sourceIndex = vector.swapped
      ? vector.enemyIndex : vector.actingIndex;
  current.targetIndex = vector.swapped
      ? vector.actingIndex : vector.enemyIndex;
  const acting = Memory.alloc(0x24);
  const enemy = Memory.alloc(0x24);
  acting.writeByteArray(Array(0x24).fill(0));
  enemy.writeByteArray(Array(0x24).fill(0));
  acting.add(4).writeU8(vector.actingIndex & 0xff);
  enemy.add(4).writeU8(vector.enemyIndex & 0xff);
  current.actingRecord = acting.toUInt32();
  current.enemyRecord = enemy.toUInt32();
  const result = scoreAction(
      acting, vector.swapped, enemy, vector.action) >>> 0;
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
          'swapped': int(row['swapped'], 16),
          'action': int(row['action'], 16),
          'actingIndex': int(row['source_index'], 16),
          'enemyIndex': int(row['enemy_index'], 16),
          'sourceActionIndex': int(row['source_action_index'], 16),
          'targetActionIndex': int(row['target_action_index'], 16),
          'validation': int(row['validation'], 16),
          'unitMask': int(row['unit_mask'], 16),
          'sourceStat2': int(row['source_stat_2'], 16),
          'sourceStat4': int(row['source_stat_4'], 16),
          'targetStat2': int(row['target_stat_2'], 16),
          'targetStat4': int(row['target_stat_4'], 16),
          'marker4': int(row['marker_4'], 16),
          'marker6': int(row['marker_6'], 16),
          'marker7': int(row['marker_7'], 16),
          'targetFriendly': int(row['target_friendly'], 16),
          'globalWord': int(row['global_word'], 16),
          'actionClass': int(row['action_class'], 16),
          'specialFlag': int(row['special_flag'], 16),
      })
  if not rows:
    raise ValueError('action-score vector file is empty')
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
      raise RuntimeError('action-score worker produced no snapshot')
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
      'suite': 'action-scores',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0043B73F'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-score snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
