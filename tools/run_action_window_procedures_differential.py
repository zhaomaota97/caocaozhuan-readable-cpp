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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_window_procedures.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function append(value) { trace += value; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const refreshTerrain = new NativeCallback((record, _window) => {
  append('terrain=' + hex32((current.record_index * 0x48) >>> 0) + ':' +
         hex32(_window) + ';');
}, 'void', ['pointer', 'pointer'], 'thiscall');

const refreshUnit = new NativeCallback((record, _window) => {
  append('unit=' + hex32((current.record_index * 0x48) >>> 0) + ':' +
         hex32(_window) + ';');
}, 'void', ['pointer', 'pointer'], 'thiscall');

const showWindow = new NativeCallback((window, command) => {
  append('show=' + hex32(window) + ':' + hex32(command) + ';');
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const setParent = new NativeCallback((child, parent) => {
  append('parent=' + hex32(child) + ':' + hex32(parent) + ';');
  return ptr(parent >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const drawDefaultBorder = new NativeCallback(
    (deviceContext, window, mode, rectangle) => {
  append('border=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
         ':' + hex32(mode) + ':' + pointerHex(rectangle) + ';');
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const drawStyledBorder = new NativeCallback(
    (deviceContext, window, mode, rectangle) => {
  append('styled=' + pointerHex(deviceContext) + ':' + pointerHex(window) +
         ':' + hex32(mode) + ':' + pointerHex(rectangle) + ';');
}, 'void', ['pointer', 'pointer', 'int', 'pointer'], 'mscdecl');

const dispatchActionPanel = new NativeCallback(
    (object, window, message, wparam, lparam) => {
  append('panel=' + pointerHex(object) + ':' + pointerHex(window) + ':' +
         hex32(message) + ':' + hex32(wparam) + ':' + hex32(lparam) + ';');
  return current.panel_return >>> 0;
}, 'uint32', ['pointer', 'pointer', 'uint32', 'uint32', 'uint32'],
   'thiscall');

Interceptor.replace(address(0x477b62), refreshTerrain);
Interceptor.replace(address(0x4783c1), refreshUnit);
Interceptor.replace(address(0x47128b), drawDefaultBorder);
Interceptor.replace(address(0x47158b), drawStyledBorder);
Interceptor.replace(address(0x464a97), dispatchActionPanel);
replaceIat('ShowWindow', showWindow);
replaceIat('SetParent', setParent);

const procedures = {
  0x004782E6: new NativeFunction(
      address(0x4782e6), 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall'),
  0x00478553: new NativeFunction(
      address(0x478553), 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall'),
  0x00478641: new NativeFunction(
      address(0x478641), 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall'),
};
for (const [key, value] of Object.entries(procedures)) {
  void key;
  keepAlive.push(value);
}

function prepareState() {
  address(0x4b7504).writeU32(current.selected >>> 0);
  for (let index = 0; index < 8; index += 1) {
    address(0x4b6cf0).add(index * 4).writeU32(current.record_index >>> 0);
  }
  address(0x4b5fd4).writeU32(current.terrain_companion >>> 0);
  address(0x4b6010).writeU32(current.unit_companion >>> 0);
  address(0x4b6a68).writeU32(current.main_window >>> 0);
  address(0x4b6c78).writeU32(current.action_panel >>> 0);
}

function snapshot(vector) {
  current = vector;
  trace = '';
  prepareState();
  const procedure = procedures[vector.procedure];
  if (procedure === undefined) {
    throw new Error('unsupported procedure ' + hex32(vector.procedure));
  }
  const result = procedure(
      ptr(vector.window >>> 0), vector.message >>> 0,
      vector.wparam >>> 0, vector.lparam >>> 0) >>> 0;
  return 'name=' + vector.case + ' trace=' + trace + ' result=' +
      hex32(result);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: trace,
        caseName: current === null ? '' : current.case});
}
'''

HEX_FIELDS = (
    "procedure", "message", "selected", "record_index", "window",
    "terrain_companion", "unit_companion", "main_window", "action_panel",
    "wparam", "lparam", "panel_return",
)


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in rows:
        vector = {"case": row["case"]}
        for field in HEX_FIELDS:
            vector[field] = int(row[field], 16)
        vectors.append(vector)
    return vectors


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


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

    names = ('ShowWindow', 'SetParent')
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
            raise RuntimeError('action-window worker produced no snapshot')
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
        'suite': 'action-window-procedures',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x004782E6', '0x00478553', '0x00478641'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' action-window snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
