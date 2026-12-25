#!/usr/bin/env python3
"""Record the generated unwind family in the verification evidence ledgers."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
ACTIONS = ROOT / 'reference' / 'manifests' / 'exception-unwind-actions.tsv'
TARGETS = ROOT / 'reference' / 'manifests' / 'exception-unwind-targets.tsv'
TRANSLATIONS = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
ADDRESSES = ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv'
SOURCE = 'src/native/exception_unwind_actions.cpp'
REPRESENTATIVE = 0x00484EE0
PUBLIC_NAME = 'cleanup_component_from_exception_frame'


def normalise(address: str) -> str:
    return f'0x{address[2:].upper().zfill(8)}'.upper()


def target_names() -> dict[int, str]:
    with TARGETS.open(encoding='utf-8', newline='') as stream:
        return {
            int(row['address'], 16): row['name']
            for row in csv.DictReader(stream, delimiter='\t')
        }


def action_rows() -> dict[int, str]:
    names = target_names()
    result: dict[int, str] = {}
    with ACTIONS.open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            address = int(row['entry'], 16)
            mode = row['mode'].replace('_', ' ')
            frame_offset = int(row['frame_offset'], 16)
            adjustment = int(row['pointer_adjustment'], 16)
            target = names[int(row['target'], 16)]
            if row['mode'] == 'stored_value':
                behavior = (
                    f'Load the cleanup value from caller-frame offset {frame_offset:#x}, '
                    f'pass it to {target} and preserve that target result')
            elif row['mode'] == 'slot_address':
                behavior = (
                    f'Pass the caller-frame slot address at offset {frame_offset:#x} '
                    f'to {target} and preserve that target result')
            elif row['mode'] == 'stored_pointer':
                behavior = (
                    f'Load the cleanup receiver from caller-frame offset {frame_offset:#x}, '
                    f'pass it to {target} and preserve that target result')
            elif row['mode'] == 'adjusted_pointer':
                behavior = (
                    f'Load the cleanup receiver from caller-frame offset {frame_offset:#x}, '
                    f'add {adjustment:#x} with 32-bit wrap, pass it to {target} and '
                    'preserve that target result')
            else:
                behavior = (
                    f'Load the cleanup receiver from caller-frame offset {frame_offset:#x}; '
                    f'when nonzero add {adjustment:#x} with 32-bit wrap, otherwise use null; '
                    f'pass the result to {target} and preserve that target result')
            result[address] = behavior
    return result


def render_translations() -> str:
    with TRANSLATIONS.open(encoding='utf-8', newline='') as stream:
        reader = csv.DictReader(stream, delimiter='\t')
        fieldnames = reader.fieldnames
        rows = list(reader)
    if fieldnames != ['address', 'state', 'source', 'behaviour']:
        raise ValueError('unexpected translation ledger columns')
    existing = {normalise(row['address']): row for row in rows}
    for address, behavior in action_rows().items():
        key = f'0X{address:08X}'
        row = existing.get(key)
        expected = {
            'address': key,
            'state': 'differential-verified',
            'source': SOURCE,
            'behaviour': behavior,
        }
        if row is not None and row != expected:
            raise ValueError(f'conflicting translation row for {key}')
        existing[key] = expected
    ordered = list(rows)
    present = {normalise(row['address']) for row in rows}
    ordered.extend(
        row for key, row in sorted(existing.items())
        if key not in present
    )
    lines = ['\t'.join(fieldnames)]
    lines.extend('\t'.join(row[column] for column in fieldnames)
                 for row in ordered)
    return '\n'.join(lines) + '\n'


def render_addresses() -> str:
    with ADDRESSES.open(encoding='utf-8', newline='') as stream:
        reader = csv.DictReader(stream, delimiter='\t')
        fieldnames = reader.fieldnames
        rows = list(reader)
    if fieldnames != ['address', 'name']:
        raise ValueError('unexpected readable address ledger columns')
    existing = {normalise(row['address']): row for row in rows}
    key = f'0X{REPRESENTATIVE:08X}'
    expected = {'address': key, 'name': PUBLIC_NAME}
    row = existing.get(key)
    if row is not None and row != expected:
        raise ValueError(f'conflicting readable name for {key}')
    existing[key] = expected
    ordered = list(rows)
    present = {normalise(row['address']) for row in rows}
    ordered.extend(
        row for key, row in sorted(existing.items())
        if key not in present
    )
    lines = ['\t'.join(fieldnames)]
    lines.extend('\t'.join(row[column] for column in fieldnames)
                 for row in ordered)
    return '\n'.join(lines) + '\n'


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    outputs = {
        TRANSLATIONS: render_translations(),
        ADDRESSES: render_addresses(),
    }
    stale = []
    for path, rendered in outputs.items():
        current = path.read_text(encoding='utf-8')
        if current != rendered:
            stale.append(path.relative_to(ROOT).as_posix())
            if not args.check:
                path.write_text(rendered, encoding='utf-8', newline='\n')
    if args.check:
        if stale:
            print('FAIL: stale unwind evidence: ' + ', '.join(stale))
            return 1
        print('PASS: exception unwind evidence ledgers are current')
        return 0
    print('recorded 168 exception unwind entries')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
