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
DEFAULT_VECTORS = (ROOT / "tests" / "vectors" /
                   "settings_window_initialization.tsv")
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function event(text) { events += text + ';'; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function stringHex(pointer) {
  let output = '';
  for (let index = 0; index < 64; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) return output;
    output += hex32(value).slice(6);
  }
  throw new Error('settings tab text exceeded 63 bytes');
}

const getDlgItem = new NativeCallback((_window, identifier) => {
  event('item=' + hex32(identifier) + ':' + hex32(current.parent));
  return ptr(current.parent >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');

const sendDlgItemMessage = new NativeCallback(
    (window, identifier, message, wparam, lparam) => {
  let text = 'send=' + pointerHex(window) + ':' + hex32(identifier) + ':' +
             hex32(message) + ':' + hex32(wparam) + ':';
  if ((message >>> 0) === 0x1307) {
    text += 'flag=' + hex32(lparam.readU32());
  } else {
    text += hex32(lparam.toUInt32());
  }
  event(text);
  return 0;
}, 'int', ['pointer', 'int', 'uint', 'uint', 'pointer'], 'stdcall');

const getWindowLong = new NativeCallback((_window, index) => {
  event('long=' + hex32(current.window) + ':' + hex32(index) + ':' +
        hex32(current.instance));
  return current.instance | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const createDialog = new NativeCallback(
    (instance, resource, parent, procedure, parameter) => {
  const handle = current.handles[current.create_index] >>> 0;
  event('create=' + pointerHex(instance) + ':' + pointerHex(resource) + ':' +
        pointerHex(parent) + ':' + pointerHex(procedure) + ':' +
        pointerHex(parameter) + ':' + hex32(handle));
  current.create_index += 1;
  return ptr(handle);
}, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'],
   'stdcall');

const initializeTextObject = new NativeCallback(object => {
  event('init=' + pointerHex(object));
  return object;
}, 'pointer', ['pointer'], 'thiscall');

const appendExitCallback = new NativeCallback(callback => {
  event('append=' + hex32(callback));
  return 0;
}, 'int', ['uint'], 'mscdecl');

const installWindowTracker = new NativeCallback((holder, window) => {
  event('install=' + pointerHex(holder) + ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');

const copyString = new NativeCallback((destination, source) => {
  const result = destination;
  for (;;) {
    const value = source.readU8();
    destination.writeU8(value);
    source = source.add(1);
    destination = destination.add(1);
    if (value === 0) break;
  }
  event('copy=' + stringHex(result));
  return result;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const selectTab = new NativeCallback(tab => {
  current.last_select = tab | 0;
  event('select=' + hex32(tab));
}, 'void', ['int'], 'mscdecl');

const refreshPanel = new NativeCallback((record, window) => {
  event('refresh=' + pointerHex(record) + ':' + pointerHex(window));
}, 'void', ['pointer', 'pointer'], 'thiscall');

keepAlive.push(getDlgItem, sendDlgItemMessage, getWindowLong, createDialog,
               initializeTextObject, appendExitCallback,
               installWindowTracker, copyString, selectTab, refreshPanel);
replaceIat('GetDlgItem', getDlgItem);
replaceIat('SendDlgItemMessageA', sendDlgItemMessage);
replaceIat('GetWindowLongA', getWindowLong);
replaceIat('CreateDialogParamA', createDialog);
Interceptor.replace(address(0x40e290), initializeTextObject);
Interceptor.replace(address(0x481100), appendExitCallback);
Interceptor.replace(address(0x46280a), installWindowTracker);
Interceptor.replace(address(0x481190), copyString);
Interceptor.replace(address(0x4790da), selectTab);
Interceptor.replace(address(0x478688), refreshPanel);

const initializeSettingsWindow = new NativeFunction(
    address(0x478f7b), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(initializeSettingsWindow);

function prepareState(vector) {
  current = Object.assign({}, vector);
  current.create_index = 0;
  current.last_select = 0;
  address(0x4b6bbc).writeU8(vector.initial_flag & 0xff);
  address(0x48e9a8).writeU32(vector.selected >>> 0);
  address(0x4b6a90).writePointer(ptr(vector.main_panel >>> 0));
  const sentinels = [0x11111111, 0x22222222, 0x33333333,
                     0x44444444, 0x55555555];
  for (let index = 0; index < 5; index += 1) {
    address(0x4b6ba8 + index * 4).writeU32(sentinels[index]);
  }
}

function snapshot(vector) {
  events = '';
  prepareState(vector);
  initializeSettingsWindow(ptr(vector.action_record >>> 0),
                           ptr(vector.window >>> 0));
  let handles = [];
  for (let index = 0; index < 5; index += 1) {
    handles.push(hex32(address(0x4b6ba8 + index * 4).readU32()));
  }
  return 'name=' + vector.case_name + ' trace=' + events +
      ' flag=' + hex32(address(0x4b6bbc).readU8()) +
      ' tabs=' + handles.join(',') +
      ' selected=' + hex32(address(0x48e9a8).readU32()) +
      ' last-select=' + hex32(current.last_select);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? '' : current.case_name});
}
'''

HEX_FIELDS = (
    "initial_flag", "selected", "action_record", "window", "parent",
    "instance", "main_panel", "handle0", "handle1", "handle2", "handle3",
    "handle4",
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
      source_field = 'init_flag' if field == 'initial_flag' else field
      vector[field] = int(row[source_field], 16)
    vector['handles'] = [vector['handle0'], vector['handle1'],
                         vector['handle2'], vector['handle3'],
                         vector['handle4']]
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

  names = ('GetDlgItem', 'SendDlgItemMessageA', 'GetWindowLongA',
           'CreateDialogParamA')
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
      raise RuntimeError('settings-window worker produced no snapshot')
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
      'suite': 'settings-window-initialization',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00478F7B'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' settings-window snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
