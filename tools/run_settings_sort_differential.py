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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'settings_sort.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = Memory.alloc(0x20);
const rightRecord = recordBase.add(0x10);
const unitBase = Memory.alloc(0x48);
const rightUnit = unitBase.add(0x24);
const kindTable = Memory.alloc(0x10);
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
const nativeUnitBase = address(0x4b2c50);
let nativeLeftUnit = nativeUnitBase;
let nativeRightUnit = nativeUnitBase;
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0').toUpperCase();
}
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function event(text) { events += text + ';'; }
function isLeftRecord(pointer) {
  return pointer.toUInt32() === recordBase.toUInt32();
}
function isLeftUnit(pointer) {
  return pointer.toUInt32() === nativeLeftUnit.toUInt32();
}
function wrappedDifference(right, left) {
  return ((right >>> 0) - (left >>> 0)) | 0;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('send=' + pointerHex(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + hex32(lparam));
  return current.send_result | 0;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

const findUnit = new NativeCallback(record => {
  const left = isLeftRecord(record);
  event('find=' + (left ? 'L' : 'R') + ':' +
        hex32(left ? current.left_unit : current.right_unit));
  return (left ? current.left_unit : current.right_unit) & 0xff;
}, 'uint8', ['pointer'], 'thiscall');

const identity = new NativeCallback(record => {
  const left = isLeftRecord(record);
  const value = left ? current.left_id : current.right_id;
  event('identity=' + (left ? 'L' : 'R') + ':' + hex32(value));
  return value & 0xffff;
}, 'uint16', ['pointer'], 'thiscall');

const rank = new NativeCallback(record => {
  const left = isLeftRecord(record);
  const value = left ? current.left_rank : current.right_rank;
  event('rank=' + (left ? 'L' : 'R') + ':' + hex32(value));
  return value >>> 0;
}, 'uint', ['pointer'], 'thiscall');

function makeByteCallback(field, label) {
  return new NativeCallback(record => {
    const left = isLeftRecord(record);
    const value = left ? current['left_' + field] : current['right_' + field];
    event(label + '=' + (left ? 'L' : 'R') + ':' + hex32(value));
    return value & 0xff;
  }, 'uint8', ['pointer'], 'thiscall');
}

function makeFieldCallback(field, label) {
  return new NativeCallback(unit => {
    const left = isLeftUnit(unit);
    const value = left ? current['left_' + field] : current['right_' + field];
    event(label + '=' + (left ? 'L' : 'R') + ':' + hex32(value));
    return value >>> 0;
  }, 'uint', ['pointer'], 'thiscall');
}

function makeScoreCallback(index) {
  return new NativeCallback(record => {
    const left = isLeftRecord(record);
    const values = left ? current.left_scores : current.right_scores;
    const value = values[index] >>> 0;
    event('score' + index + '=' + (left ? 'L' : 'R') + ':' + hex32(value));
    return value;
  }, 'uint', ['pointer'], 'thiscall');
}

function makeStatCallback(index) {
  return new NativeCallback(unit => {
    const left = isLeftUnit(unit);
    const values = left ? current.left_stats : current.right_stats;
    const value = values[index] >>> 0;
    event('stat' + index + '=' + (left ? 'L' : 'R') + ':' + hex32(value));
    return value;
  }, 'uint', ['pointer'], 'thiscall');
}

const byte2c = makeByteCallback('byte_2c', 'byte2c');
const byte2d = makeByteCallback('byte_2d', 'byte2d');
const field10 = makeFieldCallback('field_10', 'field10');
const field14 = makeFieldCallback('field_14', 'field14');
const scoreCallbacks = [0, 1, 2, 3, 4, 5, 6].map(makeScoreCallback);
const statCallbacks = [0, 1, 2, 3, 4].map(makeStatCallback);

replaceIat('SendMessageA', sendMessage);
Interceptor.replace(address(0x477adc), findUnit);
Interceptor.replace(address(0x409500), identity);
Interceptor.replace(address(0x407872), rank);
Interceptor.replace(address(0x4065d0), byte2c);
Interceptor.replace(address(0x406650), byte2d);
Interceptor.replace(address(0x472c90), field10);
Interceptor.replace(address(0x472840), field14);
const scoreAddresses = [0x40721b, 0x40724a, 0x407126, 0x407188,
                        0x407157, 0x4071b9, 0x4071ea];
const statAddresses = [0x43f4fe, 0x43f5e3, 0x43f595, 0x43f631, 0x43f67f];
for (let index = 0; index < scoreCallbacks.length; index += 1) {
  Interceptor.replace(address(scoreAddresses[index]), scoreCallbacks[index]);
}
for (let index = 0; index < statCallbacks.length; index += 1) {
  Interceptor.replace(address(statAddresses[index]), statCallbacks[index]);
}

const spacingFunction = new NativeFunction(
    address(0x479da1), 'int', ['pointer', 'int'], 'thiscall');
const compareFunction = new NativeFunction(
    address(0x479f91), 'int', ['pointer', 'pointer', 'uint'], 'stdcall');
keepAlive.push(sendMessage, findUnit, identity, rank, byte2c, byte2d,
               field10, field14, ...scoreCallbacks, ...statCallbacks,
               spacingFunction, compareFunction);

const spacingParameters = [
  0x00486bf0, 0x00486ab8, 0x00486ac4, 0x00486ad4, 0x00486c00,
  0x00486c00, 0x00486ae8, 0x00486af8, 0x00486b08, 0x00486b18,
];

function prepare(vector) {
  current = Object.assign({}, vector);
  events = '';
  nativeLeftUnit = nativeUnitBase.add((current.left_unit & 0xff) * 0x24);
  nativeRightUnit = nativeUnitBase.add((current.right_unit & 0xff) * 0x24);
  recordBase.writeByteArray(new Uint8Array(0x20));
  unitBase.writeByteArray(new Uint8Array(0x48));
  kindTable.writeByteArray(new Uint8Array(0x10));
  kindTable.add(current.index * 4).writeU32(current.kind >>> 0);
  const object = Memory.alloc(0x20);
  object.add(0x10).writeU32(current.window >>> 0);
  object.add(0x18).writePointer(kindTable);
  Memory.protect(address(0x486b28), 4, 'rw-');
  address(0x486b28).writeU32(current.item_parameter >>> 0);
  return object;
}

function snapshotSpacing(vector) {
  const object = prepare(vector);
  if (vector.kind === 10) {
    event('parameter=' + hex32(vector.item_parameter));
  }
  const result = spacingFunction(object, vector.index | 0);
  return 'name=' + vector.case_name + ' trace=' + events +
         ' result=' + hex32(result);
}

function snapshotCompare(vector) {
  prepare(vector);
  const result = compareFunction(recordBase, rightRecord, vector.mode >>> 0);
  return 'name=' + vector.case_name + ' trace=' + events +
         ' result=' + hex32(result);
}

try {
  const spacingVectors = vectors.filter(v => v.function === 0x00479da1);
  const compareVectors = vectors.filter(v => v.function === 0x00479f91);
  const rows = spacingVectors.map(snapshotSpacing)
      .concat(compareVectors.map(snapshotCompare));
  send({rows: rows, done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? '' : current.case_name});
}
'''

HEX_FIELDS = (
    'function', 'index', 'kind', 'window', 'left_unit', 'right_unit',
    'mode', 'send_result', 'item_parameter', 'left_id', 'right_id',
    'left_rank', 'right_rank', 'left_byte_2c', 'right_byte_2c',
    'left_byte_2d', 'right_byte_2d', 'left_field_10', 'right_field_10',
    'left_field_14', 'right_field_14', 'left_score0', 'left_score1',
    'left_score2', 'left_score3', 'left_score4', 'left_score5',
    'left_score6', 'right_score0', 'right_score1', 'right_score2',
    'right_score3', 'right_score4', 'right_score5', 'right_score6',
    'left_stat0', 'left_stat1', 'left_stat2', 'left_stat3', 'left_stat4',
    'right_stat0', 'right_stat1', 'right_stat2', 'right_stat3', 'right_stat4',
)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  vectors = []
  for row in rows:
    vector = {'case_name': row['case']}
    for field in HEX_FIELDS:
      vector[field] = int(row[field], 16)
    vector['left_scores'] = [
        vector['left_score' + str(index)] for index in range(7)
    ]
    vector['right_scores'] = [
        vector['right_score' + str(index)] for index in range(7)
    ]
    vector['left_stats'] = [
        vector['left_stat' + str(index)] for index in range(5)
    ]
    vector['right_stats'] = [
        vector['right_stat' + str(index)] for index in range(5)
    ]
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

  iat = {'SendMessageA': find_import_iat(executable, 'SendMessageA')}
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
      raise RuntimeError('settings-sort worker produced no snapshot')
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
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'settings-sort',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00479DA1', '0x00479F91'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' settings-sort snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
