#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_stats.tsv'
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

const scoreCallback = new NativeCallback((record, classCode) => {
  classCode &= 0xff;
  if (current.expectedRecord !== 0xffffffff) {
    const index = (((record.toUInt32() - 0x4a1b68) >>> 0) / 0x48);
    event('record:' + hex8(index));
    if (index !== current.expectedRecord) return 0xdeadbeef;
  }
  event('score:' + hex8(classCode));
  return current.score >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(scoreCallback);
Interceptor.replace(address(0x407c0e),
    makeThiscallReplacement(scoreCallback, true, 1));

const actionFunctions = [
  new NativeFunction(address(0x407126), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x407157), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x407188), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x4071b9), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x4071ea), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x43f4fe), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x43f595), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x43f5e3), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x43f631), 'uint', ['pointer'], 'thiscall'),
  new NativeFunction(address(0x43f67f), 'uint', ['pointer'], 'thiscall'),
];
keepAlive.push(...actionFunctions);

function makeRecord(record, vector) {
  record.writeByteArray(Array(0x48).fill(0));
  record.add(0x15).writeU8(vector.field15 & 0xff);
  record.add(0x16).writeU8(vector.field16 & 0xff);
  record.add(0x17).writeU8(vector.field17 & 0xff);
  record.add(0x18).writeU8(vector.field18 & 0xff);
  record.add(0x19).writeU8(vector.field19 & 0xff);
}

const rows = vectors.map((vector, index) => {
  current = vector;
  events = '';
  let result = 0;
  if (vector.operation.startsWith('action_')) {
    const classCode = Number(vector.operation.slice(7));
    const record = Memory.alloc(0x48);
    makeRecord(record, vector);
    result = actionFunctions[classCode](record) >>> 0;
  } else if (vector.operation.startsWith('unit_')) {
    const classCode = Number(vector.operation.slice(5));
    const canonical = address(0x4a1b68)
        .add(vector.actionIndex * 0x48);
    const backup = canonical.readByteArray(0x48);
    try {
      makeRecord(canonical, vector);
      const unit = Memory.alloc(0x24);
      unit.writeByteArray(Array(0x24).fill(0));
      unit.add(0).writeU32(vector.actionIndex >>> 0);
      unit.add(0x18).writeU8(vector.quality & 0xff);
      unit.add(0x19).writeU8(vector.quality & 0xff);
      unit.add(0x1a).writeU8(vector.quality & 0xff);
      unit.add(0x1b).writeU8(vector.quality & 0xff);
      unit.add(0x1c).writeU8(vector.quality & 0xff);
      result = actionFunctions[classCode + 5](unit) >>> 0;
    } finally {
      canonical.writeByteArray(backup);
    }
  } else {
    throw new Error('unknown action-stat operation: ' + vector.operation);
  }
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' events=' + events;
});

send({rows, done: true});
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
          'score': int(row['score'], 16),
          'field15': int(row['field15'], 16),
          'field16': int(row['field16'], 16),
          'field17': int(row['field17'], 16),
          'field18': int(row['field18'], 16),
          'field19': int(row['field19'], 16),
          'actionIndex': int(row['action_index'], 16),
          'quality': int(row['quality'], 16),
          'expectedRecord': (int(row['action_index'], 16)
                             if row['operation'].startswith('unit_')
                             else 0xffffffff),
      })
  if not rows:
    raise ValueError('action-stat vector file is empty')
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
      raise RuntimeError('action-stat worker produced no snapshot')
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
      'suite': 'action-stats',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [
          '0x00407126', '0x00407157', '0x00407188', '0x004071B9',
          '0x004071EA', '0x0043F4FE', '0x0043F595', '0x0043F5E3',
          '0x0043F631', '0x0043F67F',
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' action-stat snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
