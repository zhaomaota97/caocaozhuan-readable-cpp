#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

WRAPPERS = [
    (0x00403188, 0x0040319A),
    (0x004031C7, 0x004031D9),
    (0x0040B5A1, 0x0040B5B3),
    (0x0040B5ED, 0x0040B5FF),
    (0x0040B639, 0x0040B64B),
    (0x0040B685, 0x0040B697),
    (0x0040B6D1, 0x0040B6E3),
    (0x0040B71D, 0x0040B72F),
    (0x004109CE, 0x004109E0),
    (0x0041958E, 0x004195A0),
    (0x0041EF5E, 0x0041EF70),
    (0x0041EF9D, 0x0041EFAF),
    (0x00425B8E, 0x00425BA0),
    (0x004267AC, 0x004267BE),
    (0x004267F4, 0x00426806),
    (0x00426844, 0x00426856),
    (0x0042B08E, 0x0042B0A0),
    (0x0042B0DE, 0x0042B0F0),
    (0x0042B137, 0x0042B149),
    (0x0042B18D, 0x0042B19F),
    (0x0042B1E3, 0x0042B1F5),
    (0x0042B239, 0x0042B24B),
    (0x0042B28F, 0x0042B2A1),
    (0x0042B2D7, 0x0042B2E9),
    (0x0042B410, 0x0042B422),
    (0x0042B44F, 0x0042B461),
    (0x0042B48E, 0x0042B4A0),
    (0x0043E4AC, 0x0043E4BE),
    (0x00449AAE, 0x00449AC0),
    (0x0044F9FE, 0x0044FA10),
    (0x0045E679, 0x0045E68B),
    (0x0045F86E, 0x0045F880),
    (0x0045F8AD, 0x0045F8BF),
    (0x0047436E, 0x00474380),
    (0x004743AD, 0x004743BF),
    (0x00475907, 0x00475919),
    (0x00475946, 0x00475958),
    (0x00476E76, 0x00476E88),
    (0x004785F4, 0x00478606),
]

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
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

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const exitEntry = new NativeCallback(callback => {
  event('callback:' + hex8(u32(callback)) + ':');
  return current.result;
}, 'int', ['pointer'], 'mscdecl');
const exitReplacement = makeCdeclReplacement(exitEntry, 1);
keepAlive.push(exitEntry, exitReplacement);
Interceptor.replace(address(0x481100), exitReplacement);

const functions = {};
for (const vector of vectors) {
  if (functions[vector.function] === undefined) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'int', [], 'mscdecl');
  }
}
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  events = '';
  const result = functions[vector.function]() & 0xffffffff;
  return 'name=' + hex8(vector.function).toUpperCase() + '-' + hex8(vector.result) +
      ' result=' + hex8(result) + ' events=' + events;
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
  return [
      {'function': function, 'callback': callback, 'result': result}
      for function, callback in WRAPPERS
      for result in (0x12345678, 0)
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
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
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
      raise RuntimeError('fixed exit registration worker produced no snapshot')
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

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'fixed-exit-registrations',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(items),
      'outputSha256': output_digest,
      'functions': ['0x%08X' % function for function, _ in WRAPPERS],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(items)) +
        ' fixed exit registration snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
