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
const staticMetadata = 0x48f568;
let firstMetadata = 0;

function address(value) {
  return base.add(value - 0x400000);
}

function u32(value) {
  return address(value).readU32();
}

function classify(value, metadata) {
  if (value === staticMetadata) return 'static';
  if (value === metadata) return 'self';
  return 'dynamic';
}

function fnv(pointer, size) {
  const bytes = new Uint8Array(pointer.readByteArray(size));
  let hash = 2166136261;
  for (const value of bytes) {
    hash ^= value;
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash;
}

function normalizedPageHash(metadata) {
  const descriptor = address(metadata);
  const regionAddress = descriptor.add(0x10).readU32();
  const region = address(regionAddress);
  const bytes = new Uint8Array(region.readByteArray(0x10000));
  let hash = 2166136261;
  for (let offset = 0; offset < bytes.length; offset++) {
    let value = bytes[offset];
    if (offset % 0x1000 < 4) {
      const page = offset - (offset % 0x1000);
      const relative = address(regionAddress + page).readU32() - regionAddress;
      value = (relative >>> ((offset % 4) * 8)) & 0xff;
    }
    hash ^= value;
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash;
}

function snapshot(metadata) {
  const descriptor = address(metadata);
  return {
    metadata: metadata === staticMetadata ? 'static' : 'dynamic',
    next: classify(descriptor.readU32(), metadata),
    previous: classify(descriptor.add(4).readU32(), metadata),
    descriptorDelta: descriptor.add(8).readU32() - metadata,
    pageDelta: descriptor.add(0xc).readU32() - metadata,
    span: descriptor.add(0x14).readU32() - descriptor.add(0x10).readU32(),
    descriptorHash: fnv(descriptor.add(0x18), 0x2000),
    pageHash: normalizedPageHash(metadata),
  };
}

Interceptor.attach(address(0x483ea0), {
  onLeave(retval) {
    firstMetadata = retval.toUInt32();
  }
});

Interceptor.attach(address(0x483bc0), {
  onLeave(retval) {
    try {
      const first = snapshot(firstMetadata);
      const initializePrivateHeap = new NativeFunction(
          address(0x483ea0), 'uint32', [], 'mscdecl');
      const secondMetadata = initializePrivateHeap();
      send({
        startupResult: retval.toUInt32(),
        handleNonzero: u32(0x4bd764) !== 0,
        first,
        secondResultNonzero: secondMetadata !== 0,
        second: snapshot(secondMetadata),
        list: snapshot(staticMetadata),
        done: true,
      });
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
  }
});
'''


def render_snapshot(name, snapshot):
    return [
        f'{name}.next={snapshot["next"]}',
        f'{name}.previous={snapshot["previous"]}',
        f'{name}.descriptor-delta={snapshot["descriptorDelta"]}',
        f'{name}.page-delta={snapshot["pageDelta"]}',
        f'{name}.span={snapshot["span"]}',
        f'{name}.descriptor-hash={snapshot["descriptorHash"]}',
        f'{name}.page-hash={snapshot["pageHash"]}',
    ]


def render_native(payload):
    lines = [
        f'startup-result={payload["startupResult"]}',
        f'handle-nonzero={int(payload["handleNonzero"])}',
        'first.metadata=static',
    ]
    lines.extend(render_snapshot('first', payload['first']))
    lines.append(f'second-result-nonzero={int(payload["secondResultNonzero"])}')
    lines.append('second.metadata=dynamic')
    lines.extend(render_snapshot('second', payload['second']))
    lines.extend(render_snapshot('list', payload['list']))
    return lines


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
            raise RuntimeError('startup heap worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]
    finally:
        session.detach()
        device.kill(pid)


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
            'suite': 'startup-heap',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'outputSha256': output_digest,
            'functions': ['0x00483BC0', '0x00483EA0'],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: startup heap snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
