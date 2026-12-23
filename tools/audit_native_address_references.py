#!/usr/bin/env python3
'''Audit native function addresses still present in C++ source.'''
import argparse
import csv
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
ADDRESS = re.compile(r'\b0[xX]([0-9A-Fa-f]{8})(?:[uUlL]{0,3})\b')
FUNCTION_ENTRY_CALL = re.compile(
    r'reinterpret_cast\s*<[^;]{0,220}?>\s*\(\s*'
    r'static_cast\s*<\s*std::uintptr_t\s*>\s*\(\s*'
    r'0[xX]([0-9A-Fa-f]{8})[uUlL]*\s*\)\s*\)\s*\(',
    re.IGNORECASE | re.DOTALL)
SOURCES = (ROOT / 'include', ROOT / 'src')
SUFFIXES = {'.h', '.hpp', '.c', '.cc', '.cpp', '.cxx'}


def load_functions():
    ledger = ROOT / 'reference/manifests/function-ledger.json'
    data = json.loads(ledger.read_text(encoding='utf-8'))
    modules = [data['mainModule'], *data.get('dllModules', [])]
    return {f['address'].upper() for m in modules for f in m['functions']}


def load_states():
    path = ROOT / 'reference/manifests/translation-ledger.tsv'
    with path.open(newline='', encoding='utf-8') as stream:
        return {row['address'].upper(): row['state']
                for row in csv.DictReader(stream, delimiter='\t')}


def scan():
    functions = load_functions()
    states = load_states()
    rows = []
    for root in SOURCES:
        for path in root.rglob('*'):
            if not path.is_file() or path.suffix not in SUFFIXES:
                continue
            lines = path.read_text(encoding='utf-8').splitlines()
            for number, line in enumerate(lines, 1):
                for match in ADDRESS.finditer(line):
                    address = '0X' + match.group(1).upper()
                    if address not in functions:
                        continue
                    comment = line.find('//')
                    rows.append({
                        'address': address,
                        'state': states.get(address, 'untranslated'),
                        'source': path.relative_to(ROOT).as_posix(),
                        'line': number,
                        'comment': comment >= 0 and match.start() > comment,
                        'text': line.strip(),
                    })
    return rows


def unique_count(rows):
    return len({row['address'] for row in rows})


def scan_function_entry_calls():
    functions = load_functions()
    rows = []
    for root in SOURCES:
        for path in root.rglob('*'):
            if not path.is_file() or path.suffix not in SUFFIXES:
                continue
            text = path.read_text(encoding='utf-8')
            for match in FUNCTION_ENTRY_CALL.finditer(text):
                address = '0X' + match.group(1).upper()
                if address not in functions:
                    continue
                rows.append({
                    'address': address,
                    'source': path.relative_to(ROOT).as_posix(),
                    'line': text.count('\n', 0, match.start()) + 1,
                })
    return rows


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--list-untranslated', action='store_true')
    parser.add_argument('--require-no-untranslated', action='store_true')
    parser.add_argument('--list-function-entry-address-calls', action='store_true')
    parser.add_argument(
        '--require-no-function-entry-address-calls', action='store_true')
    args = parser.parse_args()
    rows = scan()
    entry_calls = scan_function_entry_calls()
    print('native function address references:')
    print('  occurrences:', len(rows))
    print('  unique functions:', unique_count(rows))
    print('  comments:', sum(row['comment'] for row in rows))
    print('  code or data:', sum(not row['comment'] for row in rows))
    for state in sorted({row['state'] for row in rows}):
        selected = [row for row in rows if row['state'] == state]
        print('  {}: occurrences={} unique={}'.format(
            state, len(selected), unique_count(selected)))
    print('native function entry address calls:')
    print('  occurrences:', len(entry_calls))
    print('  unique functions:', unique_count(entry_calls))
    pending = [row for row in rows
               if row['state'] == 'untranslated' and not row['comment']]
    if args.list_untranslated:
        for row in pending:
            print('{} {}:{} {}'.format(
                row['address'], row['source'], row['line'], row['text']))
    if args.require_no_untranslated and pending:
        print('FAIL: code references unrecovered native functions')
        return 1
    if args.list_function_entry_address_calls:
        for row in entry_calls:
            print('{} {}:{}'.format(
                row['address'], row['source'], row['line']))
    if args.require_no_function_entry_address_calls and entry_calls:
        print('FAIL: code calls native functions through entry addresses')
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
