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
function event(text) { events += text + '/'; }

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

const candidateBase = address(0x4ac748);
const candidateCursor = address(0x4b2c34);
const selectedCandidate = address(0x4b2c28);

const tileEntry = new NativeCallback((x, y, marker, flags, blocked) => {
  x &= 0xff; y &= 0xff; marker &= 0xff; flags &= 0xff; blocked &= 0xff;
  event('tile:' + x + ':' + y + ':' + marker + ':' + flags + ':' + blocked);
  if (current.rangeIndex < current.rangeAppends.length) {
    const value = current.rangeAppends[current.rangeIndex++] & 0xff;
    const cursor = candidateCursor.readPointer();
    cursor.writeU8(value);
    candidateCursor.writePointer(cursor.add(1));
    event('append:' + value);
  }
  return 0;
}, 'uint', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const directEntry = new NativeCallback((position, flags, blocked, marker) => {
  marker &= 0xff; flags &= 0xff; blocked &= 0xff;
  event('direct:' + marker + ':' + flags + ':' + blocked);
  return 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const diagonalEntry = new NativeCallback((position, flags, blocked, marker) => {
  marker &= 0xff; flags &= 0xff; blocked &= 0xff;
  event('diagonal:' + marker + ':' + flags + ':' + blocked);
  return 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const sweepEntry = new NativeCallback((marker, flags, blocked) => {
  marker &= 0xff; flags &= 0xff; blocked &= 0xff;
  event('sweep:' + marker + ':' + flags + ':' + blocked);
  return 0;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');

const replacements = [
  [0x437a04, makeReplacement(tileEntry, 5, false, false)],
  [0x437bfa, makeReplacement(directEntry, 4, false, false)],
  [0x437c7a, makeReplacement(diagonalEntry, 4, false, false)],
  [0x437ce9, makeReplacement(sweepEntry, 3, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const expand = new NativeFunction(
    address(0x436586), 'uint',
    ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(expand);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    rangeIndex: 0,
    coordinates: Memory.alloc(2),
    context: Memory.alloc(16)
  });
  current.coordinates.writeU8(10);
  current.coordinates.add(1).writeU8(10);
  current.context.writeByteArray(new Array(16).fill(0));
  current.context.add(4).writeU8(7);
  candidateBase.writeByteArray(new Array(512).fill(0xff));
  candidateCursor.writePointer(candidateBase);
  selectedCandidate.writeU8(current.selected & 0xff);
  events = '';
  if (current.mode !== 0xff && current.blocked === 0) event('reset');
  const result = expand(current.context, current.coordinates,
                        current.mode, current.flags, current.blocked) & 0xff;
  if (current.mode !== 0xff && current.blocked === 0) event('append:255');
  const candidates = [];
  for (let index = 0; index < 512; index++) {
    const value = candidateBase.add(index).readU8();
    if (value === 0xff) break;
    candidates.push(value);
  }
  return 'name=' + current.name + ' result=' + hex8(result) +
      ' events=' + events + ' candidates=' + candidates.join(':');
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

def vectors():
  rows = []
  for mode in range(16):
    rows.append({'name': 'shape' + str(mode), 'mode': mode, 'flags': 0,
                 'blocked': 1, 'selected': 0xff, 'rangeAppends': []})
  rows.extend([
    {'name': 'center', 'mode': 0, 'flags': 1, 'blocked': 1,
     'selected': 0xff, 'rangeAppends': []},
    {'name': 'highbit', 'mode': 0x85, 'flags': 0, 'blocked': 1,
     'selected': 0xff, 'rangeAppends': []},
    {'name': 'invalid', 'mode': 0xff, 'flags': 1, 'blocked': 0,
     'selected': 0xff, 'rangeAppends': []},
    {'name': 'candidate_hit', 'mode': 11, 'flags': 1, 'blocked': 0,
     'selected': 5, 'rangeAppends': [5]},
    {'name': 'candidate_miss', 'mode': 11, 'flags': 1, 'blocked': 0,
     'selected': 6, 'rangeAppends': [5]}
  ])
  return rows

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
      raise RuntimeError('action range expansion worker produced no snapshot')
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
    'suite': 'action-range-expansion',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x00436586'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' action range expansion snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
