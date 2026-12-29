#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'game_record.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
RECORD_BYTES = 0x3D10


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def parse_initial(text):
    result = []
    if not text:
        return result
    for field in text.split(','):
        offset, value = field.split('=', 1)
        result.append([int(offset, 16), int(value, 16)])
    return result


def load_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            argc = int(row['argc'], 16)
            if argc > 2:
                raise ValueError('unsupported argument count')
            rows.append({
                'case': row['case'],
                'address': int(row['address'], 16),
                'argc': argc,
                'arg0': int(row['argument0'], 16),
                'arg1': int(row['argument1'], 16),
                'initial': parse_initial(row['initial']),
            })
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

function makeWrapper(address, argc, cleanupBytes) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xE5, 0x51];
  if (argc === 2) code.push(0xFF, 0x75, 0x10, 0xFF, 0x75, 0x0C);
  if (argc === 1) code.push(0xFF, 0x75, 0x0C);
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xC4, cleanupBytes, 0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(nextOffset)).toInt32());
  return new NativeFunction(trampoline, 'pointer',
                            ['pointer', 'uint32', 'uint32']);
}

function makeUnitParserWrapper(address) {
  const trampoline = Memory.alloc(48);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xE5, 0x51,
                0x8B, 0x45, 0x08, 0x05, 0x00, 0x01, 0x00, 0x00,
                0xFF, 0x75, 0x10, 0x50, 0xFF, 0x75, 0x0C,
                0x8B, 0x4D, 0x08, 0xE8, 0, 0, 0, 0,
                0x59, 0xC9, 0xC3];
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(23).writeS32(target.sub(trampoline.add(27)).toInt32());
  return new NativeFunction(trampoline, 'pointer',
                            ['pointer', 'uint32', 'uint32']);
}

const specs = {
  0x408BE3: [2, 4],
  0x40CC65: [1, 4], 0x40CF6A: [1, 4],
  0x40C537: [1, 4], 0x40C674: [1, 1],
  0x40C812: [0, 3], 0x40CB81: [0, 3],
  0x40C7A9: [1, 3], 0x40D51B: [1, 1], 0x40DA45: [1, 1],
  0x4065A0: [1, 4], 0x4065D0: [0, 1], 0x4065F0: [1, 1],
  0x406610: [0, 1], 0x406630: [0, 2], 0x406650: [0, 1],
  0x406670: [1, 3], 0x406690: [1, 3], 0x4066C0: [1, 3],
  0x4066E0: [1, 1], 0x406710: [0, 3], 0x406730: [0, 3],
  0x406783: [1, 3], 0x409500: [0, 2], 0x409520: [0, 1],
  0x409540: [0, 1], 0x409560: [0, 1], 0x409580: [1, 1],
  0x4095A0: [1, 1], 0x4095C0: [1, 1],
  0x4095E0: [1, 1], 0x409600: [0, 1], 0x409620: [2, 3],
  0x409650: [2, 3], 0x409680: [1, 1], 0x418C20: [0, 3],
  0x418C30: [0, 1], 0x418C50: [1, 3], 0x418C70: [1, 3],
  0x418C90: [0, 1], 0x418CB0: [1, 3], 0x418CD0: [2, 4],
  0x418D00: [1, 3], 0x418D20: [1, 3], 0x418D40: [1, 3],
  0x418D60: [1, 3], 0x418D80: [0, 1], 0x418DA0: [1, 3],
  0x418DD0: [1, 4], 0x418DF0: [1, 3]
};
for (const [address, spec] of Object.entries(specs)) {
  if (Number(address) === 0x408BE3) {
    specs[address].push(makeUnitParserWrapper(Number(address)));
  } else {
    const cleanup = Number(address) === 0x406783 ? spec[0] * 4 : 0;
    specs[address].push(makeWrapper(Number(address), spec[0], cleanup));
  }
}

const ignoredReturns = new Set([
  0x406670, 0x406690, 0x4066C0, 0x406730, 0x409620,
  0x409650, 0x418C50, 0x418C70, 0x418CB0, 0x418D00,
  0x418D20, 0x418D40, 0x418D60, 0x418DA0, 0x418DF0,
  0x40CB81,
]);
const pointerArguments = new Set([
  0x4065A0, 0x40CC65, 0x40CF6A, 0x40C537,
]);
const globalEntryFunctions = new Set([0x40D51B, 0x40DA45]);
const globalEntryTable = moduleBase.add(0x4A1140 - 0x400000);

const crcTable = new Uint32Array(256);
for (let n = 0; n < 256; n++) {
  let value = n;
  for (let bit = 0; bit < 8; bit++) {
    value = (value & 1) ? ((value >>> 1) ^ 0xEDB88320) : (value >>> 1);
  }
  crcTable[n] = value >>> 0;
}

function crc32(pointer, size) {
  let crc = 0xFFFFFFFF;
  for (let i = 0; i < size; i++) {
    crc = ((crc >>> 8) ^ crcTable[(crc ^ pointer.add(i).readU8()) & 0xFF]) >>> 0;
  }
  return (~crc) >>> 0;
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function snapshot(vector) {
  send({progress: vector.case});
  const state = Memory.alloc(__RECORD_BYTES__);
  state.writeByteArray(new Array(__RECORD_BYTES__).fill(0));
  for (const [offset, value] of vector.initial) {
    state.add(offset).writeU8(value & 0xFF);
  }
  const spec = specs[vector.address];
  if (!spec) throw new Error('missing native wrapper');
  if (globalEntryFunctions.has(vector.address)) {
    globalEntryTable.writeByteArray(
        state.add(0x2000).readByteArray(0x1900));
  }
  const argument0 = pointerArguments.has(vector.address)
      ? state.add(vector.arg0).toUInt32() : vector.arg0;
  const returned = spec[2](state, argument0, vector.arg1);
  let value = returned.toUInt32();
  if (spec[1] === 1) value &= 0xFF;
  if (spec[1] === 2) value &= 0xFFFF;
  if (spec[1] === 4) value = returned.sub(state).toUInt32();
  if (ignoredReturns.has(vector.address)) value = 0;
  return [
    vector.case,
    hex8(vector.address),
    String(spec[1]),
    hex8(value),
    hex8(crc32(state, __RECORD_BYTES__)),
  ].join('\t');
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
    last_progress = []

    def on_message(message, data):
        messages.append(message)
        if message.get('type') == 'send' and 'progress' in message.get('payload', {}):
            last_progress.append(message['payload']['progress'])
        elif message.get('type') == 'send':
            finished.set()

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        source = FRIDA_SOURCE.replace(
            '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
        source = source.replace('__RECORD_BYTES__', str(RECORD_BYTES))
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(20):
            progress = last_progress[-1] if last_progress else '<none>'
            raise RuntimeError('native differential worker produced no snapshot; '
                               'last vector: ' + progress)
        for message in messages:
            if message.get('type') == 'send' and 'rows' in message.get('payload', {}):
                return message['payload']['rows']
        raise RuntimeError(messages[0].get('description', 'native worker failed'))
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def run_cxx(probe, vectors_path, address=None):
    command = [str(probe), str(vectors_path)]
    if address is not None:
        command.extend(['--address', hex(address)])
    completed = subprocess.run(
        command, check=True, capture_output=True, text=True, encoding='utf-8')
    return completed.stdout.splitlines()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--address', type=lambda value: int(value, 0))
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors)
    if args.address is not None:
        vectors = [vector for vector in vectors
                   if vector['address'] == args.address]
        if not vectors:
            raise ValueError('differential address was not found: '
                             + hex(args.address))
    reference = load_reference_image()
    actual_digest = sha256(executable)
    if actual_digest != reference['sha256']:
        raise ValueError('Ekd5.exe digest does not match the reference manifest')
    cxx_rows = run_cxx(probe, args.vectors.resolve(), args.address)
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
    addresses = sorted({row['address'] for row in vectors})
    report = {
        'schemaVersion': 1,
        'suite': 'game-record',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': actual_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'recordBytes': RECORD_BYTES,
        'outputSha256': output_digest,
        'functions': [f'0x{address:08X}' for address in addresses],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' native/C++ record snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
