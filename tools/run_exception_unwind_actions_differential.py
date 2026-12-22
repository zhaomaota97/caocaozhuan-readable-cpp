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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'exception_unwind_actions.tsv'
FRIDA_PATH = Path(__file__).with_name('exception_unwind_actions_native.js')


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        source = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in source:
        vectors.append({
            'name': row['case'],
            'entry': int(row['entry'], 16),
            'mode': row['mode'],
            'frame_offset': int(row['frame_offset'], 16),
            'pointer_adjustment': int(row['pointer_adjustment'], 16),
            'target': int(row['target'], 16),
            'variant': row['variant'],
            'stored_value': int(row['stored_value'], 16),
            'result': int(row['return_result'], 16),
        })
    if not vectors:
        raise ValueError('exception unwind vector file is empty')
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
        if not finished.wait(120):
            raise RuntimeError('exception unwind worker produced no snapshot')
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
    entries = sorted({vector['entry'] for vector in vectors})
    report = {
        'schemaVersion': 1,
        'suite': 'exception-unwind-actions',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'snapshotCount': len(cxx_rows),
        'functionCount': len(entries),
        'outputSha256': output_digest,
        'functions': [f'0x{entry:08X}' for entry in entries],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(cxx_rows)) +
          ' exception unwind snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
