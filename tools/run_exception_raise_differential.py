#!/usr/bin/env python3
import argparse
import hashlib
import json
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

SCRIPT_TEMPLATE = r'''
const raiseIat = Process.getModuleByName('__MODULE_NAME__').base.add(
    __IAT_RVA__);
const raiseTarget = raiseIat.readPointer();
const performNativeCall = __CALL_NATIVE__;
const captured = {
  calls: 0,
  code: 0,
  flags: 0,
  count: 0,
  arguments: [],
};

function capture(code, flags, count, argumentsPointer) {
  captured.calls++;
  captured.code = code >>> 0;
  captured.flags = flags >>> 0;
  captured.count = count >>> 0;
  captured.arguments = [];
  for (let index = 0; index < count; index++) {
    captured.arguments.push(argumentsPointer.add(index * 4).readU32());
  }
  if (!performNativeCall) {
    send({captured, done: true});
  }
}

const replacement = new NativeCallback(
    capture, 'void', ['uint32', 'uint32', 'uint32', 'pointer'], 'stdcall');
Memory.protect(raiseIat, Process.pointerSize, 'rw-');
raiseIat.writePointer(replacement);

if (performNativeCall) {
  const base = Process.getModuleByName('Ekd5.exe').base;
  function address(value) {
    return base.add(value - 0x400000);
  }
  Interceptor.attach(address(0x483bc0), {
    onLeave() {
      try {
        const raiseCppException = new NativeFunction(
            address(0x481030), 'void', ['uint32', 'uint32'], 'stdcall');
        raiseCppException(0x12345678, 0x9abcdef0);
        raiseIat.writePointer(raiseTarget);
        send({captured, done: true});
      } catch (error) {
        send({error: String(error && error.stack || error)});
      }
    }
  });
}
'''


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_raise_iat(executable):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == b'RaiseException':
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError('RaiseException import is absent')


def run_frida_command(command, cwd, call_native):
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
    pid = device.spawn([str(command)], cwd=str(cwd), stdio='pipe')
    session = device.attach(pid)
    try:
        module_name = command.name
        source = SCRIPT_TEMPLATE.replace(
            '__CALL_NATIVE__', 'true' if call_native else 'false').replace(
                '__MODULE_NAME__', module_name).replace(
                    '__IAT_RVA__', hex(find_raise_iat(command)))
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(20):
            raise RuntimeError('exception probe produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]['captured']
    finally:
        session.detach()
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass


def render(payload):
    return [
        f'calls={payload["calls"]}',
        f'code={payload["code"]}',
        f'flags={payload["flags"]}',
        f'count={payload["count"]}',
        'arguments=' + ','.join(str(value) for value in payload['arguments']),
    ]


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

    native = render(run_frida_command(executable, cwd, True))
    cxx = render(run_frida_command(probe, probe.parent, False))
    if native != cxx:
        for index, (expected, actual) in enumerate(zip(native, cxx)):
            if expected != actual:
                print(f'mismatch at line {index}: C++={actual!r} '
                      f'native={expected!r}')
                break
        if len(native) != len(cxx):
            print(f'row count mismatch: C++={len(cxx)} native={len(native)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'exception-raise',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'outputSha256': output_digest,
            'functions': ['0x00481030'],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: C++ exception snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
