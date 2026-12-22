#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
VECTORS = ROOT / 'tests' / 'vectors' / 'turn_ratio_bar.tsv'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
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

function hexBytes(bytes) {
  let result = '';
  for (let index = 0; index < 0x20; index += 1) {
    const value = bytes.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

muteNativeAudioImports();

const selectEntry = new NativeCallback(surface => {
  event('select=' + hex8(surface) + '/');
}, 'void', ['uint'], 'mscdecl');

const retainEntry = new NativeCallback(() => {
  event('retain/');
}, 'void', [], 'mscdecl');

const modeEntry = new NativeCallback(mode => {
  event('mode=' + hex8(mode) + '/');
}, 'void', ['uint'], 'mscdecl');

const lookupEntry = new NativeCallback((object, offset, first, count) => {
  lastOffset = offset >>> 0;
  event('lookup=' + hex8(offset) + '/');
  return ptr(0x21000000 + (offset >>> 0));
}, 'pointer', ['uint', 'uint', 'uint', 'pointer'], 'mscdecl');

let lastOffset = 0;
const paletteEntry = new NativeCallback((first, count, source) => {
  event('palette=' + hex8(first) + ':' + count.toString() + ':' +
        hex8(lastOffset) + '/');
}, 'void', ['uint', 'int', 'pointer'], 'mscdecl');

const rectangleEntry = new NativeCallback((left, top, right, bottom, mode) => {
  event('rect=' + left.toString() + ':' + top.toString() + ':' +
        right.toString() + ':' + bottom.toString() + ':' +
        mode.toString() + '/');
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');

const configureEntry = new NativeCallback((state, color, tail) => {
  event('configure=' + hex8(state) + ':' + hex8(color) + ':' +
        hex8(tail) + '/');
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');

const stateEntry = new NativeCallback((object, value) => {
  event('state=' + hex8(value) + '/');
}, 'void', ['uint', 'pointer'], 'mscdecl');

const moveEntry = new NativeCallback((object, x, y) => {
  event('move=' + hex8(x) + ':' + hex8(y) + '/');
}, 'void', ['uint', 'uint', 'pointer'], 'mscdecl');

const colorEntry = new NativeCallback((object, value) => {
  event('color=' + hex8(value) + '/');
}, 'void', ['uint', 'pointer'], 'mscdecl');

const tailEntry = new NativeCallback((object, value) => {
  event('tail=' + hex8(value) + '/');
}, 'void', ['uint', 'pointer'], 'mscdecl');

const drawEntry = new NativeCallback((ignored, format) => {
  event('draw=' + hexBytes(format) + '/');
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const releaseEntry = new NativeCallback(() => {
  event('release/');
}, 'void', [], 'mscdecl');

const replacements = [
  [0x47cae3, makeReplacement(selectEntry, 1, false, false)],
  [0x41e5db, makeReplacement(retainEntry, 0, false, false)],
  [0x47d1ca, makeReplacement(modeEntry, 1, false, false)],
  [0x47fa40, makeReplacement(lookupEntry, 3, true, true)],
  [0x47d38d, makeReplacement(paletteEntry, 3, false, false)],
  [0x47dbc3, makeReplacement(rectangleEntry, 5, false, false)],
  [0x47d1f1, makeReplacement(configureEntry, 3, false, false)],
  [0x40ed36, makeReplacement(stateEntry, 1, true, true)],
  [0x40ebd7, makeReplacement(moveEntry, 2, true, true)],
  [0x40ec84, makeReplacement(colorEntry, 1, true, true)],
  [0x40ecbc, makeReplacement(tailEntry, 1, true, true)],
  [0x40faa0, makeReplacement(drawEntry, 2, false, false)],
  [0x41e5f6, makeReplacement(releaseEntry, 0, false, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const render = new NativeFunction(
    address(0x47631d), 'void', ['uint', 'uint'], 'mscdecl');
keepAlive.push(render);

function snapshot(vector) {
  address(0x48691c).writeU32(vector.height >>> 0);
  events = '';
  render(vector.first >>> 0, vector.second >>> 0);
  return 'name=' + vector.name + ' events=' + events;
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
  result = []
  lines = VECTORS.read_text(encoding='utf-8').splitlines()
  for line in lines[1:]:
    fields = line.split('\t')
    if len(fields) != 4:
      continue
    result.append({
      'name': fields[0],
      'first': int(fields[1], 16),
      'second': int(fields[2], 16),
      'height': int(fields[3], 16),
    })
  return result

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

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(items, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('turn ratio bar worker produced no snapshot')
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
  completed = subprocess.run(
      [str(probe), str(VECTORS)], check=True, capture_output=True,
      text=True, encoding='utf-8')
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

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
    'schemaVersion': 1,
    'suite': 'turn-ratio-bar',
    'nativeImage': 'Ekd5.exe',
    'nativeImageSha256': digest,
    'cxxProbeSha256': sha256(probe),
    'vectorCount': len(items),
    'outputSha256': output_digest,
    'functions': ['0x0047631D'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print('PASS: ' + str(len(items)) + ' turn ratio bar snapshots match')
  print('output sha256: ' + output_digest)
  return 0

if __name__ == '__main__':
  raise SystemExit(main())
