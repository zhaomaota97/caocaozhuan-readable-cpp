#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'text_layout_cursor.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def load_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            parsed = {'case': row['case'], 'operation': row['operation']}
            for name in ('cursor_x', 'cursor_y', 'left', 'right', 'top',
                         'bottom', 'line_start_x', 'line_height',
                         'argument_x', 'argument_y'):
                parsed[name] = int(row[name], 0)
            rows.append(parsed)
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def load_reference_image():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module
    raise ValueError('Ekd5.exe is absent from the reference manifest')


FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function makeThiscallWrapper(rva, cleanupBytes) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [
    0x55, 0x89, 0xE5, 0x51,
    0xFF, 0x75, 0x10,
    0xFF, 0x75, 0x0C,
    0x8B, 0x4D, 0x08,
    0xE8, 0, 0, 0, 0,
    0x83, 0xC4, cleanupBytes,
    0x59, 0xC9, 0xC3,
  ];
  Memory.patchCode(trampoline, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  const target = Process.getModuleByName('Ekd5.exe').base.add(rva);
  trampoline.add(14).writeS32(target.sub(trampoline.add(18)).toInt32());
  return new NativeFunction(trampoline, 'void',
                            ['pointer', 'uint32', 'uint32']);
}

const moveX = makeThiscallWrapper(0xEB54, 4);
const moveY = makeThiscallWrapper(0xEB97, 4);
const moveTo = makeThiscallWrapper(0xEBD7, 0);
const lineStart = makeThiscallWrapper(0xEBFC, 4);
const advance = makeThiscallWrapper(0xEC3F, 8);
const setShadowIndex = makeThiscallWrapper(0xECF4, 4);
const setShadowEnabled = makeThiscallWrapper(0xED0A, 4);
const setRenderMode = makeThiscallWrapper(0xED20, 4);
const setLineHeight = makeThiscallWrapper(0xED6D, 4);
const setRightLimit = makeThiscallWrapper(0xED8C, 4);
const resetRightLimit = makeThiscallWrapper(0xEDAB, 8);
const writeSignedDecimal = new NativeFunction(
    moduleBase.add(0xE499), 'uint32', ['pointer', 'int']);
const writeUnsignedDecimal = new NativeFunction(
    moduleBase.add(0xE501), 'uint32', ['pointer', 'uint32']);

function makeState(vector) {
  const state = Memory.alloc(0x100);
  state.writeByteArray(new Array(0x100).fill(0));
  state.add(0x04).writeU32(vector.cursor_x);
  state.add(0x08).writeU32(vector.cursor_y);
  state.add(0x0C).writeU32(vector.left);
  state.add(0x10).writeU32(vector.right);
  state.add(0x14).writeU32(vector.top);
  state.add(0x18).writeU32(vector.bottom);
  state.add(0x1C).writeU32(vector.line_start_x);
  state.add(0x24).writeU8(vector.line_height);
  return state;
}

function snapshot(vector) {
  const state = makeState(vector);
  let decimalResult = null;
  let decimalOutput = null;
  let decimalUsed = 0;
  if (vector.operation === 'decimal_signed' ||
      vector.operation === 'decimal_unsigned') {
    decimalOutput = Memory.alloc(64);
    decimalOutput.writeByteArray(new Array(64).fill(0xCC));
    const cursorSlot = Memory.alloc(4);
    cursorSlot.writePointer(decimalOutput);
    if (vector.operation === 'decimal_signed') {
      decimalResult = writeSignedDecimal(
          cursorSlot, vector.argument_x | 0);
    } else {
      decimalResult = writeUnsignedDecimal(
          cursorSlot, vector.argument_x);
    }
    decimalUsed = cursorSlot.readPointer().sub(decimalOutput).toUInt32();
  } else switch (vector.operation) {
    case 'move_x':
      moveX(state, vector.argument_x, 0);
      break;
    case 'move_y':
      moveY(state, vector.argument_y, 0);
      break;
    case 'move_to':
      moveTo(state, vector.argument_x, vector.argument_y);
      break;
    case 'line_start':
      lineStart(state, vector.argument_x, 0);
      break;
    case 'advance':
      advance(state, 0, 0);
      break;
    case 'set_line_height':
      setLineHeight(state, vector.argument_x, 0);
      break;
    case 'set_right_limit':
      setRightLimit(state, vector.argument_x, 0);
      break;
    case 'reset_right_limit':
      resetRightLimit(state, 0, 0);
      break;
    case 'set_shadow_index':
      setShadowIndex(state, vector.argument_x, 0);
      break;
    case 'set_shadow_enabled':
      setShadowEnabled(state, vector.argument_x, 0);
      break;
    case 'set_render_mode':
      setRenderMode(state, vector.argument_x, 0);
      break;
    default:
      throw new Error('unknown operation: ' + vector.operation);
  }
  let bytes = '';
  for (let i = 0; i < 0x40; i++) {
    bytes += state.add(i).readU8().toString(16).padStart(2, '0');
  }
  let row = vector.case + '\t' + vector.operation + '\t' +
      state.add(4).readU32() + '\t' + state.add(8).readU32() + '\t' +
      state.add(0x1C).readU32() + '\t' + bytes;
  if (decimalResult !== null) {
    row += '\t' + decimalResult + '\t' + decimalUsed;
    for (let index = 0; index < 64; index++) {
      row += decimalOutput.add(index).readU8().toString(16).padStart(2, '0');
    }
  }
  return row;
}

send({rows: vectors.map(snapshot)});
'''


def run_native(vectors, executable, working_directory):
    try:
        import frida
    except ImportError as error:
        raise RuntimeError('Frida is required for native differential tests') from error

    finished = threading.Event()
    messages = []

    def on_message(message, data):
        messages.append(message)
        if message.get('type') == 'send':
            finished.set()

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(
            FRIDA_SOURCE.replace('__VECTORS__',
                                 json.dumps(vectors, separators=(',', ':'))))
        script.on('message', on_message)
        script.load()
        if not finished.wait(15):
            raise RuntimeError('native differential worker produced no snapshot')
        response = messages[0]
        if response.get('type') != 'send':
            raise RuntimeError(response.get('description', 'native worker failed'))
        return response['payload']['rows']
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def run_cxx(probe, vectors_path):
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    return completed.stdout.splitlines()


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
    vectors = load_vectors(args.vectors)
    reference = load_reference_image()
    actual_digest = sha256(executable)
    if actual_digest != reference['sha256']:
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    cxx_rows = run_cxx(probe, args.vectors.resolve())
    native_rows = run_native(vectors, executable, working_directory)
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
        'suite': 'text-layout-cursor',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': actual_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [
            '0x0040EB54', '0x0040EB97', '0x0040EBD7',
            '0x0040EBFC', '0x0040EC3F', '0x0040ECF4',
            '0x0040ED0A', '0x0040ED20', '0x0040ED6D',
            '0x0040ED8C', '0x0040EDAB',
            '0x0040E499', '0x0040E501',
        ],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' native/C++ snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
