#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_placement.tsv'
DEFAULT_PREPARATION_VECTORS = ROOT / 'tests' / 'vectors' / 'window_preparation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const preparationVectors = __PREPARATION_VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const base = module.base;
const keepAlive = [];
let vector = null;
let preparation = null;
let events = [];
let heightIndex = 0;
let placement = null;
let object = null;
let attachedOffset = -1;
let selectedCursor = 0;

function callback(signature, arguments_, implementation) {
  const value = new NativeCallback(implementation, signature, arguments_,
                                   'stdcall');
  keepAlive.push(value);
  return value;
}

function installIat(rva, value) {
  const slot = base.add(rva);
  slot.writePointer(value);
  keepAlive.push(slot);
}

const cursorCallback = callback('int', ['pointer'], cursor => {
  events.push('cursor');
  cursor.writeS32(vector.cursor_x);
  cursor.add(4).writeS32(vector.cursor_y);
  return 1;
});

const rectangleCallback = callback(
    'int', ['uint32', 'pointer'], (window, rectangle) => {
      events.push('rectangle:' + window);
      rectangle.writeS32(vector.rect_left);
      rectangle.add(4).writeS32(vector.rect_top);
      rectangle.add(8).writeS32(vector.rect_right);
      rectangle.add(12).writeS32(vector.rect_bottom);
      return 1;
    });

const metricCallback = callback('int', ['int'], index => {
  events.push('metric:' + index);
  if (index === 0) return vector.screen_width;
  const result = index === 1 ? (heightIndex++ === 0
      ? vector.screen_height_first : vector.screen_height_second) : 0;
  return result;
});

const realMulDivSlot = base.add(0x860E8).readPointer();
const realMulDiv = new NativeFunction(realMulDivSlot, 'int',
                                      ['int', 'int', 'int']);
const mulDivCallback = callback(
    'int', ['int', 'int', 'int'], (number, numerator, denominator) => {
      events.push('muldiv:' + number + ':' + numerator + ':' + denominator);
      return realMulDiv(number, numerator, denominator);
    });

const setWindowPosCallback = callback(
    'int', ['uint32', 'uint32', 'int', 'int', 'int', 'int', 'uint32'],
    (window, insertAfter, x, y, width, height, flags) => {
      events.push('set');
      placement = [window, x, y, width, height, flags];
      return 1;
    });

const getParentCallback = callback('uint32', ['uint32'], window => {
  if (preparation !== null) {
    events.push('parent:' + window);
    return preparation.parent_window;
  }
  return 0;
});
const enableWindowCallback = callback('int', ['uint32', 'int'],
                                      (window, enable) => {
  if (preparation !== null) {
    events.push('enable:' + window + ':' + enable);
    object.add(4).writeU32(preparation.mutated_window);
  }
  return 0;
});
const loadCursorCallback = callback('uint32', ['uint32', 'uint32'],
                                    (instance, resource) => {
  if (preparation !== null) {
    events.push('load:' + instance + ':' + resource);
    return preparation.cursor;
  }
  return 0;
});
const setCursorCallback = callback('uint32', ['uint32'], cursor => {
  if (preparation !== null) {
    events.push('set-cursor:' + cursor);
    selectedCursor = cursor;
  }
  return 0;
});

installIat(0x86268, cursorCallback);
installIat(0x86398, rectangleCallback);
installIat(0x8627C, metricCallback);
installIat(0x860E8, mulDivCallback);
installIat(0x86280, setWindowPosCallback);
installIat(0x8639C, getParentCallback);
installIat(0x862E8, enableWindowCallback);
installIat(0x863B0, loadCursorCallback);
installIat(0x86294, setCursorCallback);

Interceptor.attach(base.add(0x6E982), {
  onEnter() {
    if (vector !== null) {
      events.push('prepare');
      object.add(4).writeU32(vector.prepared_window);
    }
  },
});

const updateBoldCallback = callback('void', ['pointer'], _command => {
  events.push('bold');
});
Interceptor.replace(base.add(0x746AD), updateBoldCallback);

function makeFastcall0(rva) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [
    0x55, 0x89, 0xE5, 0x51, 0x8B, 0x4D, 0x08,
    0xE8, 0, 0, 0, 0, 0x59, 0xC9, 0xC3,
  ];
  Memory.patchCode(trampoline, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  const target = base.add(rva);
  trampoline.add(8).writeS32(target.sub(trampoline.add(12)).toInt32());
  return new NativeFunction(trampoline, 'void', ['pointer']);
}

const placeFloatingWindow = makeFastcall0(0x6F9BA);
const prepareFloatingWindow = makeFastcall0(0x6E982);

const attachEmbeddedCallback = new NativeCallback(
    (embedded, window, parent) => {
      events.push('attach:' + window + ':' + parent);
      attachedOffset = embedded.sub(object).toInt32();
    }, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
keepAlive.push(attachEmbeddedCallback);
Interceptor.replace(base.add(0x6E523), attachEmbeddedCallback);

function snapshot(value) {
  vector = value;
  preparation = null;
  events = [];
  heightIndex = 0;
  placement = null;
  if (object === null) object = Memory.alloc(0x30);
  object.writeByteArray(new Array(0x30).fill(0));
  object.writeU32(0x12345678);
  object.add(4).writeU32(0x11111111);
  object.add(8).writeU32(0xAABBCCDD);

  placeFloatingWindow(object);
  const result = placement === null
      ? [0, 0, 0, 0, 0, 0] : placement;
  return [
    value.name || value.case,
    events.join(','),
    object.add(4).readU32(),
    result[0], result[1], result[2], result[3], result[4], result[5],
  ].join('\t');
}

function snapshotPreparation(value) {
  vector = null;
  preparation = value;
  events = [];
  attachedOffset = -1;
  selectedCursor = 0;
  if (object === null) object = Memory.alloc(0x30);
  object.writeByteArray(new Array(0x30).fill(0));
  object.writeU32(0x12345678);
  object.add(4).writeU32(value.initial_window);
  object.add(8).writeU32(0xAABBCCDD);
  object.add(12).writeU32(0x11223344);

  prepareFloatingWindow(object);
  return [
    value.case,
    events.join(','),
    object.add(4).readU32(),
    attachedOffset,
    selectedCursor,
  ].join('\t');
}

send({rows: vectors.map(snapshot).concat(
    preparationVectors.map(snapshotPreparation))});
'''


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if not rows:
        raise ValueError('window-placement vector file is empty')
    for row in rows:
        for name in row:
            if name != 'case':
                row[name] = int(row[name], 0)
    return rows


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(executable, cwd, vectors, preparation_vectors):
    try:
        import frida
    except ImportError as error:
        raise RuntimeError('Frida is required for native differential tests') from error

    finished = threading.Event()
    errors = []
    payloads = []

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
        elif 'rows' in payload:
            payloads.append(payload['rows'])
            finished.set()

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        source = (FRIDA_SOURCE
                  .replace('__VECTORS__',
                           json.dumps(vectors, separators=(',', ':')))
                  .replace('__PREPARATION_VECTORS__',
                           json.dumps(preparation_vectors,
                                      separators=(',', ':'))))
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(30):
            raise RuntimeError('window-placement worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--preparation-vectors', type=Path,
                        default=DEFAULT_PREPARATION_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    vectors_path = args.vectors.resolve()
    preparation_vectors_path = args.preparation_vectors.resolve()
    probe = args.cxx_probe.resolve()
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    vectors = load_vectors(vectors_path)
    preparation_vectors = load_vectors(preparation_vectors_path)
    native = run_native(executable, cwd, vectors, preparation_vectors)
    completed = subprocess.run(
        [str(probe), str(vectors_path), str(preparation_vectors_path)],
        check=True, capture_output=True, text=True, encoding='utf-8')
    cxx = completed.stdout.splitlines()
    if cxx != native:
        for index, (expected, actual) in enumerate(zip(cxx, native)):
            if expected != actual:
                print(f'mismatch at vector {index}: C++={expected!r} '
                      f'native={actual!r}')
                break
        if len(cxx) != len(native):
            print(f'row count mismatch: C++={len(cxx)} native={len(native)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'window-placement-and-preparation',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors) + len(preparation_vectors),
            'outputSha256': output_digest,
            'functions': ['0x0046F9BA', '0x0046E982'],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: ' + str(len(cxx)) + ' native/C++ snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
