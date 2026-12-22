#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_scene_sequences.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042B6B2, 0x0042BC5F, 0x0042BD60, 0x0042B95E)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const loopByteAddress = moduleBase.add(0x497a70 - 0x400000);
const screenFirstAddress = moduleBase.add(0x48e858 - 0x400000);
const screenSecondAddress = moduleBase.add(0x48e85c - 0x400000);
let current = null;
let loopReadsRemaining = 0;
let holderCalls = 0;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ':' + hex32(u32(value));
  trace += ';';
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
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

muteNativeAudioImports();

const rendererReset = new NativeCallback(() => {
  log('renderer-reset');
}, 'void', [], 'mscdecl');
const closeFixedMenu = new NativeCallback(object => {
  log('close-fixed-menu', [object]);
}, 'void', ['pointer'], 'thiscall');
const pumpMouse = new NativeCallback(() => {
  log('pump-mouse');
}, 'void', [], 'mscdecl');
const constructContext = new NativeCallback(() => {
  log('construct-context');
}, 'void', ['pointer'], 'thiscall');
const configureSequence = new NativeCallback((first, second) => {
  log('configure-sequence', [first, second]);
}, 'void', ['uint', 'uint'], 'mscdecl');
const loadLogo = new NativeCallback((object, name) => {
  log('load-logo', [name]);
}, 'void', ['pointer', 'pointer'], 'thiscall');
const queryHolder = new NativeCallback((object, first, second, third) => {
  const sequence = holderCalls++;
  const result = (0x70000000 + sequence * 0x1000 + first + second + third) >>> 0;
  log('holder', [object, first, second, third, result]);
  return result;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const bindContext = new NativeCallback((object, index, data) => {
  log('bind-context', [index, data]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const finalizeContext = new NativeCallback(() => {
  log('finalize-context');
}, 'void', ['pointer'], 'thiscall');
const presentFrame = new NativeCallback(() => {
  log('present-frame');
}, 'void', [], 'mscdecl');
const selectSurface = new NativeCallback(value => {
  log('select-surface', [value]);
}, 'void', ['uint'], 'mscdecl');
const finishFrame = new NativeCallback(() => {
  log('finish-frame');
}, 'void', [], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, data) => {
  log('draw-bitmap', [x, y, width, height, data]);
}, 'void', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const waitTick = new NativeCallback(() => {
  if (loopReadsRemaining > 0) loopReadsRemaining -= 1;
  loopByteAddress.writeU8(0);
  log('wait-tick', [loopReadsRemaining]);
}, 'void', [], 'mscdecl');
const flushInput = new NativeCallback(() => {
  log('flush-input');
}, 'void', [], 'mscdecl');
const queueScene = new NativeCallback(value => {
  log('queue-scene', [value]);
}, 'void', ['uint'], 'mscdecl');
const prepareScene = new NativeCallback(() => {
  log('prepare-scene');
}, 'void', [], 'mscdecl');
const initializeText = new NativeCallback(() => {
  log('initialize-text');
}, 'void', [], 'mscdecl');
const sizeSurface = new NativeCallback((first, second, third) => {
  log('size-surface', [first, second, third]);
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const queryIcon = new NativeCallback(index => {
  const lowIndex = index & 0xff;
  const result = (current.iconMask >>> lowIndex) & 1;
  log('query-icon', [lowIndex, result]);
  return result;
}, 'uint', ['uint'], 'mscdecl');
const destructContext = new NativeCallback(() => {
  log('destruct-context');
}, 'void', ['pointer'], 'thiscall');
const controlAudio = new NativeCallback(value => {
  log('control-audio', [value]);
}, 'void', ['uint'], 'mscdecl');
const applyGlobalMode = new NativeCallback((object, value) => {
  log('apply-global-mode', [object, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const sizeWindow = new NativeCallback((first, second, third) => {
  log('size-window', [first, second, third]);
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const initializeRenderer = new NativeCallback(() => {
  log('initialize-renderer');
}, 'void', ['pointer'], 'thiscall');
const initializeScene = new NativeCallback(() => {
  log('initialize-scene');
}, 'void', [], 'mscdecl');
const initializeBuffers = new NativeCallback(() => {
  log('initialize-buffers');
}, 'void', [], 'mscdecl');
const loadMarkerResource = new NativeCallback(() => {
  log('load-marker-resource');
  return 1;
}, 'uint', [], 'mscdecl');
const resetMessageState = new NativeCallback(object => {
  log('reset-message-state', [object]);
}, 'void', ['pointer'], 'thiscall');
const setSceneMode = new NativeCallback(value => {
  log('set-scene-mode', [value]);
}, 'void', ['uint'], 'mscdecl');
const initializeMenu = new NativeCallback(value => {
  log('initialize-menu', [value]);
}, 'void', ['uint'], 'mscdecl');
const bindResources = new NativeCallback(() => {
  log('bind-resources');
}, 'void', [], 'mscdecl');
const prepareRender = new NativeCallback(value => {
  log('prepare-render', [value]);
}, 'void', ['uint'], 'mscdecl');
const startAudio = new NativeCallback(() => {
  log('start-audio');
}, 'void', [], 'mscdecl');
const configureAttractAudio = new NativeCallback(() => {
  log('configure-attract-audio');
}, 'void', [], 'mscdecl');
const presentLogo = new NativeCallback(() => {
  log('present-logo');
}, 'void', [], 'mscdecl');
const configureStartupAudio = new NativeCallback(() => {
  log('configure-startup-audio');
}, 'void', [], 'mscdecl');
const presentTitle = new NativeCallback(() => {
  log('present-title');
}, 'void', [], 'mscdecl');

for (const [target, callback] of [
  [0x47b4f7, rendererReset], [0x474619, closeFixedMenu],
  [0x42c600, pumpMouse], [0x4032b0, constructContext],
  [0x41e050, configureSequence], [0x41fb35, loadLogo],
  [0x47fa40, queryHolder], [0x41fc89, bindContext],
  [0x4192c5, finalizeContext], [0x41e5db, presentFrame],
  [0x47cae3, selectSurface], [0x41e68f, finishFrame],
  [0x47e09b, drawBitmap], [0x41e5f6, waitTick],
  [0x41e405, flushInput], [0x42c540, queueScene],
  [0x41e5c2, prepareScene], [0x41e222, initializeText],
  [0x47d1f1, sizeSurface], [0x41a284, queryIcon],
  [0x4032d0, destructContext],
  [0x4759bc, controlAudio], [0x40be00, applyGlobalMode],
  [0x47ec82, sizeWindow], [0x48044d, initializeRenderer],
  [0x42c89c, initializeScene], [0x42bac8, initializeBuffers],
  [0x42ba29, loadMarkerResource], [0x425c48, resetMessageState],
  [0x42c858, setSceneMode], [0x42b81b, initializeMenu],
  [0x42bc2b, bindResources], [0x47fb05, prepareRender],
  [0x475967, startAudio], [0x42bf54, configureAttractAudio],
  [0x42bf1e, configureStartupAudio],
]) {
  Interceptor.replace(address(target), callback);
}

const voidFunctions = {};
for (const operation of [0x42b6b2, 0x42bc5f, 0x42bd60]) {
  voidFunctions[operation] = new NativeFunction(
      address(operation), 'void', [], 'mscdecl');
}
const startupScene = new NativeFunction(
    address(0x42b95e), 'uint', [], 'mscdecl');
keepAlive.push(...Object.values(voidFunctions), startupScene);

function snapshot(vector) {
  current = vector;
  loopReadsRemaining = vector.loopReads;
  loopByteAddress.writeU8(loopReadsRemaining === 0 ? 0 : 1);
  screenFirstAddress.writeU32(vector.screenFirst);
  screenSecondAddress.writeU32(vector.screenSecond);
  holderCalls = 0;
  trace = '';
  if (vector.operation === 0x42b95e) {
    const result = startupScene();
    return trace + 'return=' + hex32(result) + ';';
  }
  voidFunctions[vector.operation]();
  return trace + 'return=void;';
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'operation': int(row['operation'], 16),
          'loopReads': int(row['loop_reads'], 16),
          'iconMask': int(row['icon_mask'], 16),
          'screenFirst': int(row['screen_first'], 16),
          'screenSecond': int(row['screen_second'], 16),
      })
  return vectors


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
      if payload.get('done'):
        payloads.append(payload)
      else:
        errors.append(str(payload))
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
      raise RuntimeError('startup scene worker produced no snapshot')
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
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-scene-sequences',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{operation:08X}' for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' startup scene snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
