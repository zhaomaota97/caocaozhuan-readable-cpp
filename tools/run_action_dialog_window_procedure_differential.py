#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_dialog_window_procedure.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0046AA02,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let receiverBase = null;
let events = '';
function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return typeof value === 'number' ? value >>> 0 : value.toUInt32(); }
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) { return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0; }
function pointerOrConstant(value) { return value < 0x10000 ? value : offset(ptr(value)); }
function pointerAt(value) { return value === 0 ? ptr(0) : receiverBase.add(value); }
function makeThiscallCallbackWrapper(callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1) code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3); else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function replaceImport(rva, callback) {
  const slot = moduleBase.add(rva - 0x400000);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}
const initialize = new NativeCallback(receiver => { event('initialize=' + hex32(offset(receiver))); }, 'void', ['pointer'], 'mscdecl');
const dispatchWindow = new NativeCallback((subobject, window, message, wparam, lparam) => {
  const value = offset(subobject);
  const result = value === 0x0c ? current.frontResult : current.backResult;
  event('window=' + hex32(value) + ':' + hex32(offset(window)) + ':' + hex32(message) + ':' + hex32(wparam) + ':' + hex32(pointerOrConstant(lparam)) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'thiscall');
const secondary = new NativeCallback((subobject, value) => {
  if (current.message === 2) event('store=' + hex32(offset(subobject)) + ':' + hex32(value));
  else event('prepare=' + hex32(offset(subobject)) + ':' + hex32(offset(ptr(value))));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const finish = new NativeCallback(subobject => { event('finish=' + hex32(offset(subobject))); }, 'void', ['pointer'], 'mscdecl');
const close = new NativeCallback((receiver, mode) => { event('close=' + hex32(offset(receiver)) + ':' + hex32(mode & 0xff)); }, 'void', ['pointer', 'uint'], 'mscdecl');
const beginMouse = new NativeCallback((subobject, wparam, low, high) => {
  event('begin-mouse=' + hex32(offset(subobject)) + ':' + hex32(wparam) + ':' + hex32(low & 0xffff));
  return current.beginResult;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const reset = new NativeCallback(() => { event('reset'); }, 'void', [], 'mscdecl');
const paint = new NativeCallback((subobject, lparam) => {
  event('paint=' + hex32(offset(subobject)) + ':' + hex32(offset(ptr(lparam))));
  return current.paintResult;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const sizing = new NativeCallback((subobject, wparam, lparam) => {
  event('sizing=' + hex32(offset(subobject)) + ':' + hex32(wparam) + ':' + hex32(offset(ptr(lparam))));
  return current.sizingResult;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const step = new NativeCallback((subobject, delta) => { event('step=' + hex32(offset(subobject)) + ':' + hex32(delta)); }, 'void', ['pointer', 'int'], 'mscdecl');
const notify = new NativeCallback((subobject, code, window) => { event('notify=' + hex32(offset(subobject)) + ':' + hex32(code) + ':' + hex32(offset(window))); }, 'void', ['pointer', 'uint', 'pointer'], 'mscdecl');
const updateMouse = new NativeCallback((subobject, wparam, low, high) => {
  event('update-mouse=' + hex32(offset(subobject)) + ':' + hex32(wparam) + ':' + hex32(low & 0xffff));
  return current.updateResult;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const getCapture = new NativeCallback(() => { event('get-capture'); return pointerAt(current.captureMatches ? 0x300 : 0x380); }, 'pointer', [], 'stdcall');
const increment = new NativeCallback(subobject => { event('increment=' + hex32(offset(subobject))); }, 'void', ['pointer'], 'mscdecl');
const hitTest = new NativeCallback(subobject => { event('hit=' + hex32(offset(subobject))); return current.hitResult & 0xff; }, 'uint8', ['pointer'], 'mscdecl');
const decrement = new NativeCallback(subobject => { event('decrement=' + hex32(offset(subobject))); }, 'void', ['pointer'], 'mscdecl');
const color = new NativeCallback((subobject, wparam, lparam) => { event('color=' + hex32(offset(subobject)) + ':' + hex32(wparam) + ':' + hex32(offset(ptr(lparam)))); return 1; }, 'uint', ['pointer', 'uint', 'uint'], 'thiscall');
const leftUp = new NativeCallback((subobject, selection) => { event('left-up=' + hex32(offset(subobject)) + ':' + hex32(selection)); }, 'void', ['pointer', 'uint8'], 'thiscall');
const rightUp = new NativeCallback((subobject, selection) => { event('right-up=' + hex32(offset(subobject)) + ':' + hex32(selection)); }, 'void', ['pointer', 'uint8'], 'thiscall');
const sendMessage = new NativeCallback((window, message, _wparam, _lparam) => { event('send=' + hex32(offset(window)) + ':' + hex32(message)); return current.sendResult; }, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');
const endDialog = new NativeCallback((window, result) => { event('end-dialog=' + hex32(offset(window)) + ':' + hex32(result)); return result; }, 'int', ['pointer', 'int'], 'stdcall');
keepAlive.push(initialize, dispatchWindow, secondary, finish, close, beginMouse, reset, paint, sizing, step, notify, updateMouse, getCapture, increment, hitTest, decrement, color, leftUp, rightUp, sendMessage, endDialog);
Interceptor.replace(address(0x46aeb8), makeThiscallCallbackWrapper(initialize, 0, 0));
Interceptor.replace(address(0x44f960), makeThiscallCallbackWrapper(secondary, 1, 1));
Interceptor.replace(address(0x469c60), makeThiscallCallbackWrapper(finish, 0, 0));
Interceptor.replace(address(0x46af6e), makeThiscallCallbackWrapper(close, 1, 1));
Interceptor.replace(address(0x46a7e8), makeThiscallCallbackWrapper(beginMouse, 3, 3));
Interceptor.replace(address(0x469e77), reset);
Interceptor.replace(address(0x46a1a3), makeThiscallCallbackWrapper(paint, 1, 1));
Interceptor.replace(address(0x46a118), makeThiscallCallbackWrapper(sizing, 2, 2));
Interceptor.replace(address(0x469adc), makeThiscallCallbackWrapper(step, 1, 1));
Interceptor.replace(address(0x469ecb), makeThiscallCallbackWrapper(notify, 2, 2));
Interceptor.replace(address(0x46a852), makeThiscallCallbackWrapper(updateMouse, 3, 3));
Interceptor.replace(address(0x46a72e), makeThiscallCallbackWrapper(increment, 0, 0));
Interceptor.replace(address(0x469b7e), makeThiscallCallbackWrapper(hitTest, 0, 0));
Interceptor.replace(address(0x46a75c), makeThiscallCallbackWrapper(decrement, 0, 0));
replaceImport(0x486384, getCapture);
replaceImport(0x4862f4, sendMessage);
replaceImport(0x4862d4, endDialog);
Interceptor.flush();
const invoke = new NativeFunction(address(0x46aa02), 'uint', ['pointer', 'pointer', 'uint', 'uint', 'pointer'], 'thiscall');
keepAlive.push(invoke);
function snapshot(vector) {
  current = vector;
  events = '';
  const object = Memory.alloc(0x5000);
  receiverBase = object;
  object.writeByteArray(new Uint8Array(0x5000).fill(0xa5));
  const window = object.add(0x300);
  object.writePointer(window);
  object.add(4).writePointer(window);
  object.add(0x400).writePointer(object.add(0x800));
  object.add(0x408).writeU32(vector.notifyCode >>> 0);
  const windowVtable = Memory.alloc(0x40);
  windowVtable.add(0x24).writePointer(dispatchWindow);
  object.add(0x0c).writePointer(windowVtable);
  object.add(0xe0).writePointer(windowVtable);
  const actionVtable = Memory.alloc(0x40);
  actionVtable.writePointer(color);
  actionVtable.add(8).writePointer(leftUp);
  actionVtable.add(12).writePointer(rightUp);
  object.add(0x1b0).writePointer(actionVtable);
  const lparam = vector.message === 0x4e ? object.add(0x400) : pointerAt(vector.lparamOffset);
  const result = invoke(object, window, vector.message >>> 0, vector.wparam >>> 0, lparam);
  return events + 'result=' + hex32(result);
}
try { send({done: true, rows: vectors.map(snapshot)}); } catch (error) { send({error: error.stack || String(error)}); }
'''

def sha256(path): return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe': return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')
FIELDS = (('message', 'message'), ('wparam', 'wparam'), ('lparamOffset', 'lparamOffset'), ('frontResult', 'frontResult'), ('backResult', 'backResult'), ('captureMatches', 'captureMatches'), ('hitResult', 'hitResult'), ('paintResult', 'paintResult'), ('sizingResult', 'sizingResult'), ('beginResult', 'beginResult'), ('updateResult', 'updateResult'), ('sendResult', 'sendResult'), ('notifyCode', 'notifyCode'))
def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream: rows = list(csv.DictReader(stream, delimiter='\t'))
  if len(rows) == 0: raise ValueError('action dialog window procedure vector file is empty')
  vectors = []
  for row in rows:
    vector = {'name': row['name']}
    for source, target in FIELDS: vector[target] = int(row[source], 16)
    vectors.append(vector)
  return vectors
def run_native(vectors, executable, working_directory):
  finished = threading.Event(); payloads = []; errors = []
  def on_message(message, _data):
    if message.get('type') == 'error': errors.append(message.get('stack') or message.get('description', '')); finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload: errors.append(payload['error'])
      elif payload.get('done'): payloads.append(payload)
      finished.set()
  source = FRIDA_SOURCE.replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device(); pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe'); session = None
  try:
    session = device.attach(pid); script = session.create_script(source); script.on('message', on_message); script.load()
    if not finished.wait(45): raise RuntimeError('action dialog window procedure worker produced no snapshot')
    if errors: raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    if session is not None: session.detach()
    try: device.kill(pid)
    except frida.ProcessNotFoundError: pass
def main():
  parser = argparse.ArgumentParser(); parser.add_argument('--exe', type=Path, required=True); parser.add_argument('--working-directory', type=Path); parser.add_argument('--cxx-probe', type=Path, required=True); parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS); parser.add_argument('--output', type=Path); args = parser.parse_args()
  executable = args.exe.resolve(); working_directory = (args.working_directory or executable.parent).resolve(); probe = args.cxx_probe.resolve(); vectors_path = args.vectors.resolve(); vectors = load_vectors(vectors_path); digest = sha256(executable)
  if digest != reference_digest(): raise ValueError('Ekd5.exe digest does not match the reference manifest')
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run([str(probe), str(vectors_path)], check=True, capture_output=True, text=True, encoding='utf-8'); cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'; expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        print(f'mismatch at row {index}: {vectors[index]["name"]}'); print('C++:    ' + actual); print('native: ' + expected); break
    return 1
  output_digest = hashlib.sha256(('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {'schemaVersion': 1, 'suite': 'action-dialog-window-procedure', 'nativeImage': 'Ekd5.exe', 'nativeImageSha256': digest, 'cxxProbeSha256': sha256(probe), 'vectorCount': len(vectors), 'outputSha256': output_digest, 'procedures': [f'0x{value:08X}' for value in PROCEDURES]}
  if args.output: args.output.parent.mkdir(parents=True, exist_ok=True); args.output.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} action dialog window procedure snapshots match'); print('output sha256: ' + output_digest); return 0
if __name__ == '__main__': raise SystemExit(main())
