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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'import_thunks.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let captured = null;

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

  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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

function recordDde(a0, a1, a2, a3, a4, a5, a6, a7) {
  captured.count += 1;
  const asU32 = value => typeof value === 'number' ? value >>> 0 : value.toUInt32();
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2), asU32(a3),
                        asU32(a4), asU32(a5), asU32(a6), asU32(a7)];
  return currentVector.return_value >>> 0;
}

function recordUnwind(a0, a1, a2, a3) {
  captured.count += 1;
  captured.arguments = [a0.toUInt32(), a1.toUInt32(), a2.toUInt32(),
                        a3.toUInt32(), 0, 0, 0, 0];
}

muteNativeAudioImports();
const ddeReplacement = new NativeCallback(
    recordDde, 'uint32',
    ['pointer', 'uint32', 'pointer', 'pointer', 'uint32', 'uint32', 'uint32',
     'pointer'], 'stdcall');
const unwindReplacement = new NativeCallback(
    recordUnwind, 'void',
    ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(ddeReplacement, unwindReplacement);
const ddeIat = moduleBase.add(__DDE_IAT_RVA__);
const unwindIat = moduleBase.add(__UNWIND_IAT_RVA__);
Memory.protect(ddeIat, Process.pointerSize, 'rw-');
Memory.protect(unwindIat, Process.pointerSize, 'rw-');
ddeIat.writePointer(ddeReplacement);
unwindIat.writePointer(unwindReplacement);

const dde = new NativeFunction(
    moduleBase.add(0x47C74E - 0x400000), 'uint32',
    ['uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
     'uint32'], 'stdcall');
const unwind = new NativeFunction(
    moduleBase.add(0x484ED0 - 0x400000), 'void',
    ['uint32', 'uint32', 'uint32', 'uint32'], 'stdcall');
keepAlive.push(dde, unwind);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function snapshot(vector) {
  currentVector = vector;
  captured = {count: 0, arguments: [0, 0, 0, 0, 0, 0, 0, 0]};
  let result = 0;
  const args = vector.arguments;
  if (vector.function === 0x0047C74E) {
    result = dde(args[0], args[1], args[2], args[3], args[4], args[5],
                 args[6], args[7]);
  } else if (vector.function === 0x00484ED0) {
    unwind(args[0], args[1], args[2], args[3]);
  } else {
    throw new Error('unknown vector function: ' + vector.name);
  }
  let matches = 0;
  const compared = vector.function === 0x0047C74E ? 8 : 4;
  for (let index = 0; index < compared; index++) {
    if (captured.arguments[index] === args[index]) matches |= 1 << index;
  }
  let line = `name=${vector.name} calls=${captured.count} args=` +
      captured.arguments.map(hex8).join(',') + ` matches=${hex8(matches)}`;
  if (vector.function === 0x0047C74E) {
    line += ` result=${hex8(result)}`;
  }
  return line;
}

Interceptor.attach(moduleBase.add(0x483BC0 - 0x400000), {
  onLeave() {
    try {
      send({rows: vectors.map(snapshot), done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': int(row['function'], 16),
                'arguments': [int(row[f'a{index}'], 16) for index in range(8)],
                'return_value': int(row['return_value'], 16),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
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


def run_native(vectors, executable, cwd):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
            finished.set()
            return
        if message.get('type') != 'send':
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif payload.get('done'):
            payloads.append(payload)
            finished.set()

    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__DDE_IAT_RVA__',
                       hex(find_import_iat(executable, 'DdeClientTransaction')))
              .replace('__UNWIND_IAT_RVA__',
                       hex(find_import_iat(executable, 'RtlUnwind'))))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('import thunk worker produced no snapshot')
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
    parser.add_argument('--case')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    probe_command = [str(probe), str(args.vectors.resolve())]
    if args.case:
        probe_command.append(args.case)
    completed = subprocess.run(
        probe_command, check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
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
            'suite': 'import-thunks',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047C74E', '0x00484ED0'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} import thunk snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
