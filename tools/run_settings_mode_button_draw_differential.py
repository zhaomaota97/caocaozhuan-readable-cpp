#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'settings_mode_button_draw.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0045BD05,)

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function pointerValue(value) {
  if (value === null || value === undefined) return 0;
  if (typeof value === 'number') return value >>> 0;
  return parseInt(value.toString(), 16) >>> 0;
}
function hex32(value) {
  return pointerValue(value).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);

  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const optionalHeader = ntHeaders.add(20);
  const importDirectory = optionalHeader.add(0x60 + 8);
  const importRva = importDirectory.readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');

  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;

    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        if ((thunk & 0x80000000) !== 0) {
          throw new Error('unexpected WINMM ordinal import');
        }
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

let requestedControlId = 0;
let controlIdCalls = 0;
const getControlId = new NativeCallback(
    (control) => {
      controlIdCalls++;
      return requestedControlId >>> 0;
    }, 'uint', ['pointer'], 'stdcall');
const drawButton = new NativeFunction(
    address(0x45bd05), 'void',
    ['pointer', 'pointer', 'pointer'], 'thiscall');
keepAlive.push(getControlId, drawButton);

const drawRecord = Memory.alloc(8 * 4);
drawRecord.writeByteArray(new Array(8 * 4).fill(0));
const recordDraw = new NativeCallback(
    (deviceContext, control, mode, parameters, rectangle) => {
      drawRecord.writeU32(1);
      drawRecord.add(4).writePointer(deviceContext);
      drawRecord.add(8).writePointer(control);
      drawRecord.add(12).writeU32(mode);
      const parameterValue = parseInt(parameters.toString(), 16) >>> 0;
      drawRecord.add(16).writeU32(parameterValue === 0 ? 0 : 1);
      if (parameterValue !== 0) {
        drawRecord.add(20).writeU32(ptr(parameterValue).readU32());
        drawRecord.add(24).writeU32(ptr(parameterValue + 4).readU32());
      }
      drawRecord.add(28).writePointer(rectangle);
    }, 'void', ['pointer', 'pointer', 'int', 'pointer', 'pointer'],
    'mscdecl');
keepAlive.push(recordDraw);

const controlIdSlot = address(0x486394);
Memory.protect(controlIdSlot, Process.pointerSize, 'rw-');
controlIdSlot.writePointer(getControlId);
const drawTarget = address(0x471981);
Memory.patchCode(drawTarget, 6, code => {
  code.writeByteArray([0xb8]);
  code.add(1).writePointer(recordDraw);
  code.add(5).writeByteArray([0xff, 0xe0]);
});

function snapshot(vector) {
  events = '';
  drawRecord.writeByteArray(new Array(8 * 4).fill(0));
  requestedControlId = vector.controlId;
  controlIdCalls = 0;
  address(0x492e1c).writePointer(ptr(vector.imageList));
  drawButton(
      ptr(0x12345678), ptr(vector.deviceContext), ptr(vector.control));
  if (controlIdCalls !== 1) {
    throw new Error('GetDlgCtrlID call count is not one');
  }
  const record = drawRecord;
  if (record.readU32() !== 1) throw new Error('draw call count is not one');
  event('control-id=' + hex32(vector.controlId));
  let text = 'draw=dc=' + hex32(record.add(4).readU32()) +
      ':control=' + hex32(record.add(8).readU32()) +
      ':mode=' + hex32(record.add(12).readU32()) + ':parameters=';
  if (record.add(16).readU32() === 0) {
    text += 'null';
  } else {
    text += hex32(record.add(20).readU32()) + ':' +
        hex32(record.add(24).readU32());
  }
  event(text + ':rectangle=' + hex32(record.add(28).readU32()));
  return events;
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
    rows = list(csv.DictReader(stream, delimiter=chr(9)))
  if len(rows) == 0:
    raise ValueError('settings mode button vector file is empty')
  return [{
      'name': row['name'],
      'controlId': int(row['control_id'], 16),
      'deviceContext': int(row['device_context'], 16),
      'control': int(row['control'], 16),
      'imageList': int(row['image_list'], 16),
  } for row in rows]


def run_native(vectors, executable, working_directory):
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
    if finished.wait(45) is False:
      raise RuntimeError('settings mode button worker produced no snapshot')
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
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else '<missing>'
      expected = native_rows[index] if index < len(native_rows) else '<missing>'
      if actual != expected:
        name = vectors[index]['name'] if index < len(vectors) else '<missing>'
        print(f'mismatch at row {index}: {name}')
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    return 1
  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'settings-mode-button-draw',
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
  print(f'PASS: {len(vectors)} settings mode button snapshots match')


if __name__ == '__main__':
  raise SystemExit(main())
