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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_geometry.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let clientIndex = 0;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function pointText(x, y) {
  return hex8(x | 0) + ':' + hex8(y | 0);
}

function setWord(rva, value) {
  address(rva).writeU32(value >>> 0);
}

function readWord(rva) {
  return address(rva).readU32() >>> 0;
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
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const parametersInfoReplacement = new NativeCallback(
    (action, parameter, data, winIni) => {
      events += 'spi:' + hex8(action) + ':' + hex8(parameter) + ':' +
                hex8(winIni) + '/';
      if (!data.isNull()) {
        data.writeS32(0);
        data.add(4).writeS32(0);
        data.add(8).writeS32(currentVector.workareaRight | 0);
        data.add(12).writeS32(currentVector.workareaBottom | 0);
      }
      return currentVector.workareaResult;
    }, 'int', ['uint', 'uint', 'pointer', 'uint'], 'stdcall');
const systemMetricsReplacement = new NativeCallback((index) => {
  events += 'metric:' + hex8(index) + '/';
  if (index === 0) return currentVector.screenWidth;
  if (index === 1) return currentVector.screenHeight;
  if (index === 4) return currentVector.metricFrame;
  if (index === 0x0f) return currentVector.metricCaption;
  return (0x70000000 + index) | 0;
}, 'int', ['int'], 'stdcall');
const setWindowPositionReplacement = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
      events += 'set:' + hex8(window) + ':' + hex8(insertAfter) + ':' +
                pointText(x, y) + ':' + pointText(width, height) + ':' +
                hex8(flags) + '/';
      return 1;
    }, 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'], 'stdcall');
const getClientRectangleReplacement = new NativeCallback(
    (_window, rectangle) => {
      let selected = 0;
      if (currentVector.clientCount !== 0) {
        selected = Math.min(clientIndex, currentVector.clientCount - 1);
      }
      selected = Math.min(selected, currentVector.clientSizes.length - 1);
      const size = currentVector.clientSizes[selected];
      clientIndex += 1;
      rectangle.writeS32(0);
      rectangle.add(4).writeS32(0);
      rectangle.add(8).writeS32(size[0]);
      rectangle.add(12).writeS32(size[1]);
      events += 'client:' + pointText(size[0], size[1]) + '/';
      return 1;
    }, 'int', ['pointer', 'pointer'], 'stdcall');
const getWindowRectangleReplacement = new NativeCallback(
    (_window, rectangle) => {
      const value = currentVector.windowRectangle;
      rectangle.writeS32(value[0]);
      rectangle.add(4).writeS32(value[1]);
      rectangle.add(8).writeS32(value[2]);
      rectangle.add(12).writeS32(value[3]);
      events += 'windowrect:' + pointText(value[0], value[1]) + ':' +
                pointText(value[2], value[3]) + '/';
      return 1;
    }, 'int', ['pointer', 'pointer'], 'stdcall');
const moveWindowReplacement = new NativeCallback(
    (window, x, y, width, height, repaint) => {
      events += 'move:' + hex8(window) + ':' + pointText(x, y) + ':' +
                pointText(width, height) + ':' + hex8(repaint) + '/';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
keepAlive.push(parametersInfoReplacement, systemMetricsReplacement,
               setWindowPositionReplacement, getClientRectangleReplacement,
               getWindowRectangleReplacement, moveWindowReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

muteNativeAudioImports();
replaceIat('SystemParametersInfoA', parametersInfoReplacement);
replaceIat('GetSystemMetrics', systemMetricsReplacement);
replaceIat('SetWindowPos', setWindowPositionReplacement);
replaceIat('GetClientRect', getClientRectangleReplacement);
replaceIat('GetWindowRect', getWindowRectangleReplacement);
replaceIat('MoveWindow', moveWindowReplacement);

const queryWorkArea = new NativeFunction(
    address(0x47ec2b), 'void', ['pointer', 'pointer'], 'mscdecl');
const resizeGameWindow = new NativeFunction(
    address(0x47ec82), 'void', ['int', 'int', 'uint'], 'mscdecl');
const queryWidth = Memory.alloc(4);
const queryHeight = Memory.alloc(4);
keepAlive.push(queryWorkArea, resizeGameWindow, queryWidth, queryHeight);

function snapshot(vector) {
  currentVector = vector;
  clientIndex = 0;
  events = '';
  setWord(0x4bc02c, vector.blockCopy);
  setWord(0x4bd044, vector.selected);
  setWord(0x4b9220 + vector.selected * 4, vector.surfaceWidth);
  setWord(0x4b9ae0 + vector.selected * 4, vector.surfaceHeight);
  setWord(0x4bbe80 + vector.selected * 4, vector.window);
  queryWidth.writeS32(0);
  queryHeight.writeS32(0);

  if (vector.function === 0x0047ec2b) {
    queryWorkArea(queryWidth, queryHeight);
  } else if (vector.function === 0x0047ec82) {
    resizeGameWindow(vector.desiredWidth, vector.desiredHeight,
                     vector.flags);
  } else {
    throw new Error('unsupported function: ' + hex8(vector.function));
  }

  return 'name=' + vector.name +
      ' width=' + hex8(queryWidth.readS32()) +
      ' height=' + hex8(queryHeight.readS32()) +
      ' requested_width=' + hex8(readWord(0x4b75b8)) +
      ' requested_height=' + hex8(readWord(0x4ba220)) +
      ' flags=' + hex8(readWord(0x4b9e08)) +
      ' events=' + events;
}

const rows = [];
for (const vector of vectors) rows.push(snapshot(vector));
send({done: true, rows: rows});
'''


def parse_hex(text):
    return int(text, 16)


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': parse_hex(row['function']),
                'desiredWidth': parse_hex(row['desired_width']),
                'desiredHeight': parse_hex(row['desired_height']),
                'flags': parse_hex(row['flags']),
                'blockCopy': parse_hex(row['block_copy']),
                'selected': parse_hex(row['selected']),
                'surfaceWidth': parse_hex(row['surface_width']),
                'surfaceHeight': parse_hex(row['surface_height']),
                'window': parse_hex(row['window']),
                'workareaResult': parse_hex(row['workarea_result']),
                'workareaRight': parse_hex(row['workarea_right']),
                'workareaBottom': parse_hex(row['workarea_bottom']),
                'screenWidth': parse_hex(row['screen_width']),
                'screenHeight': parse_hex(row['screen_height']),
                'metricCaption': parse_hex(row['metric_caption']),
                'metricFrame': parse_hex(row['metric_frame']),
                'windowRectangle': [parse_hex(row['window_left']),
                                    parse_hex(row['window_top']),
                                    parse_hex(row['window_right']),
                                    parse_hex(row['window_bottom'])],
                'clientCount': parse_hex(row['client_count']),
                'clientSizes': [
                    [parse_hex(row['client0_width']),
                     parse_hex(row['client0_height'])],
                    [parse_hex(row['client1_width']),
                     parse_hex(row['client1_height'])],
                    [parse_hex(row['client2_width']),
                     parse_hex(row['client2_height'])],
                    [parse_hex(row['client3_width']),
                     parse_hex(row['client3_height'])],
                ],
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY[
            'IMAGE_DIRECTORY_ENTRY_IMPORT']])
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

    import_names = ('SystemParametersInfoA', 'GetSystemMetrics',
                    'SetWindowPos', 'GetClientRect', 'GetWindowRect',
                    'MoveWindow')
    iat = {name: find_import_iat(executable, name) for name in import_names}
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
        device.resume(pid)
        if not finished.wait(45):
            raise RuntimeError('window geometry worker produced no snapshot')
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
    parser.add_argument('--case')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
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
            'suite': 'window-geometry',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0047EC2B', '0x0047EC82'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} window-geometry snapshots match')


if __name__ == '__main__':
    raise SystemExit(main())
