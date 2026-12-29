#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

from native_snapshot_cache import (
    load_native_snapshot,
    native_snapshot_key,
    snapshot_path,
    store_native_snapshot,
)

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'text_dialog_save_load.tsv'
DEFAULT_SOURCE = ROOT / 'tools' / 'text_dialog_save_load_native.js'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
DEFAULT_NATIVE_CACHE = ROOT / 'build-win32' / '.native-differential-cache'


def parse_hex(value):
    return int(value, 16)


def parse_s32(value):
    parsed = parse_hex(value)
    return parsed - 0x100000000 if parsed & 0x80000000 else parsed


def load_vectors(path):
    vectors = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            vectors.append({
                'name': row['case'],
                'index': parse_s32(row['index']),
                'confirm': parse_hex(row['confirm']),
                'header': parse_hex(row['header']),
                'open_zero': parse_hex(row['open_zero']),
                'open_editor': parse_hex(row['open_editor']),
                'editor': parse_hex(row['editor']),
                'config_first': parse_hex(row['config_first']),
                'config_second': parse_hex(row['config_second']),
                'transition_seed': parse_hex(row['transition_seed']),
                'flag_seed': parse_hex(row['flag_seed']),
                'map_seed': parse_hex(row['map_seed']),
            })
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


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + ' import is absent')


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
            raise RuntimeError('text dialog save/load worker timeout')
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError('text dialog save/load worker returned no rows')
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
    parser.add_argument('--native-cache-dir', type=Path,
                        default=DEFAULT_NATIVE_CACHE)
    parser.add_argument('--no-native-cache', action='store_true')
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_cache_key = native_snapshot_key(
        executable_digest=digest, working_directory=working_directory,
        vectors=vectors, input_paths=[
            Path(__file__), args.source.resolve(),
        ])
    native_cache_path = snapshot_path(
        args.native_cache_dir, 'text-dialog-save-load', native_cache_key)
    native_rows = None
    if not args.no_native_cache:
        native_rows = load_native_snapshot(
            native_cache_path, native_cache_key)
    native_cache_hit = native_rows is not None
    if native_rows is None:
        native_rows = run_native(
            args.source.resolve().read_text(encoding='utf-8'), vectors,
            executable, working_directory,
            {'wsprintfA': find_import_iat(executable, 'wsprintfA')})
        if not args.no_native_cache:
            store_native_snapshot(
                native_cache_path, native_cache_key, digest, native_rows)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if len(cxx_rows) != len(native_rows):
        print('row count mismatch: C++=' + str(len(cxx_rows)) +
              ' native=' + str(len(native_rows)))
        return 1
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f'mismatch at vector {index}')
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
            'suite': 'text-dialog-save-load',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': sha256(probe),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': ['0x0041AD06'],
            'nativeCacheHit': native_cache_hit,
            'nativeCacheKey': (
                native_cache_key if not args.no_native_cache else None),
        }, indent=2) + '\n', encoding='utf-8')
    print('PASS: ' + str(len(vectors)) +
          ' text-dialog save/load snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
