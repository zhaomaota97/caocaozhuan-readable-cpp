#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_records.tsv'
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

const recordByteCallback = new NativeCallback(record => {
  const address = record.toUInt32();
  const index = ((address - 0x4a1b68) >>> 0) / 0x48;
  event('record:' + hex8(index));
  return current.actionByte & 0xff;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(recordByteCallback);
Interceptor.replace(address(0x4065d0), recordByteCallback);

const unitFieldCallback = new NativeCallback(record => {
  const address = record.toUInt32();
  const index = ((address - 0x4b2c50) >>> 0) / 0x24;
  event('unit:' + hex8(index));
  if (index === current.matchIndex) return current.value >>> 0;
  return (0x5a5a0000 | (index & 0xff)) >>> 0;
}, 'uint', ['pointer'], 'thiscall');
keepAlive.push(unitFieldCallback);
Interceptor.replace(address(0x45f670), unitFieldCallback);

function conditionEntryIndex(entry) {
  return (((entry.toUInt32() - 0x4a1140) >>> 0) / 0x19);
}

const entryByte11Callback = new NativeCallback(entry => {
  event('byte11:' + hex8(conditionEntryIndex(entry)));
  return current.entryByte11 & 0xff;
}, 'int', ['pointer'], 'thiscall');
const entryByte14Callback = new NativeCallback(entry => {
  event('byte14:' + hex8(conditionEntryIndex(entry)));
  return current.entryByte14 & 0xff;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(entryByte11Callback, entryByte14Callback);
Interceptor.replace(address(0x409540), entryByte11Callback);
Interceptor.replace(address(0x409520), entryByte14Callback);

const recordTripleCallback = new NativeCallback(index => {
  index &= 0xff;
  let value = current.record2;
  if (index === 0) value = current.record0;
  if (index === 1) value = current.record1;
  value &= 0xff;
  event('triple:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['uint'], 'mscdecl');
const effectCountCallback = new NativeCallback(index => {
  index &= 0xff;
  event('effect:' + hex8(index));
  return current.effectCount & 0xff;
}, 'int', ['uint'], 'mscdecl');
const scaledValueCallback = new NativeCallback((entry, count) => {
  count &= 0xff;
  event('scaled:' + hex8(conditionEntryIndex(entry)) + ':' + hex8(count));
  return current.scaledValue & 0xff;
}, 'int', ['pointer', 'uint'], 'mscdecl');
const earlyFlagCallback = new NativeCallback(entry => {
  event('early:' + hex8(conditionEntryIndex(entry)));
  return current.earlyFlag & 0xff;
}, 'uint', ['pointer'], 'thiscall');
const field15Callback = new NativeCallback(entry => {
  event('field15:' + hex8(conditionEntryIndex(entry)));
  return current.finalValue & 0xff;
}, 'int', ['pointer'], 'thiscall');
const field16Callback = new NativeCallback(entry => {
  event('field16:' + hex8(conditionEntryIndex(entry)));
  return current.branchValue & 0xff;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(recordTripleCallback, effectCountCallback,
    scaledValueCallback, earlyFlagCallback, field15Callback,
    field16Callback);
const recordTripleReplacement =
    makeThiscallReplacement(recordTripleCallback, false, 1);
const effectCountReplacement =
    makeThiscallReplacement(effectCountCallback, false, 1);
const scaledValueReplacement =
    makeThiscallReplacement(scaledValueCallback, true, 1);
Interceptor.replace(address(0x4065f0), recordTripleReplacement);
Interceptor.replace(address(0x4095e0), effectCountReplacement);
Interceptor.replace(address(0x40c674), scaledValueReplacement);
Interceptor.replace(address(0x40c76e), earlyFlagCallback);
Interceptor.replace(address(0x41dd70), field15Callback);
Interceptor.replace(address(0x41ddb0), field16Callback);

const recordByteFunction = new NativeFunction(
    address(0x43e3f0), 'uint', ['pointer'], 'thiscall');
const unitLookupFunction = new NativeFunction(
    address(0x43e4d6), 'uint', ['uint'], 'mscdecl');
const conditionClassFunction = new NativeFunction(
    address(0x40681a), 'uint', ['uint'], 'mscdecl');
const branchClassFunction = new NativeFunction(
    address(0x40678e), 'uint', ['uint'], 'mscdecl');
const recordScoreFunction = new NativeFunction(
    address(0x407c0e), 'uint', ['pointer', 'uint'], 'thiscall');
const score500Function = new NativeFunction(
    address(0x40721b), 'uint', ['pointer'], 'thiscall');
const score250Function = new NativeFunction(
    address(0x40724a), 'uint', ['pointer'], 'thiscall');
keepAlive.push(recordByteFunction, unitLookupFunction,
    conditionClassFunction, branchClassFunction, recordScoreFunction,
    score500Function, score250Function);

const selection = Memory.alloc(4);
const results = new Array(vectors.length);
const savedEvents = new Array(vectors.length);

function makeRecord(vector) {
  const record = Memory.alloc(0x48);
  record.writeByteArray(Array(0x48).fill(0));
  record.add(0x2e).writeU8(vector.record0 & 0xff);
  record.add(0x2f).writeU8(vector.record1 & 0xff);
  record.add(0x30).writeU8(vector.record2 & 0xff);
  record.add(0x1c).writeU32(vector.recordBase >>> 0);
  record.add(0x20).writeU8(vector.objectByte20 & 0xff);
  return record;
}

for (let index = 0; index < vectors.length; index++) {
  const vector = vectors[index];
  if (vector.operation === 'score_500' ||
      vector.operation === 'score_250') continue;
  current = vector;
  events = '';
  let result = 0;
  if (vector.operation === 'record_byte') {
    selection.writeU32(vector.selection);
    result = recordByteFunction(selection) & 0xff;
  } else if (vector.operation === 'unit_lookup') {
    result = unitLookupFunction(vector.value) >>> 0;
  } else if (vector.operation === 'condition_class') {
    result = conditionClassFunction(vector.entryIndex) >>> 0;
  } else if (vector.operation === 'branch_class') {
    result = branchClassFunction(vector.entryIndex) >>> 0;
  } else if (vector.operation === 'score') {
    const record = makeRecord(vector);
    result = recordScoreFunction(record, vector.classCode) >>> 0;
  } else {
    throw new Error('unknown action-record operation: ' + vector.operation);
  }
  results[index] = hex8(result);
  savedEvents[index] = events;
}

const replacementScoreCallback = new NativeCallback(classCode => {
  classCode &= 0xff;
  event('score:' + hex8(classCode));
  return current.score >>> 0;
}, 'uint', ['uint'], 'mscdecl');
keepAlive.push(replacementScoreCallback);
const replacementScoreStub =
    makeThiscallReplacement(replacementScoreCallback, false, 1);
Interceptor.replace(address(0x407c0e), replacementScoreStub);

for (let index = 0; index < vectors.length; index++) {
  const vector = vectors[index];
  if (vector.operation !== 'score_500' &&
      vector.operation !== 'score_250') continue;
  current = vector;
  events = '';
  const record = makeRecord(vector);
  const result = vector.operation === 'score_500'
      ? score500Function(record)
      : score250Function(record);
  results[index] = hex8(result >>> 0);
  savedEvents[index] = events;
}

const rows = vectors.map((vector, index) =>
    'name=' + vector.name + ' result=' + results[index] +
    ' events=' + savedEvents[index]);

send({rows, done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def parse_number(text):
  return int(text, 16)


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'operation': row['operation'],
          'selection': parse_number(row['selection']),
          'actionByte': parse_number(row['action_byte']),
          'value': parse_number(row['value']),
          'matchIndex': parse_number(row['match_index']),
          'expected': parse_number(row['expected']),
          'entryIndex': parse_number(row['entry_index']),
          'entryByte11': parse_number(row['entry_byte11']),
          'entryByte14': parse_number(row['entry_byte14']),
          'classCode': parse_number(row['class_code']),
          'record0': parse_number(row['record0']),
          'record1': parse_number(row['record1']),
          'record2': parse_number(row['record2']),
          'effectCount': parse_number(row['effect_count']),
          'scaledValue': parse_number(row['scaled_value']),
          'earlyFlag': parse_number(row['early_flag']),
          'branchValue': parse_number(row['branch_value']),
          'finalValue': parse_number(row['final_value']),
          'recordBase': parse_number(row['record_base']),
          'objectByte20': parse_number(row['object_byte20']),
          'score': parse_number(row['score']),
      })
  if not rows:
    raise ValueError('action-record vector file is empty')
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
      raise RuntimeError('action-record worker produced no snapshot')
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
      'suite': 'action-records',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [
          '0x0043E3F0', '0x0043E4D6', '0x0040681A', '0x0040678E',
          '0x00407C0E', '0x0040721B', '0x0040724A',
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-record snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
