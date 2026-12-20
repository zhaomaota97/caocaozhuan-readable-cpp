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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_hover_renderer.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let currentBlock = null;
let currentBlockText = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function rectangleText(pointer) {
  return hex32(pointer.readS32()) + ':' +
      hex32(pointer.add(4).readS32()) + ':' +
      hex32(pointer.add(8).readS32()) + ':' +
      hex32(pointer.add(12).readS32());
}
function blockText(pointer) {
  const words = [];
  for (let offset = 0; offset < 0x20; offset += 4) {
    words.push(hex32(pointer.add(offset).readU32()));
  }
  return words.join(':');
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function append(value) { trace += value; }

const getControlId = new NativeCallback(_window => {
  append('id=' + hex32(current.window_id) + ';');
  return current.window_id | 0;
}, 'int', ['pointer'], 'stdcall');

const getClientRectangle = new NativeCallback((_window, rectangle) => {
  rectangle.writeS32(current.left | 0);
  rectangle.add(4).writeS32(current.top | 0);
  rectangle.add(8).writeS32(current.right | 0);
  rectangle.add(12).writeS32(current.bottom | 0);
  append('client=' + rectangleText(rectangle) + ';');
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getSystemColor = new NativeCallback(index => {
  const value = index === 0x0d ? current.system13 : current.system14;
  append('sys=' + hex32(index) + ':' + hex32(value) + ';');
  return value;
}, 'uint', ['int'], 'stdcall');

const readRecordTriple = new NativeCallback((record, index) => {
  const value = record.add(0x30 + (index & 0xff) * 3).readU8();
  append('byte=' + hex32(index) + ':' + hex32(value) + ';');
  return value;
}, 'uint8', ['pointer', 'uint32'], 'thiscall');

const initializeBlock = new NativeCallback(
    (block, first, second, third, count) => {
  append('init-block=' + hex32(first) + ':' + hex32(second) + ':' +
         hex32(third) + ':' + hex32(count) + ';');
  for (let index = 0; index < 0x26; index += 1) {
    block.add(index).writeU8((0x40 + index) & 0xff);
  }
  currentBlock = block;
  return block;
}, 'pointer', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'],
   'thiscall');

const initializeFields = new NativeCallback(
    (block, first, second, third) => {
  append('fields=' + hex32(first) + ':' +
         hex32(second) + ':' + hex32(third) + ';');
  block.writeU32(first);
  block.add(4).writeU32(second);
  block.add(8).writeU32(third);
  currentBlock = block;
  return first;
}, 'uint32', ['pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');

const drawStyledControl = new NativeCallback(
    (_dc, _window, primary, secondary, mode, _rectangle) => {
  append('control=' + hex32(primary) + ':' + hex32(secondary) + ':' +
         hex32(mode) + ':null;');
}, 'void',
   ['pointer', 'pointer', 'uint32', 'uint32', 'int', 'pointer'], 'mscdecl');

const drawDefaultBorder = new NativeCallback(
    (_dc, _window, mode, _rectangle) => {
  append('border=' + hex32(mode) + ':null;');
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const renderStyledText = new NativeCallback(
    (block, dc, rectangle, text, mode) => {
  append('render=' + pointerHex(dc) + ':' + rectangleText(rectangle) + ':' +
         (text.isNull() ? 'null' : text.readUtf8String()) + ':' +
         hex32(mode) + ';');
  append('render-block=' + blockText(block) + ';');
  currentBlock = block;
  currentBlockText = blockText(block);
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint32'],
   'thiscall');

keepAlive.push(getControlId, getClientRectangle, getSystemColor,
               readRecordTriple, initializeBlock, initializeFields,
               drawStyledControl, drawDefaultBorder, renderStyledText);
replaceIat('GetDlgCtrlID', getControlId);
replaceIat('GetClientRect', getClientRectangle);
replaceIat('GetSysColor', getSystemColor);
Interceptor.replace(address(0x4715ba), drawStyledControl);
Interceptor.replace(address(0x47158b), drawDefaultBorder);
Interceptor.replace(address(0x46146f), renderStyledText);

Interceptor.attach(address(0x409680), {
  onEnter() {
    const record = this.context.ecx;
    const index = this.context.esp.add(4).readU32();
    const value = record.add(0x30 + (index & 0xff) * 3).readU8();
    append('byte=' + hex32(index) + ':' + hex32(value) + ';');
  }
});

Interceptor.attach(address(0x4613f3), {
  onEnter() {
    const block = this.context.ecx;
    const esp = this.context.esp;
    append('init-block=' + hex32(esp.add(4).readU32()) + ':' +
           hex32(esp.add(8).readU32()) + ':' +
           hex32(esp.add(12).readU32()) + ':' +
           hex32(esp.add(16).readU32()) + ';');
    currentBlock = block;
  }
});

Interceptor.attach(address(0x461448), {
  onEnter() {
    const block = this.context.ecx;
    const esp = this.context.esp;
    append('fields=' + hex32(esp.add(4).readU32()) + ':' +
           hex32(esp.add(8).readU32()) + ':' +
           hex32(esp.add(12).readU32()) + ';');
    currentBlock = block;
  }
});

function prepareRecords() {
  address(0x4b7504).writeU32(current.selected >>> 0);
  for (let index = 0; index < 8; index += 1) {
    const recordIndex = current.record_indexes[index % 4] >>> 0;
    address(0x4b6cf0).add(index * 4).writeU32(recordIndex);
    const record = address(0x4a1b68).add(Math.imul(recordIndex, 0x48) >>> 0);
    for (let byteIndex = 0; byteIndex < 0x48; byteIndex += 1) {
      record.add(byteIndex).writeU8(0xa5);
    }
    record.add(0x30).writeU8((current.record0 + index) & 0xff);
    record.add(0x33).writeU8((current.record1 + index) & 0xff);
  }
}

function directRecord() {
  const record = Memory.alloc(0x48);
  for (let index = 0; index < 0x48; index += 1) record.add(index).writeU8(0xa5);
  record.add(0x30).writeU8(current.record0 & 0xff);
  record.add(0x33).writeU8(current.record1 & 0xff);
  return record;
}

function emptyBlock() {
  return 'A5A5A5A5:A5A5A5A5:A5A5A5A5:A5A5A5A5:A5A5A5A5:A5A5A5A5:A5A5A5A5:A5A5A5A5';
}

function snapshot(vector) {
  current = vector;
  trace = '';
  currentBlock = null;
  currentBlockText = null;
  prepareRecords();
  const dc = ptr(vector.dc >>> 0);
  const window = ptr(vector.window >>> 0);
  if (vector.operation === 0x4775c6) {
    new NativeFunction(address(0x4775c6), 'void',
                       ['pointer', 'pointer', 'pointer', 'uint32'], 'mscdecl')(
        ptr(0), dc, window, vector.hovered_index >>> 0);
  } else if (vector.operation === 0x477697) {
    new NativeFunction(address(0x477697), 'void',
                       ['pointer', 'pointer', 'pointer'], 'mscdecl')(
        dc, window, directRecord());
  } else {
    throw new Error('unknown window-hover operation');
  }
  const block = currentBlockText === null ? emptyBlock() : currentBlockText;
  return 'name=' + vector.case + ' trace=' + trace + ' block=' + block +
      ' client=' + hex32(vector.left) + ':' + hex32(vector.top) + ':' +
      hex32(vector.right) + ':' + hex32(vector.bottom);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: trace});
}
'''

HEX_FIELDS = (
    "operation", "window_id", "hovered_index", "left", "top", "right",
    "bottom", "record0", "record1", "selected", "index0", "index1",
    "index2", "index3", "system13",
)


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in rows:
        vector = {"case": row["case"]}
        for field in HEX_FIELDS:
            vector[field] = int(row[field], 16)
        vector["record_indexes"] = [
            vector["index0"], vector["index1"], vector["index2"],
            vector["index3"]]
        vector["dc"] = 0x00DC4775
        vector["window"] = 0x005A4775
        vector["system14"] = 0x000E4775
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
                errors.append(payload['error'] + ' trace=' +
                              payload.get('trace', ''))
            else:
                payloads.append(payload)
            finished.set()

    names = ('GetDlgCtrlID', 'GetClientRect', 'GetSysColor')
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
            raise RuntimeError('window-hover worker produced no snapshot')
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


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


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
        'suite': 'window-hover-renderer',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004775C6', '0x00477697'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' window-hover snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
