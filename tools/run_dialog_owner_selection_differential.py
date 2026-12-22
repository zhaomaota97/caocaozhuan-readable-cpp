#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'dialog_owner_selection.tsv'
DEFAULT_SOURCE = ROOT / 'tools' / 'dialog_owner_selection_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
IMPORTS = ('GetWindowLongA', 'IsWindowVisible', 'GetWindowThreadProcessId',
           'EnumThreadWindows', 'GetParent')


def parse_hex(value):
    return int(value, 16)


def parse_list(value):
    if value == '-':
        return []
    return [parse_hex(item) for item in value.split(';')]


def load_vectors(path):
    vectors = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vector = {
                'name': row['case'],
                'operation': parse_hex(row['operation']),
                'selection': parse_hex(row['selection']),
                'window': parse_hex(row['window']),
                'style': parse_hex(row['style']),
                'visible': parse_hex(row['visible']),
                'initial_owner': parse_hex(row['initial_owner']),
                'initial_probe': parse_hex(row['initial_probe']),
                'cursor_window': parse_hex(row['cursor_window']),
            }
            for name in ('owner_sequence', 'node_window_sequence', 'enum_windows',
                         'enum_style', 'enum_visible', 'enum_owner',
                         'enum_probe', 'parent_sequence', 'alloc_sequence'):
                vector[name] = parse_list(row[name])
            vectors.append(vector)
    if not vectors:
        raise ValueError('differential vector file is empty')
    return vectors


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def import_iat(executable, names):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    base = image.OPTIONAL_HEADER.ImageBase
    result = {}
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name and imported.name.decode('ascii') in names:
                result[imported.name.decode('ascii')] = imported.address - base
    missing = [name for name in names if name not in result]
    if missing:
        raise RuntimeError('missing imports: ' + ','.join(missing))
    return result


def run_native(source, vectors, executable, working_directory, iat):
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

    script_source = source.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
            '__IAT__', json.dumps(iat, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(script_source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(45):
            raise RuntimeError('dialog-owner worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError('dialog-owner worker returned no rows')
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
    parser.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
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

    native_rows = run_native(
        args.source.resolve().read_text(encoding='utf-8'), vectors,
        executable, working_directory, import_iat(executable, IMPORTS))
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print('mismatch at vector ' + str(index))
                print('C++:    ' + actual)
                print('native: ' + expected)
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=' + str(len(cxx_rows)) +
                  ' native=' + str(len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'dialog-owner-selection',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0046E523', '0x0046E5FF'],
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' dialog-owner selection snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
