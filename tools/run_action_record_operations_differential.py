#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function hex2(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function event(text) { events += text; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(() => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(() => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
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

function makeReplacement(callback, externalArguments, passEcx, calleeCleans) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  if (passEcx) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + (passEcx ? 1 : 0)) * 4, 0xc9);
  if (calleeCleans && externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (calleeCleans && externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const classTableEntry = new NativeCallback((row) => {
  event('table:');
  return current.classTableByte & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const scoreEntry = new NativeCallback((record, classCode) => {
  event('score:' + (classCode & 0xff) + ':');
  return current.score7 & 0xff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const sumEntry = new NativeCallback((first, second, limit) => {
  event('sum:' + (first & 0xff) + ':' + (second & 0xff) + ':' +
        (limit & 0xff) + ':');
  return current.sumResult >>> 0;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');

const limitEntry = new NativeCallback((record) => {
  event('limit:');
  return current.score250 >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const limit500Entry = new NativeCallback((record) => {
  event('limit500:');
  return current.score500 >>> 0;
}, 'uint', ['pointer'], 'mscdecl');

const maskEntry = new NativeCallback((object, mask) => {
  event('mask:' + (mask >>> 0) + ':');
  return current.maskResult >>> 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const subtractEntry = new NativeCallback((first, second) => {
  event('sub:' + (first & 0xff) + ':' + (second & 0xff) + ':');
  return current.subtractResult >>> 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');

const replacements = [
  [0x40b8b0, makeReplacement(classTableEntry, 0, true, false)],
  [0x407c0e, makeReplacement(scoreEntry, 1, true, true)],
  [0x47fab5, makeReplacement(sumEntry, 3, false, false)],
  [0x40724a, makeReplacement(limitEntry, 0, true, false)],
  [0x40721b, makeReplacement(limit500Entry, 0, true, false)],
  [0x4066e0, makeReplacement(maskEntry, 1, true, true)],
  [0x47fad0, makeReplacement(subtractEntry, 2, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

Interceptor.attach(address(0x40727b), {
  onEnter() {
    if (current.operation === 'adjusted') event('recordScore:');
  }
});

const score = new NativeFunction(address(0x40727b), 'uint', ['pointer'], 'thiscall');
const cap500 = new NativeFunction(address(0x43f6cd), 'void', ['pointer', 'uint'], 'thiscall');
const cap = new NativeFunction(address(0x43f70e), 'void', ['pointer', 'uint'], 'thiscall');
const adjusted = new NativeFunction(address(0x43f74f), 'uint', ['pointer'], 'thiscall');
keepAlive.push(score, cap500, cap, adjusted);

function makeObject(vector) {
  const object = Memory.alloc(64);
  const bytes = [];
  for (let index = 0; index < 64; index++) bytes.push((index * 37 + 11) & 0xff);
  object.writeByteArray(bytes);
  object.writeU32(vector.actionIndex >>> 0);
  object.add(0x1d).writeU8(vector.objectState & 0xff);
  return object;
}

function snapshot(vector) {
  current = Object.assign({}, vector);
  const object = makeObject(current);
  events = '';
  let result = 0;
  if (current.operation === 'score')
    result = score(object) & 0xff;
  else if (current.operation === 'cap500')
    cap500(object, current.limit >>> 0);
  else if (current.operation === 'cap')
    cap(object, current.limit >>> 0);
  else if (current.operation === 'adjusted')
    result = adjusted(object) & 0xff;

  const bytes = new Uint8Array(object.readByteArray(64));
  let objectHex = '';
  for (const byte of bytes) objectHex += hex2(byte);
  return 'name=' + current.name + ' result=' + hex8(result) +
      ' object=' + objectHex + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def vector(name, operation, action_index=3, class_table_byte=0,
           score7=0, sum_result=0, score250=0, limit=0,
           mask_result=0, object_state=0, subtract_result=0, score500=0):
  return {
      'name': name,
      'operation': operation,
      'actionIndex': action_index,
      'classTableByte': class_table_byte,
      'score7': score7,
      'sumResult': sum_result,
      'score250': score250,
      'limit': limit,
      'maskResult': mask_result,
      'objectState': object_state,
      'subtractResult': subtract_result,
      'score500': score500,
  }


def vectors():
  return [
      vector('score-zero', 'score'),
      vector('score-normal', 'score', class_table_byte=10,
             score7=20, sum_result=30),
      vector('score-clamp', 'score', class_table_byte=200,
             score7=100, sum_result=255),
      vector('cap-caller', 'cap', action_index=4,
             score250=200, limit=100),
      vector('cap-record', 'cap', action_index=4,
             score250=50, limit=100),
      vector('cap-equal', 'cap', action_index=4,
             score250=255, limit=255),
      vector('cap500-caller', 'cap500', action_index=4,
             score500=600, limit=500),
      vector('cap500-record', 'cap500', action_index=4,
             score500=400, limit=500),
      vector('cap500-equal', 'cap500', action_index=4,
             score500=500, limit=500),
      vector('adjusted-mask', 'adjusted', action_index=5,
             class_table_byte=10, score7=20, sum_result=20,
             mask_result=2, subtract_result=19),
      vector('adjusted-state0', 'adjusted', action_index=5,
             class_table_byte=10, score7=20, sum_result=20,
             object_state=0, subtract_result=19),
      vector('adjusted-state2', 'adjusted', action_index=5,
             class_table_byte=10, score7=20, sum_result=20,
             object_state=2, subtract_result=19),
      vector('adjusted-state3', 'adjusted', action_index=5,
             class_table_byte=10, score7=20, sum_result=20,
             object_state=3, subtract_result=19),
      vector('adjusted-state4', 'adjusted', action_index=5,
             class_table_byte=10, score7=20, sum_result=23,
             object_state=4, subtract_result=19),
      vector('adjusted-stateff', 'adjusted', action_index=5,
             class_table_byte=255, score7=255, sum_result=255,
             object_state=255),
      vector('score-high-class', 'score', action_index=7,
             class_table_byte=255, score7=255, sum_result=255),
      vector('adjusted-flag-sequential', 'adjusted', action_index=8,
             class_table_byte=14, score7=10, sum_result=24,
             mask_result=1, subtract_result=23),
      vector('adjusted-zero-sequential', 'adjusted', action_index=8,
             class_table_byte=14, object_state=1),
  ]


def run_native(items, executable, working_directory):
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
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace('__VECTORS__', json.dumps(items, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('action record operations worker produced no snapshot')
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()
  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  digest = sha256(executable)
  if digest != load_reference_image()['sha256']:
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  items = vectors()
  native_rows = run_native(items, executable, working_directory)
  completed = subprocess.run([str(probe), '--probe'], check=True,
                             capture_output=True, text=True, encoding='utf-8')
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

  output_digest = hashlib.sha256(('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
    'schemaVersion': 1,
    'suite': 'action-record-operations',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': [
      '0x0040727B',
      '0x0043F6CD',
      '0x0043F70E',
      '0x0043F74F',
    ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action record operation snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
