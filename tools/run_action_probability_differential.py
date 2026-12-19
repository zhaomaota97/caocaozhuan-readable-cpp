#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_probability.tsv'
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function unitIndex(pointer) {
  return ((u32(pointer) - 0x4b2c50) >>> 0) / 0x24;
}
function actionIndex(pointer) {
  return ((u32(pointer) - 0x4a1b68) >>> 0) / 0x48;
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
  if (externalArguments !== 0) stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const friendlyReplacement = new NativeCallback(pointer => {
  if (u32(pointer) !== current.enemyRecord) return 0xee;
  event('friendly:enemy');
  return current.enemyIndex & 0xff;
}, 'int', ['pointer'], 'thiscall');

const actionIndexReplacement = new NativeCallback(pointer => {
  const index = unitIndex(pointer);
  event('action-index:' + hex8(index));
  return (index === current.sourceNumber
      ? current.sourceActionIndex : current.targetActionIndex) >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const maskCallback = new NativeCallback(mask => {
  mask &= 0xff;
  event('mask:' + hex8(current.targetNumber) + ':' + hex8(mask));
  return current.unitMask & 0xff;
}, 'int', ['uint'], 'mscdecl');

const statReplacement = new NativeCallback(pointer => {
  const index = unitIndex(pointer);
  event('stat:' + hex8(index));
  return (index === current.sourceNumber
      ? current.sourceStat : current.targetStat) >>> 0;
}, 'uint', ['pointer'], 'thiscall');

function markerSide(record) {
  return actionIndex(record) === current.sourceActionIndex ? 'source' : 'target';
}

const markerPresentCallback = new NativeCallback((record, marker) => {
  const side = markerSide(record);
  marker &= 0xff;
  event('present:' + side + ':' + hex8(marker));
  if (marker === 0x38) return current.marker38 ? 1 : 0;
  if (marker === 0x27) return side === 'source' ? current.marker27 : 0;
  if (marker === 0x35) return side === 'target' ? current.marker35 : 0;
  return side === 'target' ? current.marker37 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const markerValueCallback = new NativeCallback((record, marker) => {
  const side = markerSide(record);
  marker &= 0xff;
  event('value:' + side + ':' + hex8(marker));
  if (marker === 0x27) return current.value27 & 0xff;
  if (marker === 0x35) return current.value35 & 0xff;
  return current.value37 & 0xff;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const classReplacement = new NativeCallback(pointer => {
  if (u32(pointer) === current.unitRecord) {
    event('class:direct');
    return current.sourceClass & 0xff;
  }
  const index = unitIndex(pointer);
  event('class:' + hex8(index));
  return (index === current.sourceNumber
      ? current.sourceClass : current.targetClass) & 0xff;
}, 'int', ['pointer'], 'thiscall');

const scoreReplacement = new NativeCallback((acting, swapped, enemy, action) => {
  event('score:' + hex8(u32(acting) === current.unitRecord ? 1 : 0) +
        ':' + hex8(u32(enemy) === current.enemyRecord ? 1 : 0) +
        ':' + hex8(swapped >>> 0) + ':' + hex8(action & 0xff));
  return current.scoreResult >>> 0;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');

const randomReplacement = new NativeCallback(threshold => {
  event('random:' + hex8(threshold));
  return current.randomResult & 0xff;
}, 'int', ['uint'], 'mscdecl');

const replacements = [
  [0x41c2b0, friendlyReplacement],
  [0x45f670, actionIndexReplacement],
  [0x4066e0, makeThiscallReplacement(maskCallback, false, 1)],
  [0x43f631, statReplacement],
  [0x407a09, makeThiscallReplacement(markerPresentCallback, true, 1)],
  [0x407af2, makeThiscallReplacement(markerValueCallback, true, 1)],
  [0x43b470, classReplacement],
  [0x43b73f, makeThiscallReplacement(scoreReplacement, true, 3)],
  [0x47fb32, randomReplacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const gateFunction = new NativeFunction(
    address(0x44005d), 'uint', ['pointer'], 'thiscall');
const relationFunction = new NativeFunction(
    address(0x43b50d), 'uint', ['pointer', 'int', 'pointer', 'uint'], 'thiscall');
const wrapperFunction = new NativeFunction(
    address(0x43b4b0), 'uint', ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(gateFunction, relationFunction, wrapperFunction);

function snapshot(vector) {
  current = vector;
  events = '';
  const acting = Memory.alloc(0x24);
  const enemy = Memory.alloc(0x24);
  acting.writeByteArray(Array(0x24).fill(0));
  enemy.writeByteArray(Array(0x24).fill(0));
  acting.add(4).writeU8(vector.sourceIndex & 0xff);
  enemy.add(4).writeU8(vector.enemyIndex & 0xff);
  current.unitRecord = u32(acting);
  current.enemyRecord = u32(enemy);
  const effectiveSwapped = vector.operation === 'relation' ? vector.swapped : 0;
  current.sourceNumber = effectiveSwapped ? vector.enemyIndex : vector.sourceIndex;
  current.targetNumber = effectiveSwapped ? vector.sourceIndex : vector.enemyIndex;
  let result = 0;
  if (vector.operation === 'gate') {
    result = gateFunction(acting) >>> 0;
  } else if (vector.operation === 'relation') {
    result = relationFunction(
        acting, vector.swapped, enemy, vector.action) >>> 0;
  } else if (vector.operation === 'wrapper') {
    result = wrapperFunction(
        acting, enemy, vector.mode, vector.action) >>> 0;
  } else {
    throw new Error('unknown operation: ' + vector.operation);
  }
  return 'name=' + vector.name + ' result=' + hex8(result) + ' events=' + events;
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
          'operation': row['operation'],
          'expected': int(row['expected'], 16),
          'mode': int(row['mode'], 16),
          'randomResult': int(row['random_result'], 16),
          'swapped': int(row['swapped'], 16),
          'action': int(row['action'], 16),
          'sourceIndex': int(row['source_index'], 16),
          'enemyIndex': int(row['enemy_index'], 16),
          'sourceActionIndex': int(row['source_action_index'], 16),
          'targetActionIndex': int(row['target_action_index'], 16),
          'sourceClass': int(row['source_class'], 16),
          'targetClass': int(row['target_class'], 16),
          'unitMask': int(row['unit_mask'], 16),
          'sourceStat': int(row['source_stat'], 16),
          'targetStat': int(row['target_stat'], 16),
          'marker38': int(row['marker38'], 16),
          'marker27': int(row['marker27'], 16),
          'value27': int(row['value27'], 16),
          'marker35': int(row['marker35'], 16),
          'value35': int(row['value35'], 16),
          'marker37': int(row['marker37'], 16),
          'value37': int(row['value37'], 16),
          'scoreResult': int(row['score_result'], 16),
      })
  if not rows:
    raise ValueError('action-probability vector file is empty')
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
      errors.append(message.get('stack') or message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('action-probability worker produced no snapshot')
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
    cxx_rows = [line for line in cxx_rows if line.startswith('name=' + args.case + ' ')]
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index))
        print('C++:    ' + expected)
        print('native: ' + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) + ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-probability',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x0044005D', '0x0043B50D', '0x0043B4B0'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-probability snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
