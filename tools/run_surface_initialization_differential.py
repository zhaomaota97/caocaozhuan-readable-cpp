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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'surface_initialization.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let active = null;
let events = [];

function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function hex8(value) {
  return asU32(value).toString(16).padStart(8, '0');
}

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
}

function readWord16(rva) {
  return address(rva).readU16();
}

function initialValue(storage, index, seed) {
  return asU32(seed + Math.imul(index, 0x01010101) +
               Math.imul(storage, 0x00010001) + 0x5a5a5a5a);
}

function crc32(bytes) {
  let crc = 0xffffffff;
  for (let index = 0; index < bytes.length; index += 1) {
    crc ^= bytes[index];
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function fillPattern(pointer, seed, surface) {
  for (let offset = 0; offset < 0x4000; offset += 1) {
    pointer.add(offset).writeU8(
        (seed + surface * 0x65 + offset * 37 + 11) & 0xff);
  }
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function patchIat(rva, replacement) {
  const target = moduleBase.add(rva);
  Memory.protect(target, Process.pointerSize, 'rw-');
  target.writePointer(replacement);
}

const bits = [Memory.alloc(0x4000), Memory.alloc(0x4000),
              Memory.alloc(0x4000)];
keepAlive.push(...bits);

const getObjectReplacement = new NativeCallback(
    (object, size, output) => {
      const value = asU32(object);
      let index = 3;
      for (let candidate = 0; candidate < 3; candidate += 1) {
        if (value === asU32(0x00600000 + candidate * 0x100)) {
          index = candidate;
          break;
        }
      }
      if (index === 3 || size !== 24) return 0;
      for (let offset = 0; offset < 24; offset += 1) {
        output.add(offset).writeU8(0x5a);
      }
      output.add(20).writePointer(bits[index]);
      events.push('o:' + hex8(value) + ':b' + index);
      return 24;
    }, 'int', ['pointer', 'int32', 'pointer'], 'stdcall');

const showWindowReplacement = new NativeCallback((window, command) => {
  events.push('show:' + hex8(window) + ':' + hex8(command));
  return 1;
}, 'int', ['pointer', 'int32'], 'stdcall');

keepAlive.push(getObjectReplacement, showWindowReplacement);

muteNativeAudioImports();
patchIat(__GETOBJECTA_IAT_RVA__, getObjectReplacement);
patchIat(__SHOWWINDOW_IAT_RVA__, showWindowReplacement);

const initializeSurfaces = new NativeFunction(
    address(0x47cf49), 'void', [], 'mscdecl');
const refreshRectangle = new NativeFunction(
    address(0x47d340), 'void', [], 'mscdecl');
keepAlive.push(initializeSurfaces, refreshRectangle);

function wordList(base, stride, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(hex8(readWord(base + index * stride)));
  }
  return values.join(',');
}

function hex16List(base, stride, count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    values.push(hex8(readWord16(base + index * stride)));
  }
  return values.join(',');
}

function snapshot(vector) {
  active = vector;
  events = [];
  for (let index = 0; index < 3; index += 1) {
    fillPattern(bits[index], active.seed, index);
  }

  setWord(0x4bd044, active.selected_index);
  setWord(0x4bc018, 1);
  setWord(0x4bc028, active.surface_count);
  setWord(0x4bc02c, 0x33333333);
  setWord(0x4ba21c,
          active.initial_draw_base < 3
              ? asU32(bits[active.initial_draw_base])
              : active.initial_draw_base);
  setWord(0x4ba3b8, 0x11111111);
  setWord(0x4ba210, 0x22222222);

  const bases = [0x4b8278, 0x4b8408, 0x4b80e8, 0x4b93b8, 0x4b9c70,
                 0x4b75c0, 0x4ba3e0, 0x4ba228, 0x4b88b8, 0x4b7a90,
                 0x4b7c20, 0x4b7dc8, 0x4b7f58, 0x4b7750, 0x4b9948,
                 0x4b9220, 0x4b9ae0, 0x4b8be0, 0x4b8be4, 0x4b8be8,
                 0x4b8bec, 0x4bd120, 0x4bd124, 0x4bd128, 0x4bd12c];
  for (let storage = 0; storage < bases.length; storage += 1) {
    const stride = storage >= 17 ? 16 : 4;
    for (let index = 0; index < 16; index += 1) {
      setWord(bases[storage] + index * stride,
              initialValue(storage + 1, index, active.seed));
    }
  }
  for (let index = 0; index < 16; index += 1) {
    setWord(0x4b8598 + index * 8,
            initialValue(0x30, index, active.seed));
    setWord(0x4b859c + index * 8,
            initialValue(0x31, index, active.seed));
    setWord(0x4bbe80 + index * 4, asU32(0x00400000 + index * 0x100));
    setWord(0x4b7750 + index * 4, asU32(0x00600000 + index * 0x100));
    address(0x4ba3c0 + index * 2).writeU16(
        initialValue(0x40, index, active.seed) & 0xffff);
  }
  setWord(0x4bc01c, 10);
  setWord(0x4bc020, 7);
  setWord(0x4bc024, 3);

  const widths = [active.width_0, active.width_1, active.width_2];
  const heights = [active.height_0, active.height_1, active.height_2];
  const modes = [active.mode_0, active.mode_1, active.mode_2];
  if (active.function === 0x47cf49) {
    for (let index = 0; index < active.surface_count && index < 3;
         index += 1) {
      setWord(0x4b9220 + index * 4, widths[index]);
      setWord(0x4b9ae0 + index * 4, heights[index]);
      setWord(0x4b88b8 + index * 4, modes[index]);
    }
    initializeSurfaces();
  } else if (active.function === 0x47d340 && active.selected_index < 3) {
    const index = active.selected_index;
    setWord(0x4b9220 + index * 4, widths[index]);
    setWord(0x4b9ae0 + index * 4, heights[index]);
    setWord(0x4b88b8 + index * 4, modes[index]);
    refreshRectangle();
  } else {
    throw new Error('unknown vector function: ' + active.name);
  }

  const drawValue = readWord(0x4ba21c);
  let draw = hex8(drawValue);
  for (let index = 0; index < 3; index += 1) {
    if (drawValue === asU32(bits[index])) {
      draw = 'b' + index;
      break;
    }
  }
  const bufferRows = bits.map((pointer, index) => {
    const bytes = new Uint8Array(pointer.readByteArray(0x4000));
    return 'b' + index + ':' + hex8(crc32(bytes));
  }).join(',');

  return 'name=' + active.name + ' index=' + hex8(readWord(0x4bd044)) +
      ' count=' + hex8(readWord(0x4bc028)) + ' draw=' + draw +
      ' state=' + hex8(readWord(0x4ba3b8)) + ',' +
      hex8(readWord(0x4ba210)) +
      ' widths=' + wordList(0x4b9220, 4, 16) +
      ' heights=' + wordList(0x4b9ae0, 4, 16) +
      ' modes=' + wordList(0x4b88b8, 4, 16) +
      ' masks=' + wordList(0x4b8278, 4, 16) +
      ' primary=' + wordList(0x4ba3e0, 4, 16) +
      ' secondary=' + wordList(0x4b75c0, 4, 16) +
      ' primary_colors=' + wordList(0x4b9c70, 4, 16) +
      ' primary_tails=' + wordList(0x4b93b8, 4, 16) +
      ' secondary_colors=' + wordList(0x4b80e8, 4, 16) +
      ' secondary_tails=' + wordList(0x4b8408, 4, 16) +
      ' dirty_x=' + wordList(0x4b7dc8, 4, 16) +
      ' dirty_y=' + wordList(0x4b7f58, 4, 16) +
      ' dirty_w=' + wordList(0x4b7a90, 4, 16) +
      ' dirty_h=' + wordList(0x4b7c20, 4, 16) +
      ' objects=' + wordList(0x4b7750, 4, 16) +
      ' surfaces=' + wordList(0x4b9948, 4, 16) +
      ' windows=' + wordList(0x4bbe80, 4, 16) +
      ' offset_x=' + wordList(0x4b8598, 8, 16) +
      ' offset_y=' + wordList(0x4b859c, 8, 16) +
      ' clip_l=' + wordList(0x4bd120, 16, 16) +
      ' clip_t=' + wordList(0x4bd124, 16, 16) +
      ' clip_r=' + wordList(0x4bd128, 16, 16) +
      ' clip_b=' + wordList(0x4bd12c, 16, 16) +
      ' rect_x=' + wordList(0x4b8be0, 16, 16) +
      ' rect_y=' + wordList(0x4b8be4, 16, 16) +
      ' rect_w=' + wordList(0x4b8be8, 16, 16) +
      ' rect_h=' + wordList(0x4b8bec, 16, 16) +
      ' values=' + wordList(0x4ba228, 4, 16) +
      ' queue=' + hex8(readWord(0x4bc01c)) + ',' +
      hex8(readWord(0x4bc020)) + ',' + hex8(readWord(0x4bc024)) +
      ' queue_values=' + hex16List(0x4ba3c0, 2, 16) +
      ' buffers=' + bufferRows +
      ' events=' + (events.length === 0 ? 'none' : events.join('|'));
}

send({rows: vectors.map(snapshot), done: true});
'''

INTEGER_FIELDS = (
    'function', 'selected_index', 'surface_count', 'width_0', 'height_0',
    'mode_0', 'width_1', 'height_1', 'mode_1', 'width_2', 'height_2',
    'mode_2', 'initial_draw_base', 'seed',
)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            loaded = {'name': row['case']}
            for field in INTEGER_FIELDS:
                loaded[field] = int(row[field], 16)
            rows.append(loaded)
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

    replacements = {
        '__VECTORS__': json.dumps(vectors, separators=(',', ':')),
    }
    for name in ('GetObjectA', 'ShowWindow'):
        replacements['__' + name.upper() + '_IAT_RVA__'] = hex(
            find_import_iat(executable, name))
    source = FRIDA_SOURCE
    for key, value in replacements.items():
        source = source.replace(key, value)
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(45):
            raise RuntimeError('surface initialization worker produced no snapshot')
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
    command = [str(probe), str(args.vectors.resolve())]
    if args.case:
        command.append(args.case)
    completed = subprocess.run(
        command, check=True, capture_output=True, text=True, encoding='utf-8')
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
            'suite': 'surface-initialization',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047D340', '0x0047CF49'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} surface initialization snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
