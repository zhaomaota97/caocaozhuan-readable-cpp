#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const base = Process.getModuleByName('Ekd5.exe').base;
function address(value) {
  return base.add(value - 0x400000);
}

function hashTable() {
  const table = address(0x49f1c0);
  let hash = 2166136261;
  for (let index = 0; index < 4000; index++) {
    const value = table.add(index * 2).readU16();
    hash ^= value & 0xff;
    hash = Math.imul(hash, 16777619) >>> 0;
    hash ^= value >>> 8;
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash >>> 0;
}

function samples(start) {
  const table = address(0x49f1c0);
  const values = [];
  for (let index = start; index < start + 8; index++) {
    values.push(table.add(index * 2).readU16());
  }
  return values;
}

Interceptor.attach(address(0x483bc0), {
  onLeave() {
    try {
      const table = address(0x49f1c0);
      for (let index = 0; index < 4000; index++) {
        const value = (Math.imul(index, 40503) + 0x5a5a) & 0xffff;
        table.add(index * 2).writeU16(value);
      }
      const reduce = new NativeFunction(
          address(0x427f8e), 'void', [], 'mscdecl');
      reduce();
      const first = {
        count: 4000,
        hash: hashTable(),
        first: samples(0),
        last: samples(3992),
      };
      reduce();
      const second = {
        count: 4000,
        hash: hashTable(),
        first: samples(0),
        last: samples(3992),
      };
      send({first, second, done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
  }
});
'''


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def run_native(executable, cwd):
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

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = device.attach(pid)
    try:
        script = session.create_script(FRIDA_SOURCE)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('status table worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]
    finally:
        session.detach()
        device.kill(pid)


def render_snapshot(name, snapshot):
    return [
        f'{name}-count={snapshot["count"]}',
        f'{name}-hash={snapshot["hash"]}',
        f'{name}-first=' + ','.join(str(value) for value in snapshot['first']),
        f'{name}-last=' + ','.join(str(value) for value in snapshot['last']),
    ]


def render_native(payload):
    return (render_snapshot('first', payload['first']) +
            render_snapshot('second', payload['second']))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native = render_native(run_native(executable, cwd))
    completed = subprocess.run(
        [str(probe)], check=True, capture_output=True, text=True,
        encoding='utf-8')
    cxx = completed.stdout.splitlines()
    if cxx != native:
        for index, (expected, actual) in enumerate(zip(cxx, native)):
            if expected != actual:
                print(f'mismatch at line {index}: C++={expected!r} '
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
            'suite': 'status-word-table',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'outputSha256': output_digest,
            'functions': ['0x00427F8E'],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: status word table snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
