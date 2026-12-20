#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_attract_loop.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042BF8A,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const transitionStateAddress = moduleBase.add(0x4abf9c - 0x400000);
const gameWindowAddress = moduleBase.add(0x4b6a68 - 0x400000);
let current = null;
let dialogIndex = 0;
let activeIndex = 0;
let inputIndex = 0;
let titleIndex = 0;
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
function nextValue(values, index) {
  return index.i < values.length ? values[index.i++] >>> 0 : null;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const beginLoopFrame = new NativeCallback(() => {
  log('begin-loop-frame');
}, 'void', ['pointer'], 'thiscall');
const commitLoopFrame = new NativeCallback(() => {
  log('commit-loop-frame');
}, 'void', ['pointer'], 'thiscall');
const renderLoopBackground = new NativeCallback(() => {
  log('render-loop-background');
}, 'void', [], 'mscdecl');
const layoutLoopOverlay = new NativeCallback(object => {
  log('layout-loop-overlay', [object]);
}, 'void', ['pointer'], 'thiscall');
const runDialogFlow = new NativeCallback(() => {
  const value = nextValue(current.dialogResults, dialogCursor);
  const result = value === null ? 0xffffffff : value;
  log('dialog-flow', [result]);
  return result;
}, 'uint', [], 'mscdecl');
const prepareScene = new NativeCallback(() => {
  log('prepare-scene');
}, 'void', [], 'mscdecl');
const finishScene = new NativeCallback(() => {
  log('finish-scene');
}, 'void', [], 'mscdecl');
const queryLoopActive = new NativeCallback(object => {
  const value = nextValue(current.activeResults, activeCursor);
  const result = value === null ? 0 : value;
  log('loop-active', [object, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const closeFixedMenu = new NativeCallback(object => {
  log('close-fixed-menu', [object]);
}, 'void', ['pointer'], 'thiscall');
const initializeStartMenu = new NativeCallback(() => {
  log('initialize-start-menu');
}, 'void', [], 'mscdecl');
const pollLoopInput = new NativeCallback(() => {
  const value = nextValue(current.inputResults, inputCursor);
  const result = value === null ? 0x20 : value;
  log('poll-loop-input', [result]);
  return result;
}, 'uint', [], 'mscdecl');
const clearInput = new NativeCallback(object => {
  log('clear-input', [object]);
}, 'void', ['pointer'], 'thiscall');
const prepareTitle = new NativeCallback(() => {
  const value = nextValue(current.titleResults, titleCursor);
  const result = value === null ? 0 : value;
  log('prepare-title', [result]);
  return result;
}, 'uint', [], 'mscdecl');
const setSceneMode = new NativeCallback(value => {
  log('set-scene-mode', [value]);
}, 'void', ['uint'], 'mscdecl');
const resetAudio = new NativeCallback(value => {
  log('reset-audio', [value]);
}, 'void', ['uint'], 'mscdecl');
const presentTitle = new NativeCallback(() => {
  log('present-title');
}, 'void', [], 'mscdecl');
const setActiveWindow = new NativeCallback(window => {
  log('set-active-window', [window]);
  return window;
}, 'pointer', ['pointer'], 'stdcall');

for (const [target, callback] of [
  [0x417966, beginLoopFrame], [0x417980, commitLoopFrame],
  [0x4607ff, renderLoopBackground], [0x41023c, layoutLoopOverlay],
  [0x41bf67, runDialogFlow], [0x41e5c2, prepareScene],
  [0x41e68f, finishScene], [0x417ed2, queryLoopActive],
  [0x474619, closeFixedMenu], [0x40bba8, initializeStartMenu],
  [0x42c223, pollLoopInput], [0x473179, clearInput],
  [0x42c0a2, prepareTitle], [0x42c858, setSceneMode],
  [0x4759bc, resetAudio], [0x42bd60, presentTitle],
]) {
  Interceptor.replace(address(target), callback);
}
replaceIat('SetActiveWindow', setActiveWindow);
keepAlive.push(beginLoopFrame, commitLoopFrame, renderLoopBackground,
               layoutLoopOverlay, runDialogFlow, prepareScene, finishScene,
               queryLoopActive, closeFixedMenu, initializeStartMenu,
               pollLoopInput, clearInput, prepareTitle, setSceneMode,
               resetAudio, presentTitle, setActiveWindow);

const runAttractLoop = new NativeFunction(
    address(0x42bf8a), 'void', [], 'mscdecl');
keepAlive.push(runAttractLoop);

function snapshot(vector) {
  current = vector;
  dialogIndex = 0;
  activeIndex = 0;
  inputIndex = 0;
  titleIndex = 0;
  trace = '';
  transitionStateAddress.writeU32(0x12345678);
  gameWindowAddress.writeU32(vector.gameWindow);
  globalThis.dialogCursor = {i: 0};
  globalThis.activeCursor = {i: 0};
  globalThis.inputCursor = {i: 0};
  globalThis.titleCursor = {i: 0};
  runAttractLoop();
  return trace + 'state=' + hex32(transitionStateAddress.readU32()) + ';';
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


def parse_sequence(text):
  if text == '-':
    return []
  return [int(value, 16) for value in text.split(',')]


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'dialogResults': parse_sequence(row['dialog_results']),
          'activeResults': parse_sequence(row['active_results']),
          'inputResults': parse_sequence(row['input_results']),
          'titleResults': parse_sequence(row['title_results']),
          'gameWindow': int(row['game_window'], 16),
      })
  return vectors


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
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

  iat = {'SetActiveWindow': find_import_iat(executable, 'SetActiveWindow')}
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__IAT__', json.dumps(iat, separators=(',', ':')))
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
      raise RuntimeError('startup attract worker produced no snapshot')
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
      'suite': 'startup-attract-loop',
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
        ' startup attract-loop snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
