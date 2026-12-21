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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_class_registration.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (
    0x0045FBBE, 0x0045FC27, 0x0045FC90, 0x0045FD04, 0x0045FD6D,
    0x0045FDD6, 0x0045FE3F, 0x0045FEA8, 0x0045FF11, 0x0045FF71,
    0x0045FFD1, 0x0046003A, 0x004600A3,
    0x00460103, 0x00460163, 0x004601C3, 0x0046022C,
)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const loadCursorReplacement = new NativeCallback((instance, name) => {
  trace += 'cursor=' + hex32(instance.toUInt32()) + ':' +
      hex32(name.toUInt32()) + ';';
  return ptr(current.cursor_result);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const loadIconReplacement = new NativeCallback((instance, name) => {
  trace += 'icon=' + hex32(instance.toUInt32()) + ':' +
      hex32(name.toUInt32()) + ';';
  return ptr(current.icon_result);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const registerClassReplacement = new NativeCallback((windowClass) => {
  const style = windowClass.readU32();
  const procedure = windowClass.add(4).readU32();
  const classExtra = windowClass.add(8).readU32();
  const windowExtra = windowClass.add(12).readU32();
  const instance = windowClass.add(16).readU32();
  const icon = windowClass.add(20).readU32();
  const cursor = windowClass.add(24).readU32();
  const background = windowClass.add(28).readU32();
  const menuName = windowClass.add(32).readU32();
  const className = windowClass.add(36).readU32();
  trace += 'class=' + hex32(style) + ':' + hex32(procedure) + ':' +
      hex32(classExtra) + ':' + hex32(windowExtra) + ':' + hex32(instance) +
      ':' + hex32(icon) + ':' + hex32(cursor) + ':' + hex32(background) +
      ':' + hex32(menuName) + ':' +
      ptr(className).readUtf8String() + ';';
  return current.atom_result >>> 0;
}, 'uint', ['pointer'], 'stdcall');
keepAlive.push(loadCursorReplacement, loadIconReplacement,
    registerClassReplacement);

for (const [name, rva] of Object.entries(iat)) {
  const slot = moduleBase.add(rva);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(name === 'LoadCursorA' ? loadCursorReplacement :
                    name === 'LoadIconA' ? loadIconReplacement :
                    registerClassReplacement);
}

const procedures = {
  0x45fbbe: new NativeFunction(address(0x45fbbe), 'uint', ['pointer'],
      'mscdecl'),
  0x45fc27: new NativeFunction(address(0x45fc27), 'uint', ['pointer'],
      'mscdecl'),
  0x45fc90: new NativeFunction(address(0x45fc90), 'uint', ['pointer'],
      'mscdecl'),
  0x45fd04: new NativeFunction(address(0x45fd04), 'uint', ['pointer'],
      'mscdecl'),
  0x45fd6d: new NativeFunction(address(0x45fd6d), 'uint', ['pointer'],
      'mscdecl'),
  0x45fdd6: new NativeFunction(address(0x45fdd6), 'uint', ['pointer'],
      'mscdecl'),
  0x45fe3f: new NativeFunction(address(0x45fe3f), 'uint', ['pointer'],
      'mscdecl'),
  0x45fea8: new NativeFunction(address(0x45fea8), 'uint', ['pointer'],
      'mscdecl'),
  0x45ff11: new NativeFunction(address(0x45ff11), 'uint', ['pointer'],
      'mscdecl'),
  0x45ff71: new NativeFunction(address(0x45ff71), 'uint', ['pointer'],
      'mscdecl'),
  0x45ffd1: new NativeFunction(address(0x45ffd1), 'uint', ['pointer'],
      'mscdecl'),
  0x46003a: new NativeFunction(address(0x46003a), 'uint', ['pointer'],
      'mscdecl'),
  0x4600a3: new NativeFunction(address(0x4600a3), 'uint', ['pointer'],
      'mscdecl'),
  0x460103: new NativeFunction(address(0x460103), 'uint', ['pointer'],
      'mscdecl'),
  0x460163: new NativeFunction(address(0x460163), 'uint', ['pointer'],
      'mscdecl'),
  0x4601c3: new NativeFunction(address(0x4601c3), 'uint', ['pointer'],
      'mscdecl'),
  0x46022c: new NativeFunction(address(0x46022c), 'uint', ['pointer'],
      'mscdecl'),
};

const rows = [];
for (const vector of vectors) {
  current = vector;
  trace = '';
  const result = procedures[vector.operation](ptr(vector.instance)) >>> 0;
  rows.push('name=' + vector.case + ' ret=' + hex32(result) +
      ' trace=' + trace);
}
send({done: true, rows: rows});
'''

FIELDS = ('operation', 'instance', 'atom_result', 'cursor_result',
          'icon_result')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, symbol):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for entry in image.DIRECTORY_ENTRY_IMPORT:
    for imported in entry.imports:
      if imported.name and imported.name.decode('ascii') == symbol:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError('missing import: ' + symbol)


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  return [{'case': row['case'], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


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
        errors.append(payload['error'])
      elif payload.get('done'):
        payloads.append(payload)
      finished.set()

  iat = {
      name: find_import_iat(executable, name)
      for name in ('LoadCursorA', 'LoadIconA', 'RegisterClassA')
  }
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
    if not finished.wait(45):
      raise RuntimeError('window class worker produced no snapshot')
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print(f'mismatch at row {index}: C++={actual!r} native={expected!r}')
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
        'suite': 'window-class-registration',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [f'0x{operation:08X}' for operation in PROCEDURES],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window class registration snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
