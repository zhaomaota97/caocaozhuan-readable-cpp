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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "settings_summary_window.tsv"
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

const refreshSummary = new NativeCallback((record, window) => {
  event('refresh=' + recordOffset(record) + ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');
const drawDefault = new NativeCallback((deviceContext, window, mode,
                                        rectangle) => {
  event('default=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
        ':' + hex32(mode) + ':' + pointerHex(rectangle));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const drawStyled = new NativeCallback((deviceContext, window, mode,
                                       rectangle) => {
  event('styled=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
        ':' + hex32(mode) + ':' + pointerHex(rectangle));
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const renderButtonBoundary = new NativeCallback((deviceContext, window,
                                                  record) => {
  event('button=' + recordOffset(record) + ':' + pointerHex(deviceContext) +
        ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');

const findUnit = new NativeCallback(identifier => {
  event('find=' + recordOffset(identifier) + ':' +
        hex32(current.unit_index));
  return current.unit_index & 0xff;
}, 'uint8', ['pointer'], 'thiscall');

function makeActionValue(index) {
  return new NativeCallback(record => {
    const value = current.actions[index] >>> 0;
    event('a' + index + '=' + recordOffset(record) + ':' + hex32(value));
    return value;
  }, 'uint', ['pointer'], 'thiscall');
}
function makeUnitField(index) {
  return new NativeCallback(_unit => {
    const value = current.statuses[index] & 0xff;
    event('s' + index + '=' + hex32(value));
    return value;
  }, 'uint8', ['pointer'], 'thiscall');
}
function makeUnitValue(index) {
  return new NativeCallback(_unit => {
    const value = current.unit_values[index] >>> 0;
    event('u' + index + '=' + hex32(value));
    return value;
  }, 'uint', ['pointer'], 'thiscall');
}

const getControlId = new NativeCallback(_window => {
  event('id=' + hex32(current.control));
  return current.control | 0;
}, 'int', ['pointer'], 'stdcall');

const initializeBlock = new NativeCallback((block, first, second, third,
                                             count) => {
  event('init=' + hex32(first) + ':' + hex32(second) + ':' + hex32(third) +
        ':' + hex32(count));
  return block;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');

const getClientRectangle = new NativeCallback((window, rectangle) => {
  for (let index = 0; index < 4; index += 1) {
    rectangle.add(index * 4).writeS32(current.rectangle[index]);
  }
  event('rect=' + pointerHex(window) + ':' +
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
  event('render=' + pointerHex(deviceContext) + ':' + pointerHex(text) + ':' +
        hex32(mode));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'],
   'thiscall');

const actionCallbacks = [0, 1, 2, 3, 4].map(makeActionValue);
const fieldCallbacks = [0, 1, 2, 3, 4].map(makeUnitField);
const valueCallbacks = [0, 1, 2, 3, 4].map(makeUnitValue);

keepAlive.push(refreshSummary, drawDefault, drawStyled, renderButtonBoundary,
               findUnit, getControlId, initializeBlock, getClientRectangle,
               configureBlock, renderText, ...actionCallbacks,
               ...fieldCallbacks, ...valueCallbacks);
replaceIat('GetDlgCtrlID', getControlId);
replaceIat('GetClientRect', getClientRectangle);
Interceptor.replace(address(0x476987), refreshSummary);
Interceptor.replace(address(0x47128b), drawDefault);
Interceptor.replace(address(0x47158b), drawStyled);
Interceptor.replace(address(0x476b85), renderButtonBoundary);
Interceptor.replace(address(0x477adc), findUnit);
const actionAddresses = [0x407126, 0x407188, 0x407157, 0x4071b9, 0x4071ea];
const fieldAddresses = [0x41df90, 0x41dfd0, 0x41dfb0, 0x41dff0, 0x41e010];
const valueAddresses = [0x43f4fe, 0x43f5e3, 0x43f595, 0x43f631, 0x43f67f];
for (let index = 0; index < 5; index += 1) {
  Interceptor.replace(address(actionAddresses[index]), actionCallbacks[index]);
  Interceptor.replace(address(fieldAddresses[index]), fieldCallbacks[index]);
  Interceptor.replace(address(valueAddresses[index]), valueCallbacks[index]);
}
Interceptor.replace(address(0x4613f3), initializeBlock);
Interceptor.replace(address(0x461448), configureBlock);
Interceptor.replace(address(0x46146f), renderText);

const dispatchSummaryWindow = new NativeFunction(
    address(0x476adf), 'int', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const renderSummaryButton = new NativeFunction(
    address(0x476b85), 'void', ['pointer', 'pointer', 'pointer'], 'mscdecl');
keepAlive.push(dispatchSummaryWindow, renderSummaryButton);

function prepareState(vector) {
  current = Object.assign({}, vector);
  address(0x4b7504).writeU32(vector.selected >>> 0);
  for (let index = 0; index < 8; index += 1) {
    address(0x4b6cf0 + index * 4).writeU32(vector.record_index >>> 0);
  }
  recordBase.writeByteArray(new Uint8Array(0x800));
}

function snapshotDispatcher(vector) {
  events = '';
  prepareState(vector);
  dispatchSummaryWindow(ptr(vector.window >>> 0), vector.message >>> 0,
                        vector.device_context >>> 0, vector.target >>> 0);
  return 'name=' + vector.case_name + ' trace=' + events;
}

function snapshotButton(vector) {
  events = '';
  prepareState(vector);
  const record = recordBase.add(vector.record_index * 0x48);
  renderSummaryButton(ptr(vector.device_context >>> 0),
                      ptr(vector.target >>> 0), record);
  return 'name=' + vector.case_name + ' trace=' + events;
}

try {
  const dispatcherVectors = vectors.filter(v => v.function === 0x00476ADF);
  const buttonVectors = vectors.filter(v => v.function === 0x00476B85);
  const dispatcherRows = dispatcherVectors.map(snapshotDispatcher);
  Interceptor.revert(address(0x476b85));
  const buttonRows = buttonVectors.map(snapshotButton);
  send({rows: dispatcherRows.concat(buttonRows), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? '' : current.case_name});
}
'''

HEX_FIELDS = (
    "function", "message", "selected", "record_index", "unit", "control",
    "window", "device_context", "target", "rect0", "rect1", "rect2",
    "rect3", "a0", "a1", "a2", "a3", "a4", "s0", "s1", "s2", "s3", "s4",
    "u0", "u1", "u2", "u3", "u4",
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
      source_field = 'unit' if field == 'unit' else field
      vector[field] = int(row[source_field], 16)
    vector['unit_index'] = vector['unit']
    vector['control'] = vector['control']
    vector['rectangle'] = [vector['rect0'], vector['rect1'],
                           vector['rect2'], vector['rect3']]
    vector['actions'] = [vector['a0'], vector['a1'], vector['a2'],
                         vector['a3'], vector['a4']]
    vector['statuses'] = [vector['s0'], vector['s1'], vector['s2'],
                          vector['s3'], vector['s4']]
    vector['unit_values'] = [vector['u0'], vector['u1'], vector['u2'],
                             vector['u3'], vector['u4']]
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

  names = ('GetDlgCtrlID', 'GetClientRect')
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
      raise RuntimeError('settings-summary worker produced no snapshot')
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
      'suite': 'settings-summary-window',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00476ADF', '0x00476B85'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' settings-summary snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
