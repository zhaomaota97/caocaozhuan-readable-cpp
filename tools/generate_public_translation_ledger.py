#!/usr/bin/env python3
"""Generate the public implementation ledger without address-named functions."""
from __future__ import annotations

import argparse
import csv
import io
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
DLL_EVIDENCE = ROOT / 'reference' / 'manifests' / 'dll-translation-ledger.tsv'
NAMES = ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv'
DLL_NAMES = (
    ROOT / 'reference' / 'manifests' / 'dll-readable-function-addresses.tsv')
PROSE_NAMES = ROOT / 'reference' / 'manifests' / 'function-prose-names.tsv'
OUTPUT = ROOT / 'translations' / 'implementations.tsv'
FUNCTION_ADDRESS = re.compile(r'\b0x([0-9A-Fa-f]{5,8})\b')


def normalise_address(address: str) -> str:
    return f'0X{address[2:].upper().zfill(8)}'


def read_evidence() -> dict[str, dict[str, str]]:
    with EVIDENCE.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'state', 'source', 'behaviour']:
            raise ValueError('unexpected native evidence ledger columns')
        evidence = {
            normalise_address(row['address']): row
            for row in rows
        }
    with DLL_EVIDENCE.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != [
                'module', 'address', 'state', 'source', 'behaviour']:
            raise ValueError('unexpected DLL evidence ledger columns')
        evidence.update({
            f"{row['module']}::{normalise_address(row['address'])}": row
            for row in rows
        })
    return evidence


def read_names() -> list[tuple[str, str]]:
    with NAMES.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name']:
            raise ValueError('unexpected readable-function name columns')
        names = [
            (normalise_address(row['address']), row['name'])
            for row in rows
        ]
    with DLL_NAMES.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['module', 'address', 'name']:
            raise ValueError('unexpected DLL readable-function name columns')
        names.extend(
            (f"{row['module']}::{normalise_address(row['address'])}",
             row['name'])
            for row in rows
        )
    return names


def read_prose_names() -> dict[str, str]:
    with PROSE_NAMES.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name', 'provenance']:
            raise ValueError('unexpected function prose-name columns')
        return {
            normalise_address(row['address']): row['name']
            for row in rows
        }


def replace_function_addresses(
        behaviour: str, names: dict[str, str]) -> str:
    def replace(match: re.Match[str]) -> str:
        address = normalise_address(f'0x{match.group(1)}')
        return names.get(address, match.group(0))

    return FUNCTION_ADDRESS.sub(replace, behaviour)


def render_ledger() -> str:
    evidence = read_evidence()
    functions = read_names()
    names = read_prose_names()
    names.update(dict(functions))
    seen_names: set[str] = set()
    rows: list[dict[str, str]] = []
    for address, name in functions:
        source = evidence.get(address)
        if source is None or source['state'] != 'differential-verified':
            continue
        if name in seen_names:
            raise ValueError(f'duplicate readable implementation: {name}')
        seen_names.add(name)
        rows.append({
            'implementation': name,
            'state': source['state'],
            'source': source['source'],
            'behaviour': ' '.join(replace_function_addresses(
                source['behaviour'], names).split()),
        })
    rows.sort(key=lambda row: row['implementation'])

    stream = io.StringIO(newline='')
    writer = csv.DictWriter(
        stream,
        fieldnames=['implementation', 'state', 'source', 'behaviour'],
        delimiter='\t',
        lineterminator='\n',
    )
    writer.writeheader()
    writer.writerows(rows)
    return stream.getvalue()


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
        print('PASS: public translation ledger uses readable names')
        return 0
    if existing != rendered:
        OUTPUT.write_text(rendered, encoding='utf-8', newline='')
    print(f'wrote {len(rendered.splitlines()) - 1} readable implementation rows')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
