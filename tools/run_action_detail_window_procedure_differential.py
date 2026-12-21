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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_detail_window_procedure.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const actionTrace = Memory.alloc(4);
let current = null;
let trace = '';
let imageCall = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function append(value) { trace += value; }

function makeMarkedReturn(rva) {
  const code = [0x8b, 0x44, 0x24, 0x08, 0xa3, 0, 0, 0, 0, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(actionTrace);
  Interceptor.replace(address(rva), stub);
  keepAlive.push(stub);
}

const ownsDialog = new NativeCallback(_window => {
  append('owner=' + hex32(current.owner) + ';');
  return current.owner | 0;
}, 'uint32', ['pointer'], 'mscdecl');

const beginHover = new NativeCallback((_window, hitCode, mouseMessage) => {
  append('begin=' + hex32(hitCode & 0xffff) + ':' +
         hex32(mouseMessage) + ';');
  return current.begin_result | 0;
}, 'int', ['pointer', 'uint32', 'uint32'], 'mscdecl');

const getCapture = new NativeCallback(() => {
  const value = current.capture_owner ? current.window : current.other_window;
  append('capture=' + hex32(value) + ';');
  return ptr(value >>> 0);
}, 'pointer', [], 'stdcall');

const releaseCapture = new NativeCallback(() => {
  append('release;');
  return 1;
}, 'int', [], 'stdcall');

const updateHover = new NativeCallback((_window, state) => {
  const openedRowValue = actionTrace.readU32();
  if (openedRowValue !== 0xffffffff) {
    const openedRow = openedRowValue & 0xff;
    append('open=' + hex32(openedRow) + ';');
    actionTrace.writeU32(0xffffffff);
  }
  append('update=' + hex32(state.readU8()) + ';');
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const getDialogItem = new NativeCallback((_dialog, id) => {
  const value = (0x00600000 + (id >>> 0)) >>> 0;
  append('item=' + hex32(id) + ':' + hex32(value) + ';');
  return ptr(value);
}, 'pointer', ['pointer', 'int'], 'stdcall');

const installTracker = new NativeCallback((holder, window) => {
  append('install=' + pointerHex(holder) + ':' + hex32(window) + ';');
}, 'void', ['pointer', 'uint32'], 'thiscall');

const readImageSource = new NativeCallback(_source => {
  const value = current.images[imageCall % 3] >>> 0;
  append('image=' + hex32(imageCall) + ':' + hex32(value) + ';');
  imageCall += 1;
  return value;
}, 'uint32', ['pointer'], 'thiscall');

const setImageList = new NativeCallback((holder, imageList) => {
  append('set-image=' + pointerHex(holder) + ':' + hex32(imageList) + ';');
}, 'void', ['pointer', 'uint32'], 'thiscall');

const refreshDetail = new NativeCallback((_record, _dialog) => {
  append('refresh=' + hex32((current.record_index * 0x48) >>> 0) + ';');
}, 'void', ['pointer', 'pointer'], 'thiscall');

const drawBorder = new NativeCallback(
    (deviceContext, window, mode, _rectangle) => {
  append('border=' + pointerHex(deviceContext) + ':' + pointerHex(window) + ':' +
         hex32(mode) + ';');
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const renderHover = new NativeCallback(
    (unused, deviceContext, window, hoveredIndex) => {
  append('hover=' + pointerHex(unused) + ':' + pointerHex(deviceContext) + ':' +
         pointerHex(window) + ':' + hex32(hoveredIndex) + ';');
}, 'void', ['pointer', 'pointer', 'pointer', 'uint32'], 'mscdecl');

makeMarkedReturn(0x47753d);
Interceptor.replace(address(0x46280a), installTracker);
Interceptor.replace(address(0x45f670), readImageSource);
Interceptor.replace(address(0x46337d), setImageList);
Interceptor.replace(address(0x476eab), refreshDetail);

Interceptor.replace(address(0x47774e), ownsDialog);
Interceptor.replace(address(0x477442), beginHover);
Interceptor.replace(address(0x47748b), updateHover);
Interceptor.replace(address(0x47128b), drawBorder);
Interceptor.replace(address(0x4775c6), renderHover);
replaceIat('GetCapture', getCapture);
replaceIat('ReleaseCapture', releaseCapture);
replaceIat('GetDlgItem', getDialogItem);
const callActionDetailWindow = new NativeFunction(
    address(0x477794), 'int',
    ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall');
keepAlive.push(callActionDetailWindow);

function prepareState() {
  address(0x4b750c).writeU32(current.lock >>> 0);
  address(0x48eba4).writeU8(current.hover_state & 0xff);
  address(0x4b7504).writeU32(current.selected >>> 0);
  for (let index = 0; index < 8; index += 1) {
    address(0x4b6cf0).add(index * 4).writeU32(current.record_index >>> 0);
  }
  address(0x492e14).writeU32(0x00492e14);
}

function snapshot(vector) {
  current = vector;
  trace = '';
  imageCall = 0;
  actionTrace.writeU32(0xffffffff);
  prepareState();
  append('entry=' + hex32(vector.message) + ';');
  const result = callActionDetailWindow(
      ptr(vector.window >>> 0), vector.message >>> 0,
      vector.wparam >>> 0, vector.lparam >>> 0) | 0;
  const lock = address(0x4b750c).readU32();
  const state = address(0x48eba4).readU8();
  return 'name=' + vector.case + ' trace=' + trace + ' result=' +
      hex32(result) + ' lock=' + hex32(lock) + ' state=' + hex32(state) +
      ' records=' + imageCall;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: trace,
        caseName: current === null ? '' : current.case});
}
'''

HEX_FIELDS = (
    "message", "lock", "owner", "begin_result", "capture_owner",
    "hover_state", "selected", "record_index", "wparam", "lparam",
    "image0", "image1", "image2",
)


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in rows:
        vector = {"case": row["case"]}
        for field in HEX_FIELDS:
            vector[field] = int(row[field], 16)
        vector["images"] = [vector["image0"], vector["image1"],
                            vector["image2"]]
        vector["window"] = 0x005A7794
        vector["other_window"] = 0x005A0001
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
                errors.append(payload['error'] + ' case=' +
                              payload.get('caseName', '') + ' trace=' +
                              payload.get('trace', ''))
            else:
                payloads.append(payload)
            finished.set()

    names = ('GetCapture', 'ReleaseCapture', 'GetDlgItem')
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
            raise RuntimeError('action-detail worker produced no snapshot')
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
        'suite': 'action-detail-window-procedure',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00477794'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' action-detail window snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
