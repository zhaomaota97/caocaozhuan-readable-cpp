#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'startup_title_text.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x0042F114, 0x0042F190, 0x0042F422, 0x0042F890)

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const titleBuffer = moduleBase.add(0x4b1a18 - 0x400000);
let currentObject = 0;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function pointerToU32(pointer) { return ptr(pointer).toUInt32(); }
function hexBytes(pointer, length) {
  const bytes = new Uint8Array(pointer.readByteArray(length));
  let result = '';
  for (let index = 0; index < bytes.length; index += 1) {
    result += bytes[index].toString(16).padStart(2, '0');
  }
  return result;
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) {
    trace += ':' + (value >>> 0).toString(16).padStart(8, '0');
  }
  trace += ';';
}
function allocateBytes(bytes) {
  const buffer = Memory.alloc(bytes.length + 1);
  buffer.writeByteArray(new Uint8Array(bytes.concat([0])));
  return buffer;
}

function allocateStringList(bytes) {
  const data = Memory.alloc(bytes.length + 1);
  data.writeByteArray(new Uint8Array(bytes.concat([0])));
  const starts = [];
  let start = 0;
  while (start < bytes.length) {
    let end = start;
    while (end < bytes.length && bytes[end] !== 0) end += 1;
    starts.push(start);
    if (end === bytes.length) break;
    start = end + 1;
  }
  const pointers = Memory.alloc((starts.length + 1) * 4);
  for (let index = 0; index < starts.length; index += 1) {
    pointers.add(index * 4).writeU32(
        data.add(starts[index]).toUInt32());
  }
  pointers.add(starts.length * 4).writeU32(0);
  return {data: data, pointers: pointers};
}

const constructRecords = new NativeCallback(
    (base, stride, count, constructor, destructor) => {
      log('construct', [base.toUInt32() - currentObject, stride, count,
                        0x42fa40, 0x42b510]);
    }, 'void', ['pointer', 'uint', 'int', 'pointer', 'pointer'], 'stdcall');
Interceptor.replace(address(0x481440), constructRecords);

const fullwidth = new NativeFunction(
    address(0x42f114), 'void', ['pointer', 'uint'], 'mscdecl');
const formatter = new NativeFunction(
    address(0x42f190), 'void', ['pointer'], 'mscdecl');
const forwarder = new NativeFunction(
    address(0x42f422), 'void', ['uint', 'uint', 'uint', 'uint'], 'mscdecl');
const initializeList = new NativeFunction(
    address(0x42f890), 'pointer',
    ['pointer', 'pointer', 'pointer', 'uint', 'uint'], 'thiscall');

function snapshot(vector) {
  if (vector.operation === 0x42f114) {
    const output = Memory.alloc(64);
    output.writeByteArray(new Uint8Array(64));
    fullwidth(output, vector.value);
    return hexBytes(output, 64);
  }

  if (vector.operation === 0x42f890) {
    const object = Memory.alloc(0x134);
    object.writeByteArray(new Uint8Array(0x134));
    currentObject = ptr(object).toUInt32();
    trace = '';
    const stringList = allocateStringList(vector.text);
    const strings = stringList.pointers;
    let fixedData = ptr(0);
    if (vector.format.length !== 0) {
      fixedData = Memory.alloc(vector.format.length);
      fixedData.writeByteArray(new Uint8Array(vector.format));
    }
    initializeList(object, strings, fixedData,
                   vector.values[0] >>> 0, vector.values[1] >>> 0);
    object.add(4).writeU32(0);
    return trace + 'object=' + hexBytes(object, 0x134);
  }

  const format = allocateBytes(vector.format);
  const text = allocateBytes(vector.text);
  if (vector.operation === 0x42f422) {
    const stackArguments = [pointerToU32(format)];
    if (vector.usesText) stackArguments.push(pointerToU32(text));
    for (const value of vector.values) stackArguments.push(value);
    while (stackArguments.length < 4) stackArguments.push(0);
    titleBuffer.writeByteArray(new Uint8Array(0x200));
    forwarder(stackArguments[0], stackArguments[1],
              stackArguments[2], stackArguments[3]);
    return hexBytes(titleBuffer, 0x200);
  }

  const argBlock = Memory.alloc((vector.values.length + 2) * 4);
  argBlock.writeU32(pointerToU32(format));
  let argumentIndex = 1;
  if (vector.usesText) {
    argBlock.add(argumentIndex * 4).writeU32(pointerToU32(text));
    argumentIndex += 1;
  }
  for (let index = 0; index < vector.values.length; index += 1) {
    argBlock.add((argumentIndex + index) * 4).writeU32(vector.values[index]);
  }
  titleBuffer.writeByteArray(new Uint8Array(0x200));
  formatter(argBlock);
  return hexBytes(titleBuffer, 0x200);
}

send({rows: vectors.map(snapshot), done: true});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise ValueError('Ekd5.exe is absent from the reference manifest')


def decode_bytes(text):
  return [] if text == '-' else [
      int(text[index:index + 2], 16) for index in range(0, len(text), 2)]


def uses_text_argument(format_bytes):
  index = 0
  while index + 1 < len(format_bytes):
    if format_bytes[index] != 0x25:
      index += 1
      continue
    conversion = index + 1
    if 0x31 <= format_bytes[conversion] <= 0x38:
      conversion += 1
      if conversion >= len(format_bytes):
        return False
    if format_bytes[conversion] == ord('s'):
      return True
    index += 1
  return False


def load_vectors(path):
  vectors = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      values = [] if row['values'] == '-' else [
          int(value, 16) for value in row['values'].split(',')]
      vectors.append({
          'name': row['case'],
          'operation': int(row['operation'], 16),
          'value': int(row['value'], 16),
          'format': decode_bytes(row['format_hex']),
          'text': decode_bytes(row['text_hex']),
          'values': values,
      })
      vectors[-1]['usesText'] = uses_text_argument(vectors[-1]['format'])
  return vectors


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
      errors.append(message.get('stack') or message.get('description'))
      finished.set()
    elif message.get('type') == 'send':
      payloads.append(message.get('payload', {}))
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
    if not finished.wait(45):
      raise RuntimeError('startup title text worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print('mismatch at row ' + str(index))
        print('C++:    ' + actual)
        print('native: ' + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print('row count mismatch: C++=' + str(len(cxx_rows)) +
            ' native=' + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  report = {
      'schemaVersion': 1,
      'suite': 'startup-title-text',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': [f'0x{operation:08X}' for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) + ' startup title text snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
