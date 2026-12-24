#!/usr/bin/env python3
"""Generate the public behaviour ledger from address-keyed evidence."""
from __future__ import annotations

import argparse
import csv
import json
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
ADDRESS_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv')
TRANSLATION_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv')
DLL_TRANSLATION_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'dll-translation-ledger.tsv')
PROSE_NAME_MANIFEST = (
    ROOT / 'reference' / 'manifests' / 'function-prose-names.tsv')
DLL_ADDRESS_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'dll-readable-function-addresses.tsv')
FUNCTION_MANIFEST = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
OUTPUT = ROOT / 'docs' / 'function-ledger.md'
FUNCTION_ADDRESS = re.compile(r'\b0x([0-9A-Fa-f]{5,8})\b')


def normalise_address(address: str) -> str:
    return f'0x{address[2:].upper().zfill(8)}'.upper()


def read_verified_rows() -> dict[str, tuple[str, str]]:
    rows: dict[str, tuple[str, str]] = {}
    with TRANSLATION_LEDGER.open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            address = normalise_address(row['address'])
            if address in rows:
                raise ValueError(f'duplicate translation row: {address}')
            if row['state'] != 'differential-verified':
                continue
            rows[address] = (row['state'], row['behaviour'])
    with DLL_TRANSLATION_LEDGER.open(
            encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            key = f"{row['module']}::{normalise_address(row['address'])}"
            if key in rows:
                raise ValueError(f'duplicate translation row: {key}')
            if row['state'] != 'differential-verified':
                continue
            rows[key] = (row['state'], row['behaviour'])
    return rows


def read_function_addresses() -> set[str]:
    manifest = json.loads(FUNCTION_MANIFEST.read_text(encoding='utf-8'))
    addresses = {
        normalise_address(function['address'])
        for function in manifest['mainModule']['functions']
    }
    for module in manifest['dllModules']:
        addresses.update(
            f"{module['module']}::{normalise_address(function['address'])}"
            for function in module.get('functions', ())
        )
    return addresses


def read_public_names() -> list[tuple[str, str]]:
    with ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name']:
            raise ValueError('readable address ledger must have address/name columns')
        names = [
            (normalise_address(row['address']), row['name'])
            for row in rows
        ]
    with DLL_ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['module', 'address', 'name']:
            raise ValueError(
                'DLL readable address ledger must have module/address/name '
                'columns')
        names.extend(
            (f"{row['module']}::{normalise_address(row['address'])}",
             row['name'])
            for row in rows
        )
    return names


def read_prose_names() -> dict[str, str]:
    names: dict[str, str] = {}
    with PROSE_NAME_MANIFEST.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name', 'provenance']:
            raise ValueError(
                'function prose manifest must have address/name/provenance '
                'columns')
        for row in rows:
            names[normalise_address(row['address'])] = row['name']
    return names


def replace_function_addresses(behaviour: str, names: dict[str, str]) -> str:
    def replace(match: re.Match[str]) -> str:
        address = normalise_address(f'0x{match.group(1)}')
        name = names.get(address)
        if name is None:
            return match.group(0)
        return chr(96) + name + chr(96)

    return FUNCTION_ADDRESS.sub(replace, behaviour)


def render_ledger() -> str:
    functions_in_image = read_function_addresses()
    verified = {
        address: row
        for address, row in read_verified_rows().items()
        if address in functions_in_image
    }
    functions = read_public_names()
    prose_names = read_prose_names()
    prose_names.update(dict(functions))
    seen_addresses: set[str] = set()
    seen_names: set[str] = set()
    result: list[tuple[str, str, str]] = []
    for address, name in functions:
        if address not in verified:
            continue
        if address in seen_addresses:
            raise ValueError(f'duplicate public address: {address}')
        if name in seen_names:
            raise ValueError(f'duplicate public name: {name}')
        state, behaviour = verified[address]
        seen_addresses.add(address)
        seen_names.add(name)
        behaviour = replace_function_addresses(behaviour, prose_names)
        behaviour = ' '.join(behaviour.split()).replace('|', r'\|')
        result.append((name, behaviour, state))

    result.sort(key=lambda row: row[0])
    lines = [
        '# Readable function ledger',
        '',
        '| C++ implementation | Behaviour | State |',
        '| --- | --- | --- |',
    ]
    lines.extend(
        f'| `{name}` | {behaviour} | `{state}` |'
        for name, behaviour, state in result
    )
    return '\n'.join(lines) + '\n'


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    rendered = render_ledger()
    existing = OUTPUT.read_text(encoding='utf-8') if OUTPUT.exists() else None
    if args.check:
        if existing != rendered:
            print(f'FAIL: {OUTPUT.relative_to(ROOT).as_posix()} is stale')
            return 1
        print('PASS: readable function ledger is current')
        return 0
    if existing != rendered:
        OUTPUT.write_text(rendered, encoding='utf-8', newline='\n')
    print(f'wrote {len(rendered.splitlines()) - 4} readable function entries')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
