#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'record_validation.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let entry11Calls = 0;
let entry15Calls = 0;
let validationHooksInstalled = false;

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function smallIndex(pointer) {
  const value = pointer.toUInt32();
  if (value >= 0x4a1140 && value < 0x4a1140 + 0x68 * 0x19) {
    return Math.floor((value - 0x4a1140) / 0x19);
  }
  return 0xffffffff;
}

function event(text) {
  events += text + '/';
}

function entry(index) {
  return current.entries[index] || [0, 0, 0, 0, 0];
}

const tripleReplacement = new NativeCallback((record, index) => {
  index &= 0xff;
  const value = index < 3 ? current.triple[index] : 0;
  event('triple:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer', 'uint'], 'thiscall');

const earlyReplacement = new NativeCallback(pointer => {
  const index = smallIndex(pointer);
  const value = index < 0x68 ? entry(index)[4] : 0;
  event('early:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer'], 'thiscall');

const field00Replacement = new NativeCallback(pointer => {
  const unit = Math.floor((pointer.toUInt32() - 0x4b2c50) / 0x24);
  event('field00:' + hex8(unit) + ':' + hex8(current.index));
  return current.index;
}, 'uint', ['pointer'], 'thiscall');

const field10Replacement = new NativeCallback(pointer => {
  const unit = Math.floor((pointer.toUInt32() - 0x4b2c50) / 0x24);
  event('field10:' + hex8(unit) + ':' + hex8(current.field10));
  return current.field10;
}, 'uint', ['pointer'], 'thiscall');

const directionReplacement = new NativeCallback(() => {
  event('direction:' + hex8(current.direction));
  return current.direction;
}, 'int', ['pointer'], 'thiscall');

const markerPresentReplacement = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('marker_present:' + hex8(marker) + ':' + hex8(current.hasMarker));
  return current.hasMarker;
}, 'uint', ['pointer', 'int'], 'thiscall');

const markerValueReplacement = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('marker_value:' + hex8(marker) + ':' + hex8(current.markerValue));
  return current.markerValue;
}, 'int', ['pointer', 'int'], 'thiscall');

const entry11Replacement = new NativeCallback(pointer => {
  const index = smallIndex(pointer);
  if (current.operation === 'validate') {
    entry11Calls += 1;
    return index === current.searchMatch ? 0x32 : 0;
  }
  const value = index < 0x68 ? entry(index)[0] : 0;
  event('entry11:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer'], 'thiscall');

const entry14Replacement = new NativeCallback(pointer => {
  const index = smallIndex(pointer);
  const value = index < 0x68 ? entry(index)[1] : 0;
  event('entry14:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer'], 'thiscall');

const entry15Replacement = new NativeCallback(pointer => {
  const index = smallIndex(pointer);
  if (current.operation === 'validate') {
    entry15Calls += 1;
    return index === current.searchMatch ? current.action : 0;
  }
  const value = index < 0x68 ? entry(index)[2] : 0;
  event('entry15:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer'], 'thiscall');

const entry16Replacement = new NativeCallback(pointer => {
  const index = smallIndex(pointer);
  const value = index < 0x68 ? entry(index)[3] : 0;
  event('entry16:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'int', ['pointer'], 'thiscall');

const identityReplacement = new NativeCallback(pointer => {
  const value = pointer.toUInt32();
  if (value >= 0x4af4c0) {
    event('identity:type:' + hex8(Math.floor((value - 0x4af4c0) / 0x46)));
  } else {
    event('identity:entry:' + hex8(smallIndex(pointer)));
  }
  return pointer;
}, 'pointer', ['pointer'], 'thiscall');

function messageName(pointer) {
  switch (pointer.toUInt32()) {
    case 0x48b780: return 'weather';
    case 0x48b798: return 'hp';
    case 0x48b7a4:
    case 0x48b7cc:
    case 0x48b7f0:
    case 0x48b814: return 'requires';
    case 0x48b7b4: return 'bad_weather';
    case 0x48b7dc: return 'sunny';
    case 0x48b800: return 'cloudy';
    default: return 'unknown';
  }
}

const messageReplacement = new NativeCallback(
    (level, format, argument1, argument2) => {
      const name = messageName(format);
      event('message:' + name + ':' + hex8(level));
      if (name === 'requires') {
        const type = Math.floor((argument1.toUInt32() - 0x4af4c0) / 0x46);
        event('message_type:' + hex8(type));
        event('message_entry:' + hex8(smallIndex(argument2)));
      }
      return 1;
    }, 'int', ['int', 'pointer', 'pointer', 'pointer'], 'mscdecl');

const helperReplacements = [
  [0x4065f0, tripleReplacement],
  [0x40c76e, earlyReplacement],
  [0x45f670, field00Replacement],
  [0x472c90, field10Replacement],
  [0x44a1d4, directionReplacement],
  [0x409540, entry11Replacement],
  [0x409520, entry14Replacement],
  [0x41dd70, entry15Replacement],
  [0x41ddb0, entry16Replacement],
  [0x45f710, identityReplacement],
  [0x42f699, messageReplacement]
];
for (const [rva, replacement] of helperReplacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const hasMarker = new NativeFunction(
    address(0x407a09), 'uint', ['pointer', 'int'], 'thiscall');
const markerValue = new NativeFunction(
    address(0x407af2), 'uint', ['pointer', 'int'], 'thiscall');
const validateAction = new NativeFunction(
    address(0x41fec9), 'int', ['uint', 'uint', 'int'], 'mscdecl');
keepAlive.push(hasMarker, markerValue, validateAction);

const installedMarkerPresence = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('marker_present:' + hex8(marker) + ':' + hex8(current.hasMarker));
  return current.hasMarker;
}, 'uint', ['pointer', 'int'], 'thiscall');
const installedMarkerValue = new NativeCallback((record, marker) => {
  marker &= 0xff;
  event('marker_value:' + hex8(marker) + ':' + hex8(current.markerValue));
  return current.markerValue;
}, 'int', ['pointer', 'int'], 'thiscall');
keepAlive.push(installedMarkerPresence, installedMarkerValue);

function installValidationHooks() {
  if (validationHooksInstalled) return;
  Interceptor.replace(address(0x407a09), installedMarkerPresence);
  Interceptor.replace(address(0x407af2), installedMarkerValue);
  validationHooksInstalled = true;
}

function snapshot(vector) {
  current = vector;
  events = '';
  entry11Calls = 0;
  entry15Calls = 0;
  let result = 0;
  if (vector.operation === 'has' || vector.operation === 'value') {
    const record = Memory.alloc(0x40);
    record.writeByteArray(new Array(0x40).fill(0));
    record.add(0x2e).writeByteArray(vector.triple);
    result = vector.operation === 'has'
        ? hasMarker(record, vector.marker)
        : markerValue(record, vector.marker) & 0xff;
  } else if (vector.operation === 'validate') {
    installValidationHooks();
    result = validateAction(vector.action, vector.unit, vector.show) >>> 0;
  } else {
    throw new Error('unknown operation: ' + vector.operation);
  }
  return 'name=' + vector.name + ' result=' + hex8(result) +
      ' entry11_calls=' + hex8(entry11Calls) +
      ' entry15_calls=' + hex8(entry15Calls) + ' events=' + events;
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def parse_number(text):
    return int(text, 16)


def parse_triple(text):
    values = [int(value, 16) for value in text.split(',')]
    if len(values) != 3:
        raise ValueError('invalid triple')
    return values


def parse_entries(text):
    entries = [[0, 0, 0, 0, 0] for _ in range(0x68)]
    if text == '-':
        return entries
    for record in text.split(';'):
        fields = record.split(':')
        if len(fields) != 6:
            raise ValueError('invalid table entry')
        index = int(fields[0], 16)
        if not 0 <= index < len(entries):
            raise ValueError('table entry index out of range')
        entries[index] = [int(value, 16) for value in fields[1:]]
    return entries


def load_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'operation': row['operation'],
                'marker': parse_number(row['marker']),
                'triple': parse_triple(row['triple']),
                'entries': parse_entries(row['entries']),
                'unit': parse_number(row['unit']),
                'action': parse_number(row['action']),
                'show': parse_number(row['show']),
                'index': parse_number(row['index']),
                'field10': parse_number(row['field10']),
                'direction': parse_number(row['direction']),
                'hasMarker': parse_number(row['has_marker']),
                'markerValue': parse_number(row['marker_value']),
                'searchMatch': parse_number(row['search_match']),
            })
    if not rows:
        raise ValueError('record-validation vector file is empty')
    return rows


def load_reference_image():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module
    raise ValueError('Ekd5.exe is absent from the reference manifest')


def run_native(vectors, executable, working_directory):
    try:
        import frida
    except ImportError as error:
        raise RuntimeError('Frida is required for native differential tests') from error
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
                errors.append(payload['error'])
            elif payload.get('done'):
                payloads.append(payload)
            finished.set()

    source = FRIDA_SOURCE.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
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
            raise RuntimeError('record-validation worker produced no snapshot')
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
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    if args.case:
        vectors = [vector for vector in vectors if vector['name'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    digest = sha256(executable)
    if digest != load_reference_image()['sha256']:
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if args.case:
        cxx_rows = [line for line in cxx_rows
                    if line.startswith('name=' + args.case + ' ')]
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
        'suite': 'record-validation',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [
            '0x00407A09',
            '0x00407AF2',
            '0x0041FEC9',
        ],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) +
          ' record-validation snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
