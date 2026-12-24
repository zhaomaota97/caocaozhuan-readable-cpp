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
ADDRESS_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'readable-function-addresses.tsv')
DLL_ADDRESS_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'dll-readable-function-addresses.tsv')
TRANSLATION_LEDGER = ROOT / 'translations' / 'implementations.tsv'
TRANSLATION_EVIDENCE_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv')
DLL_TRANSLATION_EVIDENCE_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'dll-translation-ledger.tsv')
FUNCTION_MANIFEST = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
PROSE_NAME_MANIFEST = (
    ROOT / 'reference' / 'manifests' / 'function-prose-names.tsv')
DOCUMENTS = (ROOT / 'README.md',)
LEDGER_ROW = re.compile(
    r'^\| `([^`]+)` \|.*\| `([^`]+)` \|$',
    re.MULTILINE,
)
ADDRESS = re.compile(r'\b0x[0-9A-Fa-f]{5,8}\b')
IDENTIFIER = re.compile(r'\b[A-Za-z_][A-Za-z0-9_]*\b')
HEX_ADDRESS_SEGMENT = re.compile(r'(?:^|_)([0-9A-Fa-f]{5,8})(?=_|$)')


def normalise_address(address: str) -> str:
    return f'0x{address[2:].upper().zfill(8)}'.upper()


def module_address(module: str, address: str) -> str:
    return f'{module}::{normalise_address(address)}'


def ledger_behaviour_names() -> dict[str, str]:
    with ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name']:
            return {}
        names = {
            row['address'].upper(): row['name']
            for row in rows
            if row['address'] and row['name']
        }
    with DLL_ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['module', 'address', 'name']:
            return {}
        names.update({
            module_address(row['module'], row['address']): row['name']
            for row in rows
            if row['module'] and row['address'] and row['name']
        })
    return names


def prose_behaviour_names() -> dict[str, str]:
    names = ledger_behaviour_names()
    with PROSE_NAME_MANIFEST.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames == ['address', 'name', 'provenance']:
            names.update({
                normalise_address(row['address']): row['name']
                for row in rows
            })
    return names


def readable_behaviour(behaviour: str, names: dict[str, str]) -> str:
    return ADDRESS.sub(
        lambda match: names.get(
            normalise_address(match.group(0)), match.group(0)),
        ' '.join(behaviour.split()),
    )


def readable_address_manifest_failures(
        names: dict[str, str], verified: set[str],
        identifiers: set[str]) -> list[str]:
    failures: list[str] = []
    relative = ADDRESS_LEDGER.relative_to(ROOT).as_posix()
    with ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['address', 'name']:
            return [f'{relative}: expected address/name columns']
        seen_addresses: set[str] = set()
        seen_names: set[str] = set()
        for line_number, row in enumerate(rows, 2):
            address = normalise_address(row['address'])
            name = row['name']
            if address in seen_addresses:
                failures.append(
                    f'{relative}:{line_number}: duplicate address {address}')
            if name in seen_names:
                failures.append(
                    f'{relative}:{line_number}: duplicate name {name}')
            seen_addresses.add(address)
            seen_names.add(name)
            symbol = name.rsplit('::', 1)[-1]
            if not name or symbol not in identifiers:
                failures.append(
                    f'{relative}:{line_number}: {address} names missing '
                    f'implementation {name}')
    documented = {
        name for name, _ in LEDGER_ROW.findall(LEDGER.read_text(encoding='utf-8'))
    }
    for address, name in sorted(names.items()):
        if address in verified and name not in documented:
            failures.append(
                f'{relative}: {address} maps to {name}, which is absent from '
                'the readable function ledger')
    dll_relative = DLL_ADDRESS_LEDGER.relative_to(ROOT).as_posix()
    with DLL_ADDRESS_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['module', 'address', 'name']:
            failures.append(
                f'{dll_relative}: expected module/address/name columns')
        else:
            for line_number, row in enumerate(rows, 2):
                address = module_address(row['module'], row['address'])
                name = row['name']
                if address in seen_addresses:
                    failures.append(
                        f'{dll_relative}:{line_number}: duplicate address {address}')
                if name in seen_names:
                    failures.append(
                        f'{dll_relative}:{line_number}: duplicate name {name}')
                seen_addresses.add(address)
                seen_names.add(name)
                symbol = name.rsplit('::', 1)[-1]
                if not name or symbol not in identifiers:
                    failures.append(
                        f'{dll_relative}:{line_number}: {address} names missing '
                        f'implementation {name}')
                if address in verified and name not in documented:
                    failures.append(
                        f'{dll_relative}: {address} maps to {name}, which is '
                        'absent from the readable function ledger')
    return failures


def function_addresses() -> set[str]:
    manifest = json.loads(FUNCTION_MANIFEST.read_text(encoding='utf-8'))
    functions = {
        function['address'].upper()
        for function in manifest['mainModule']['functions']
    }
    for module in manifest['dllModules']:
        functions.update(
            module_address(module['module'], function['address'])
            for function in module.get('functions', ())
        )
    return functions


def verified_functions() -> set[str]:
    with TRANSLATION_EVIDENCE_LEDGER.open(
            encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        verified = {
            normalise_address(row['address'])
            for row in rows
            if row['state'] == 'differential-verified'
        }
    with DLL_TRANSLATION_EVIDENCE_LEDGER.open(
            encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        verified.update({
            module_address(row['module'], row['address'])
            for row in rows
            if row['state'] == 'differential-verified'
        })
    return verified & function_addresses()


def implementation_names(source: str) -> set[str]:
    return set(IDENTIFIER.findall(source))


def public_translation_ledger_failures(identifiers: set[str]) -> list[str]:
    failures: list[str] = []
    relative = TRANSLATION_LEDGER.relative_to(ROOT).as_posix()
    expected_fields = ['implementation', 'state', 'source', 'behaviour']
    native_functions = function_addresses()
    verified = verified_functions()
    behaviour_names = prose_behaviour_names()
    names = {
        address: name
        for address, name in ledger_behaviour_names().items()
        if address in verified
    }
    addresses_by_name: dict[str, list[str]] = {}
    for address, name in names.items():
        addresses_by_name.setdefault(name, []).append(address)

    evidence: dict[str, dict[str, str]] = {}
    with TRANSLATION_EVIDENCE_LEDGER.open(
            encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            evidence[normalise_address(row['address'])] = row
    with DLL_TRANSLATION_EVIDENCE_LEDGER.open(
            encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            evidence[module_address(row['module'], row['address'])] = row

    seen_names: set[str] = set()
    with TRANSLATION_LEDGER.open(encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != expected_fields:
            return [
                f'{relative}: expected implementation/state/source/behaviour '
                'columns without a public native-address identity'
            ]
        for line_number, row in enumerate(rows, 2):
            name = row['implementation']
            for match in ADDRESS.finditer(row['behaviour']):
                address = normalise_address(match.group(0))
                if address in native_functions:
                    failures.append(
                        f'{relative}:{line_number}: native function '
                        f'{address} is still used as a prose name')
            if not name or re.search(r'(?i)(?:^|_)0x[0-9a-f]', name):
                failures.append(
                    f'{relative}:{line_number}: native address presented as '
                    'the implementation name')
                continue
            symbol = name.rsplit('::', 1)[-1]
            if symbol not in identifiers:
                failures.append(
                    f'{relative}:{line_number}: missing readable C++ '
                    f'implementation {name}')
            if name in seen_names:
                failures.append(
                    f'{relative}:{line_number}: duplicate implementation '
                    f'{name}')
            seen_names.add(name)
            addresses = addresses_by_name.get(name, [])
            if len(addresses) != 1:
                failures.append(
                    f'{relative}:{line_number}: {name} must map to exactly '
                    'one verified native entry')
                continue
            expected = evidence.get(addresses[0])
            if expected is None:
                failures.append(
                    f'{relative}:{line_number}: {name} has no native evidence')
                continue
            expected_row = dict(expected)
            expected_row['behaviour'] = readable_behaviour(
                expected_row['behaviour'], behaviour_names)
            for field in ('state', 'source', 'behaviour'):
                if row[field] != expected_row[field]:
                    failures.append(
                        f'{relative}:{line_number}: stale {field} for {name}')
    for name in sorted(set(names.values()) - seen_names):
        failures.append(
            f'{relative}: missing readable implementation {name}')
    return failures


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
            if (address not in verified and
                    row['provenance'] != 'recovered-call-target-name'):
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
        name, _ = match.groups()
        if any(
            any(character.isdigit() for character in segment.group(1))
            for segment in HEX_ADDRESS_SEGMENT.finditer(name)
        ):
            failures.append(
                f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                f'uses address-suffixed implementation name {name}'
            )
    return failures


def ledger_presentation_failures() -> list[str]:
    expected_header = '| C++ implementation | Behaviour | State |'
    failures: list[str] = []
    lines = LEDGER.read_text(encoding='utf-8').splitlines()
    expected_prefix = [
        '# Readable function ledger',
        '',
        expected_header,
        '| --- | --- | --- |',
    ]
    if lines[:len(expected_prefix)] != expected_prefix:
        failures.append(
            f'{LEDGER.relative_to(ROOT).as_posix()}:1: expected a generated '
            'readable implementation, behaviour and state ledger')
    row_count = 0
    for line_number, line in enumerate(lines, 1):
        if line.startswith('| `0x'):
            failures.append(
                f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                'native address is presented as the implementation name')
        if line_number > len(expected_prefix) and LEDGER_ROW.fullmatch(line) is None:
            failures.append(
                f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                'expected only three-column readable function rows')
        elif line_number > len(expected_prefix):
            row_count += 1
    verified = verified_functions()
    expected_rows = sum(
        address in verified for address in ledger_behaviour_names())
    if row_count != expected_rows:
        failures.append(
            f'{LEDGER.relative_to(ROOT).as_posix()}: expected {expected_rows} '
            f'readable function rows, found {row_count}')
    return failures


def ledger_function_address_failures(
        names: dict[str, str], addresses: set[str]) -> list[str]:
    failures: list[str] = []
    for line_number, line in enumerate(
            LEDGER.read_text(encoding='utf-8').splitlines(), 1):
        for match in ADDRESS.finditer(line):
            address = normalise_address(match.group(0))
            if address in addresses:
                replacement = (
                    f'; use {names[address]}' if address in names else
                    '; add a readable native call-target name')
                failures.append(
                    f'{LEDGER.relative_to(ROOT).as_posix()}:{line_number}: '
                    f'recovered function {address} is named by its native '
                    f'address{replacement}')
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
    identifiers = implementation_names(source)
    failures = readable_address_manifest_failures(
        names, verified, identifiers)
    failures.extend(public_translation_ledger_failures(identifiers))
    manifest_names, manifest_failures = prose_name_manifest_failures(
        source, addresses, verified)
    failures.extend(manifest_failures)
    for address, name in manifest_names.items():
        if address in names:
            failures.append(
                f'{PROSE_NAME_MANIFEST.relative_to(ROOT).as_posix()}: '
                f'{address} duplicates the function ledger name {names[address]}')
        else:
            names[address] = name
    failures.extend(ledger_identifier_failures())
    failures.extend(ledger_presentation_failures())
    failures.extend(ledger_function_address_failures(names, addresses))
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
