#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

from run_map_phase_transition_differential import reference_digest, sha256

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'positioned_sequence_text_render.tsv'
FRIDA_PATH = Path(__file__).with_name('positioned_sequence_text_render_native.js')
PROCEDURES = (0x004327EF,)


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        source = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in source:
        text = row['text']
        sizes = row['render_sizes']
        vectors.append({
            'name': row['case'],
            'transition': int(row['transition'], 16),
            'x': int(row['x'], 16),
            'y': int(row['y'], 16),
            'first': int(row['first'], 16),
            'second': int(row['second'], 16),
            'third': int(row['third'], 16),
            'unitWord': int(row['unit_word'], 16),
            'actionMode': int(row['action_mode'], 16),
            'text': ([] if text == '-' else list(bytes.fromhex(text))) + [0],
            'renderSizes': [] if sizes == '-' else [
                int(value) for value in sizes.split(',')],
        })
    if not vectors:
        raise ValueError('positioned render vector file is empty')
    return vectors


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
                errors.append(payload['error'])
                finished.set()
            elif payload.get('done'):
                payloads.append(payload)
                finished.set()

    source = FRIDA_PATH.read_text(encoding='utf-8').replace(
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
            raise RuntimeError('positioned render worker produced no snapshot')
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
        for index in range(min(len(cxx_rows), len(native_rows))):
            if cxx_rows[index] != native_rows[index]:
                print('mismatch at row ' + str(index))
                print('C++:    ' + cxx_rows[index])
                print('native: ' + native_rows[index])
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=' + str(len(cxx_rows)) +
                  ' native=' + str(len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': 'positioned-sequence-text-render',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': [f'0x{address:08X}' for address in PROCEDURES],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(cxx_rows)) +
          ' positioned render snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
