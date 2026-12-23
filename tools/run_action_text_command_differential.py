#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'action_text_command.tsv'
WORKER = ROOT / 'tools' / 'action_text_command_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURE = 0x00413661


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


def load_vectors(path):
    vectors = []
    with Path(path).open(encoding='utf-8', newline='') as stream:
        header = stream.readline().rstrip('\r\n').split('\t')
        expected_header = [
            'case', 'mode', 'source', 'validate', 'parse', 'class0',
            'class1', 'class2', 'identity0', 'identity1', 'identity2',
            'name', 'text', 'expected']
        if header != expected_header:
            raise ValueError('unexpected action text command columns')
        for line in stream:
            fields = line.rstrip('\r\n').split('\t')
            if len(fields) < 13:
                raise ValueError('malformed action text command vector')
            if len(fields) == 13:
                fields.append('')
            vectors.append({
                'name': fields[0],
                'mode': int(fields[1], 16),
                'source': int(fields[2], 16),
                'validate': int(fields[3], 16),
                'parse': int(fields[4], 16),
                'classes': [int(fields[index], 16)
                            for index in range(5, 8)],
                'identities': [int(fields[index], 16)
                               for index in range(8, 11)],
                'name_index': int(fields[11], 16),
                'text': list(bytes.fromhex(fields[12])) + [0],
                'expected': fields[13],
            })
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
            errors.append(message.get('stack') or
                          message.get('description', 'native worker failed'))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if 'error' in payload:
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                payloads.append(payload)
                finished.set()

    source = WORKER.read_text(encoding='utf-8').replace(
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
        if not finished.wait(60):
            raise RuntimeError('action text command worker produced no snapshot')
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
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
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

    for vector, row in zip(vectors, cxx_rows):
        if vector['expected'] and row != vector['expected']:
            print('vector expectation mismatch: ' + vector['name'])
            print('actual:   ' + row)
            print('expected: ' + vector['expected'])
            return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': 'action-text-command',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [f'0x{PROCEDURE:08X}'],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) +
          ' action text command snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
