#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_candidate_bonus.tsv'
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

function actionIndex(record) {
  return Math.floor((u32(record) - 0x4a1b68) / 0x48) >>> 0;
}

function candidateSlot(candidate) {
  return current.candidates.filter(value => value !== 0xff).indexOf(candidate);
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
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const eligibilityReplacement = new NativeCallback((source, candidate, action) => {
  const result = current.eligibleCandidates.includes(candidate & 0xff) ? 1 : 0;
  event('eligible:' + hex8(source) + ':' + hex8(candidate) + ':' +
        hex8(action) + ':' + hex8(result));
  return result;
}, 'int', ['uint', 'uint', 'uint'], 'mscdecl');

const unitActionResult = new NativeCallback(pointer => {
  const candidate = unitIndex(pointer) & 0xff;
  event('unit-action:' + hex8(candidate));
  return current.candidateActionIndices[candidateSlot(candidate)] >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const scoreResult = new NativeCallback((source, actionRecord, probability, reduce) => {
  const sourceRecord = (0x4b2c50 + current.sourceIndex * 0x24) >>> 0;
  event('score:' + hex8(u32(source) === sourceRecord ? 1 : 0) + ':' +
        hex8(actionIndex(actionRecord)) + ':' + hex8(probability) + ':' +
        hex8(reduce));
  return current.combatScore >>> 0;
}, 'uint', ['pointer', 'pointer', 'int', 'int'], 'mscdecl');

const capacityResult = new NativeCallback(pointer => {
  const candidate = unitIndex(pointer) & 0xff;
  event('capacity:' + hex8(candidate));
  return current.candidateCapacities[candidateSlot(candidate)] >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const limitResult = new NativeCallback(record => {
  event('limit:' + hex8(actionIndex(record)));
  return current.actionLimit >>> 0;
}, 'uint', ['pointer'], 'thiscall');

const sourceTargetResult = new NativeCallback(pointer => {
  const sourceRecord = (0x4b2c50 + current.sourceIndex * 0x24) >>> 0;
  event('source-target:' + hex8(u32(pointer) === sourceRecord ? 1 : 0));
  return current.sourceTargetIndex & 0xff;
}, 'int', ['pointer'], 'thiscall');

const field18Result = new NativeCallback(pointer => {
  const candidate = unitIndex(pointer) & 0xff;
  event('field18:' + hex8(candidate));
  return current.field18[candidateSlot(candidate)] & 0xff;
}, 'int', ['pointer'], 'thiscall');

const field19Result = new NativeCallback(pointer => {
  const candidate = unitIndex(pointer) & 0xff;
  event('field19:' + hex8(candidate));
  return current.field19[candidateSlot(candidate)] & 0xff;
}, 'int', ['pointer'], 'thiscall');

const field1eResult = new NativeCallback(pointer => {
  const candidate = unitIndex(pointer) & 0xff;
  event('field1e:' + hex8(candidate));
  return current.field1e[candidateSlot(candidate)] & 0xff;
}, 'int', ['pointer'], 'thiscall');

const replacements = [
  [0x4390ef, eligibilityReplacement],
  [0x45f670, unitActionResult],
  [0x43bc4b, makeThiscallReplacement(scoreResult, 3)],
  [0x472c90, capacityResult],
  [0x40721b, limitResult],
  [0x41c310, sourceTargetResult],
  [0x41df90, field18Result],
  [0x41dfb0, field19Result],
  [0x41e030, field1eResult]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const candidateBonus = new NativeFunction(
    address(0x438d96), 'int',
    ['pointer', 'int', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(candidateBonus);

function snapshot(vector) {
  current = vector;
  events = '';
  const buffer = Memory.alloc(64);
  const bytes = vector.candidates.slice();
  while (bytes.length < 64) bytes.push(0xff);
  buffer.writeByteArray(bytes);
  const result = candidateBonus(
      buffer, vector.baseScore, vector.mode,
      vector.sourceIndex, vector.action) >>> 0;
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


def parse_number(text):
  return int(text, 16)


def parse_signed(text):
  value = parse_number(text)
  return value - 0x100000000 if value & 0x80000000 else value


def parse_numbers(text):
  return [] if not text else [parse_number(item) for item in text.split(',')]


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'expected': parse_number(row['expected']),
          'candidates': parse_numbers(row['candidates']),
          'baseScore': parse_signed(row['base_score']),
          'mode': parse_number(row['mode']),
          'sourceIndex': parse_number(row['source_index']),
          'action': parse_number(row['action']),
          'eligibleCandidates': parse_numbers(row['eligible_candidates']),
          'candidateActionIndices': parse_numbers(
              row['candidate_action_indices']),
          'candidateCapacities': parse_numbers(row['candidate_capacities']),
          'sourceTargetIndex': parse_number(row['source_target_index']),
          'combatScore': parse_number(row['combat_score']),
          'actionLimit': parse_number(row['action_limit']),
          'field18': parse_numbers(row['field18']),
          'field19': parse_numbers(row['field19']),
          'field1e': parse_numbers(row['field1e']),
      })
  if not rows:
    raise ValueError('action-candidate-bonus vector file is empty')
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
  pid = device.spawn(
      [str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('action-candidate-bonus worker produced no snapshot')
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
  working_directory = (
      args.working_directory or executable.parent).resolve()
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
      'suite': 'action-candidate-bonus',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00438D96'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-candidate-bonus snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
