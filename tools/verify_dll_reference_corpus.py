#!/usr/bin/env python3
'''Validate imported Ghidra evidence for the recovered game DLLs.'''
from __future__ import annotations

import argparse
import csv
import hashlib
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
GHIDRA_ROOT = ROOT / 'reference' / 'ghidra'
FUNCTION_LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
MODULES = {
    'Koeicda.dll': GHIDRA_ROOT / 'Koeicda',
    'AutoDLL.dll': GHIDRA_ROOT / 'AutoDLL',
}


def hash_path(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1 << 20), b''):
            digest.update(block)
    return digest.hexdigest()


def read_rows(path: Path) -> list[dict[str, str]]:
    with path.open(newline='', encoding='utf-8') as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def address(value: str) -> str:
    return f'{int(value, 16):08x}'


def build_module(module: str, directory: Path, ledger, modules) -> dict:
    functions = read_rows(directory / 'functions.tsv')
    inventory = {
        address(row['address']): int(row['bytes'])
        for row in ledger
    }
    decompiler = {address(row['address']): int(row['size'])
                  for row in functions}
    if len(inventory) != len(ledger):
        raise ValueError(f'{module}: duplicate native function address')
    if len(decompiler) != len(functions):
        raise ValueError(f'{module}: duplicate Ghidra function address')

    file_digests = {}
    for row in functions:
        key = address(row['address'])
        if row['pseudocode_bytes'] == '-':
            continue
        path = directory / 'pseudocode' / f'{key}.c'
        if not path.is_file():
            raise ValueError(f'{module}: missing pseudocode {path.name}')
        text = path.read_text(encoding='utf-8')
        if f'Address: {key}' not in text:
            raise ValueError(f'{module}: missing provenance in {path.name}')
        file_digests[key] = {
            'bytes': path.stat().st_size,
            'sha256': hash_path(path),
        }
    pseudocode_files = {
        path.stem.lower()
        for path in (directory / 'pseudocode').glob('*.c')
    }
    if pseudocode_files != set(file_digests):
        raise ValueError(f'{module}: pseudocode inventory is inconsistent')

    matching = sorted(set(inventory) & set(decompiler))
    reference_manifest = next(
        row for row in modules if row['file'] == module)
    return {
        'schemaVersion': 1,
        'kind': 'ghidra-decompilation-evidence',
        'authority': 'reading-aid-not-source-of-truth',
        'provider': {'name': 'Ghidra', 'version': '12.1.4'},
        'module': {
            'file': module,
            'sha256': reference_manifest['sha256'],
        },
        'inventory': {
            'nativeFunctions': len(inventory),
            'decompiledFunctions': len(functions),
            'pseudocodeFiles': len(file_digests),
            'exactBoundaryMatches': sum(
                inventory[key] == decompiler[key] for key in matching),
            'inventoryAddressesMissing': sorted(
                set(inventory) - set(decompiler)),
            'decompilerOnlyAddresses': sorted(
                set(decompiler) - set(inventory)),
            'boundarySizeDifferences': [
                {
                    'address': key,
                    'nativeBytes': inventory[key],
                    'ghidraBytes': decompiler[key],
                }
                for key in matching
                if inventory[key] != decompiler[key]
            ],
        },
        'boundaryPolicy': (
            'The recovered binary inventory and x86 assembly define function '
            'boundaries. Ghidra function entries are decompilation reading '
            'aids; extra, split or merged Ghidra functions never replace the '
            'binary function identity.'),
        'inputs': {'functions.tsv': hash_path(directory / 'functions.tsv')},
        'pseudocode': file_digests,
    }


def build() -> dict[str, dict]:
    ledger = {
        module['module']: module['functions']
        for module in json.loads(
            FUNCTION_LEDGER.read_text(encoding='utf-8'))['dllModules']
    }
    modules = json.loads(
        REFERENCE_MODULES.read_text(encoding='utf-8'))['modules']
    return {
        module: build_module(
            module, directory, ledger[module], modules)
        for module, directory in MODULES.items()
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument('--write', action='store_true')
    modes.add_argument('--check', action='store_true')
    args = parser.parse_args()

    failures = []
    for module, value in build().items():
        encoded = (json.dumps(value, indent=2, sort_keys=True) + '\n').encode()
        manifest = MODULES[module] / 'manifest.json'
        if args.write:
            manifest.write_bytes(encoded)
        elif not manifest.is_file() or manifest.read_bytes() != encoded:
            failures.append(module)
        else:
            inventory = value['inventory']
            print(
                f'{module}: {inventory["decompiledFunctions"]} Ghidra '
                f'functions, {inventory["pseudocodeFiles"]} pseudocode files, '
                f'{inventory["exactBoundaryMatches"]} exact native boundaries')
    if failures:
        print('ERROR: stale DLL decompilation corpus manifest: ' +
              ', '.join(failures))
        return 1
    if not args.write:
        print('PASS: DLL decompilation evidence matches the imported corpus')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
