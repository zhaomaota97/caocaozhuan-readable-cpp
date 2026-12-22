#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_ROLE_RESET_VECTORS = (
    ROOT / 'tests' / 'vectors' / 'action_dialog_role_reset.tsv')
DEFAULT_RECORD_ORDER_VECTORS = (
    ROOT / 'tests' / 'vectors' / 'action_dialog_setup.tsv')
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
OPERATIONS = {
    'role-reset': {
        'vectors': DEFAULT_ROLE_RESET_VECTORS,
        'procedure': 0x0046B32A,
        'record_fill': 0x0046677D,
        'record_prefix': 'records',
        'suite': 'action-dialog-role-reset',
        'label': 'action dialog role reset',
    },
    'record-order': {
        'vectors': DEFAULT_RECORD_ORDER_VECTORS,
        'procedure': 0x0046878A,
        'record_fill': 0x00466B2D,
        'record_prefix': 'actions',
        'suite': 'action-dialog-record-order',
        'label': 'action dialog record order initialization',
    },
}

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const sendIat = __IAT__;
const focusIat = __FOCUS_IAT__;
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
  return (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  }
  return hash >>> 0;
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send=' + hex32(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam));
  return 0x76543210;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const initialize = new NativeCallback((receiver, count, values) => {
  const byteCount = count & 0xff;
  let text = 'init=' + hex32(byteCount) + ':';
  for (let index = 0; index < byteCount * 4; index += 1)
    text += values.add(index).readU8().toString(16).padStart(2, '0');
  text += 'receiver=' + hex32(offset(receiver));
  event(text);
}, 'void', ['pointer', 'uint', 'pointer'], 'mscdecl');
const reset = new NativeCallback(() => {
  event('reset=1');
}, 'void', [], 'mscdecl');
const records = new NativeCallback(
    (receiver, recordPointer, filter, predicate, fillValues) => {
      event(__RECORD_PREFIX__ + '=' + hex32(offset(recordPointer)) + ':' +
            hex32(filter) + ':' + hex32(predicate) + ':' + hex32(fillValues) +
            ';' + __RECORD_PREFIX__ + '-receiver=' + hex32(offset(receiver)));
      return 0x1234;
    }, 'int', ['pointer', 'pointer', 'uint', 'pointer', 'int'], 'mscdecl');
const currentRole = new NativeCallback((_receiver, value, condition) => {
  event('current=' + hex32(value) + ':' + hex32(condition));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const layout = new NativeCallback(() => {
  event('layout=1');
}, 'void', [], 'mscdecl');
const focus = new NativeCallback(window => {
  event('focus=' + hex32(window));
  return ptr(0x24681357);
}, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(sendMessage, initialize, reset, records, currentRole, layout,
               focus);

const sendSlot = moduleBase.add(sendIat);
Memory.protect(sendSlot, Process.pointerSize, 'rw-');
sendSlot.writePointer(sendMessage);
if (focusIat !== null) {
  const focusSlot = moduleBase.add(focusIat);
  Memory.protect(focusSlot, Process.pointerSize, 'rw-');
  focusSlot.writePointer(focus);
}
Interceptor.replace(address(0x463cfb),
                    makeThiscallCallbackWrapper(initialize, 2, 2));
Interceptor.replace(address(0x4676ef),
                    makeThiscallCallbackWrapper(reset, 0, 0));
Interceptor.replace(address(__RECORD_FILL_ADDRESS__),
                    makeThiscallCallbackWrapper(records, 4, 4));
Interceptor.replace(address(0x464d2b),
                    makeThiscallCallbackWrapper(currentRole, 2, 2));
Interceptor.replace(address(0x4640cd),
                    makeThiscallCallbackWrapper(layout, 0, 0));
Interceptor.flush();

const invokeProcedure = new NativeFunction(
    address(__PROCEDURE_ADDRESS__), 'void', ['pointer'], 'thiscall');
keepAlive.push(invokeProcedure);
function snapshot(vector) {
  current = vector;
  events = '';
  const receiver = Memory.alloc(0x700);
  receiverBase = receiver;
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.add(0x10).writeU32(vector.window >>> 0);
  receiver.add(0x14).writeU32(vector.high >>> 0);
  receiver.add(0x14).writeU8(vector.mode & 0xff);
  invokeProcedure(receiver);
  const state = fnv1a(receiver.add(0x10), 0x100);
  return events + 'state=' + hex32(state);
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


def load_vectors(path, label):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0:
    raise ValueError(label + ' vector file is empty')
  return [{
      'name': row['name'],
      'window': int(row['window'], 16),
      'mode': int(row['mode'], 16),
      'high': int(row['high'], 16),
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


def run_native(vectors, executable, working_directory, send_iat, focus_iat,
               operation):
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
            .replace('__IAT__', str(send_iat))
            .replace('__FOCUS_IAT__',
                     'null' if focus_iat is None else str(focus_iat))
            .replace('__PROCEDURE_ADDRESS__', hex(operation['procedure']))
            .replace('__RECORD_FILL_ADDRESS__', hex(operation['record_fill']))
            .replace('__RECORD_PREFIX__',
                     json.dumps(operation['record_prefix'])))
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
      raise RuntimeError(operation['label'] + ' worker produced no snapshot')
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
  parser.add_argument('--operation', choices=tuple(OPERATIONS),
                      default='role-reset')
  parser.add_argument('--vectors', type=Path)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  operation = OPERATIONS[args.operation]
  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = (args.vectors or operation['vectors']).resolve()
  vectors = load_vectors(vectors_path, operation['label'])
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')
  send_iat = find_import_iat(executable, 'SendMessageA')
  focus_iat = (find_import_iat(executable, 'SetFocus')
               if args.operation == 'role-reset' else None)
  native_rows = run_native(
      vectors, executable, working_directory, send_iat, focus_iat, operation)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index][name]}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': operation['suite'],
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'procedures': ['0x' + format(operation['procedure'], '08X')],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' ' + operation['label'] +
        ' snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
