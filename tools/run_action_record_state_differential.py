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

const classEntry = new NativeCallback((object) => {
  event('class:' + current.classValue + ':');
  return current.classValue & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const markerPresentEntry = new NativeCallback((record, marker) => {
  event('present:' + (marker & 0xff) + ':');
  return current.markerPresent ? 1 : 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const markerValueEntry = new NativeCallback((record, marker) => {
  event('value:' + (marker & 0xff) + ':');
  return current.markerValue & 0xff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const stateReadEntry = new NativeCallback((record) => {
  event('read:' + (current.recordState & 0xff) + ':');
  return current.recordState & 0xff;
}, 'uint', ['pointer'], 'mscdecl');

const stateStoreEntry = new NativeCallback((record, value) => {
  const byte = value & 0xff;
  event('store:' + byte + ':');
  current.recordState = byte;
  return 0;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const replacements = [
  [0x406610, makeReplacement(classEntry, 0, true, false)],
  [0x407a09, makeReplacement(markerPresentEntry, 1, true, true)],
  [0x407af2, makeReplacement(markerValueEntry, 1, true, true)],
  [0x418d80, makeReplacement(stateReadEntry, 0, true, false)],
  [0x40dfb0, makeReplacement(stateStoreEntry, 1, true, true)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

Interceptor.attach(address(0x407818), {
  onEnter() {
    if (current.operation === 'discard_special') event('special:');
  }
});

const specialClass = new NativeFunction(
    address(0x407818), 'uint', ['pointer'], 'thiscall');
const discardSpecial = new NativeFunction(
    address(0x43f917), 'void', ['pointer'], 'thiscall');
const invalidateState = new NativeFunction(
    address(0x43f935), 'uint', ['pointer'], 'thiscall');
const setDirectionState = new NativeFunction(
    address(0x43f98e), 'void', ['pointer', 'uint', 'int'], 'thiscall');
keepAlive.push(specialClass, discardSpecial, invalidateState, setDirectionState);

function makeObject(vector) {
  const object = Memory.alloc(64);
  const bytes = [];
  for (let index = 0; index < 64; index++) bytes.push((index * 37 + 11) & 0xff);
  object.writeByteArray(bytes);
  object.writeU32(vector.actionIndex >>> 0);
  if (vector.operation === 'direction_state')
    object.add(0x18 + vector.directionIndex).writeU8(vector.recordState & 0xff);
  return object;
}

function snapshot(vector) {
  current = Object.assign({}, vector);
  current.recordState = vector.recordState & 0xff;
  const object = makeObject(current);
  events = '';
  let result = 0;
  if (current.operation === 'special_class')
    result = specialClass(object) & 0xff;
  else if (current.operation === 'discard_special')
    discardSpecial(object);
  else if (current.operation === 'invalidate_state')
    result = invalidateState(object) & 0xff;
  else if (current.operation === 'direction_state')
    setDirectionState(object, current.directionIndex & 0xff, current.enabled | 0);

  const bytes = new Uint8Array(object.readByteArray(64));
  let objectHex = '';
  for (const byte of bytes) objectHex += hex2(byte);
  return 'name=' + current.name + ' result=' + hex8(result) +
      ' state=' + hex2(current.recordState) + ' object=' + objectHex +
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


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def vector(name, operation, action_index=3, class_value=0,
           marker_present=False, marker_value=0, record_state=0,
           direction_index=0, enabled=0):
  return {
      'name': name,
      'operation': operation,
      'actionIndex': action_index,
      'classValue': class_value,
      'markerPresent': marker_present,
      'markerValue': marker_value,
      'recordState': record_state,
      'directionIndex': direction_index,
      'enabled': enabled,
  }


def vectors():
  return [
      vector('special-10', 'special_class', class_value=0x10,
             marker_present=True),
      vector('special-11', 'special_class', class_value=0x11),
      vector('special-2b', 'special_class', class_value=0x2B),
      vector('special-none', 'special_class', class_value=0x12),
      vector('special-value', 'special_class', class_value=0x12,
             marker_present=True, marker_value=0xA5),
      vector('special-ff', 'special_class', class_value=0xFF,
             marker_present=True, marker_value=0x5A),
      vector('discard-10', 'discard_special', action_index=4,
             class_value=0x10),
      vector('discard-2b', 'discard_special', action_index=5,
             class_value=0x2B),
      vector('discard-marker', 'discard_special', action_index=6,
             marker_present=True, marker_value=0x33),
      vector('state-zero', 'invalidate_state', action_index=7),
      vector('state-ff', 'invalidate_state', action_index=7,
             record_state=0xFF),
      vector('state-one', 'invalidate_state', action_index=7,
             record_state=1),
      vector('state-fe', 'invalidate_state', action_index=7,
             record_state=0xFE),
      vector('dir-0-off', 'direction_state', record_state=0,
             direction_index=0, enabled=0),
      vector('dir-0-on', 'direction_state', record_state=0,
             direction_index=0, enabled=1),
      vector('dir-3-off', 'direction_state', record_state=3,
             direction_index=3, enabled=0),
      vector('dir-3-on', 'direction_state', record_state=3,
             direction_index=3, enabled=1),
      vector('dir-4-off', 'direction_state', record_state=4,
             direction_index=4, enabled=0),
      vector('dir-ff-on', 'direction_state', record_state=0xFF,
             direction_index=5, enabled=-1),
      vector('dir-alt-byte', 'direction_state', record_state=0x80,
             direction_index=0x06, enabled=1),
      vector('dir-index6', 'direction_state', record_state=7,
             direction_index=6, enabled=1),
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
      raise RuntimeError('action record state worker produced no snapshot')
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
    'suite': 'action-record-state',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': [
      '0x00407818',
      '0x0043F917',
      '0x0043F935',
      '0x0043F98E',
    ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action record state snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
