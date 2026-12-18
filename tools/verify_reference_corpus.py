#!/usr/bin/env python3
'''Validate imported native decompilation evidence.'''
import argparse
import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GHIDRA = ROOT / 'reference' / 'ghidra' / 'Ekd5'
LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
MANIFEST = GHIDRA / 'manifest.json'


def hash_path(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1 << 20), b''):
            digest.update(block)
    return digest.hexdigest()


def rows(path):
    with path.open(newline='', encoding='utf-8') as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def address(value):
    return f'{int(value, 16):08x}'


def build():
    ledger = json.loads(LEDGER.read_text(encoding='utf-8'))['mainModule']['functions']
    by_address = {address(str(row['address'])): row for row in ledger}
    functions = rows(GHIDRA / 'functions.tsv')
    calls = rows(GHIDRA / 'calls.tsv')
    function_addresses = {address(row['address']) for row in functions}
    if len(function_addresses) != len(functions):
        raise ValueError('duplicate function address')
    if not function_addresses <= by_address.keys():
        raise ValueError('decompiler inventory contains unknown addresses')
    expected = {
        key for key, row in by_address.items()
        if str(row.get('decompileStatus', '')).lower() == 'complete'
    }
    files = {path.stem.lower(): path
             for path in (GHIDRA / 'pseudocode').glob('*.c')}
    if set(files) != expected:
        raise ValueError('pseudocode files do not match complete inventory')
    file_digests = {}
    for key, path in sorted(files.items()):
        text = path.read_text(encoding='utf-8')
        if f'Address: {key}' not in text:
            raise ValueError(f'missing provenance marker: {path.name}')
        file_digests[key] = {
            'bytes': path.stat().st_size,
            'sha256': hash_path(path),
        }
    edges = set()
    external_edges = set()
    for row in calls:
        caller = address(row['caller'])
        callee = row['callee']
        if caller not in function_addresses:
            raise ValueError(f'call edge has unknown caller: {caller}')
        if callee.upper().startswith('EXTERNAL:'):
            external_edges.add((caller, callee))
            continue
        target = address(callee)
        if target not in function_addresses:
            raise ValueError(f'call edge has unknown callee: {target}')
        edges.add((caller, target))
    return {
        'schemaVersion': 1,
        'kind': 'ghidra-decompilation-evidence',
        'authority': 'reading-aid-not-source-of-truth',
        'provider': {'name': 'Ghidra', 'version': '12.1.4'},
        'module': {
            'file': 'Ekd5.exe',
            'sha256': ('199b1b67cf966ead46c49b430b9aab84bdc7d4f0e8'
                       'dfa8e0ebeec5da280b01e0'),
        },
        'inventory': {
            'nativeFunctions': len(ledger),
            'decompiledFunctions': len(functions),
            'unavailableDecompilations': len(ledger) - len(functions),
            'internalCallEdges': len(edges),
            'externalCallEdges': len(external_edges),
        },
        'inputs': {
            'functions.tsv': hash_path(GHIDRA / 'functions.tsv'),
            'calls.tsv': hash_path(GHIDRA / 'calls.tsv'),
        },
        'pseudocode': file_digests,
    }


def main():
    parser = argparse.ArgumentParser()
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument('--write', action='store_true')
    modes.add_argument('--check', action='store_true')
    args = parser.parse_args()
    value = build()
    encoded = (json.dumps(value, indent=2, sort_keys=True) + '\n').encode()
    if args.write:
        MANIFEST.write_bytes(encoded)
    elif not MANIFEST.is_file() or MANIFEST.read_bytes() != encoded:
        print('ERROR: stale decompilation corpus manifest')
        return 1
    info = value['inventory']
    print('{decompiledFunctions}/{nativeFunctions} decompiled, '
          '{internalCallEdges} internal call edges'.format(**info))
    print('PASS: decompilation evidence matches the native inventory')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
