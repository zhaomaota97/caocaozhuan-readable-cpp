#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_title_scene.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042F433, 0x0042F699, 0x0042F754)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const sceneFlag = moduleBase.add(0x48e7d0 - 0x400000);
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function hexBytes(bytes) {
  let result = '';
  for (let index = 0; index < bytes.length; index += 1) {
    result += bytes[index].toString(16).padStart(2, '0');
  }
  return result;
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ':' + hex32(value);
  trace += ';';
}

const formatText = new NativeCallback(() => {
  log('format');
  trace += hexBytes(current.format) + ':' + hexBytes(current.text) + ';';
}, 'void', ['pointer'], 'mscdecl');
const pumpMouse = new NativeCallback(() => {
  log(current.operation === 0x42f433 ? 'wait' : 'pump');
}, 'void', [], 'mscdecl');
const drainInput = new NativeCallback(() => {
  log('drain');
}, 'void', [], 'mscdecl');
const loadMenu = new NativeCallback((text, first, second) => {
  log('load', [first, second]);
  trace += hexBytes(current.text) + ';';
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const replaceMenu = new NativeCallback((text, unused, mode) => {
  log('replace', [mode, current.menuResult]);
  return current.menuResult;
}, 'uint', ['pointer', 'pointer', 'uint'], 'mscdecl');
const drawMenu = new NativeCallback(() => {
  log('draw');
}, 'void', ['pointer'], 'mscdecl');
const sendMessage = new NativeCallback(() => {
  log('click');
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const noArg = new NativeCallback(() => {
  log('noarg');
}, 'void', [], 'mscdecl');
const method = new NativeCallback(receiver => {
  log('method', [receiver]);
}, 'void', ['pointer'], 'thiscall');
const methodValue = new NativeCallback((receiver, value) => {
  log('method-value', [receiver, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const audioConfig = new NativeCallback((first, second, third, fourth, fifth) => {
  log('audio', [first & 0xffff, second, third, fourth, fifth]);
}, 'void', ['uint', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const textLength = new NativeCallback(() => {
  const length = current.text.length >>> 0;
  log('length', [length]);
  return length;
}, 'uint', ['pointer'], 'mscdecl');
const editorMode = new NativeCallback(() => {
  const value = current.values[0] >>> 0;
  log('editor', [value]);
  return value & 0xff;
}, 'uint8', [], 'mscdecl');
const windowWidth = new NativeCallback(() => {
  const value = current.values[1] >>> 0;
  log('width', [value]);
  return value;
}, 'uint', ['pointer'], 'thiscall');
const windowHeight = new NativeCallback(() => {
  const value = current.values[2] >>> 0;
  log('height', [value]);
  return value;
}, 'uint', ['pointer'], 'thiscall');
const cursorUpdate = new NativeCallback(index => {
  log('cursor', [index]);
}, 'void', ['int'], 'mscdecl');
const showCursor = new NativeCallback(receiver => {
  log('show', [receiver]);
}, 'void', ['pointer'], 'thiscall');
const retainFrame = new NativeCallback(() => {
  log('retain');
}, 'void', [], 'mscdecl');
const drawWindow = new NativeCallback((receiver, x, y, width, height, style) => {
  log('window', [receiver, x, y, width, height, style]);
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
const configureState = new NativeCallback((receiver, value) => {
  log(current.operation === 0x42f754 ? 'method-value' : 'state',
      [receiver, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const configureShadow = new NativeCallback((receiver, value) => {
  log('shadow', [receiver, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const configureColor = new NativeCallback((receiver, value) => {
  log(current.operation === 0x42f754 ? 'method-value' : 'color',
      [receiver, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const configureTail = new NativeCallback((receiver, value) => {
  log('tail', [receiver, value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const moveText = new NativeCallback((receiver, x, y) => {
  log('move', [receiver, x, y]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const processText = new NativeCallback((receiver, text) => {
  log('text', [receiver]);
  trace += hexBytes(current.text) + ';';
  return 0;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const releaseFrame = new NativeCallback(() => {
  log('release');
}, 'void', [], 'mscdecl');
const actionByte = new NativeCallback(receiver => {
  const value = current.values[3] & 0xff;
  log('action', [value]);
  return value;
}, 'uint8', ['pointer'], 'thiscall');
const delay = new NativeCallback(amount => {
  log('delay', [amount]);
}, 'void', ['int'], 'mscdecl');
const popWindow = new NativeCallback(receiver => {
  log('pop', [receiver]);
}, 'void', ['pointer'], 'thiscall');

keepAlive.push(formatText, pumpMouse, drainInput, loadMenu, replaceMenu,
               drawMenu, sendMessage, noArg, method, methodValue, audioConfig,
               textLength, editorMode, windowWidth, windowHeight, cursorUpdate,
               showCursor, retainFrame, drawWindow,
               configureState, configureShadow, configureColor, configureTail,
               moveText, processText, releaseFrame, actionByte, delay,
               popWindow);
for (const [target, callback] of [
  [0x42f190, formatText], [0x42c600, pumpMouse], [0x42c557, drainInput],
  [0x474b59, loadMenu], [0x474af0, replaceMenu], [0x42f433, drawMenu],
  [0x4759bc, noArg], [0x474619, method],
  [0x474652, method], [0x41e68f, noArg], [0x41f862, audioConfig],
  [0x41e222, noArg], [0x47fc5a, textLength], [0x40b922, editorMode],
  [0x455e44, windowWidth], [0x455e6b, windowHeight],
  [0x42b81b, cursorUpdate], [0x426066, showCursor],
  [0x41e5db, retainFrame], [0x4735bb, drawWindow],
  [0x40ed36, configureState], [0x40ed0a, configureShadow],
  [0x40ec84, configureColor], [0x40ecbc, configureTail],
  [0x40ebd7, moveText], [0x40fa1a, processText],
  [0x41e5f6, releaseFrame], [0x41c330, actionByte],
  [0x42c646, delay], [0x473623, popWindow],
]) {
  Interceptor.replace(address(target), callback);
}
Interceptor.replace(
    Process.getModuleByName('user32.dll').getExportByName('SendMessageA'),
    sendMessage);

const executeMenuAction = new NativeFunction(
    address(0x42f699), 'uint', ['uint', 'pointer'], 'mscdecl');
const exitTitleScene = new NativeFunction(
    address(0x42f754), 'void', ['uint'], 'mscdecl');
const drawTitleMenu = new NativeFunction(
    address(0x42f433), 'void', ['pointer'], 'mscdecl');
let drawMenuDetached = false;

function allocateText(bytes) {
  const buffer = Memory.alloc(bytes.length + 1);
  buffer.writeByteArray(new Uint8Array(bytes.concat([0])));
  return buffer;
}

function snapshot(vector) {
  current = vector;
  trace = '';
  if (vector.operation === 0x42f433) {
    if (!drawMenuDetached) {
      Interceptor.revert(address(0x42f433));
      drawMenuDetached = true;
    }
    const text = allocateText(vector.text);
    drawTitleMenu(text);
    trace += ';';
    return trace;
  }

  if (vector.operation === 0x42f699) {
    const format = allocateText(vector.format);
    const text = allocateText(vector.text);
    const argBlock = Memory.alloc((vector.values.length + 2) * 4);
    argBlock.writeU32(ptr(format).toUInt32());
    let argumentIndex = 1;
    if (vector.text.length !== 0) {
      argBlock.add(argumentIndex * 4).writeU32(ptr(text).toUInt32());
      argumentIndex += 1;
    }
    for (let index = 0; index < vector.values.length; index += 1) {
      argBlock.add((argumentIndex + index) * 4).writeU32(vector.values[index]);
    }
    const result = executeMenuAction(vector.mode, argBlock);
    trace += ':' + hex32(result) + ';';
    return trace;
  }

  sceneFlag.writeU32(vector.sceneFlag);
  exitTitleScene(vector.mode);
  trace += ';';
  return trace;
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


def decode_bytes(text):
  return [] if text == '-' else [
      int(text[index:index + 2], 16) for index in range(0, len(text), 2)]


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      values = [] if row['values'] == '-' else [
          int(value, 16) for value in row['values'].split(',')]
      vectors.append({
          'name': row['case'],
          'operation': int(row['operation'], 16),
          'mode': int(row['mode'], 16),
          'format': decode_bytes(row['format_hex']),
          'text': decode_bytes(row['text_hex']),
          'values': values,
          'menuResult': int(row['menu_result'], 16),
          'sceneFlag': int(row['scene_flag'], 16),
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
      errors.append(message.get('stack') or message.get('description'))
      finished.set()
    elif message.get('type') == 'send':
      payloads.append(message.get('payload', {}))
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
      raise RuntimeError('startup title scene worker produced no snapshot')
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
      'suite': 'startup-title-scene',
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
  print('PASS: ' + str(len(vectors)) + ' startup title scene snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
