#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_title_list_row.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (
    0x00473C61,
    0x00473E33,
    0x004740E5,
    0x004741DF,
    0x00474237,
)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let trace = '';
let currentVector = null;
let currentList = null;
let currentCodeCount = 0;
let pollCount = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ':' + hex32(value);
  trace += ';';
}
function textHex(pointer) {
  if (pointer.isNull()) return '';
  let result = '';
  for (let index = 0; ; index += 1) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) break;
    result += byte.toString(16).padStart(2, '0');
  }
  return result;
}
function rowIndex(row) {
  if (currentList === null) return 0;
  return (row.toUInt32() - currentList.toUInt32() - 8) / 0x18;
}
function replaceOne(rva, callback) {
  Interceptor.replace(address(rva), callback);
}

const setState = new NativeCallback((_surface, value) => {
  log('state', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const setColor = new NativeCallback((_surface, value) => {
  log('color', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const setTail = new NativeCallback((_surface, value) => {
  log('tail', [value]);
}, 'void', ['pointer', 'uint'], 'thiscall');
const selectSurface = new NativeCallback(surface => {
  log('select', [surface]);
}, 'void', ['int'], 'mscdecl');
const frameBegin = new NativeCallback(() => {
  log('frame+', []);
}, 'void', [], 'mscdecl');
const frameEnd = new NativeCallback(() => {
  log('frame-', []);
}, 'void', [], 'mscdecl');
const configure = new NativeCallback((first, second, third) => {
  log('cfg', [first, second, third]);
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const rectangle = new NativeCallback((first, second, third, fourth, fifth) => {
  log('rect', [first, second, third, fourth, fifth]);
}, 'void', ['int', 'int', 'int', 'int', 'int'], 'mscdecl');
const moveText = new NativeCallback((_surface, x, y) => {
  log('move', [x, y]);
}, 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const formatted = new NativeCallback((_ignored, format, text) => {
  log('format', [format.toUInt32()]);
  trace += 'text:' + textHex(text) + ';';
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');

const initializeRow = new NativeCallback(
    (row, x, y, width, height, text, action, flags) => {
      row.writeU32((x << 3) >>> 0);
      row.add(4).writeU32(y >>> 0);
      row.add(8).writeU32((width << 3) >>> 0);
      row.add(12).writeU32(height >>> 0);
      row.add(16).writePointer(text);
      row.add(20).writeU8(action & 0xff);
      row.add(21).writeU8(flags & 0xff);
      log('init', [(x << 3) >>> 0, y, (width << 3) >>> 0, height,
                   action, flags]);
      trace += 'text:' + textHex(text) + ';';
    }, 'void',
    ['pointer', 'int', 'int', 'uint', 'uint', 'pointer', 'int', 'int'],
    'thiscall');
const renderRow = new NativeCallback(row => {
  log('render-row', [row.readU32(), row.add(4).readU32(),
                     row.add(8).readU32(), row.add(12).readU32(),
                     row.add(20).readU8(), row.add(21).readU8(),
                     row.add(22).readU8()]);
  trace += 'text:' + textHex(row.add(16).readPointer()) + ';';
}, 'void', ['pointer'], 'thiscall');
const interactRow = new NativeCallback(row => {
  const index = rowIndex(row);
  const result = index < currentVector.actions.length
      ? currentVector.actions[index] & 0xff : 0xff;
  log('interact', [index, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');
const rowState = new NativeCallback(row => {
  const index = rowIndex(row);
  const result = index < currentVector.states.length
      ? currentVector.states[index] & 0xff : 0;
  log('row-state', [index, result]);
  return result;
}, 'uint', ['pointer'], 'thiscall');

const pollCursor = new NativeCallback(() => {
  log('poll', [pollCount]);
  pollCount += 1;
}, 'void', ['pointer'], 'thiscall');
const interactionCode = new NativeCallback(() => {
  const result = currentCodeCount < currentVector.codes.length
      ? currentVector.codes[currentCodeCount] >>> 0 : 0;
  log('code', [result]);
  currentCodeCount += 1;
  return result;
}, 'uint', ['pointer'], 'thiscall');
function sampleComponent(index, component) {
  const position = index * 2 + component;
  return position < currentVector.samples.length
      ? currentVector.samples[position] >>> 0 : 0;
}
const cursorX = new NativeCallback(() => sampleComponent(
    pollCount === 0 ? 0 : pollCount - 1, 0),
    'uint', ['pointer'], 'thiscall');
const cursorY = new NativeCallback(() => sampleComponent(
    pollCount === 0 ? 0 : pollCount - 1, 1),
    'uint', ['pointer'], 'thiscall');
const showCursor = new NativeCallback(() => {
  log('show', []);
}, 'void', ['pointer'], 'thiscall');
const playSound = new NativeCallback((_state, sound, restart) => {
  log('sound', [sound, restart]);
}, 'void', ['pointer', 'int', 'int'], 'thiscall');
const overlay = new NativeCallback(() => ptr(0),
    'pointer', ['pointer'], 'thiscall');
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  log('capture', [x, y, width, height, bitmap.isNull() ? 0 : 1]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  log('bitmap', [x, y, width, height, bitmap.isNull() ? 0 : 1]);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const waitEnd = new NativeCallback(() => { log('wait-end', []); },
    'void', [], 'mscdecl');
const startDelay = new NativeCallback(amount => { log('delay', [amount]); },
    'void', ['int'], 'mscdecl');
const waitDelay = new NativeCallback(() => { log('wait-delay', []); },
    'void', [], 'mscdecl');

keepAlive.push(setState, setColor, setTail, selectSurface, frameBegin,
    frameEnd, configure, rectangle, moveText, formatted, initializeRow,
    renderRow, interactRow, rowState, pollCursor, interactionCode, cursorX,
    cursorY, showCursor, playSound, overlay, capture, drawBitmap, waitEnd,
    startDelay, waitDelay);

const renderFunctions = {
  0x473c61: new NativeFunction(
      address(0x473c61), 'void', ['pointer'], 'thiscall'),
};
const drawRows = new NativeFunction(
    address(0x4740e5), 'void',
    ['pointer', 'int', 'int', 'uint', 'uint'], 'thiscall');
const processRows = new NativeFunction(
    address(0x4741df), 'uint', ['pointer'], 'thiscall');
const hasRowState = new NativeFunction(
    address(0x474237), 'uint', ['pointer'], 'thiscall');
const interactFunction = new NativeFunction(
    address(0x473e33), 'uint', ['pointer'], 'thiscall');
keepAlive.push(renderFunctions[0x473c61], drawRows, processRows,
    hasRowState, interactFunction);

function makeList(vector) {
  const list = Memory.alloc(0x134);
  list.writeByteArray(new Uint8Array(0x134));
  list.writeU8(vector.flags & 0xff);
  list.add(1).writeU8(vector.state & 0xff);
  const segments = [];
  let start = 0;
  while (start < vector.text.length) {
    let end = start;
    while (end < vector.text.length && vector.text[end] !== 0) end += 1;
    const value = Memory.alloc(end - start + 1);
    value.writeByteArray(new Uint8Array(vector.text.slice(start, end)));
    value.add(end - start).writeU8(0);
    segments.push(value);
    if (end === vector.text.length) break;
    start = end + 1;
  }
  const pointers = Memory.alloc(Math.max(segments.length, 1) * 4);
  for (let index = 0; index < segments.length; index += 1) {
    pointers.add(index * 4).writePointer(segments[index]);
  }
  list.add(4).writePointer(pointers);
  for (let index = 0; index < vector.defaults.length; index += 1) {
    list.add(0x128 + index).writeU8(vector.defaults[index]);
  }
  keepAlive.push(list, pointers, ...segments);
  return list;
}

function makeRow(vector) {
  const row = Memory.alloc(0x18);
  row.writeByteArray(new Uint8Array(0x18));
  row.writeU32(vector.x >>> 0);
  row.add(4).writeU32(vector.y >>> 0);
  row.add(8).writeU32(vector.width >>> 0);
  row.add(12).writeU32(0x13);
  const text = Memory.alloc(vector.text.length + 1);
  text.writeByteArray(new Uint8Array(vector.text.concat([0])));
  row.add(16).writePointer(text);
  row.add(20).writeU8(vector.action & 0xff);
  row.add(21).writeU8(vector.flags & 0xff);
  row.add(22).writeU8(vector.state & 0xff);
  keepAlive.push(row, text);
  return row;
}

function runRender(vector) {
  const row = makeRow(vector);
  renderFunctions[0x473c61](row);
  return trace + 'state-field:' + hex32(row.add(22).readU8());
}

function runDrawRows(vector) {
  const list = makeList(vector);
  currentList = list;
  drawRows(list, vector.x | 0, vector.y | 0, vector.row_step >>> 0,
           vector.fixed_origin >>> 0);
  currentList = null;
  return trace;
}

function runProcessRows(vector) {
  const list = makeList(vector);
  currentList = list;
  const result = processRows(list);
  currentList = null;
  return trace + 'result:' + hex32(result & 0xff);
}

function runHasState(vector) {
  const list = makeList(vector);
  currentList = list;
  const result = hasRowState(list);
  currentList = null;
  return trace + 'result:' + hex32(result);
}

function runInteraction(vector) {
  const row = makeRow(vector);
  pollCount = 0;
  currentCodeCount = 0;
  const result = interactFunction(row);
  return trace + 'result:' + hex32(result & 0xff) + 'state-field:' +
      hex32(row.add(22).readU8());
}

function setupOperation(operation) {
  if (operation === 0x473c61) {
    replaceOne(0x40ed36, setState);
    replaceOne(0x40ec84, setColor);
    replaceOne(0x40ecbc, setTail);
    replaceOne(0x47cae3, selectSurface);
    replaceOne(0x41e5db, frameBegin);
    replaceOne(0x47d1f1, configure);
    replaceOne(0x47dbc3, rectangle);
    replaceOne(0x40ebd7, moveText);
    replaceOne(0x40faa0, formatted);
    replaceOne(0x41e5f6, frameEnd);
  } else if (operation === 0x4740e5) {
    replaceOne(0x41e5db, frameBegin);
    replaceOne(0x42fab0, initializeRow);
    replaceOne(0x473c61, renderRow);
    replaceOne(0x41e5f6, frameEnd);
  } else if (operation === 0x4741df) {
    replaceOne(0x473e33, interactRow);
  } else if (operation === 0x474237) {
    replaceOne(0x474330, rowState);
  } else if (operation === 0x473e33) {
    replaceOne(0x425bc2, pollCursor);
    replaceOne(0x425c0d, interactionCode);
    replaceOne(0x425c26, cursorX);
    replaceOne(0x425c37, cursorY);
    replaceOne(0x426066, showCursor);
    replaceOne(0x47467a, playSound);
    replaceOne(0x41e5db, frameBegin);
    replaceOne(0x40e090, overlay);
    replaceOne(0x47e251, capture);
    replaceOne(0x47d1f1, configure);
    replaceOne(0x47dbc3, rectangle);
    replaceOne(0x47e09b, drawBitmap);
    replaceOne(0x42c600, waitEnd);
    replaceOne(0x42c4cb, startDelay);
    replaceOne(0x42c4e0, waitDelay);
    replaceOne(0x473c61, renderRow);
    replaceOne(0x41e5f6, frameEnd);
  }
}

function snapshot(vector) {
  currentVector = vector;
  trace = '';
  try {
    if (vector.operation === 0x473c61) return runRender(vector);
    if (vector.operation === 0x4740e5) return runDrawRows(vector);
    if (vector.operation === 0x4741df) return runProcessRows(vector);
    if (vector.operation === 0x474237) return runHasState(vector);
    if (vector.operation === 0x473e33) return runInteraction(vector);
    throw new Error('unsupported title-list row operation ' +
                    hex32(vector.operation));
  } catch (error) {
    throw new Error(vector.name + ': ' + (error.stack || error.toString()));
  }
}

try {
  if (vectors.length === 0) throw new Error('no vectors provided');
  for (const vector of vectors) {
    if (vector.operation !== vectors[0].operation) {
      throw new Error('native worker requires one operation per process');
    }
  }
  setupOperation(vectors[0].operation);
  send({rows: vectors.map(snapshot), done: true});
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
          'operation': int(row['operation'], 16),
          'x': int(row['x'], 16),
          'y': int(row['y'], 16),
          'width': int(row['width'], 16),
          'text': decode_bytes(row['text_hex']),
          'action': int(row['action'], 16),
          'flags': int(row['flags'], 16),
          'state': int(row['state'], 16),
          'defaults': decode_bytes(row['defaults_hex']),
          'actions': decode_values(row['actions']),
          'states': decode_values(row['states']),
          'samples': decode_values(row['samples']),
          'codes': decode_values(row['codes']),
          'row_step': int(row['row_step'], 16),
          'fixed_origin': int(row['fixed_origin'], 16),
      })
  if not vectors:
    raise ValueError('differential vector file is empty')
  return vectors


def run_native_group(vectors, executable, working_directory, frida):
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
      raise RuntimeError('startup title-list row worker produced no snapshot')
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


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError('Frida is required for native differential tests') from error
  results = [None] * len(vectors)
  operations = []
  for operation in dict.fromkeys(vector['operation'] for vector in vectors):
    operations.append(operation)
  for operation in operations:
    indices = [index for index, vector in enumerate(vectors)
               if vector['operation'] == operation]
    group = [vectors[index] for index in indices]
    group_rows = run_native_group(
        group, executable, working_directory, frida)
    if len(group_rows) != len(group):
      raise RuntimeError('native row count mismatch for operation ' +
                         f'0x{operation:08X}')
    for index, row in zip(indices, group_rows):
      results[index] = row
  return results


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
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index) + ': ' + vectors[index]['name'])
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
      'suite': 'startup-title-list-row',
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
  print('PASS: ' + str(len(vectors)) + ' startup title-list row snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
