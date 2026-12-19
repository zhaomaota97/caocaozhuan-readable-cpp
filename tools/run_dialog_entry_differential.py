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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_entry.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const dialogInstanceAddress = moduleBase.add(0xB6A60);
const dialogParentAddress = moduleBase.add(0xB6A68);
const captured = {
  calls: 0,
  instance: 0,
  parent: 0,
  template: 0,
  procedure: 0,
  parameter: 0,
};
let currentVector = null;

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

function recordDialogBox(instance, templateName, parent, procedure, parameter) {
  captured.calls += 1;
  captured.instance = instance.toUInt32();
  captured.parent = parent.toUInt32();
  captured.template = templateName.toUInt32();
  captured.procedure = procedure.toUInt32();
  captured.parameter = parameter.toUInt32();
  return currentVector.return_value | 0;
}

muteNativeAudioImports();
const dialogReplacement = new NativeCallback(
    recordDialogBox, 'int',
    ['pointer', 'pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(dialogReplacement);
const dialogIat = moduleBase.add(__DIALOG_IAT_RVA__);
Memory.protect(dialogIat, Process.pointerSize, 'rw-');
dialogIat.writePointer(dialogReplacement);
const createIat = moduleBase.add(__CREATE_IAT_RVA__);
Memory.protect(createIat, Process.pointerSize, 'rw-');
createIat.writePointer(dialogReplacement);

function makeWrapper(address, argc, calleeCleanup) {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7f) throw new Error('wrapper cleanup is too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
       'uint32']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const configuration = makeWrapper(0x4680B2, 2, 8);
const alternative = makeWrapper(0x46A9CD, 2, 8);
const dialog479f5f = makeWrapper(0x479F5F, 2, 8);
const dialog46b799 = makeWrapper(0x46B799, 2, 8);
const dialog46c030 = makeWrapper(0x46C030, 2, 8);
const dynamicDialog = makeWrapper(0x46D098, 2, 8);
const dialog46eafc = makeWrapper(0x46EAFC, 1, 4);
const dialog46eba9 = makeWrapper(0x46EBA9, 1, 4);
const dialog46ee76 = makeWrapper(0x46EE76, 0, 0);
const dialog45bc05 = makeWrapper(0x45BC05, 0, 0);
const dialog46d3d2 = makeWrapper(0x46D3D2, 2, 8);
const dialog46efdc = makeWrapper(0x46EFDC, 1, 4);
const dialog46f982 = makeWrapper(0x46F982, 5, 0x14);
const dialog471080 = makeWrapper(0x471080, 0, 0);
const dialog47008d = makeWrapper(0x47008D, 2, 8);
const dialog4700c4 = makeWrapper(0x4700C4, 4, 0x10);
const dialog4701fb = makeWrapper(0x4701FB, 3, 0x0C);
const dynamicCreate = makeWrapper(0x46D0C8, 2, 8);
const kankyouDialog = makeWrapper(0x41BF43, 0, 0);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function snapshot(vector) {
  currentVector = vector;
  captured.calls = 0;
  captured.instance = 0;
  captured.parent = 0;
  captured.template = 0;
  captured.procedure = 0;
  captured.parameter = 0;
  const object = Memory.alloc(0x2100);
  object.writeByteArray(Array(0x2100).fill(0));
  const previousDialogInstance = dialogInstanceAddress.readPointer();
  const previousDialogParent = dialogParentAddress.readPointer();
  if ([0x0046D098, 0x0046D0C8, 0x0046EAFC, 0x0046EBA9, 0x0046EE76,
       0x0045BC05, 0x0046D3D2, 0x0046EFDC, 0x0046F982, 0x00471080,
       0x0047008D, 0x004700C4, 0x004701FB,
       0x0041BF43].includes(vector.function)) {
    dialogInstanceAddress.writePointer(ptr(vector.instance));
    dialogParentAddress.writePointer(ptr(vector.parent));
  }
  let result = 0;
  if (vector.function === 0x004680B2) {
    result = configuration(object, vector.instance, vector.parent,
                           0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046A9CD) {
    result = alternative(object, vector.instance, vector.parent,
                         0, 0, 0, 0, 0);
  } else if (vector.function === 0x00479F5F) {
    result = dialog479f5f(object, vector.instance, vector.parent,
                          0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046B799) {
    result = dialog46b799(object, vector.instance, vector.parent,
                          0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046C030) {
    result = dialog46c030(object, vector.instance, vector.parent,
                          0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046D098) {
    result = dynamicDialog(object, vector.resource, vector.parent,
                           0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046EAFC) {
    result = dialog46eafc(object, vector.parent, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046EBA9) {
    result = dialog46eba9(object, vector.parent, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046EE76) {
    result = dialog46ee76(object, 0, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0045BC05) {
    result = dialog45bc05(object, 0, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046D3D2) {
    result = dialog46d3d2(object, vector.parent, vector.resource,
                         0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046EFDC) {
    result = dialog46efdc(object, vector.resource, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0046F982) {
    result = dialog46f982(object, vector.parent, 0x10203040, 0x50607080,
                          vector.resource, 0x90A0B0C0, 0, 0);
  } else if (vector.function === 0x00471080) {
    result = dialog471080(object, 0, 0, 0, 0, 0, 0, 0);
  } else if (vector.function === 0x0047008D) {
    result = dialog47008d(object, vector.parent, vector.resource,
                          0, 0, 0, 0, 0);
  } else if (vector.function === 0x004700C4) {
    result = dialog4700c4(object, vector.parent, vector.resource, 0xAA, 0xBB,
                          0, 0, 0);
  } else if (vector.function === 0x004701FB) {
    result = dialog4701fb(object, 0x10203040, 0x50607080, vector.parent,
                          0, 0, 0, 0);
  } else if (vector.function === 0x0046D0C8) {
    result = dynamicCreate(object, vector.resource, vector.parent,
                           0, 0, 0, 0, 0);
  } else if (vector.function === 0x0041BF43) {
    result = kankyouDialog(object, 0, 0, 0, 0, 0, 0, 0);
  } else {
    throw new Error('unknown vector function: ' + vector.name);
  }
  const fieldOffset = vector.function === 0x004680B2 ? 0x54 :
      vector.function === 0x00479F5F ? 0x50 :
      vector.function === 0x0046D3D2 ? 0x24 :
      vector.function === 0x0046EFDC ? 0x278 :
      vector.function === 0x0046F982 ? 0x0C :
      vector.function === 0x0047008D ? 0x2024 :
      vector.function === 0x004700C4 ? 0x24 : 0x04;
  const field = object.add(fieldOffset).readU32();
  const expected = {
    0x004680B2: [0x145, 0x0046D00B],
    0x0046A9CD: [0x147, 0x0046CE1C],
    0x00479F5F: [0x0BA, 0x0047AE9C],
    0x0046B799: [0x149, 0x0046CEA9],
    0x0046C030: [0x148, 0x0046CF36],
    0x0046D098: [vector.resource & 0xFFFF, 0x0046D0F8],
    0x0046D0C8: [vector.resource & 0xFFFF, 0x0046D0F8],
    0x0046EAFC: [0x011A, 0x0046D0F8],
    0x0046EBA9: [0x00F2, 0x0046D0F8],
    0x0046EE76: [0x014F, 0x0046D0F8],
    0x0045BC05: [0x0117, 0x0046D0F8],
    0x0046D3D2: [0x0159, 0x0046D0F8],
    0x0046EFDC: [vector.resource === 0 ? 0x0151 : 0x0152, 0x0046D0F8],
    0x0046F982: [vector.resource, 0x0046D0F8],
    0x00471080: [0x014D, 0x0046D0F8],
    0x0047008D: [0x011D, 0x0046D0F8],
    0x004700C4: [0x00A7, 0x0046D0F8],
    0x004701FB: [0x014E, 0x0046D0F8],
    0x0041BF43: [0x0048B600, 0x0041BADD],
  }[vector.function];
  const expectedTemplate = expected[0];
  const expectedProcedure = expected[1];
  dialogInstanceAddress.writePointer(previousDialogInstance);
  dialogParentAddress.writePointer(previousDialogParent);
  keepAlive.push(object);
  return `name=${vector.name} result=${hex8(result)} ` +
         `expected=${hex8(vector.return_value)} field=${hex8(field)} ` +
         `calls=${captured.calls} ` +
         `instance=${captured.instance === vector.instance ? 1 : 0} ` +
         `parent=${captured.parent === vector.parent ? 1 : 0} ` +
         `object=${captured.parameter === object.toUInt32() ? 1 : 0} ` +
         `lparam=${captured.parameter === object.toUInt32() ? 1 : 0} ` +
         `template=${hex8(captured.template)} expected=${hex8(expectedTemplate)} ` +
         `procedure=${hex8(captured.procedure)} expected=${hex8(expectedProcedure)}`;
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
                'instance': int(row['instance'], 16),
                'parent': int(row['parent'], 16),
                'return_value': int(row['return_value'], 16),
                'resource': int(row['resource'], 16),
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


def find_import_iat(executable, import_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == import_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(f'{import_name} import is absent')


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
              .replace('__DIALOG_IAT_RVA__',
                       hex(find_import_iat(executable, 'DialogBoxParamA')))
              .replace('__CREATE_IAT_RVA__',
                       hex(find_import_iat(executable, 'CreateDialogParamA'))))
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
            raise RuntimeError('dialog entry worker produced no snapshot')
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
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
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
            'suite': 'dialog-entry',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x004680B2', '0x0046A9CD', '0x00479F5F',
                          '0x0046B799', '0x0046C030', '0x0046D098',
                          '0x0046D0C8', '0x0041BF43'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} dialog entry snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
