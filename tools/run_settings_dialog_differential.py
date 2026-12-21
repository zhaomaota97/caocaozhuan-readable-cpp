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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "settings_dialog.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = moduleBase.add(0x4a1b68 - 0x400000);
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function event(text) { events += text + ';'; }
function recordOffset(pointer) {
  return hex32(pointer.toUInt32() - recordBase.toUInt32());
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const notification = Memory.alloc(12);

const drawItem = new NativeCallback((item, mode, point) => {
  event('item=' + pointerHex(item) + ':' + hex32(mode) + ':' +
        pointerHex(point));
}, 'void', ['pointer', 'int', 'pointer'], 'mscdecl');
const showWindow = new NativeCallback((window, command) => {
  event('show=' + pointerHex(window) + ':' + hex32(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setParent = new NativeCallback((child, parent) => {
  event('parent=' + pointerHex(child) + ':' + pointerHex(parent));
  return parent;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const initializeSettings = new NativeCallback((record, window) => {
  event('init=' + recordOffset(record) + ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send=' + pointerHex(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam));
  return current.tab >>> 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const selectTab = new NativeCallback(tab => {
  event('tab=' + hex32(tab));
}, 'void', ['int'], 'mscdecl');
const drawOwner = new NativeCallback((deviceContext, window, mode,
                                       rectangle) => {
  event('owner=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
        ':' + hex32(mode) + ':' + pointerHex(rectangle));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const drawBorder = new NativeCallback((deviceContext, window, mode,
                                        rectangle) => {
  event('border=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
        ':' + hex32(mode) + ':' + pointerHex(rectangle));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const drawStyled = new NativeCallback((deviceContext, window, mode,
                                        rectangle) => {
  event('styled=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
        ':' + hex32(mode) + ':' + pointerHex(rectangle));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const refresh = new NativeCallback((record, window) => {
  event('refresh=' + recordOffset(record) + ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const redraw = new NativeCallback(window => {
  event('redraw=' + pointerHex(window));
}, 'void', ['pointer'], 'mscdecl');
const reparent = new NativeCallback(window => {
  event('reparent=' + pointerHex(window));
}, 'void', ['pointer'], 'mscdecl');
const repaint = new NativeCallback(window => {
  event('repaint=' + pointerHex(window));
}, 'void', ['pointer'], 'mscdecl');
const subtract = new NativeCallback((first, second) => {
  event('sub=' + hex32(first) + ':' + hex32(second));
  return first > second ? first - second : 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const add = new NativeCallback((first, second, limit) => {
  event('add=' + hex32(first) + ':' + hex32(second) + ':' + hex32(limit));
  const sum = (first + second) >>> 0;
  return (sum | 0) > (limit | 0) ? limit : sum;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');
const renderStatsBoundary = new NativeCallback((deviceContext, control,
                                                 record) => {
  event('stats=' + recordOffset(record) + ':' +
        pointerHex(deviceContext) + ':' + pointerHex(control));
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');

const findUnit = new NativeCallback(record => {
  event('find=' + recordOffset(record) + ':' + hex32(current.unit));
  return current.unit & 0xff;
}, 'uint8', ['pointer'], 'thiscall');
const score500 = new NativeCallback(record => {
  event('score500=' + recordOffset(record) + ':' +
        hex32(current.score_500));
  return current.score_500 >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const score250 = new NativeCallback(record => {
  event('score250=' + recordOffset(record) + ':' +
        hex32(current.score_250));
  return current.score_250 >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const actionByte = new NativeCallback(record => {
  event('byte=' + recordOffset(record) + ':' + hex32(current.action_byte));
  return current.action_byte & 0xff;
}, 'uint8', ['pointer'], 'thiscall');
const testBits = new NativeCallback((_unit, mask) => {
  event('bits=' + hex32(mask));
  return (mask === 0x10 ? current.flag_10 : current.flag_04) & 0xff;
}, 'uint8', ['pointer', 'uint'], 'thiscall');
const field10 = new NativeCallback(_unit => {
  event('field10=' + hex32(current.unit_field_10));
  return current.unit_field_10 >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const field14 = new NativeCallback(_unit => {
  event('field14=' + hex32(current.unit_field_14));
  return current.unit_field_14 >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const getControlId = new NativeCallback(_control => {
  event('control=' + hex32(current.control));
  return current.control | 0;
}, 'int', ['pointer'], 'stdcall');
const initializeBlock = new NativeCallback((block, first, second, third,
                                             count) => {
  event('block=' + hex32(first) + ':' + hex32(second) + ':' +
        hex32(third) + ':' + hex32(count));
  return block;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
const getClientRectangle = new NativeCallback((control, rectangle) => {
  for (let index = 0; index < 4; index += 1) {
    rectangle.add(index * 4).writeS32(current.rectangle[index]);
  }
  event('rect=' + pointerHex(control) + ':' +
        hex32(current.rectangle[0]) + ':' + hex32(current.rectangle[1]) +
        ':' + hex32(current.rectangle[2]) + ':' +
        hex32(current.rectangle[3]));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const configureBlock = new NativeCallback((_block, first, second, third) => {
  event('configure=' + hex32(first) + ':' + hex32(second) + ':' +
        hex32(third));
  return second >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const renderText = new NativeCallback((_block, deviceContext, _rectangle,
                                       text, mode) => {
  event('render=' + pointerHex(deviceContext) + ':' + pointerHex(text) +
        ':' + hex32(mode));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'],
   'thiscall');

keepAlive.push(drawItem, showWindow, setParent, initializeSettings,
               sendMessage, selectTab, drawOwner, drawBorder, drawStyled,
               refresh, redraw, reparent, repaint, subtract, add,
               renderStatsBoundary, findUnit, score500, score250,
               actionByte, testBits, field10, field14, getControlId,
               initializeBlock, getClientRectangle, configureBlock,
               renderText);

replaceIat('ShowWindow', showWindow);
replaceIat('SetParent', setParent);
replaceIat('SendMessageA', sendMessage);
replaceIat('GetDlgCtrlID', getControlId);
replaceIat('GetClientRect', getClientRectangle);
Interceptor.replace(address(0x471fde), drawItem);
Interceptor.replace(address(0x478f7b), initializeSettings);
Interceptor.replace(address(0x4790da), selectTab);
Interceptor.replace(address(0x471981), drawOwner);
Interceptor.replace(address(0x478688), refresh);
Interceptor.replace(address(0x47963c), redraw);
Interceptor.replace(address(0x47252b), reparent);
Interceptor.replace(address(0x47257e), repaint);
Interceptor.replace(address(0x47fa9e), subtract);
Interceptor.replace(address(0x47fa89), add);
Interceptor.replace(address(0x47128b), drawBorder);
Interceptor.replace(address(0x47158b), drawStyled);
Interceptor.replace(address(0x477adc), findUnit);
Interceptor.replace(address(0x40721b), score500);
Interceptor.replace(address(0x40724a), score250);
Interceptor.replace(address(0x406650), actionByte);
Interceptor.replace(address(0x4066e0), testBits);
Interceptor.replace(address(0x472c90), field10);
Interceptor.replace(address(0x472840), field14);
Interceptor.replace(address(0x4613f3), initializeBlock);
Interceptor.replace(address(0x461448), configureBlock);
Interceptor.replace(address(0x46146f), renderText);

const dispatchDialog = new NativeFunction(
    address(0x479164), 'uint32',
    ['pointer', 'uint32', 'uint32', 'pointer'],
    'stdcall');
const renderStats = new NativeFunction(
    address(0x4794a2), 'void', ['pointer', 'pointer', 'pointer'],
    'mscdecl');
keepAlive.push(dispatchDialog, renderStats);

function prepare(vector) {
  current = Object.assign({}, vector);
  events = '';
  address(0x4b7504).writeU32(vector.selected >>> 0);
  for (let index = 0; index <= 0x200; index += 1) {
    address(0x4b6cf0 + index * 4).writeU32(vector.record_index >>> 0);
  }
  address(0x4b6cf0 + vector.next_slot * 4).writeU32(
      vector.next_record_index >>> 0);
  address(0x4b5fd0).writeU32(vector.popup >>> 0);
  address(0x4b5fd8).writeU32(vector.popup_message >>> 0);
  address(0x4b6a68).writeU32(vector.main_window >>> 0);
  address(0x4b7508).writeU32(vector.secondary_window >>> 0);
  notification.writePointer(ptr(vector.notification_control >>> 0));
  notification.add(8).writeU32(vector.notification_code >>> 0);
  recordBase.writeByteArray(new Uint8Array(0x201 * 0x48));
}

function snapshotProcedure(vector) {
  prepare(vector);
  const parameter = vector.message === 0x4e
      ? notification
      : ptr(vector.lparam >>> 0);
  dispatchDialog(ptr(vector.target >>> 0), vector.message >>> 0,
                 vector.wparam >>> 0, parameter);
  event('selected=' + hex32(address(0x4b7504).readU32()));
  return 'name=' + vector.case_name + ' trace=' + events;
}

function snapshotRender(vector) {
  prepare(vector);
  const record = recordBase.add(vector.record_index * 0x48);
  renderStats(ptr(vector.device_context >>> 0), ptr(vector.target >>> 0),
              record);
  return 'name=' + vector.case_name + ' trace=' + events;
}

try {
  const procedureVectors = vectors.filter(v => v.function === 0x00479164);
  const renderVectors = vectors.filter(v => v.function === 0x004794A2);
  Interceptor.replace(address(0x4794a2), renderStatsBoundary);
  const procedureRows = procedureVectors.map(snapshotProcedure);
  Interceptor.revert(address(0x4794a2));
  const renderRows = renderVectors.map(snapshotRender);
  send({rows: procedureRows.concat(renderRows), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? '' : current.case_name});
}
'''

HEX_FIELDS = (
    "function", "message", "selected", "record_index", "next_slot",
    "next_record_index", "wparam", "lparam", "device_context", "target",
    "popup", "popup_message", "main_window", "secondary_window",
    "notification_control", "notification_code", "tab", "unit", "control",
    "rect0", "rect1", "rect2", "rect3", "score_500", "score_250",
    "action_byte", "unit_field_10", "unit_field_14", "flag_10", "flag_04",
)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in rows:
    vector = {'case_name': row['case']}
    for field in HEX_FIELDS:
      vector[field] = int(row[field], 16)
    vector['rectangle'] = [vector['rect0'], vector['rect1'],
                           vector['rect2'], vector['rect3']]
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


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
      if 'error' in payload:
        errors.append(payload['error'] + ' case=' +
                      payload.get('caseName', '') + ' trace=' +
                      payload.get('trace', ''))
      else:
        payloads.append(payload)
      finished.set()

  names = ('ShowWindow', 'SetParent', 'SendMessageA', 'GetDlgCtrlID',
           'GetClientRect')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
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
      raise RuntimeError('settings-dialog worker produced no snapshot')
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
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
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
      'suite': 'settings-dialog',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00479164', '0x004794A2'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' settings-dialog snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
