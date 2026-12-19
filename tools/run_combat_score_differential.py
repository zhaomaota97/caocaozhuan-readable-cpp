#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'combat_score.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(() => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2).readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + '/'; }
function u32(value) { return typeof value === 'number' ? value >>> 0 : value.toUInt32(); }
function makeThiscallReplacement(callback, passThis, externalArguments) {
  if (externalArguments < 0 || externalArguments > 3) throw new Error('unsupported arity');
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) code.push(0xff, 0x75, 8 + index * 4);
  if (passThis) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const cleanup = (externalArguments + (passThis ? 1 : 0)) * 4;
  if (cleanup !== 0) code.push(0x83, 0xc4, cleanup);
  code.push(0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0) stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const actionIndexReplacement = new NativeCallback(record => {
  event('action-index:' + hex8(u32(record) === current.targetRecord ? 1 : 0));
  return current.targetActionIndex >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const lookupReplacement = new NativeCallback(actionIndex => {
  event('lookup:' + hex8(actionIndex));
  return current.targetUnitIndex >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const chanceReplacement = new NativeCallback(pointer => {
  const source = u32(pointer) === current.sourceRecord;
  event('chance:' + (source ? 'source' : 'target'));
  return (source ? current.sourceChance : current.targetChance) & 0xff;
}, 'int', ['pointer'], 'thiscall');

const classReplacement = new NativeCallback(pointer => {
  const source = u32(pointer) === current.sourceRecord;
  event('class:' + (source ? 'source' : 'target'));
  return (source ? current.sourceClass : current.targetClass) & 0xff;
}, 'int', ['pointer'], 'thiscall');

const attackReplacement = new NativeCallback(pointer => {
  event('attack:' + hex8(u32(pointer) === current.sourceRecord ? 1 : 0));
  return current.sourceAttack >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const defenseReplacement = new NativeCallback(pointer => {
  event('defense:' + hex8(u32(pointer) === current.targetUnit ? 1 : 0));
  return current.targetDefense >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const recordByteReplacement = new NativeCallback(pointer => {
  event('record-byte:' + hex8(u32(pointer) === current.sourceRecord ? 1 : 0));
  return current.sourceRecordByte >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const probabilityReplacement = new NativeCallback((source, target, mode, action) => {
  event('probability:' + hex8(u32(source) === current.sourceRecord ? 1 : 0) + ':' +
        hex8(u32(target) === current.targetUnit ? 1 : 0) + ':' +
        hex8(mode & 0xff) + ':' + hex8(action & 0xff));
  return current.probabilityResult >>> 0;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint'], 'mscdecl');

const markerPresentReplacement = new NativeCallback((record, marker) => {
  marker &= 0xff;
  const side = marker === 0x2d ? 'source' : 'target';
  event('present:' + side + ':' + hex8(marker));
  if (marker === 0x3d) return current.marker3d;
  return current.marker2d;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const markerValueReplacement = new NativeCallback((record, marker) => {
  marker &= 0xff;
  const side = marker === 0x2d ? 'source' : 'target';
  event('value:' + side + ':' + hex8(marker));
  return (marker === 0x3d ? current.value3d : current.value2d) & 0xff;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const unitActionReplacement = new NativeCallback(pointer => {
  event('unit-action:' + hex8(u32(pointer) === current.targetUnit ? 1 : 0));
  return current.targetUnitActionIndex >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const capacityReplacement = new NativeCallback(pointer => {
  event('capacity:' + hex8(u32(pointer) === current.targetUnit ? 1 : 0));
  return current.capacity >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const randomReplacement = new NativeCallback(limit => {
  event('random:' + hex8(limit));
  return current.randomResult >>> 0;
}, 'uint', ['uint'], 'mscdecl');

const replacements = [
  [0x40be7d, actionIndexReplacement],
  [0x43e4d6, lookupReplacement],
  [0x43f84d, makeThiscallReplacement(chanceReplacement, true, 0)],
  [0x43b470, makeThiscallReplacement(classReplacement, true, 0)],
  [0x43f4fe, makeThiscallReplacement(attackReplacement, true, 0)],
  [0x43f595, makeThiscallReplacement(defenseReplacement, true, 0)],
  [0x43e3f0, makeThiscallReplacement(recordByteReplacement, true, 0)],
  [0x43b4b0, makeThiscallReplacement(probabilityReplacement, true, 3)],
  [0x407a09, makeThiscallReplacement(markerPresentReplacement, true, 1)],
  [0x407af2, makeThiscallReplacement(markerValueReplacement, true, 1)],
  [0x45f670, makeThiscallReplacement(unitActionReplacement, true, 0)],
  [0x472c90, makeThiscallReplacement(capacityReplacement, true, 0)],
  [0x47fb13, randomReplacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const scoreFunction = new NativeFunction(
    address(0x43bc4b), 'uint', ['pointer', 'pointer', 'int', 'int'], 'thiscall');
keepAlive.push(scoreFunction);

function snapshot(vector) {
  current = vector;
  events = '';
  const source = Memory.alloc(0x48);
  const target = Memory.alloc(0x48);
  source.writeByteArray(Array(0x48).fill(0));
  target.writeByteArray(Array(0x48).fill(0));
  current.sourceRecord = u32(source);
  current.targetRecord = u32(target);
  current.targetUnit = (0x4b2c50 + (vector.targetUnitIndex & 0xff) * 0x24) >>> 0;
  current.targetActionRecord = (0x4a1b68 + vector.targetUnitActionIndex * 0x48) >>> 0;
  const result = scoreFunction(
      source, target, vector.probabilityEnabled, vector.reduceScore) >>> 0;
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
          'name': row['case'], 'expected': int(row['expected'], 16),
          'targetActionIndex': int(row['target_action_index'], 16),
          'targetUnitIndex': int(row['target_unit_index'], 16),
          'probabilityEnabled': int(row['probability_enabled'], 16),
          'reduceScore': int(row['reduce_score'], 16),
          'probabilityResult': int(row['probability_result'], 16),
          'sourceChance': int(row['source_chance'], 16),
          'targetChance': int(row['target_chance'], 16),
          'sourceClass': int(row['source_class'], 16),
          'targetClass': int(row['target_class'], 16),
          'sourceAttack': int(row['source_attack'], 16),
          'targetDefense': int(row['target_defense'], 16),
          'sourceRecordByte': int(row['source_record_byte'], 16),
          'targetUnitActionIndex': int(row['target_unit_action_index'], 16),
          'marker3d': int(row['marker3d'], 16),
          'value3d': int(row['value3d'], 16),
          'marker2d': int(row['marker2d'], 16),
          'value2d': int(row['value2d'], 16),
          'randomResult': int(row['random_result'], 16),
          'capacity': int(row['capacity'], 16),
      })
  if not rows: raise ValueError('combat-score vector file is empty')
  return rows

def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe': return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')

def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
  finished = threading.Event()
  payloads, errors = [], []
  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload: errors.append(payload['error'])
      elif payload.get('done'): payloads.append(payload)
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
    if not finished.wait(30): raise RuntimeError('combat-score worker produced no snapshot')
    if errors: raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    try: device.kill(pid)
    except frida.ProcessNotFoundError: pass
    if session is not None: session.detach()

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
    vectors = [v for v in vectors if v['name'] == args.case]
    if not vectors: raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run([str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if args.case: cxx_rows = [line for line in cxx_rows if line.startswith('name=' + args.case + ' ')]
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print('mismatch at vector ' + str(index)); print('C++:    ' + expected); print('native: ' + actual); break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) + ' native=' + str(len(native_rows)))
    return 1
  output_digest = hashlib.sha256(('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {'schemaVersion': 1, 'suite': 'combat-score', 'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest, 'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors), 'outputSha256': output_digest,
      'functions': ['0x0043BC4B']}
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' combat-score snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
