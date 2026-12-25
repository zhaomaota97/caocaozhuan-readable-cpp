#!/usr/bin/env python3
'''Derive exact DLL function bodies from the recovered instruction source.'''
from __future__ import annotations

import argparse
import hashlib
import json
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
EVIDENCE = ROOT / 'reference' / 'manifests' / 'dll-function-ranges.json'
MODULES = {
    'Koeicda.dll': ROOT / 'reference' / 'recovered' / 'Koeicda' / 'text.asm',
    'AutoDLL.dll': ROOT / 'reference' / 'recovered' / 'AutoDLL' / 'text.asm',
}
IMAGE_BASE = 0x10000000
LINE = re.compile(
    r'^\s+DB\s+(?P<data>[^;]+?)\s*;\s+'
    r'(?P<address>[0-9A-Fa-f]{8})\s+(?P<text>.*)$')


def address(value):
    return f'0x{value:08x}'


def digest(data):
    return hashlib.sha256(data).hexdigest()


def parse_source(path):
    rows = []
    cursor = None
    for number, line in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        match = LINE.match(line)
        if match is None:
            continue
        encoded = []
        for token in match.group('data').split(','):
            token = token.strip()
            if not re.fullmatch(r'[0-9A-Fa-f]{1,3}h', token):
                raise ValueError(f'{path}:{number}: invalid byte {token!r}')
            encoded.append(int(token[:-1], 16))
        start = IMAGE_BASE | int(match.group('address'), 16)
        if cursor is None:
            cursor = start
        if start != cursor:
            raise ValueError(
                f'{path}:{number}: found {address(start)}, expected {address(cursor)}')
        rows.append((start, bytes(encoded), match.group('text')))
        cursor += len(encoded)
    if not rows:
        raise ValueError(f'{path}: no instruction records')
    return rows


def select_rows(rows, start, end):
    selected = [row for row in rows if start <= row[0] < end]
    cursor = start
    for row in selected:
        if row[0] != cursor:
            raise ValueError(f'missing instruction at {address(cursor)}')
        cursor += len(row[1])
    if cursor != end:
        raise ValueError(
            f'coverage ended at {address(cursor)}, expected {address(end)}')
    return selected


def trim_fill(rows):
    split = len(rows)
    while split and rows[split - 1][1] == b'\xcc' and rows[split - 1][2] == 'int3':
        split -= 1
    return rows[:split], rows[split:]


def branch_target(text):
    match = re.match(
        r'(j[a-z]+)(?:\s+short)?\s+0x([0-9A-Fa-f]+)$', text)
    if match is None:
        return None
    return IMAGE_BASE | int(match.group(2), 16)


def reachable_end(rows, start, entries):
    by_address = {row[0]: row for row in rows}
    pending = [start]
    visited = set()
    maximum = start
    indirect_jump = False
    while pending:
        current = pending.pop()
        if current in visited or current not in by_address:
            continue
        visited.add(current)
        row = by_address[current]
        maximum = max(maximum, current + len(row[1]))
        text = row[2]
        operation = text.split(' ', 1)[0]
        following = current + len(row[1])
        target = branch_target(text)
        if operation.startswith('ret') or operation in {'int3', 'hlt'}:
            continue
        if operation == 'jmp':
            if target is None:
                indirect_jump = True
            if target is not None and (target < start or target not in entries
                                       or target == start):
                pending.append(target)
            continue
        if operation.startswith('j'):
            if target is not None:
                pending.append(target)
        if following in by_address:
            pending.append(following)
    return maximum, indirect_jump


def module_evidence(module, path, inventory):
    rows = parse_source(path)
    functions = sorted(inventory, key=lambda row: int(row['address'], 16))
    entries = {int(row['address'], 16) for row in functions}
    ranges = []
    exact = {}
    for function in functions:
        start = int(function['address'], 16)
        recorded = int(function['bytes'])
        reachable, indirect_jump = reachable_end(rows, start, entries)
        recovered = reachable - start
        if recovered <= 0:
            raise ValueError(
                f'{module}: function {address(start)} is not an instruction '
                'boundary in the recovered source')
        recorded_body = None
        try:
            recorded_body, _ = trim_fill(
                select_rows(rows, start, start + recorded))
        except ValueError:
            pass
        next_row = {row[0]: row for row in rows}.get(start + recorded)
        nonreturning_trap = bool(
            recorded_body and recorded_body[-1][2].startswith('call ')
            and next_row is not None and next_row[1] == b'\xcc'
            and next_row[2] == 'int3')
        if indirect_jump or nonreturning_trap:
            recovered = recorded
        if recovered is None:
            raise ValueError(
                f'{module}: cannot recover boundary for {address(start)}')
        exact[start] = recovered
        body_end = start + exact[start]
        body = select_rows(rows, start, body_end)
        body_bytes = b''.join(row[1] for row in body)
        ranges.append({
            'address': address(start),
            'bodyEndAddress': address(body_end),
            'bytes': len(body_bytes),
            'terminalInstruction': body[-1][2],
            'name': function['name'],
            'sha256': digest(body_bytes),
        })
    mismatches = []
    for function in functions:
        start = int(function['address'], 16)
        if int(function['bytes']) != exact[start]:
            mismatches.append({
                'address': address(start),
                'recordedBytes': int(function['bytes']),
                'exactBytes': exact[start],
            })
    value = {
        'schemaVersion': 1,
        'kind': 'exact-dll-function-ranges',
        'authority': 'recovered-instruction-source',
        'module': module,
        'inputs': {
            'instructionSource': path.relative_to(ROOT).as_posix(),
            'instructionSourceSha256': digest(path.read_bytes()),
        },
        'functionCount': len(ranges),
        'bodyBytes': sum(row['bytes'] for row in ranges),
        'functions': ranges,
    }
    return value, {
        'mismatches': mismatches,
        'functions': functions,
        'exact': exact,
    }


def build():
    ledger = json.loads(LEDGER.read_text(encoding='utf-8'))
    inventories = {
        module['module']: module['functions']
        for module in ledger['dllModules']
    }
    values = {}
    repairs = {}
    for module, path in MODULES.items():
        values[module], repairs[module] = module_evidence(
            module, path, inventories[module])
    evidence = {
        'schemaVersion': 1,
        'kind': 'exact-dll-function-ranges',
        'authority': 'recovered-instruction-source',
        'modules': values,
    }
    return evidence, repairs


def repair_ledger(repairs):
    ledger = json.loads(LEDGER.read_text(encoding='utf-8'))
    changed = 0
    for module in ledger['dllModules']:
        repair = repairs.get(module['module'])
        if repair is None:
            continue
        functions = {
            int(function['address'], 16): function
            for function in module['functions']
        }
        for start, size in repair['exact'].items():
            if int(functions[start]['bytes']) != size:
                functions[start]['bytes'] = size
                changed += 1
    encoded = (json.dumps(ledger, indent=2, sort_keys=True) + '\n').encode()
    if LEDGER.read_bytes() != encoded:
        LEDGER.write_bytes(encoded)
    return changed


def main():
    parser = argparse.ArgumentParser()
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument('--write', action='store_true')
    modes.add_argument('--repair-ledger', action='store_true')
    modes.add_argument('--check', action='store_true')
    args = parser.parse_args()

    evidence, repairs = build()
    if args.repair_ledger:
        changed = repair_ledger(repairs)
        print(f'PASS: repaired {changed} DLL function byte lengths')
        return 0

    mismatches = [
        (module, item)
        for module, repair in repairs.items()
        for item in repair['mismatches']
    ]
    if args.check and mismatches:
        for module, item in mismatches:
            print(
                'ERROR: %s %s: ledger has %d bytes, source defines %d' %
                (module, item['address'], item['recordedBytes'],
                 item['exactBytes']))
        return 1

    encoded = (json.dumps(evidence, indent=2, sort_keys=True) + '\n').encode()
    if args.write:
        EVIDENCE.write_bytes(encoded)
        print('PASS: wrote exact ranges for %d DLLs' %
              len(evidence['modules']))
        return 0
    if not EVIDENCE.is_file() or EVIDENCE.read_bytes() != encoded:
        print('ERROR: stale exact DLL function range evidence')
        return 1
    print('PASS: exact DLL function ranges match recovered instructions')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
