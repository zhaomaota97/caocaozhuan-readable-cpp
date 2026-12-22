#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_unit_details.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046942A,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const fixedText = new Set([0x486ac4, 0x486ad0, 0x4b6914, 0x4b6918,
                           0x4b691c, 0x4b6920, 0x4b6924]);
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
  return (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index++) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const lookup = new NativeCallback((controller, action) => {
  event('lookup=' + hex32(offset(controller)) + ':' +
        hex32(action & 0xff));
  return current.lookup & 0xff;
}, 'int', ['pointer', 'uint'], 'thiscall');
const first = new NativeCallback((controller, action) => {
  event('first=' + hex32(offset(controller)) + ':' + hex32(action & 0xff));
  return current.first & 0xff;
}, 'int', ['pointer', 'uint'], 'thiscall');
const second = new NativeCallback((controller, action) => {
  event('second=' + hex32(offset(controller)) + ':' + hex32(action & 0xff));
  return current.second & 0xff;
}, 'int', ['pointer', 'uint'], 'thiscall');
const getItem = new NativeCallback((dialog, control) => {
  event('item=' + hex32(offset(dialog)) + ':' + hex32(control));
  return receiverBase.add(0x1000 + u32(control) * 4);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const setText = new NativeCallback((window, text) => {
  event_begin();
  if (fixedText.has(text.toUInt32())) {
    event('text=' + hex32(offset(window)) + ':fixed=' + hex32(text));
  } else {
    event('text=' + hex32(offset(window)) + ':str=' +
          text.readUtf8String());
  }
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
function event_begin() {}
const formatText = new NativeCallback((window, format, argument) => {
  event('format=' + hex32(offset(window)) + ':' + hex32(format) + ':' +
        hex32(argument));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const initializeThree = new NativeCallback((object, firstValue, secondValue,
                                           thirdValue) => {
  event('progress=' + hex32(offset(object)) + ':' + hex32(firstValue) + ':' +
        hex32(secondValue) + ':' + hex32(thirdValue));
}, 'void', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const getRectangle = new NativeCallback((window, rectangle) => {
  event('rect=' + hex32(offset(window)));
  rectangle.writeS32(10);
  rectangle.add(4).writeS32(20);
  rectangle.add(8).writeS32(30);
  rectangle.add(12).writeS32(40);
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const invalidate = new NativeCallback((window, rectangle, erase) => {
  event('invalidate=' + hex32(offset(window)) + ':' +
        hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + hex32(erase));
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const update = new NativeCallback(window => {
  event('update=' + hex32(offset(window)));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const unitLabel = new NativeCallback((output, unit) => {
  event('unit-label=' + hex32(unit));
  output.writeUtf8String('unit=' + hex32(unit & 0xff).slice(-2));
}, 'void', ['pointer', 'int'], 'mscdecl');
const show = new NativeCallback((window, command) => {
  event('show=' + hex32(offset(window)) + ':' + hex32(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setImage = new NativeCallback((object, image) => {
  event('image=' + hex32(offset(object)) + ':' + hex32(image));
}, 'void', ['pointer', 'uint'], 'thiscall');
const conditionImage = new NativeCallback(condition => {
  event('condition=' + hex32(condition));
  return current.condition_image & 0xff;
}, 'int', ['pointer'], 'thiscall');
const identity = new NativeCallback(pointer => {
  event('identity=' + hex32(pointer));
  return pointer;
}, 'pointer', ['pointer'], 'thiscall');
const formatDetail = new NativeCallback((output, unit, field) => {
  event('detail=' + hex32(unit) + ':' + hex32(field & 0xff));
  output.writeUtf8String('detail=' + hex32(unit & 0xff).slice(-2) + ':' +
                         hex32(field & 0xff).slice(-2));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(lookup, first, second, getItem, setText, formatText,
               initializeThree, getRectangle, invalidate, update, unitLabel,
               show, setImage, conditionImage, identity, formatDetail);

replaceIat('GetDlgItem', getItem);
replaceIat('SetWindowTextA', setText);
replaceIat('InvalidateRect', invalidate);
replaceIat('UpdateWindow', update);
replaceIat('ShowWindow', show);
Interceptor.replace(address(0x4065f0), lookup);
Interceptor.replace(address(0x4095e0), first);
Interceptor.replace(address(0x409680), second);
Interceptor.replace(address(0x461ddc), formatText);
Interceptor.replace(address(0x461448), initializeThree);
Interceptor.replace(address(0x461b6a), getRectangle);
Interceptor.replace(address(0x462174), unitLabel);
Interceptor.replace(address(0x4633cf), setImage);
Interceptor.replace(address(0x472c70), conditionImage);
Interceptor.replace(address(0x45f710), identity);
Interceptor.replace(address(0x462005), formatDetail);
Interceptor.flush();

const updateDetails = new NativeFunction(
    address(0x46942a), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(updateDetails);

function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x4000);
  receiverBase = object;
  object.writeByteArray(new Array(0x4000).fill(0xa5));
  object.add(0x04).writePointer(object.add(0x300));
  object.add(0x20).writePointer(object.add(0x100));
  updateDetails(object, vector.action >>> 0);
  return events + 'state=' + hex32(fnv1a(object.add(0x30), 0x6d0));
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
    raise ValueError('action dialog unit details vector file is empty')
  return [{
      'name': row['name'],
      'action': int(row['action'], 16),
      'lookup': int(row['lookup'], 16),
      'first': int(row['first'], 16),
      'second': int(row['second'], 16),
      'condition_image': int(row['condition_image'], 16),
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
      raise RuntimeError('action dialog unit details worker produced no snapshot')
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
         for name in ('GetDlgItem', 'SetWindowTextA', 'InvalidateRect',
                      'UpdateWindow', 'ShowWindow')}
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
        mismatch = next((offset for offset, (left, right) in
                         enumerate(zip(actual, expected)) if left != right),
                        min(len(actual), len(expected)))
        print(f'mismatch at row {index}: {vectors[index]["name"]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        print(f'character: {mismatch}')
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'action-dialog-unit-details',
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
  print(f'PASS: {len(vectors)} action dialog unit detail snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
