#!/usr/bin/env python3
'''Keep recovered function addresses out of user-facing prose.'''
from __future__ import annotations

import argparse
import csv
import json
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
LEDGER = ROOT / 'docs' / 'function-ledger.md'
TRANSLATION_LEDGER = ROOT / 'translations' / 'ledger.tsv'
FUNCTION_MANIFEST = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
PROSE_NAME_MANIFEST = (
    ROOT / 'reference' / 'manifests' / 'function-prose-names.tsv')
DOCUMENTS = (ROOT / 'README.md',)
LEDGER_ROW = re.compile(
    r'^\| `([^`]+)` \|.*\| `([^`]+)` \| `(0x[0-9A-Fa-f]{8})` \|$',
    re.MULTILINE,
)
ADDRESS = re.compile(r'\b0x[0-9A-Fa-f]{6,8}\b')
IDENTIFIER = re.compile(r'\b[A-Za-z_][A-Za-z0-9_]*\b')
HEX_ADDRESS_SEGMENT = re.compile(r'(?:^|_)([0-9A-Fa-f]{5,8})(?=_|$)')


def normalise_address(address: str) -> str:
    return f'0x{address[2:].upper().zfill(8)}'.upper()


def ledger_behaviour_names() -> dict[str, str]:
    text = LEDGER.read_text(encoding='utf-8')
    return {
        address.upper(): name
        for name, state, address in LEDGER_ROW.findall(text)
        if state == 'differential-verified'
    }


def function_addresses() -> set[str]:
    manifest = json.loads(FUNCTION_MANIFEST.read_text(encoding='utf-8'))
    functions = {
        function['address'].upper()
        for function in manifest['mainModule']['functions']
    }
    for module in manifest['dllModules']:
        functions.update(
            function['address'].upper()
            for function in module.get('functions', ())
        )
    return functions


def verified_functions() -> set[str]:
    with TRANSLATION_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        verified = {
            normalise_address(row['address'])
            for row in rows
            if row['state'] == 'differential-verified'
        }
    return verified & function_addresses()


def implementation_names(source: str) -> set[str]:
    return set(IDENTIFIER.findall(source))


def prose_name_manifest_failures(
        source: str, addresses: set[str],
        verified: set[str]) -> tuple[dict[str, str], list[str]]:
    failures: list[str] = []
    names: dict[str, str] = {}
    identifiers = implementation_names(source)
    with PROSE_NAME_MANIFEST.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name', 'provenance']:
            return names, [
                f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}: '
                'expected address/name/provenance columns'
            ]
        for line_number, row in enumerate(rows, 2):
            address = normalise_address(row['address'])
            name = row['name']
            if address in names:
                failures.append(
                    f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}:'
                    f'{line_number}: duplicate address {address}')
                continue
            if address not in addresses:
                failures.append(
                    f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}:'
                    f'{line_number}: {address} is not a native function')
                continue
            if address not in verified:
                failures.append(
                    f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}:'
                    f'{line_number}: {address} is not differential-verified')
                continue
            symbol = name.rsplit('::', 1)[-1]
            if not name or symbol not in identifiers:
                failures.append(
                    f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}:'
                    f'{line_number}: {address} names missing implementation '
                    f'{name}')
                continue
            names[address] = name
    return names, failures


def translated_address_failures(
        path: Path, names: dict[str, str], translated: set[str]) -> list[str]:
    failures: list[str] = []
    relative = path.relative_to(ROOT).as_posix()
    for line_number, line in enumerate(
            path.read_text(encoding='utf-8').splitlines(), 1):
        for match in ADDRESS.finditer(line):
            address = normalise_address(match.group(0))
            if address in translated and address not in names:
                failures.append(
                    f'{relative}:{line_number}: translated function '
                    f'{address} has no prose name')
    return failures


def addressed_identifier(path: Path) -> list[str]:
    failures: list[str] = []
    for line_number, line in enumerate(
            path.read_text(encoding='utf-8').splitlines(), 1):
        for match in IDENTIFIER.finditer(line):
            identifier = match.group(0)
            if any(
                any(character.isdigit() for character in segment.group(1))
                for segment in HEX_ADDRESS_SEGMENT.finditer(identifier)
            ):
                failures.append(
                    f'{path.relative_to(ROOT).as_posix()}:{line_number}: '
                    f'{identifier}'
                )
    return failures


def ledger_identifier_failures() -> list[str]:
    failures: list[str] = []
    for line_number, line in enumerate(
            LEDGER.read_text(encoding='utf-8').splitlines(), 1):
        match = LEDGER_ROW.fullmatch(line)
        if match is None:
            continue
        name, _, address = match.groups()
        if any(
            any(character.isdigit() for character in segment.group(1))
            for segment in HEX_ADDRESS_SEGMENT.finditer(name)
        ):
            failures.append(
                f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                f'{address} uses address-suffixed implementation name {name}'
            )
    return failures


def ledger_presentation_failures() -> list[str]:
    expected_header = (
        '| C++ implementation | Behaviour | State | Native reference address |')
    failures: list[str] = []
    lines = LEDGER.read_text(encoding='utf-8').splitlines()
    if not lines or lines[2] != expected_header:
        failures.append(
            f'{LEDGER.relative_to(ROOT).as_posix()}:3: expected readable-name '
            'column before the native reference address')
    for line_number, line in enumerate(lines, 1):
        if line.startswith('| `0x'):
            failures.append(
                f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                'native address is presented as the implementation name')
    return failures


def prose_name_identifier_failures(names: dict[str, str]) -> list[str]:
    failures: list[str] = []
    for address, name in sorted(names.items()):
        if any(
            any(character.isdigit() for character in segment.group(1))
            for segment in HEX_ADDRESS_SEGMENT.finditer(name)
        ):
            failures.append(
                f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}: '
                f'{address} uses address-suffixed prose name {name}')
    return failures


def update(path: Path, names: dict[str, str], write: bool) -> list[str]:
    original = path.read_text(encoding='utf-8')
    replacements = 0

    def replace(match: re.Match[str]) -> str:
        nonlocal replacements
        address = match.group(0)
        name = names.get(normalise_address(address))
        if name is None:
            return address
        replacements += 1
        if (match.start() > 0 and original[match.start() - 1] == '`'
                and match.end() < len(original)
                and original[match.end()] == '`'):
            return name
        return f'`{name}`'

    updated = ADDRESS.sub(replace, original)
    if write and updated != original:
        path.write_text(updated, encoding='utf-8', newline='\n')
    remaining = [
        match.group(0)
        for match in ADDRESS.finditer(updated)
        if match.group(0).upper() in names
    ]
    relative = path.relative_to(ROOT).as_posix()
    if remaining:
        return [f'{relative}: {address}' for address in remaining]
    if write:
        print(f'{relative}: replaced {replacements} translated function addresses')
    elif updated != original:
        return [
            f'{relative}: {replacements} translated function '
            'addresses are still used as prose names'
        ]
    else:
        print(f'PASS: {relative} uses recovered behaviour names')
    return []


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()

    source = '\n'.join(
        path.read_text(encoding='utf-8')
        for root in (ROOT / 'include', ROOT / 'src')
        for path in root.rglob('*')
        if path.is_file() and path.suffix in {'.h', '.hpp', '.cpp'}
    )
    addresses = function_addresses()
    verified = verified_functions()
    names = ledger_behaviour_names()
    manifest_names, failures = prose_name_manifest_failures(
        source, addresses, verified)
    for address, name in manifest_names.items():
        if address in names:
            failures.append(
                f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}: '
                f'{address} duplicates the function ledger name {names[address]}')
        else:
            names[address] = name
    failures.extend(ledger_identifier_failures())
    failures.extend(ledger_presentation_failures())
    failures.extend(prose_name_identifier_failures(names))
    for path in DOCUMENTS:
        failures.extend(
            translated_address_failures(path, names, verified))
        failures.extend(update(path, names, args.write))
        failures.extend(addressed_identifier(path))
    if failures:
        for failure in failures[:100]:
            print(f'translated function address used as prose name: {failure}')
        if len(failures) > 100:
            print(f'... {len(failures) - 100} more')
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
