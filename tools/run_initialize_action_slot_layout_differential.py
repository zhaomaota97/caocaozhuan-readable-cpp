#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'initialize_action_slot_layout.tsv'
NATIVE_SOURCE = ROOT / 'tools' / 'initialize_action_slot_layout_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
PROCEDURES = (0x00423960,)


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def parse_hex(value):
    return 0 if not value or value == '-' else int(value, 16)


def parse_list(value):
    if not value or value == '-':
        return []
    return [parse_hex(item) for item in value.split(',')]


def load_vectors(path):
    vectors = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vectors.append({
                'name': row['case'],
                'action': parse_hex(row['action']),
                'source': parse_hex(row['source']),
                'sourceClass': parse_hex(row['source_class']),
                'initialC': parse_hex(row['initial_c']),
                'initialD': parse_hex(row['initial_d']),
                'object8': parse_hex(row['object8']),
                'actionResource': parse_hex(row['action_resource']),
                'activation': parse_hex(row['activation']),
                'validation': parse_hex(row['validation']),
                'slots': parse_list(row['slots']),
                'visuals': parse_list(row['visuals']),
                'delays': parse_list(row['delays']),
                'selections': parse_list(row['selections']),
                'scores': parse_list(row['scores']),
                'oldDelay': parse_hex(row['old_delay']),
                'oldSelection': parse_hex(row['old_selection']),
                'initialVisuals': parse_list(row['initial_visuals']),
                'completion': parse_hex(row['completion']),
            })
    return vectors


def run_native(vectors, executable, working_directory):
    import frida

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
            if payload.get('error'):
                errors.append(payload['error'])
            elif payload.get('done'):
                payloads.append(payload)
            else:
                errors.append(str(payload))
            finished.set()

    source = NATIVE_SOURCE.read_text(encoding='utf-8').replace(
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
            raise RuntimeError('action slot worker produced no snapshot')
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
    if len(vectors) != 12:
        raise ValueError('action slot vector count is not twelve')
    image_digest = sha256(executable)
    if image_digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print('FAIL:', vectors[index]['name'])
                print('C++:   ', actual)
                print('native:', expected)
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=%d native=%d' %
                  (len(cxx_rows), len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': 'initialize-action-slot-layout',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': image_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x%08X' % operation for operation in PROCEDURES],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: %d action slot snapshots match' % len(vectors))
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
