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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_predicates.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let recordBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function crc32(source, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= source.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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

const lookupRecord = new NativeCallback((_object, actionIndex) => {
  trace += 'lookup=' + hex32(actionIndex) + ';';
  return recordBase;
}, 'pointer', ['pointer', 'int'], 'thiscall');
const statePredicate = new NativeCallback(predicateObject => {
  trace += 'predicate=' + hex32(predicateObject.toUInt32()) + ';';
  return current.predicate >>> 0;
}, 'int', ['pointer'], 'thiscall');
keepAlive.push(lookupRecord, statePredicate);
muteNativeAudioImports();
Interceptor.replace(address(0x463f9c), lookupRecord);
Interceptor.replace(address(0x40c72a), statePredicate);

const compareValues = new NativeFunction(
    address(0x4653a9), 'int', ['pointer', 'int', 'int', 'int'], 'thiscall');
const isSelectable = new NativeFunction(
    address(0x467146), 'int', ['pointer', 'int'], 'thiscall');
keepAlive.push(compareValues, isSelectable);

const equipment = address(0x4af4c0);
const equipmentSize = 0x44 * 0x46;
Memory.protect(equipment, equipmentSize, 'rw-');

function snapshot(vector) {
  current = vector;
  trace = '';
  equipment.writeByteArray(new Uint8Array(equipmentSize));
  const setRecord = (index, fieldE, fieldF) => {
    const offset = (index >>> 0) * 0x46;
    equipment.add(offset + 0x0e).writeU8(fieldE & 0xff);
    equipment.add(offset + 0x0f).writeU8(fieldF & 0xff);
  };
  setRecord(vector.left, vector.field_0e_left, vector.field_0f_left);
  setRecord(vector.right, vector.field_0e_right, vector.field_0f_right);

  recordBase = Memory.alloc(8);
  recordBase.writeByteArray(new Uint8Array(8));
  recordBase.writeU8(vector.record_byte & 0xff);
  recordBase.add(4).writeU32(vector.record_dword4 >>> 0);

  let result = 0;
  if (vector.operation === 0x4653a9) {
    result = compareValues(ptr(0), vector.left | 0, vector.right | 0,
                           vector.mode | 0);
  } else if (vector.operation === 0x467146) {
    result = isSelectable(ptr(0), vector.action_index | 0);
  } else {
    throw new Error('unknown predicate operation');
  }
  return 'name=' + vector.case + ' ret=' + hex32(result) + ' trace=' + trace +
      ' record=' + hex32(crc32(recordBase, 8)) +
      ' equipment=' + hex32(crc32(equipment, equipmentSize));
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''

FIELDS = ('operation', 'left', 'right', 'mode', 'record_byte',
          'record_dword4', 'field_0e_left', 'field_0e_right',
          'field_0f_left', 'field_0f_right', 'predicate', 'action_index')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{'case': row['case'], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('stacktrace') or
                    repr(message))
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
    if not finished.wait(45):
      raise RuntimeError('predicate worker produced no snapshot')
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
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print(f'mismatch at row {index}: C++={actual!r} native={expected!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'action-dialog-predicates',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004653A9', '0x00467146'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} action dialog predicate snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
