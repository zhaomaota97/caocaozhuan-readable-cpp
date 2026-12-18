#!/usr/bin/env python3
'''Find decompiler-void functions whose callers consume an EAX result.

This is an evidence report and a reproducibility aid, not a claim that the
reconstructed function has been differential-verified. The generated signature
overrides only repair the ABI surface needed for compilation. Each row records
the native assembly inspected before the return.
'''
import argparse
import bisect
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'pseudocode'
FUNCTIONS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'functions.tsv'
ASSEMBLY = ROOT / 'reference' / 'recovered' / 'Ekd5' / 'text.asm'
DEFAULT_OUTPUT = (ROOT / 'reference' / 'ghidra' / 'Ekd5'
                  / 'signature-overrides-inferred.tsv')

HEADER_RE = re.compile(
    r'^\s*void\s+(?:(?P<convention>__\w+)\s+)?'
    r'(?P<name>FUN_[0-9A-Fa-f]+)\s*\(', re.MULTILINE)
VALUE_USE_RE = re.compile(
    r'(?:\b[A-Za-z_]\w*\s*=\s*|\([^()\r\n]+\)\s*)'
    r'(?P<name>FUN_[0-9A-Fa-f]+)\s*\(')
ASM_RE = re.compile(
    r'^    DB .* ; (?P<address>[0-9A-Fa-f]{8}) (?P<text>.+)$',
    re.MULTILINE)


def load_native_function_starts():
    result = []
    for line in FUNCTIONS.read_text(encoding='utf-8').splitlines()[1:]:
        fields = line.split('\t')
        if fields and fields[0]:
            result.append(int(fields[0], 16))
    return sorted(result)


def load_assembly():
    result = []
    for match in ASM_RE.finditer(ASSEMBLY.read_text(encoding='utf-8')):
        result.append((0x400000 + int(match.group('address'), 16),
                       match.group('text')))
    return result


def return_evidence(start, end, instructions, addresses):
    first = bisect.bisect_left(addresses, start)
    last = bisect.bisect_left(addresses, end)
    sequence = instructions[first:last]
    snippets = []
    has_eax = False
    for index, (_, text) in enumerate(sequence):
        if not text.startswith('ret'):
            continue
        before = [item[1] for item in sequence[max(0, index - 12):index]]
        snippets.append('; '.join(before))
        has_eax = has_eax or any(re.search(r'\beax\b', item) for item in before)
    return has_eax, ' / '.join(snippets)


def find_candidates():
    headers = {}
    uses = {}
    for path in sorted(SOURCE.glob('*.c')):
        text = path.read_text(encoding='utf-8')
        header = HEADER_RE.search(text)
        if header:
            headers[header.group('name')] = header.group('convention') or ''
        for match in VALUE_USE_RE.finditer(text):
            name = match.group('name')
            uses.setdefault(name, set()).add(path.stem)
    return headers, uses


def build_rows():
    headers, uses = find_candidates()
    starts = load_native_function_starts()
    instructions = load_assembly()
    addresses = [address for address, _ in instructions]
    rows = []
    for name in sorted(set(headers).intersection(uses)):
        address = int(name.removeprefix('FUN_'), 16)
        index = bisect.bisect_right(starts, address)
        end = starts[index] if index < len(starts) else 1 << 31
        _, evidence = return_evidence(address, end, instructions, addresses)
        convention = headers[name]
        if convention == '__thiscall':
            convention = '__fastcall'
        callers = ','.join(sorted(uses[name]))
        trace = evidence if evidence else 'no ret instruction in recovered range'
        rows.append({
            'address': f'0x{address:08x}',
            'return_type': 'u32',
            'calling_convention': convention,
            'evidence': (
                f'callers consume result ({callers}); native return trace: '
                f'{trace}'
            ),
        })
    return rows


def write_rows(path, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    columns = ('address', 'return_type', 'calling_convention', 'evidence')
    with path.open('w', encoding='utf-8', newline='') as stream:
        stream.write('\t'.join(columns) + '\n')
        for row in rows:
            stream.write('\t'.join(row[column] for column in columns) + '\n')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    rows = build_rows()
    if args.check:
        current = args.output.read_text(encoding='utf-8')
        expected = '\t'.join(rows[0].keys()) + '\n'
        expected += ''.join(
            '\t'.join(row.values()) + '\n' for row in rows)
        if current != expected:
            raise SystemExit(f'FAIL: {args.output} is stale')
        print(f'PASS: {len(rows)} inferred return signatures are current')
        return 0
    write_rows(args.output, rows)
    print(f'wrote {len(rows)} return signatures: {args.output}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
