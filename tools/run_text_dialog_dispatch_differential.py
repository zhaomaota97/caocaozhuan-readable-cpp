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
VECTORS = ROOT / 'tests' / 'vectors' / 'text_dialog_dispatch.tsv'
SOURCE = ROOT / 'tools' / 'text_dialog_dispatch_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'


def parse_hex(text):
    return int(text, 16)


def parse_s32(text):
    value = parse_hex(text)
    return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'editor_mode': parse_hex(row['editor_mode']),
                'fixed_zero': parse_hex(row['fixed_zero']),
                'mode': parse_s32(row['mode']),
                'window': parse_hex(row['window']),
                'field_2': parse_hex(row['field_2']),
                'text': parse_hex(row['text']),
                'confirm_result': parse_hex(row['confirm_result']),
                'quantity_result': parse_s32(row['quantity_result']),
            })
    return rows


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


def run_worker(source, vectors, executable, working_directory, iat):
    finished = threading.Event()
    rows = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or message.get('description', ''))
            finished.set()
        elif message.get('type') == 'send':
            payload = message.get('payload', {})
            if payload.get('done'):
                rows.extend(payload.get('rows', []))
            else:
                errors.append(str(payload))
            finished.set()

    script_source = source.replace(
        '__VECTORS__', json.dumps(vectors, separators=(',', ':'))).replace(
            '__IAT__', json.dumps(iat, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(script_source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(45):
            raise RuntimeError('text dialog dispatch worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return rows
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
    parser.add_argument('--vectors', type=Path, default=VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vector_path = args.vectors.resolve()
    vectors = load_vectors(vector_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_worker(
        SOURCE.read_text(encoding='utf-8'), vectors, executable,
        working_directory, import_iat(executable, ('GetWindowRect',)))
    completed = subprocess.run(
        [str(probe), str(vector_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f'mismatch at row {index}')
                print('C++:    ' + actual)
                print('native: ' + expected)
                break
        if len(cxx_rows) != len(native_rows):
            print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'text-dialog-dispatch',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0046D9A4'],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} text-dialog dispatch snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
