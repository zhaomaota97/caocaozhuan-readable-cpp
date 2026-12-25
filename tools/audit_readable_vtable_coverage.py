#!/usr/bin/env python3
"""Audit readable routing for native vtable slots that contain PE code."""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import re
from collections import defaultdict
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_IMAGE = ROOT / 'build' / 'native-image' / 'Ekd5.image.bin'
DEFAULT_SOURCE = ROOT / 'src' / 'readable_desktop.cpp'
DEFAULT_RECOVERED_TEXT = ROOT / 'reference' / 'recovered' / 'Ekd5' / 'text.asm'
LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
TRANSLATION = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
ADDRESS_NAMES = (
    ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv')
ENTRY = re.compile(
    r'\{\s*0[xX]([0-9A-Fa-f]{8})[uUlL]*\s*,\s*\n?'
    r'\s*reinterpret_cast\s*<\s*std::uintptr_t\s*>', re.MULTILINE)
TABLE_RANGE = re.compile(
    r'constexpr\s+std::uintptr_t\s+(kVtableBegin|kVtableEnd)\s*=\s*'
    r'0[xX]([0-9A-Fa-f]{8})[uUlL]*\s*;')
VtableInstallation = re.compile(
    r'mov\s+dword\s+ptr\s+\[\s*'
    r'(?P<destination>eax|ebx|ecx|edx|esi|edi)\s*\]\s*,\s*'
    r'0x(?P<address>[0-9A-Fa-f]{1,8})\b', re.IGNORECASE)


def format_address(value: int) -> str:
    return f'0x{value:08X}'


def parse_address(value: str) -> int:
    return int(value, 16)


def load_functions() -> dict[int, dict[str, object]]:
    data = json.loads(LEDGER.read_text(encoding='utf-8'))
    module = data['mainModule']
    return {parse_address(row['address']): row for row in module['functions']}


def load_translations() -> dict[int, dict[str, str]]:
    with TRANSLATION.open(newline='', encoding='utf-8') as stream:
        return {
            parse_address(row['address']): row
            for row in csv.DictReader(stream, delimiter='\t')
        }


def load_names() -> dict[int, str]:
    with ADDRESS_NAMES.open(newline='', encoding='utf-8') as stream:
        return {
            parse_address(row['address']): row['name']
            for row in csv.DictReader(stream, delimiter='\t')
        }


def load_routes(source: Path) -> tuple[set[int], int, int]:
    text = source.read_text(encoding='utf-8')
    routes = {int(value, 16) for value in ENTRY.findall(text)}
    ranges = {
        name: int(value, 16) for name, value in TABLE_RANGE.findall(text)
    }
    missing = {'kVtableBegin', 'kVtableEnd'} - set(ranges)
    if missing:
        raise ValueError(
            f'{source}: missing vtable range constants {sorted(missing)}')
    begin = ranges['kVtableBegin']
    end = ranges['kVtableEnd']
    if begin >= end:
        raise ValueError(f'{source}: invalid vtable range')
    return routes, begin, end


def load_vtable_starts(recovered_text: Path, begin: int,
                       end: int) -> set[int]:
    starts = set()
    for match in VtableInstallation.finditer(
            recovered_text.read_text(encoding='utf-8', errors='replace')):
        address = int(match.group('address'), 16)
        if begin <= address < end:
            starts.add(address)
    return starts


def scan_slots(
        image: Path, base: int, starts: set[int], end: int,
        functions: dict[int, dict[str, object]]) -> dict[int, list[int]]:
    payload = image.read_bytes()
    targets: dict[int, list[int]] = defaultdict(list)
    ordered_starts = sorted(starts)
    for start_index, start in enumerate(ordered_starts):
        offset = start - base
        if offset < 0 or offset + 4 > len(payload):
            raise ValueError(f'{image}: vtable is outside the mapped image')
        target = int.from_bytes(payload[offset:offset + 4], 'little')
        if target not in functions:
            raise ValueError(
                f'{format_address(start)}: vtable does not begin with a '
                'known function entry')
        stop = (ordered_starts[start_index + 1]
                if start_index + 1 < len(ordered_starts) else end)
        while offset + 4 <= len(payload) and base + offset < stop:
            target = int.from_bytes(payload[offset:offset + 4], 'little')
            if target not in functions:
                break
            targets[target].append(base + offset)
            offset += 4
    return dict(targets)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--image', type=Path, default=DEFAULT_IMAGE)
    parser.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    parser.add_argument('--recovered-text', type=Path,
                        default=DEFAULT_RECOVERED_TEXT)
    parser.add_argument('--image-base', type=lambda value: int(value, 0),
                        default=0x00400000)
    parser.add_argument('--list-covered', action='store_true')
    parser.add_argument('--output', type=Path)
    parser.add_argument('--require-complete', action='store_true')
    args = parser.parse_args()

    functions = load_functions()
    translations = load_translations()
    names = load_names()
    routes, begin, end = load_routes(args.source)
    starts = load_vtable_starts(args.recovered_text, begin, end)
    slots = scan_slots(args.image, args.image_base, starts, end, functions)
    covered = sorted(set(slots) & routes)
    missing = sorted(set(slots) - routes)

    print('readable vtable coverage:')
    print(f'  image: {args.image}')
    print('  image sha256: ' +
          hashlib.sha256(args.image.read_bytes()).hexdigest())
    print(f'  vtable range: {format_address(begin)}..{format_address(end)}')
    print(f'  installed vtables: {len(starts)}')
    print(f'  function-entry slots: {sum(len(value) for value in slots.values())}')
    print(f'  routed native entries: {len(routes)}')
    print(f'  function-entry targets in range: {len(slots)}')
    print(f'  covered targets: {len(covered)}')
    print(f'  uncovered targets: {len(missing)}')

    rows = []
    for target in missing:
        translation = translations.get(target, {})
        rows.append({
            'address': format_address(target),
            'name': names.get(target, str(functions[target]['name'])),
            'state': translation.get('state', 'missing'),
            'source': translation.get('source', ''),
            'slots': ', '.join(format_address(slot)
                               for slot in slots[target]),
        })
    if rows:
        print('uncovered function entries:')
        for row in rows:
            print('  {address} {name} [{state}] {source} slots={slots}'.format(
                **row))
    if args.list_covered:
        print('covered function entries:')
        for target in covered:
            print(f'  {format_address(target)} '
                  f'{names.get(target, str(functions[target]["name"]))}')
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'kind': 'readable-vtable-coverage',
            'imageSha256': hashlib.sha256(
                args.image.read_bytes()).hexdigest(),
            'vtableRange': [format_address(begin), format_address(end)],
            'installedVtableCount': len(starts),
            'functionSlotCount': sum(len(value) for value in slots.values()),
            'routedNativeEntries': sorted(format_address(value)
                                          for value in routes),
            'covered': [format_address(value) for value in covered],
            'uncovered': rows,
        }, indent=2) + '\n', encoding='utf-8')
    if args.require_complete and missing:
        print('FAIL: native function vtables still reach un-routed entries')
        return 1
    if not missing:
        print('PASS: every function-entry vtable slot has a readable route')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
