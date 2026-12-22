#!/usr/bin/env python3
'''Keep recovered function addresses out of user-facing prose.'''
from __future__ import annotations

import argparse
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
LEDGER = ROOT / 'docs' / 'function-ledger.md'
DOCUMENTS = (ROOT / 'README.md',)
LEDGER_ROW = re.compile(
    r'^\| `(0x[0-9A-Fa-f]{8})` \|.*\| `([^`]+)` \| `([^`]+)` \|$',
    re.MULTILINE,
)
ADDRESS = re.compile(r'\b0x[0-9A-Fa-f]{8}\b')


def behaviour_names() -> dict[str, str]:
    text = LEDGER.read_text(encoding='utf-8')
    return {
        address.upper(): name
        for address, name, state in LEDGER_ROW.findall(text)
        if state == 'differential-verified'
    }


def update(path: Path, names: dict[str, str], write: bool) -> list[str]:
    original = path.read_text(encoding='utf-8')
    replacements = 0

    def replace(match: re.Match[str]) -> str:
        nonlocal replacements
        address = match.group(0)
        name = names.get(address.upper())
        if name is None:
            return address
        replacements += 1
        if (match.start() > 0 and original[match.start() - 1] == '`'
                and match.end() < len(original)
                and original[match.end()] == '`'):
            return name
        return f'`{name}`'

    updated = ADDRESS.sub(replace, original)
    remaining = [
        match.group(0)
        for match in ADDRESS.finditer(updated)
        if match.group(0).upper() in names
    ]
    relative = path.relative_to(ROOT).as_posix()
    if remaining:
        return [f'{relative}: {address}' for address in remaining]
    if write:
        if updated != original:
            path.write_text(updated, encoding='utf-8', newline='\n')
        print(f'{relative}: replaced {replacements} translated function addresses')
    else:
        print(f'PASS: {relative} uses recovered behaviour names')
    return []


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()

    names = behaviour_names()
    failures: list[str] = []
    for path in DOCUMENTS:
        failures.extend(update(path, names, args.write))
    if failures:
        for failure in failures[:100]:
            print(f'translated function address used as prose name: {failure}')
        if len(failures) > 100:
            print(f'... {len(failures) - 100} more')
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
