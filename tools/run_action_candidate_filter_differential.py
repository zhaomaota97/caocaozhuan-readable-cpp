#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_candidate_filter.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hex2(value) {
  return (value & 0xff).toString(16).padStart(2, '0');
}

function event(text) {
  events += text + '/';
}

const expand = new NativeCallback(
    (received, unit, flag, output, mode, firstLimit, secondLimit) => {
  event('expand:' + (received.toString() === receiver.toString() ? 'receiver' : 'bad') +
        ':' + hex2(unit) + ':' + hex2(flag) + ':' +
        hex8(output.sub(object).toUInt32()) + ':' + hex2(mode) + ':' +
        hex2(firstLimit) + ':' + hex2(secondLimit) + ':' +
        hex2(object.add(0x0d).readU8()));
  current.generated.forEach((value, index) => output.add(index).writeU8(value));
  output.add(current.generated.length).writeU8(0xff);
  return output;
}, 'pointer',
   ['pointer', 'uint', 'uint', 'pointer', 'uint', 'uint', 'uint'],
   'thiscall');
keepAlive.push(expand);
Interceptor.replace(address(0x43652e), expand);

let conditionCalls = 0;
const condition = new NativeCallback((action, unit) => {
  const call = conditionCalls++;
  const result = call < current.accept.length ? current.accept[call] : 0;
  event('condition:' + hex8(call) + ':' + hex2(action) + ':' +
        hex2(unit) + ':' + hex8(result));
  return result;
}, 'uint', ['uint', 'uint'], 'mscdecl');
keepAlive.push(condition);
Interceptor.replace(address(0x42097a), condition);

const filter = new NativeFunction(
    address(0x425349), 'void', ['pointer', 'uint'], 'thiscall');
keepAlive.push(filter);
const object = Memory.alloc(0x300);
const receiver = Memory.alloc(4);

function snapshot(vector) {
  try {
    current = vector;
    events = '';
    conditionCalls = 0;
    for (let index = 0; index < 0x300; ++index) object.add(index).writeU8(0xcc);
    for (let index = 0; index < 4; ++index) receiver.add(index).writeU8(0xa5);
    object.writeU8(vector.action & 0xff);
    object.add(8).writePointer(receiver);
    object.add(0x0c).writeU8(vector.unit & 0xff);
    object.add(0x2ca).writeU8(vector.flag & 0xff);
    filter(object, vector.mode & 0xff);
    let accepted = 0;
    while (accepted < 0xff && object.add(0x0d + accepted).readU8() !== 0xff) {
      accepted += 1;
    }
    const bytes = [];
    for (let index = 0; index < 0x20; ++index) {
      bytes.push(hex2(object.add(0x0c + index).readU8()));
    }
    return 'name=' + vector.name + ' events=' + events +
        'accepted=' + hex8(accepted) + ' bytes=' + bytes.join(':');
  } catch (error) {
    send({error: error.stack || String(error)});
    return '';
  }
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


def parse_list(text):
  if text == '-':
    return []
  return [parse_number(value) for value in text.split(',')]


def load_vectors(path):
  rows = []
  with Path(path).open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'name': row['case'],
          'action': parse_number(row['action']),
          'unit': parse_number(row['unit']),
          'flag': parse_number(row['flag']),
          'mode': parse_number(row['mode']),
          'generated': [value & 0xff for value in parse_list(row['generated'])],
          'accept': parse_list(row['accept']),
          'expected': parse_number(row['expected']),
      })
  if not rows:
    raise ValueError('action candidate filter vector file is empty')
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
      raise RuntimeError('action candidate filter worker produced no snapshot')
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
      'suite': 'action-candidate-filter',
      'nativeImage': 'Ekd5.exe',
      'nativeImageSha256': digest,
      'cxxProbeSha256': sha256(probe),
      'vectorCount': len(vectors),
      'outputSha256': output_digest,
      'functions': ['0x00425349'],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + '\n',
                           encoding='utf-8')
  print('PASS: ' + str(len(vectors)) +
        ' action-candidate-filter snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
