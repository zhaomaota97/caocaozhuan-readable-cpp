#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_selection_notification.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x00469ECB,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
let current = null;
let receiverBase = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const getItem = new NativeCallback((dialog, control) => {
  event('item=' + hex32(offset(dialog)) + ':' + hex32(control));
  return receiverBase.add(0x1000 + u32(control) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  const prefix = 'message=' + hex32(offset(window)) + ':' + hex32(message) +
      ':' + hex32(wparam) + ':';
  if (message === 0x148) {
    lparam.writePointer(receiverBase.add(current.itemState));
    event(prefix + 'pointer');
    return current.stateResult | 0;
  }
  event(prefix + hex32(lparam));
  if (message === 0x147) return current.first | 0;
  if (message === 0x146) return current.second | 0;
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const enable = new NativeCallback((window, enabled) => {
  event('enable=' + hex32(offset(window)) + ':' + hex32(enabled));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const focus = new NativeCallback(() => {
  event(current.focusMatch ? 'focus=match' : 'focus=other');
  return current.focusMatch
      ? (current.window ? receiverBase.add(0x300) : receiverBase.add(0x2128))
      : receiverBase.add(0x700);
}, 'pointer', [], 'stdcall');

const setEnabled = new NativeCallback((receiver, enabled) => {
  event('setEnabled=' + hex32(offset(receiver)) + ':' + hex32(enabled));
}, 'void', ['pointer', 'int'], 'thiscall');
const sound = new NativeCallback((state, index) => {
  event('sound=' + hex32(index));
}, 'void', ['pointer', 'int'], 'thiscall');
const overview = new NativeCallback(receiver => {
  event('overview=' + hex32(offset(receiver)));
  return 1;
}, 'uint', ['pointer'], 'thiscall');
const container = new NativeCallback((object, count, first, itemOffset) => {
  event('container=' + hex32(itemOffset) + ':' + hex32(first) + ':' +
        hex32(count));
  return receiverBase.add(0x1200);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const recordWidth = new NativeCallback(record => {
  event('width=' + hex32(offset(record)));
  return current.width | 0;
}, 'int', ['pointer'], 'thiscall');
const decode = new NativeCallback((resource, index, output) => {
  event('decode=' + hex32(index) + ':' + hex32(offset(output)));
  return current.width;
}, 'uint', ['pointer', 'int', 'pointer'], 'thiscall');

const selectSurface = new NativeCallback(surface => {
  event('surface=' + hex32(surface));
}, 'void', ['int'], 'mscdecl');
const setMode = new NativeCallback(mode => {
  event('mode=' + hex32(mode));
}, 'void', ['uint'], 'mscdecl');
const configure = new NativeCallback((state, color, tail) => {
  event('configure=' + hex32(state) + ':' + hex32(color) + ':' + hex32(tail));
}, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const probe = new NativeCallback(object => {
  event('probe');
  return receiverBase.add(0x1400);
}, 'pointer', ['pointer'], 'thiscall');
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  event('draw=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(offset(bitmap)));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const updateDetails = new NativeCallback((receiver, slot) => {
  event('details=' + hex32(offset(receiver)) + ':' + hex32(slot & 0xff));
}, 'void', ['pointer', 'uint'], 'thiscall');
const virtualMethod = new NativeCallback(object => {
  event('virtual=' + hex32(offset(object)));
}, 'void', ['pointer'], 'thiscall');
keepAlive.push(getItem, sendMessage, enable, focus, setEnabled, sound,
               overview, container, recordWidth, decode, selectSurface,
               setMode, configure, probe, draw, updateDetails, virtualMethod);

replaceIat('GetDlgItem', getItem);
replaceIat('SendMessageA', sendMessage);
replaceIat('EnableWindow', enable);
replaceIat('GetFocus', focus);
Interceptor.replace(address(0x4698dd), setEnabled);
Interceptor.replace(address(0x4698af), overview);
Interceptor.replace(address(0x4746ad), sound);
Interceptor.replace(address(0x47fa40), container);
Interceptor.replace(address(0x4075a7), recordWidth);
Interceptor.replace(address(0x41fc89), decode);
Interceptor.replace(address(0x47cae3), selectSurface);
Interceptor.replace(address(0x47d1ca), setMode);
Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x40e090), probe);
Interceptor.replace(address(0x47e09b), draw);
Interceptor.replace(address(0x46942a), updateDetails);
Interceptor.flush();

const notify = new NativeFunction(
    address(0x469ecb), 'void', ['pointer', 'int', 'pointer'], 'thiscall');
keepAlive.push(notify);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x4000);
  receiverBase = object;
  object.writeByteArray(new Array(0x4000).fill(0xa5));
  object.add(0x04).writePointer(object.add(0x300));
  object.add(0x20).writePointer(object.add(vector.current));
  object.add(0x24).writePointer(object.add(0x900));
  object.add(0x900).writePointer(object.add(0xa00));
  object.add(0xa54).writePointer(virtualMethod);
  address(0x4868e8).writeU32(vector.width);
  address(0x4868ec).writeU32(vector.height);
  notify(object, vector.code | 0, vector.window ? object.add(0x300) : NULL);
  const selected = (object.add(0x20).readPointer().toUInt32() -
                    object.toUInt32()) >>> 0;
  return events + 'selected=' + hex32(selected);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError('action dialog selection-notification vector file is empty')
  return [{
      'name': row['name'],
      'code': int(row['code'], 16),
      'window': int(row['window'], 16) != 0,
      'first': int(row['first'], 16),
      'second': int(row['second'], 16),
      'stateResult': int(row['stateResult'], 16),
      'itemState': int(row['itemState'], 16),
      'current': int(row['current'], 16),
      'focusMatch': int(row['focusMatch'], 16) != 0,
      'width': int(row['width'], 16),
      'height': int(row['height'], 16),
  } for row in rows]


def find_import_iat(executable, imported_name):
  import pefile
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  wanted = imported_name.encode('ascii')
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == wanted:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory, iat):
  import frida
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or message.get('description', ''))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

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
    if finished.wait(45) is False:
      raise RuntimeError('action dialog selection-notification worker produced no snapshot')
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
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  iat = {name: find_import_iat(executable, name)
         for name in ('GetDlgItem', 'SendMessageA', 'EnableWindow', 'GetFocus')}
  native_rows = run_native(vectors, executable, working_directory, iat)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["name"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-selection-notification',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'procedures': [f'0x{value:08X}' for value in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print(f'PASS: {len(vectors)} action-dialog selection-notification snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())




