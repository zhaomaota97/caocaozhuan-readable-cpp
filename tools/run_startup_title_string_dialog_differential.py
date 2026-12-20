#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_title_string_dialog.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const overlay = Memory.alloc(0x100);
let trace = '';
let currentVector = null;
let codeIndex = 0;
let cursorXIndex = 0;
let cursorYIndex = 0;
let scrollIndex = 0;
let scrollbarFields = [0, 0, 0, 0, 0];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ':' + hex32(value);
  trace += ';';
}
function textHex(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) break;
    result += byte.toString(16).padStart(2, '0');
  }
  return result;
}
function nextValue(values, indexName) {
  if (!values.length) return 0;
  const index = indexName === 'code' ? codeIndex :
      indexName === 'cursorX' ? cursorXIndex :
      indexName === 'cursorY' ? cursorYIndex : scrollIndex;
  const result = values[Math.min(index, values.length - 1)] >>> 0;
  if (indexName === 'code') codeIndex += 1;
  else if (indexName === 'cursorX') cursorXIndex += 1;
  else if (indexName === 'cursorY') cursorYIndex += 1;
  else scrollIndex += 1;
  return result;
}
function callback(pointer) { keepAlive.push(pointer); return pointer; }
function replace(rva, value) { Interceptor.replace(address(rva), callback(value)); }

const drain = new NativeCallback(() => log('drain'), 'void', [], 'mscdecl');
const length = new NativeCallback(pointer => {
  const value = pointer.readUtf8String().length;
  log('len', [value]);
  trace += 'text:' + textHex(pointer) + ';';
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const editor = new NativeCallback(() => {
  log('editor', [currentVector.editor_mode]);
  return currentVector.editor_mode ? 1 : 0;
}, 'uchar', [], 'mscdecl');
const updateCursor = new NativeCallback(mode => {
  log('cursor', [mode]);
}, 'void', ['int'], 'mscdecl');
const drawWindow = new NativeCallback((_self, x, y, width, height, style) => {
  log('window', [x, y, width, height, style]);
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'],
   'thiscall');
const drawBackground = new NativeCallback(
    (_self, x, y, width, height, style, mode) => {
      log('background', [x, y, width, height, style, mode]);
    }, 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const lookup = new NativeCallback((_self, offset, first, count) => {
  log('lookup', [offset, first, count]);
  return (0x12340000 + (offset >>> 0)) >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  log('capture', [x, y, width, height, bitmap.isNull() ? 0 : 1]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const initializeList = new NativeCallback(
    (_self, _strings, _fixed, minimumWidth, maximumRows) => {
      log('list', [minimumWidth, maximumRows]);
      return _self;
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'uint', 'uint'],
    'thiscall');
const initializeSix = new NativeCallback(
    (_self, first, second, third, fourth, fifth) => {
      log('six', [first, second, third, fourth, fifth]);
      scrollbarFields = [(first << 3) >>> 0, second >>> 0, third >>> 0,
                         fourth >>> 0, fifth >>> 0];
      return _self;
    }, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const thumb = new NativeCallback((_self, position) => {
  log('thumb', [position]);
}, 'void', ['pointer', 'int'], 'thiscall');
const redrawFrame = new NativeCallback(_self => {
  log('frame-redraw');
}, 'void', ['pointer'], 'thiscall');
const rowsDraw = new NativeCallback((_self, x, y, step, origin) => {
  log('rows', [x, y, step, origin]);
}, 'void', ['pointer', 'int', 'int', 'uint', 'uint'], 'thiscall');
const rowsProcess = new NativeCallback(_self => {
  const result = currentVector.process_result & 0xff;
  log('process', [result]);
  return result;
}, 'uchar', ['pointer'], 'thiscall');
const rowsState = new NativeCallback(_self => {
  log('state', [currentVector.row_state]);
  return currentVector.row_state >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const wait = new NativeCallback(() => log('wait'), 'void', [], 'mscdecl');
const pop = new NativeCallback(_self => {
  log('pop');
}, 'void', ['pointer'], 'thiscall');
const destroyScrollbar = new NativeCallback(_self => {
  log('destroy-scrollbar');
}, 'void', ['pointer'], 'thiscall');
const destroyList = new NativeCallback(_self => {
  log('destroy-list');
}, 'void', ['pointer'], 'thiscall');
const show = new NativeCallback(_self => { log('show'); }, 'void',
                                ['pointer'], 'thiscall');
const surfaceState = new NativeCallback((_self, value) => {
  log('surface', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const color = new NativeCallback((_self, value) => {
  log('color', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const tail = new NativeCallback((_self, value) => {
  log('tail', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const select = new NativeCallback(value => {
  log('select', [value]);
}, 'void', ['int'], 'mscdecl');
const configure = new NativeCallback((first, second, third) => {
  log('configure', [first, second, third]);
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const move = new NativeCallback((_self, x, y) => {
  log('move', [x, y]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const formatted = new NativeCallback((_surface, format, text) => {
  log('formatted', [format.toUInt32()]);
  trace += 'text:' + textHex(text) + ';';
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const frameBegin = new NativeCallback(() => log('frame+'), 'void', [],
                                      'mscdecl');
const frameEnd = new NativeCallback(() => log('frame-'), 'void', [],
                                    'mscdecl');
const getOverlay = new NativeCallback(_self => {
  log('overlay');
  return overlay;
}, 'pointer', ['pointer'], 'thiscall');
const bitmap = new NativeCallback((x, y, width, height, source) => {
  log('bitmap', [x, y, width, height, source.isNull() ? 0 : 1]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const fill = new NativeCallback((x, y, width, height, mode, value) => {
  log('fill', [x, y, width, height, mode, value]);
}, 'void', ['int', 'int', 'int', 'int', 'int', 'uint'], 'mscdecl');
const poll = new NativeCallback(_self => {
  log('poll');
}, 'void', ['pointer'], 'thiscall');
const code = new NativeCallback(_self => {
  const result = nextValue(currentVector.codes, 'code');
  log('code', [result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const cursorX = new NativeCallback(_self => {
  const result = nextValue(currentVector.cursor_x, 'cursorX');
  log('cursor-x', [result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const cursorY = new NativeCallback(_self => {
  const result = nextValue(currentVector.cursor_y, 'cursorY');
  log('cursor-y', [result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const scrollbar = new NativeCallback(_self => {
  const result = nextValue(currentVector.scroll_positions, 'scroll');
  log('scrollbar', [result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const pump = new NativeCallback(() => log('pump'), 'void', [], 'mscdecl');

function installHooks() {
  replace(0x42c557, drain);
  replace(0x47fc5a, length);
  replace(0x40b922, editor);
  replace(0x42b81b, updateCursor);
  replace(0x4735bb, drawWindow);
  replace(0x473202, drawBackground);
  replace(0x47fa40, lookup);
  replace(0x47e251, capture);
  replace(0x42f890, initializeList);
  replace(0x42f810, initializeSix);
  replace(0x473a5b, thumb);
  replace(0x4736ec, redrawFrame);
  replace(0x4740e5, rowsDraw);
  replace(0x4741df, rowsProcess);
  replace(0x474237, rowsState);
  replace(0x42c600, wait);
  replace(0x473623, pop);
  replace(0x42b510, destroyScrollbar);
  replace(0x42fa20, destroyList);
  replace(0x426066, show);
  replace(0x40ed36, surfaceState);
  replace(0x40ec84, color);
  replace(0x40ecbc, tail);
  replace(0x47cae3, select);
  replace(0x47d1f1, configure);
  replace(0x40ebd7, move);
  replace(0x40faa0, formatted);
  replace(0x41e5db, frameBegin);
  replace(0x41e5f6, frameEnd);
  replace(0x40e090, getOverlay);
  replace(0x47e09b, bitmap);
  replace(0x41e6a3, fill);
  replace(0x425bc2, poll);
  replace(0x425c0d, code);
  replace(0x425c26, cursorX);
  replace(0x425c37, cursorY);
  replace(0x47371d, scrollbar);
  replace(0x47eac4, pump);
}

function run(vector) {
  currentVector = vector;
  trace = '';
  codeIndex = 0;
  cursorXIndex = 0;
  cursorYIndex = 0;
  scrollIndex = 0;
  scrollbarFields = [0, 0, 0, 0, 0];

  const stringBuffers = vector.strings.map(value =>
      Memory.allocUtf8String(String.fromCharCode(...value)));
  const table = Memory.alloc((stringBuffers.length + 1) * 4);
  stringBuffers.forEach((pointer, index) => {
    table.add(index * 4).writePointer(pointer);
  });
  table.add(stringBuffers.length * 4).writePointer(ptr(0));
  const fixed = vector.fixed.length ? Memory.alloc(vector.fixed.length) : ptr(0);
  for (let index = 0; index < vector.fixed.length; index += 1) {
    fixed.add(index).writeU8(vector.fixed[index]);
  }
  const selected = Memory.alloc(1);
  selected.writeU8(vector.selected & 0xff);
  const runDialog = new NativeFunction(
      address(0x42e4b9),
      'uchar',
      ['uint', 'uint', 'pointer', 'uint', 'uint', 'pointer', 'uint', 'pointer'],
      'mscdecl');
  const result = runDialog(vector.x, vector.y, table, vector.capacities,
                           vector.flags, fixed, vector.minimum_width,
                           selected);
  return trace + 'return:' + hex32(result) +
      ';selected:' + hex32(selected.readU8()) +
      ';six:' + scrollbarFields.map(hex32).join(',') + ';';
}

try {
  installHooks();
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: error.stack || error.toString()});
}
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


def decode_values(text):
  return [] if text in ('', '-') else [int(value, 16)
                                        for value in text.split(',')]


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      vectors.append({
          'name': row['case'],
          'x': int(row['x'], 16),
          'y': int(row['y'], 16),
          'strings': decode_bytes(row['strings_hex']),
          'capacities': int(row['capacities'], 16),
          'flags': int(row['flags'], 16),
          'fixed': decode_bytes(row['fixed_hex']),
          'minimum_width': int(row['minimum_width'], 16),
          'selected': int(row['selected'], 16),
          'codes': decode_values(row['codes']),
          'process_result': int(row['process_result'], 16),
          'row_state': int(row['row_state'], 16),
          'cursor_x': decode_values(row['cursor_x']),
          'cursor_y': decode_values(row['cursor_y']),
          'scroll_positions': decode_values(row['scroll_positions']),
          'editor_mode': int(row['editor_mode'], 16),
      })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error

  source_vectors = []
  for vector in vectors:
    strings = []
    start = 0
    while start < len(vector['strings']):
      end = start
      while end < len(vector['strings']) and vector['strings'][end] != 0:
        end += 1
      strings.append(vector['strings'][start:end])
      if end == len(vector['strings']):
        break
      start = end + 1
    source_vectors.append({**vector, 'strings': strings})

  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      else:
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(source_vectors, separators=(',', ':')))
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
      raise RuntimeError('startup title-string dialog worker produced no snapshot')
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

  expected = subprocess.run(
      [str(probe), str(vectors_path)], check=True, text=True,
      encoding='utf-8', capture_output=True).stdout.splitlines()
  actual = run_native(vectors, executable, working_directory)
  if len(expected) != len(actual):
    raise RuntimeError(f'snapshot count mismatch: cxx={len(expected)} '
                       f'native={len(actual)}')
  for vector, cxx, native in zip(vectors, expected, actual):
    if cxx != native:
      print(f'FAIL: {vector["name"]}')
      print('cxx   :', cxx)
      print('native:', native)
      raise SystemExit(1)

  digest = hashlib.sha256(('\n'.join(expected) + '\n').encode()).hexdigest()
  document = {
      'formatVersion': 1,
      'procedure': '0x0042E4B9',
      'referenceExeSha256': reference_digest(),
      'observedExeSha256': sha256(executable),
      'cxxProbeSha256': sha256(probe),
      'vectorFile': str(vectors_path.relative_to(ROOT)).replace('\\', '/'),
      'vectorFileSha256': sha256(vectors_path),
      'snapshots': len(vectors),
      'outputSha256': digest,
      'status': 'passed',
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(document, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} startup title-string dialog snapshots match')
  print(f'output sha256: {digest}')


if __name__ == '__main__':
  main()
