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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "styled_text_renderer.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';
let stage = 'setup';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function signed16(value) { return hex32(value | 0); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function rectangleText(pointer) {
  return signed16(pointer.readS32()) + ':' +
      signed16(pointer.add(4).readS32()) + ':' +
      signed16(pointer.add(8).readS32()) + ':' +
      signed16(pointer.add(12).readS32());
}
function surfaceWords(pointer) {
  const words = [];
  for (let index = 0; index < 7; index += 1) {
    words.push(hex32(pointer.add(index * 4).readU32()));
  }
  return words.join(',');
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}
function append(value) { trace += value; }

const getSysColor = new NativeCallback(index => {
  let value = 0;
  if (index === 0x12) value = current.sys18;
  else if (index === 0x0f) value = current.sys15;
  else if (index === 0x08) value = current.sys8;
  append('sys=' + hex32(index) + ':' + hex32(value) + ';');
  return value;
}, 'uint', ['int'], 'stdcall');

const createSolidBrush = new NativeCallback(color => {
  append('brush=' + hex32(color) + ';');
  return ptr(0x00B70001);
}, 'pointer', ['uint'], 'stdcall');

const fillRect = new NativeCallback((dc, rectangle, brush) => {
  append('fill=' + pointerHex(dc) + ':' + rectangleText(rectangle) + ':' +
         pointerHex(brush) + ';');
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer'], 'stdcall');

const deleteObject = new NativeCallback(object => {
  append('delete=' + pointerHex(object) + ';');
  return 1;
}, 'int', ['pointer'], 'stdcall');

const createRegion = new NativeCallback((left, top, right, bottom) => {
  append('region=' + signed16(left) + ':' + signed16(top) + ':' +
         signed16(right) + ':' + signed16(bottom) + ';');
  return ptr(0x00A70001);
}, 'pointer', ['int', 'int', 'int', 'int'], 'stdcall');

const selectClip = new NativeCallback((dc, region) => {
  append('clip=' + pointerHex(dc) + ':' + pointerHex(region) + ';');
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const setRegion = new NativeCallback((region, left, top, right, bottom) => {
  append('set-region=' + pointerHex(region) + ':' + signed16(left) + ':' +
         signed16(top) + ':' + signed16(right) + ':' + signed16(bottom) +
         ';');
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int'], 'stdcall');

const setBkMode = new NativeCallback((dc, mode) => {
  append('bk=' + pointerHex(dc) + ':' + signed16(mode) + ';');
  return 2;
}, 'int', ['pointer', 'int'], 'stdcall');

const getDeviceCaps = new NativeCallback((dc, index) => {
  append('caps=' + pointerHex(dc) + ':' + signed16(index) + '=' +
         signed16(current.device_caps) + ';');
  return current.device_caps | 0;
}, 'int', ['pointer', 'int'], 'stdcall');

const mulDiv = new NativeCallback((number, numerator, denominator) => {
  const quotient = Math.trunc(number * numerator / denominator);
  append('muldiv=' + signed16(number) + ':' + signed16(numerator) + ':' +
         signed16(denominator) + '=' + signed16(quotient) + ';');
  return quotient | 0;
}, 'int', ['int', 'int', 'int'], 'stdcall');

const createFont = new NativeCallback(
    (height, width, escapement, orientation, weight, italic, underline,
     strikeout, charset, outputPrecision, clipPrecision, quality,
     pitchAndFamily, face) => {
  stage = 'callback:create-font';
  append('font=' + signed16(height) + ':' + signed16(width) + ':' +
         signed16(escapement) + ':' + signed16(orientation) + ':' +
         signed16(weight) + ':' + hex32(italic) + ':' + hex32(underline) +
         ':' + hex32(strikeout) + ':' + hex32(charset) + ':' +
         hex32(outputPrecision) + ':' + hex32(clipPrecision) + ':' +
         hex32(quality) + ':' + hex32(pitchAndFamily) + ':');
  const faceBytes = new Uint8Array(face.readByteArray(5));
  for (const value of faceBytes) append(hex32(value));
  append(';');
  return ptr(0x00F00001);
}, 'pointer', ['int', 'int', 'int', 'int', 'int', 'uint', 'uint', 'uint',
                'uint', 'uint', 'uint', 'uint', 'uint', 'pointer'],
   'stdcall');

const selectObject = new NativeCallback((dc, object) => {
  const value = object.toUInt32() >>> 0;
  const result = value === 0x00F00001 ? 0x0B0B0001 : 0x0B0B0002;
  append('select=' + pointerHex(dc) + ':' + hex32(value) + '=' +
         hex32(result) + ';');
  return ptr(result);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const setTextColor = new NativeCallback((dc, color) => {
  append('text-color=' + pointerHex(dc) + ':' + hex32(color) + ';');
  return 0x00ABCDEF;
}, 'uint', ['pointer', 'uint'], 'stdcall');

const drawText = new NativeCallback((dc, text, length, rectangle, flags) => {
  append('draw=' + pointerHex(dc) + ':' + text.readUtf8String() + ':' +
         (length | 0) + ':' + rectangleText(rectangle) + ':' +
         hex32(flags) + ';');
  return length | 0;
}, 'int', ['pointer', 'pointer', 'int', 'pointer', 'uint'], 'stdcall');

replaceIat('GetSysColor', getSysColor);
replaceIat('CreateSolidBrush', createSolidBrush);
replaceIat('FillRect', fillRect);
replaceIat('DeleteObject', deleteObject);
replaceIat('CreateRectRgn', createRegion);
replaceIat('SelectClipRgn', selectClip);
replaceIat('SetRectRgn', setRegion);
replaceIat('SetBkMode', setBkMode);
replaceIat('GetDeviceCaps', getDeviceCaps);
replaceIat('MulDiv', mulDiv);
replaceIat('CreateFontA', createFont);
replaceIat('SelectObject', selectObject);
replaceIat('SetTextColor', setTextColor);
replaceIat('DrawTextA', drawText);

const formatText = new NativeCallback((output, formatPointer, first, second) => {
  stage = 'callback:format';
  const format = formatPointer.readUtf8String();
  let rendered = '';
  append('format=' + format);
  if (format === '%s ') {
    const value = first.readUtf8String();
    rendered = value + ' ';
    append(':' + value);
  } else {
    const a = first | 0;
    rendered = String(a).padStart(3, ' ');
    append(':' + signed16(a));
    if (format.includes('/')) {
      const b = second | 0;
      rendered += '/' + String(b).padStart(3, ' ');
      append(':' + signed16(b));
    }
    rendered += ' ';
  }
  output.writeUtf8String(rendered);
  output.add(rendered.length).writeU8(0);
  append(';');
}, 'void', ['pointer', 'pointer', 'pointer', 'int'], 'mscdecl');

const stringLength = new NativeCallback(text => {
  stage = 'callback:string-length';
  const value = text.readUtf8String();
  append('length=' + value + ':' + hex32(value.length) + ';');
  return value.length;
}, 'uint', ['pointer'], 'mscdecl');

const resolveImage = new NativeCallback((container, offset, first, count) => {
  stage = 'callback:resolve-image';
  const source = (0xD0000000 + (offset >>> 0)) >>> 0;
  append('image=' + pointerHex(container) + ':' + hex32(offset) + ':' +
         hex32(first) + ':' + hex32(count) + '=' + hex32(source) + ';');
  return source;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'thiscall');

const initializeSurface = new NativeCallback(
    (surface, source, width, height) => {
  stage = 'callback:initialize-surface';
  append('init-surface=' + surfaceWords(surface) + ':' + pointerHex(source) +
         ':' + hex32(width) + ':' + hex32(height) + '=' +
         signed16(current.initialize_result) + ';');
  return current.initialize_result | 0;
}, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');

const renderSurface = new NativeCallback(
    (surface, dc, x, y, width, height) => {
  stage = 'callback:render-surface';
  append('render-surface=' + surfaceWords(surface) + ':' + pointerHex(dc) +
         ':' + signed16(x) + ':' + signed16(y) + ':' + signed16(width) +
         ':' + signed16(height) + '=' + signed16(current.render_result) +
         ';');
  return current.render_result | 0;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int'], 'thiscall');

const clearSurface = new NativeCallback(surface => {
  stage = 'callback:clear-surface';
  append('clear-surface;');
  surface.writeByteArray(new Uint8Array(28));
  return surface;
}, 'pointer', ['pointer'], 'thiscall');

const destroyMarker = Memory.alloc(4);
const destroySurfaceStub = Memory.alloc(Process.pageSize);
const destroyMarkerAddress = destroyMarker.toUInt32();
const destroyCode = [0xB8,
  destroyMarkerAddress & 0xff,
  (destroyMarkerAddress >>> 8) & 0xff,
  (destroyMarkerAddress >>> 16) & 0xff,
  (destroyMarkerAddress >>> 24) & 0xff,
  0xC7, 0x00, 0x44, 0x55, 0x53, 0x54, 0xC3];
Memory.patchCode(destroySurfaceStub, destroyCode.length,
                 cursor => cursor.writeByteArray(destroyCode));
keepAlive.push(destroySurfaceStub);

rpc.exports = {
  getStage: function () { return { stage: stage, trace: trace }; }
};

keepAlive.push(getSysColor, createSolidBrush, fillRect, deleteObject,
               createRegion, selectClip, setRegion, setBkMode, getDeviceCaps,
               mulDiv, createFont, selectObject, setTextColor, drawText,
               formatText, stringLength, resolveImage, initializeSurface,
               renderSurface, clearSurface);
Interceptor.replace(address(0x47fa40), resolveImage);
Interceptor.replace(address(0x40979d), initializeSurface);
Interceptor.replace(address(0x40a154), renderSurface);
Interceptor.replace(address(0x480422), formatText);
Interceptor.replace(address(0x47fc5a), stringLength);
Interceptor.replace(address(0x40b830), clearSurface);
Interceptor.replace(address(0x40b890), destroySurfaceStub);

function makeWrapper(rva, argc, calleeCleanup, returnType = 'void') {
  const trampoline = Memory.alloc(64);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7f) throw new Error('wrapper cleanup too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  trampoline.add(callOffset + 1).writeS32(
      address(rva).sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, returnType,
      ['pointer', 'pointer', 'pointer', 'pointer', 'uint']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const renderStyledText = makeWrapper(0x46146f, 4, 16);

function snapshot(vector) {
  current = vector;
  trace = '';
  destroyMarker.writeU32(0);
  stage = 'prepare';
  const block = Memory.alloc(0x20);
  block.writeU32(vector.ratio);
  block.add(0x04).writeU32(vector.split_num);
  block.add(0x08).writeU32(vector.split_den);
  block.add(0x0c).writeU32(vector.flags);
  block.add(0x10).writeU32(vector.field10);
  block.add(0x14).writeU32(vector.field14);
  block.add(0x18).writeU32(vector.field18);
  block.add(0x1c).writeU32(vector.field1c);
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.left | 0);
  rectangle.add(4).writeS32(vector.top | 0);
  rectangle.add(8).writeS32(vector.right | 0);
  rectangle.add(12).writeS32(vector.bottom | 0);
  const rectangleBefore = rectangleText(rectangle);
  const text = vector.text === '<null>' ? ptr(0) :
      Memory.allocUtf8String(vector.text);
  stage = 'invoke';
  renderStyledText(block, ptr(0x00DC0001), rectangle, text, vector.mode);
  if (destroyMarker.readU32() === 0x54535544) append('destroy-surface;');
  stage = 'snapshot-object';
  const objectWords = [];
  for (let offset = 0; offset < 0x20; offset += 4) {
    objectWords.push(hex32(block.add(offset).readU32()));
  }
  stage = 'snapshot-case';
  const caseText = vector.case;
  stage = 'snapshot-trace';
  const traceText = trace;
  stage = 'snapshot-join';
  const objectText = objectWords.join(':');
  stage = 'snapshot-compose';
  const output = 'name=' + caseText + ' trace=' + traceText +
      ' object=' + objectText + ' rect=' + rectangleBefore;
  stage = 'snapshot-return';
  return output;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error), stage: stage, trace: trace});
}
'''

HEX_FIELDS = (
    "mode", "ratio", "split_num", "split_den", "flags", "field10",
    "field14", "field18", "field1c", "left", "top", "right", "bottom",
    "sys18", "sys15", "sys8", "device_caps",
)


def load_vectors(path):
    with path.open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in rows:
        vector = {"case": row["case"], "text": row["text"]}
        for field in HEX_FIELDS:
            vector[field] = int(row[field], 16)
        vector["initialize_result"] = int(row["init_result"], 16)
        vector["render_result"] = int(row["render_result"], 16)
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
            errors.append(json.dumps(message, sort_keys=True))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(str(payload['error']) + ' stage=' +
                              str(payload.get('stage')) + ' trace=' +
                              str(payload.get('trace')))
            else:
                payloads.append(payload)
            finished.set()

    names = (
        'GetSysColor', 'CreateSolidBrush', 'FillRect', 'DeleteObject',
        'CreateRectRgn', 'SelectClipRgn', 'SetRectRgn', 'SetBkMode',
        'GetDeviceCaps', 'MulDiv', 'CreateFontA', 'SelectObject',
        'SetTextColor', 'DrawTextA',
    )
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
            raise RuntimeError('styled-text worker produced no snapshot')
        if errors:
            try:
                diagnostic = script.exports_sync.get_stage()
            except Exception as error:  # pragma: no cover - Frida failure path
                diagnostic = {'stage_error': str(error)}
            raise RuntimeError(errors[0] + ' diagnostic=' +
                               json.dumps(diagnostic, sort_keys=True))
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
        'suite': 'styled-text-renderer',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x0046146F'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' styled-text snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
