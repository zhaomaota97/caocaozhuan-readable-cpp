#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

from run_map_phase_transition_differential import (
    find_import_iat, reference_digest, sha256)

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'item_card_overlay.tsv'
FRIDA_PATH = Path(__file__).with_name('item_card_overlay_native.js')
PROCEDURES = (0x0044B046, 0x00451913, 0x00443653, 0x00448FF5)
IMPORTS = ('GetClientRect',)


def signed32(value):
    return value - (1 << 32) if value & 0x80000000 else value


def load_vectors(path):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        source = list(csv.DictReader(stream, delimiter='\t'))
    vectors = []
    for row in source:
        number = lambda name: int(row[name], 16)
        vectors.append({
            'name': row['case'],
            'width': signed32(number('width')),
            'left': signed32(number('left')),
            'top': signed32(number('top')),
            'right': signed32(number('right')),
            'bottom': signed32(number('bottom')),
            'slots': [number('slot0'), number('slot1'), number('slot2')],
            'camera_mode': number('camera_mode'),
            'camera_width': number('camera_width'),
            'camera_height': number('camera_height'),
            'icon_x': signed32(number('icon_x')),
            'icon_y': signed32(number('icon_y')),
            'icon_width': number('icon_width'),
            'icon_height': signed32(number('icon_height')),
            'icon_state': number('icon_state'),
        })
    if not vectors:
        raise ValueError('differential vector file is empty')
    return vectors


def run_native(vectors, executable, working_directory, iat):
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

    template = FRIDA_PATH.read_text(encoding='utf-8')
    source = template.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
            '__IAT__', json.dumps(iat, separators=(',', ':')))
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
            raise RuntimeError('item-card worker produced no snapshot')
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
    iat = find_import_iat(executable, IMPORTS)

    native_rows = run_native(vectors, executable, working_directory, iat)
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

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': 'item-card-overlay',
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
    print('PASS: ' + str(len(cxx_rows)) + ' item-card snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
