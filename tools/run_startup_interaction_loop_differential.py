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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'run_startup_interaction_loop.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042C223,)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const getTickCountIat = __GET_TICK_COUNT_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const attractStateAddress = moduleBase.add(0x4abf9c - 0x400000);
const startupWaitAddress = moduleBase.add(0x4aab94 - 0x400000);
let current = null;
let modeCursor = {i: 0};
let sessionCursor = {i: 0};
let handlerCursor = {i: 0};
let editorCursor = {i: 0};
let tickCursor = {i: 0};
let loyaltyCursor = {i: 0};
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
function nextValue(values, cursor) {
  return cursor.i < values.length ? values[cursor.i++] >>> 0 : 0;
}
function replaceIat(rva, replacement) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const clearOverlayState = new NativeCallback(object => {
  log('clear-overlay', [object]);
}, 'void', ['pointer'], 'thiscall');
const updateGameCursor = new NativeCallback(value => {
  log('update-cursor', [value]);
}, 'void', ['int'], 'mscdecl');
const readConfigurationMode = new NativeCallback(object => {
  const value = nextValue(current.modes, modeCursor);
  log('configuration-mode', [object, value]);
  return value;
}, 'uint8', ['pointer'], 'thiscall');
const enableGameMenu = new NativeCallback(value => {
  log('enable-menu', [value]);
}, 'void', ['uint'], 'mscdecl');
const querySessionContent = new NativeCallback(object => {
  const value = nextValue(current.sessionContents, sessionCursor);
  log('session-content', [object, value]);
  return value;
}, 'uint', ['pointer'], 'thiscall');
const setWindowContentVisible = new NativeCallback((object, value) => {
  log('window-visible', [object, value]);
}, 'void', ['pointer', 'int'], 'thiscall');
const showCompactText = new NativeCallback(() => {
  log('compact-text');
  return 0;
}, 'uint', [], 'mscdecl');
const readLoyaltyValue = new NativeCallback(object => {
  const value = nextValue(current.loyalties, loyaltyCursor);
  log('loyalty', [object, value]);
  return value;
}, 'uint8', ['pointer'], 'thiscall');
const renderAlignmentProgressBar = new NativeCallback(value => {
  log('alignment-progress', [value]);
}, 'void', ['uint8'], 'mscdecl');
const waitForNotice = new NativeCallback(() => {
  log('notice-wait');
  return 0;
}, 'uint', [], 'mscdecl');
const resetAndWaitStartupDisplay = new NativeCallback(() => {
  const value = nextValue(current.handlerResults, handlerCursor);
  log('reset-display', [value]);
  return value;
}, 'uint', [], 'mscdecl');
const refreshStartupState = new NativeCallback(object => {
  const value = nextValue(current.handlerResults, handlerCursor);
  log('refresh-state', [object, value]);
  return value;
}, 'uint', ['pointer'], 'thiscall');
const dispatchSceneState = new NativeCallback(() => {
  const value = nextValue(current.handlerResults, handlerCursor);
  log('dispatch-scene', [value]);
  return value;
}, 'uint', [], 'mscdecl');
const getTickCount = new NativeCallback(() => {
  const value = nextValue(current.ticks, tickCursor);
  log('tick', [value]);
  return value;
}, 'uint', [], 'stdcall');
const storeRandomSeed = new NativeCallback(value => {
  log('random-seed', [value]);
  return value;
}, 'uint', ['uint'], 'mscdecl');
const runSessionCleanup = new NativeCallback(object => {
  const value = nextValue(current.editorActions, editorCursor);
  log('session-cleanup', [object, value]);
  return value;
}, 'uint8', ['pointer'], 'thiscall');
const storeConditionByteOne = new NativeCallback((object, value) => {
  log('condition-byte', [object, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const resetWindowLayout = new NativeCallback(() => {
  log('reset-window-layout');
}, 'void', [], 'mscdecl');
const serviceFixedScene = new NativeCallback(object => {
  log('service-scene', [object]);
  return 0;
}, 'uint', ['pointer'], 'thiscall');
const waitForStartupTransition = new NativeCallback(() => {
  log('startup-transition');
}, 'void', [], 'mscdecl');

for (const [target, callback] of [
  [0x42c430, clearOverlayState], [0x42b81b, updateGameCursor],
  [0x40b8b0, readConfigurationMode], [0x4759bc, enableGameMenu],
  [0x40be40, querySessionContent], [0x475e67, setWindowContentVisible],
  [0x476870, showCompactText], [0x418c30, readLoyaltyValue],
  [0x476715, renderAlignmentProgressBar], [0x476882, waitForNotice],
  [0x40bdd7, resetAndWaitStartupDisplay], [0x433310, refreshStartupState],
  [0x4298b6, dispatchSceneState], [0x47fb05, storeRandomSeed],
  [0x44f053, runSessionCleanup], [0x40be20, storeConditionByteOne],
  [0x47b4f7, resetWindowLayout], [0x417980, serviceFixedScene],
  [0x40bba8, waitForStartupTransition],
]) {
  Interceptor.replace(address(target), callback);
}
replaceIat(getTickCountIat, getTickCount);
keepAlive.push(clearOverlayState, updateGameCursor, readConfigurationMode,
               enableGameMenu, querySessionContent, setWindowContentVisible,
               showCompactText, readLoyaltyValue, renderAlignmentProgressBar,
               waitForNotice, resetAndWaitStartupDisplay, refreshStartupState,
               dispatchSceneState, getTickCount, storeRandomSeed,
               runSessionCleanup, storeConditionByteOne, resetWindowLayout,
               serviceFixedScene, waitForStartupTransition);

const runLoop = new NativeFunction(
    address(0x42c223), 'uint', [], 'mscdecl');
keepAlive.push(runLoop);

function snapshot(vector) {
  current = vector;
  modeCursor = {i: 0};
  sessionCursor = {i: 0};
  handlerCursor = {i: 0};
  editorCursor = {i: 0};
  tickCursor = {i: 0};
  loyaltyCursor = {i: 0};
  trace = '';
  attractStateAddress.writeU32(0xa5a5a5a5);
  startupWaitAddress.writeU8(0x5a);
  const result = runLoop();
  return trace + 'return=' + hex32(result) + ';attract=' +
      hex32(attractStateAddress.readU32()) + ';startup-wait=' +
      hex32(startupWaitAddress.readU8()) + ';';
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
  if not text or text == '-':
    return []
  return [int(value, 16) for value in text.split(',')]


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'modes': parse_sequence(row['modes']),
          'sessionContents': parse_sequence(row['session_contents']),
          'handlerResults': parse_sequence(row['handler_results']),
          'editorActions': parse_sequence(row['editor_actions']),
          'ticks': parse_sequence(row['ticks']),
          'loyalties': parse_sequence(row['loyalties']),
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

  iat = find_import_iat(executable, 'GetTickCount')
  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
          '__GET_TICK_COUNT_IAT__', str(iat))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(60):
      raise RuntimeError('startup interaction worker produced no snapshot')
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
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if len(vectors) != 14:
    raise ValueError('startup interaction vector count is not fourteen')
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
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
      'suite': 'run-startup-interaction-loop',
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
        ' startup interaction snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
