#!/usr/bin/env python3
"""Generate the public implementation ledger without address-named functions."""
from __future__ import annotations

import argparse
import csv
import io
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
NAMES = ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv'
OUTPUT = ROOT / 'translations' / 'implementations.tsv'


def normalise_address(address: str) -> str:
    return f'0X{address[2:].upper().zfill(8)}'


def read_evidence() -> dict[str, dict[str, str]]:
    with EVIDENCE.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'state', 'source', 'behaviour']:
            raise ValueError('unexpected native evidence ledger columns')
        return {
            normalise_address(row['address']): row
            for row in rows
        }


def read_names() -> list[tuple[str, str]]:
    with NAMES.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name']:
            raise ValueError('unexpected readable-function name columns')
        return [
            (normalise_address(row['address']), row['name'])
            for row in rows
        ]


def render_ledger() -> str:
    evidence = read_evidence()
    seen_names: set[str] = set()
    rows: list[dict[str, str]] = []
    for address, name in read_names():
        if name in seen_names:
            raise ValueError(f'duplicate readable implementation: {name}')
        source = evidence.get(address)
        if source is None:
            raise ValueError(f'missing native evidence for {name}')
        if source['state'] != 'differential-verified':
            raise ValueError(f'{name} is not differential-verified')
        seen_names.add(name)
        rows.append({
            'implementation': name,
            'state': source['state'],
            'source': source['source'],
            'behaviour': ' '.join(source['behaviour'].split()),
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
    print(f'wrote {len(read_names())} readable implementation rows')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
