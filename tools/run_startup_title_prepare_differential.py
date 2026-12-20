#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_title_prepare.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042C0A2,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const loopByteAddress = moduleBase.add(0x497a70 - 0x400000);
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

const constructContext = new NativeCallback(() => {
  log('construct-context');
}, 'void', ['pointer'], 'thiscall');
const setConfigurationByte = new NativeCallback((object, value) => {
  log('set-configuration-byte', [object, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const setStatusByte = new NativeCallback((object, value) => {
  log('set-status-byte', [object, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const closeFixedMenu = new NativeCallback(object => {
  log('close-fixed-menu', [object]);
}, 'void', ['pointer'], 'thiscall');
const stopSound = new NativeCallback(object => {
  log('stop-sound', [object]);
}, 'void', ['pointer'], 'thiscall');
const configureSound = new NativeCallback((object, first, second) => {
  log('configure-sound', [object, first, second]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const prepareScene = new NativeCallback(() => {
  log('prepare-scene');
}, 'void', [], 'mscdecl');
const finishScene = new NativeCallback(() => {
  log('finish-scene');
}, 'void', [], 'mscdecl');
const rendererReset = new NativeCallback(() => {
  log('renderer-reset');
}, 'void', [], 'mscdecl');
const resumeAudio = new NativeCallback(() => {
  log('resume-audio');
}, 'void', [], 'mscdecl');
const pumpMouse = new NativeCallback(() => {
  log('pump-mouse');
}, 'void', [], 'mscdecl');
const configureSequence = new NativeCallback((first, second) => {
  log('configure-sequence', [first, second]);
}, 'void', ['uint', 'uint'], 'mscdecl');
const loadLogo = new NativeCallback((object, name) => {
  log('load-logo', [name]);
}, 'void', ['pointer', 'pointer'], 'thiscall');
const queryHolder = new NativeCallback((object, first, second, third) => {
  const sequence = holderCalls++;
  const result = (0x71000000 + sequence * 0x1000 + first + second + third) >>> 0;
  log('holder', [object, first, second, third, result]);
  return result;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const bindContext = new NativeCallback((object, index, data) => {
  log('bind-context', [index, data]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const finalizeContext = new NativeCallback(() => {
  log('finalize-context');
}, 'void', ['pointer'], 'thiscall');
const selectSurface = new NativeCallback(value => {
  log('select-surface', [value]);
}, 'void', ['uint'], 'mscdecl');
const presentFrame = new NativeCallback(() => {
  log('present-frame');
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
const setDeadline = new NativeCallback((object, value) => {
  log('set-deadline', [object, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const waitForDeadline = new NativeCallback(() => {
  log('wait-for-deadline');
}, 'void', [], 'mscdecl');
const runTitleScene = new NativeCallback((first, second) => {
  log('run-title-scene', [first, second]);
  return current.titleResult;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const destructContext = new NativeCallback(() => {
  log('destruct-context');
}, 'void', ['pointer'], 'thiscall');

for (const [target, callback] of [
  [0x4032b0, constructContext], [0x418d60, setConfigurationByte],
  [0x42c410, setStatusByte], [0x474619, closeFixedMenu],
  [0x474652, stopSound], [0x47467a, configureSound],
  [0x41e5c2, prepareScene], [0x41e68f, finishScene],
  [0x47b4f7, rendererReset], [0x4764b8, resumeAudio],
  [0x42c600, pumpMouse], [0x41e050, configureSequence],
  [0x41fb35, loadLogo], [0x47fa40, queryHolder],
  [0x41fc89, bindContext], [0x4192c5, finalizeContext],
  [0x47cae3, selectSurface], [0x41e5db, presentFrame],
  [0x47e09b, drawBitmap], [0x41e5f6, waitTick],
  [0x41e405, flushInput], [0x403340, setDeadline],
  [0x42c4e0, waitForDeadline], [0x42f699, runTitleScene],
  [0x4032d0, destructContext],
]) {
  Interceptor.replace(address(target), callback);
}
keepAlive.push(constructContext, setConfigurationByte, setStatusByte,
               closeFixedMenu, stopSound, configureSound, prepareScene,
               finishScene, rendererReset, resumeAudio, pumpMouse,
               configureSequence, loadLogo, queryHolder, bindContext,
               finalizeContext, selectSurface, presentFrame, drawBitmap,
               waitTick, flushInput, setDeadline, waitForDeadline,
               runTitleScene, destructContext);

const prepareTitle = new NativeFunction(
    address(0x42c0a2), 'uint', [], 'mscdecl');
keepAlive.push(prepareTitle);

function snapshot(vector) {
  current = vector;
  loopReadsRemaining = vector.loopReads;
  loopByteAddress.writeU8(loopReadsRemaining === 0 ? 0 : 1);
  holderCalls = 0;
  trace = '';
  const result = prepareTitle();
  return trace + 'return=' + hex32(result) + ';';
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'loopReads': int(row['loop_reads'], 16),
          'titleResult': int(row['title_result'], 16),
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
    if not finished.wait(30):
      raise RuntimeError('startup title worker produced no snapshot')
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
      'suite': 'startup-title-prepare',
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
        ' startup title-prepare snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
