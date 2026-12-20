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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_dialog_resize.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';
let field41Calls = 0;
let item2Calls = 0;
let item59dCalls = 0;
let rectangleCalls = 0;
let clientInParentCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function bytesHex(pointer, maximum) {
  if (pointer.isNull()) return 'null';
  const bytes = new Uint8Array(pointer.readByteArray(maximum));
  let result = '';
  for (const value of bytes) {
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}
function fixedBytesHex(pointer, length) {
  const bytes = new Uint8Array(pointer.readByteArray(length));
  return Array.from(bytes, value => value.toString(16).padStart(2, '0')).join('');
}
function rectangleText(pointer) {
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(':');
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function reset(vector) {
  currentVector = vector;
  events = '';
  field41Calls = 0;
  item2Calls = 0;
  item59dCalls = 0;
  rectangleCalls = 0;
  clientInParentCalls = 0;
}

const originalWvsprintf = new NativeFunction(
    moduleBase.add(iat.wvsprintfA).readPointer(), 'int',
    ['pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(originalWvsprintf);
const wvsprintfReplacement = new NativeCallback(
    (destination, format, argumentsPointer) => {
  const result = originalWvsprintf(destination, format, argumentsPointer);
  events += 'format=' + hex32(result) + ':' + bytesHex(destination, 1024) + ';';
  return result;
}, 'int', ['pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(wvsprintfReplacement);
replaceIat('wvsprintfA', wvsprintfReplacement);

const setWindowTextReplacement = new NativeCallback((window, text) => {
  events += 'set_text=' + pointerHex(window) + ':' + bytesHex(text, 1024) +
      ':' + hex32(currentVector.set_text_result) + ';';
  return currentVector.set_text_result | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');
keepAlive.push(setWindowTextReplacement);
replaceIat('SetWindowTextA', setWindowTextReplacement);

const createDialogReplacement = new NativeCallback(
    (instance, templateName, parent, procedure, parameter) => {
  events += 'create=0c:' + hex32(templateName.toUInt32()) + ':' +
      pointerHex(parent) + ';';
  parameter.add(4).writePointer(ptr(currentVector.created_first >>> 0));
  return ptr(0);
}, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
   'stdcall');
keepAlive.push(createDialogReplacement);
replaceIat('CreateDialogParamA', createDialogReplacement);

const field41Replacement = new NativeCallback((object, unused) => {
  const values = [currentVector.dialog_first, currentVector.dialog_second,
                  currentVector.dialog_show];
  const result = field41Calls < values.length ? values[field41Calls]
                                               : currentVector.dialog_show;
  events += 'field41=' + hex32(result) + ';';
  field41Calls += 1;
  return result >>> 0;
}, 'uint', ['pointer', 'pointer'], 'fastcall');

const field473140Replacement = new NativeCallback((object, unused) => {
  events += 'field473140=' + hex32(currentVector.field473140_result) + ';';
  return currentVector.field473140_result >>> 0;
}, 'uint', ['pointer', 'pointer'], 'fastcall');

const field472840Replacement = new NativeCallback((object, unused) => {
  events += 'field472840=' + hex32(currentVector.field472840_result) + ';';
  return currentVector.field472840_result >>> 0;
}, 'uint', ['pointer', 'pointer'], 'fastcall');

const baseUnitsReplacement = new NativeCallback(() => {
  events += 'base_units=' + hex32(currentVector.base_units) + ';';
  return currentVector.base_units >>> 0;
}, 'uint', [], 'stdcall');

const dialogItemReplacement = new NativeCallback((parent, identifier) => {
  let result = 0;
  if (identifier === 2) {
    result = item2Calls === 0 ? currentVector.item2_first
                              : currentVector.item2_second;
    item2Calls += 1;
  } else if (identifier === 0x59d) {
    const values = [currentVector.item59d_first, currentVector.item59d_second,
                    currentVector.item59d_third];
    result = item59dCalls < values.length ? values[item59dCalls]
                                          : currentVector.item59d_third;
    item59dCalls += 1;
  }
  events += 'get_item=' + hex32(identifier) + ':' + hex32(result) + ';';
  return ptr(result >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');

const setWindowPositionReplacement = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  events += 'set_window_pos=' + pointerHex(window) + ':' +
      pointerHex(insertAfter) + ':' + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(flags) + ':' +
      hex32(currentVector.set_position_result) + ';';
  return currentVector.set_position_result | 0;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');

const getWindowRectangleReplacement = new NativeCallback((window, rectangleValue) => {
  const source = rectangleCalls === 0 ? currentVector.dialog_rectangle
                                      : currentVector.parent_rectangle;
  for (let index = 0; index < 4; index += 1) {
    rectangleValue.add(index * 4).writeS32(source[index] | 0);
  }
  rectangleCalls += 1;
  events += 'get_window_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangleValue) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getClientRectangleReplacement = new NativeCallback((window, rectangleValue) => {
  const source = currentVector.client_rectangle;
  for (let index = 0; index < 4; index += 1) {
    rectangleValue.add(index * 4).writeS32(source[index] | 0);
  }
  events += 'get_client_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangleValue) + ';';
  return currentVector.client_result | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const clientInParentReplacement = new NativeCallback(
    (window, rectangleValue) => {
  const source = clientInParentCalls === 0 ? currentVector.control_rectangle
                                           : currentVector.text_rectangle;
  for (let index = 0; index < 4; index += 1) {
    rectangleValue.add(index * 4).writeS32(source[index] | 0);
  }
  clientInParentCalls += 1;
  events += 'get_client_in_parent=' + pointerHex(window) + ':' +
      rectangleText(rectangleValue) + ';';
  return currentVector.client_result | 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const centerWindowReplacement = new NativeCallback((window, anchor) => {
  events += 'center=' + pointerHex(window) + ':' + pointerHex(anchor) + ';';
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const formatWindowTextReplacement = new NativeCallback(
    (window, text, first, second) => {
  events += 'format_window_text=' + pointerHex(window) + ':' +
      pointerHex(text) + ':' + pointerHex(first) + ':' + pointerHex(second) +
      ':' + bytesHex(text, 1024) + ';';
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'mscdecl');

const showWindowReplacement = new NativeCallback((window, command) => {
  events += 'show=' + pointerHex(window) + ':' + hex32(command) + ':' +
      hex32(currentVector.show_result) + ';';
  return currentVector.show_result | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

keepAlive.push(field41Replacement, field473140Replacement,
               field472840Replacement, baseUnitsReplacement,
               dialogItemReplacement, setWindowPositionReplacement,
               getWindowRectangleReplacement, getClientRectangleReplacement,
               clientInParentReplacement, centerWindowReplacement,
               formatWindowTextReplacement, showWindowReplacement);
replaceIat('GetDialogBaseUnits', baseUnitsReplacement);
replaceIat('GetDlgItem', dialogItemReplacement);
replaceIat('SetWindowPos', setWindowPositionReplacement);
replaceIat('GetWindowRect', getWindowRectangleReplacement);
replaceIat('GetClientRect', getClientRectangleReplacement);
replaceIat('ShowWindow', showWindowReplacement);
Interceptor.replace(address(0x41a170), field41Replacement);
Interceptor.replace(address(0x473140), field473140Replacement);
Interceptor.replace(address(0x472840), field472840Replacement);
Interceptor.replace(address(0x461b6a), clientInParentReplacement);
Interceptor.replace(address(0x4623a6), centerWindowReplacement);

function materializeArgument(argument) {
  if (argument.isString) {
    const value = Memory.allocUtf8String(argument.text);
    keepAlive.push(value);
    return value;
  }
  return ptr(argument.word >>> 0);
}

function materializeRectangle(rectangleValue) {
  const value = Memory.alloc(16);
  for (let index = 0; index < 4; index += 1) {
    value.add(index * 4).writeS32(rectangleValue[index] | 0);
  }
  keepAlive.push(value);
  return value;
}

const results = new Array(vectors.length);
for (let index = 0; index < vectors.length; index += 1) {
  const vector = vectors[index];
  if (vector.operation !== 0x461ddc) continue;
  reset(vector);
  const format = Memory.allocUtf8String(vector.format);
  keepAlive.push(format);
  const values = [ptr(vector.window >>> 0), format];
  for (const argument of vector.arguments) {
    values.push(materializeArgument(argument));
  }
  const entry = new NativeFunction(address(0x461ddc), 'void',
                                   values.map(() => 'pointer'), 'mscdecl');
  keepAlive.push(entry);
  entry(...values);
  const memory = '0'.repeat(256);
  results[index] = 'name=' + vector.case + ' memory=' + memory +
      ' events=' + events;
}

Interceptor.replace(address(0x461ddc), formatWindowTextReplacement);
for (let index = 0; index < vectors.length; index += 1) {
  const vector = vectors[index];
  if (vector.operation !== 0x470e93) continue;
  try {
    reset(vector);
    moduleBase.add(0x4b6a68 - 0x400000)
        .writePointer(ptr(vector.main_window >>> 0));
    const receiver = Memory.alloc(0x80);
    receiver.writeByteArray(new Uint8Array(0x80));
    receiver.add(4).writePointer(ptr(vector.parent >>> 0));
    const entry = new NativeFunction(address(0x470e93), 'void',
                                     ['pointer', 'pointer'], 'fastcall');
    keepAlive.push(entry);
    entry(receiver, ptr(0));
    const memory = fixedBytesHex(receiver, 0x80);
    results[index] = 'name=' + vector.case + ' memory=' + memory +
        ' events=' + events;
  } catch (error) {
    send({error: JSON.stringify({case: vector.case, events: events,
                                 message: String(error),
                                 stack: error.stack || ''})});
  }
}
send({rows: results, done: true});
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


def word(value):
  return int(value, 16)


def signed_word(value):
  result = word(value)
  return result - 0x100000000 if result & 0x80000000 else result


def parse_argument(field):
  if len(field) < 3 or field[1] != ':':
    raise ValueError('malformed dialog argument')
  if field[0] == 'n':
    return {'isString': False, 'word': word(field[2:]), 'text': ''}
  if field[0] == 's':
    return {'isString': True, 'word': 0, 'text': field[2:]}
  raise ValueError('unknown dialog argument type')


def rectangle(row, prefix):
  return [signed_word(row[prefix + '_' + side])
          for side in ('left', 'top', 'right', 'bottom')]


def load_vectors(path):
  result = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      count = word(row['arg_count'])
      arguments = [parse_argument(row['arg' + str(index)])
                   for index in range(count)]
      result.append({
          'case': row['case'],
          'operation': word(row['operation']),
          'window': word(row['window']),
          'set_text_result': signed_word(row['set_text_result']),
          'format': row['format'],
          'arguments': arguments,
          'receiver': word(row['receiver']),
          'parent': word(row['parent']),
          'created_first': word(row['created_first']),
          'dialog_first': word(row['dialog_first']),
          'dialog_second': word(row['dialog_second']),
          'dialog_show': word(row['dialog_show']),
          'main_window': word(row['main_window']),
          'dialog_rectangle': rectangle(row, 'dialog'),
          'client_rectangle': rectangle(row, 'client'),
          'control_rectangle': rectangle(row, 'control'),
          'text_rectangle': rectangle(row, 'text'),
          'parent_rectangle': rectangle(row, 'parent'),
          'base_units': word(row['base_units']),
          'item2_first': word(row['item2_first']),
          'item2_second': word(row['item2_second']),
          'item59d_first': word(row['item59d_first']),
          'item59d_second': word(row['item59d_second']),
          'item59d_third': word(row['item59d_third']),
          'set_position_result': signed_word(row['set_position_result']),
          'client_result': signed_word(row['client_result']),
          'field473140_result': word(row['field473140_result']),
          'field472840_result': word(row['field472840_result']),
          'show_result': signed_word(row['show_result']),
      })
  return result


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
      errors.append(json.dumps(message, ensure_ascii=False, sort_keys=True))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      else:
        payloads.append(payload)
      finished.set()

  import_names = (
      'CreateDialogParamA', 'GetWindowRect', 'GetClientRect', 'GetDlgItem',
      'GetDialogBaseUnits', 'SetWindowPos', 'ShowWindow', 'wvsprintfA',
      'SetWindowTextA')
  iat = {name: find_import_iat(executable, name) for name in import_names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('dialog resize worker produced no snapshot')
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
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--case')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector['case'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(vectors_path)]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(command, check=True, capture_output=True,
                             text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        print(f'mismatch at row {index}: C++={cxx_rows[index]!r} '
              f'native={native_rows[index]!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'window-dialog-resize',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00461DDC', '0x00470E93'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window-dialog-resize snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
