#!/usr/bin/env python3
'''Audit native function addresses still present in C++ source.'''
import argparse
import csv
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
ADDRESS = re.compile(r'\b0[xX]([0-9A-Fa-f]{8})(?:[uUlL]{0,3})\b')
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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--list-untranslated', action='store_true')
    parser.add_argument('--require-no-untranslated', action='store_true')
    args = parser.parse_args()
    rows = scan()
    print('native function address references:')
    print('  occurrences:', len(rows))
    print('  unique functions:', unique_count(rows))
    print('  comments:', sum(row['comment'] for row in rows))
    print('  code or data:', sum(not row['comment'] for row in rows))
    for state in sorted({row['state'] for row in rows}):
        selected = [row for row in rows if row['state'] == state]
        print('  {}: occurrences={} unique={}'.format(
            state, len(selected), unique_count(selected)))
    pending = [row for row in rows
               if row['state'] == 'untranslated' and not row['comment']]
    if args.list_untranslated:
        for row in pending:
            print('{} {}:{} {}'.format(
                row['address'], row['source'], row['line'], row['text']))
    if args.require_no_untranslated and pending:
        print('FAIL: code references unrecovered native functions')
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
