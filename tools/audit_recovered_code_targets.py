#!/usr/bin/env python3
'''Audit every code target encoded in the recovered DLL instruction corpus.

Function-entry scans miss callbacks passed in registers, exception handlers,
unwind continuations and other code pointers embedded as instruction operands.
This audit resolves both absolute image addresses and short direct branch
targets, then requires each target to be either a recovered function entry or
an explicitly classified piece of control metadata.
'''
from __future__ import annotations

import argparse
import json
import re
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
FUNCTION_LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
CLASSIFICATIONS = (
    ROOT / 'reference' / 'manifests' / 'recovered-code-targets.json')
RECOVERED_ROOT = ROOT / 'reference' / 'recovered'
MODULES = ('Koeicda.dll', 'AutoDLL.dll')
MODULE_DIRECTORIES = {
    'Koeicda.dll': 'Koeicda',
    'AutoDLL.dll': 'AutoDLL',
}
IMAGE_BASE = 0x10000000
LINE = re.compile(
    r'^\s+DB\s+(?P<data>[^;]+?)\s*;\s+'
    r'(?P<address>[0-9A-Fa-f]{8})\s+(?P<text>.*)$')
HEX_TOKEN = re.compile(r'\b0x([0-9A-Fa-f]{8})\b', re.IGNORECASE)
REQUIRED_CLASSIFICATION_FIELDS = {
    'kind', 'description', 'evidence', 'implementation'}
TEXT_KINDS = {'fixed-status-token', 'seh-handler', 'seh-continuation'}


@dataclass(frozen=True)
class Instruction:
    address: int
    length: int
    text: str


@dataclass(frozen=True)
class Reference:
    module: str
    instruction_address: int
    target: int
    text: str


def format_address(value: int) -> str:
    return f'0x{value:08X}'


def parse_source(path: Path) -> list[Instruction]:
    instructions: list[Instruction] = []
    for number, line in enumerate(
            path.read_text(encoding='utf-8').splitlines(), 1):
        match = LINE.match(line)
        if match is None:
            continue
        encoded = []
        for token in match.group('data').split(','):
            token = token.strip()
            if not re.fullmatch(r'[0-9A-Fa-f]{1,3}h', token):
                raise ValueError(f'{path}:{number}: invalid byte {token!r}')
            encoded.append(int(token[:-1], 16))
        instructions.append(Instruction(
            IMAGE_BASE | int(match.group('address'), 16),
            len(encoded),
            match.group('text').strip()))
    if not instructions:
        raise ValueError(f'{path}: no recovered instructions')
    return instructions


def load_functions() -> dict[str, list[tuple[int, int]]]:
    ledger = json.loads(FUNCTION_LEDGER.read_text(encoding='utf-8'))
    return {
        module['module']: sorted(
            (int(function['address'], 16),
             int(function['address'], 16) + int(function['bytes']))
            for function in module['functions']
        )
        for module in ledger['dllModules']
    }


def load_classifications() -> dict[str, dict[int, dict[str, str]]]:
    data = json.loads(CLASSIFICATIONS.read_text(encoding='utf-8'))
    if data.get('schemaVersion') != 1:
        raise ValueError('unsupported recovered-code-target schema')
    if data.get('kind') != 'recovered-code-target-classifications':
        raise ValueError('unexpected recovered-code-target manifest kind')
    result: dict[str, dict[int, dict[str, str]]] = {}
    for module, entries in data.get('modules', {}).items():
        if module not in MODULES:
            raise ValueError(f'unknown classification module: {module}')
        result[module] = {}
        for raw_address, value in entries.items():
            address = int(raw_address, 16)
            if format_address(address) != raw_address:
                raise ValueError(f'{module}: non-canonical address {raw_address}')
            if address in result[module]:
                raise ValueError(f'{module}: duplicate classification {raw_address}')
            missing = REQUIRED_CLASSIFICATION_FIELDS - set(value)
            if missing:
                raise ValueError(
                    f'{module} {raw_address}: missing {sorted(missing)}')
            if value['kind'] not in TEXT_KINDS:
                raise ValueError(
                    f'{module} {raw_address}: unsupported kind {value[kind]}')
            for field in REQUIRED_CLASSIFICATION_FIELDS:
                if not isinstance(value[field], str) or not value[field]:
                    raise ValueError(
                        f'{module} {raw_address}: empty {field}')
            implementation = value['implementation']
            if not (ROOT / implementation).is_file():
                raise ValueError(
                    f'{module} {raw_address}: missing {implementation}')
            result[module][address] = value
    return result


def collect_references(module: str) -> tuple[list[Reference], int, int]:
    instructions = parse_source(
        RECOVERED_ROOT / MODULE_DIRECTORIES[module] / 'text.asm')
    text_start = min(row.address for row in instructions)
    text_end = max(row.address + row.length for row in instructions)
    references: set[Reference] = set()
    for row in instructions:
        for match in HEX_TOKEN.finditer(row.text):
            target = int(match.group(1), 16)
            if text_start <= target < text_end:
                references.add(Reference(
                    module, row.address, target, row.text))
    return sorted(references, key=lambda row: (
        row.target, row.instruction_address)), text_start, text_end


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--list-unclassified', action='store_true')
    parser.add_argument('--require-classified', action='store_true')
    args = parser.parse_args()

    functions = load_functions()
    classifications = load_classifications()
    all_references: list[Reference] = []
    for module in MODULES:
        references, _, _ = collect_references(module)
        all_references.extend(references)

    def function_entry(module: str, target: int) -> bool:
        return any(start == target for start, _ in functions.get(module, ()))

    def function_body(module: str, target: int) -> bool:
        return any(start <= target < end
                   for start, end in functions.get(module, ()))

    targets = {(row.module, row.target) for row in all_references}
    unknown = sorted(
        target for target in targets
        if not function_body(target[0], target[1]) and
        target[1] not in classifications.get(target[0], {}))
    stale = sorted(
        (module, target) for module, values in classifications.items()
        for target in values if (module, target) not in targets)
    entry_classifications = sorted(
        (module, target) for module, values in classifications.items()
        for target in values if function_body(module, target))

    print('recovered .text code targets:')
    print('  references:', len(all_references))
    print('  unique targets:', len(targets))
    print('  function entries:', sum(
        function_entry(module, target) for module, target in targets))
    print('  within function bodies:', sum(
        function_body(module, target) for module, target in targets))
    print('  classified control metadata:', sum(
        target in classifications.get(module, {})
        for module, target in targets))
    print('  unclassified:', len(unknown))
    if args.list_unclassified:
        for module, target in unknown:
            selected = [row for row in all_references
                        if row.module == module and row.target == target]
            samples = '; '.join(
                f'{format_address(row.instruction_address)} {row.text}'
                for row in selected[:4])
            print(f'{module} {format_address(target)} '
                  f'references={len(selected)} {samples}')
    failures = False
    if unknown:
        print('FAIL: recovered code targets lack function or metadata coverage')
        failures = True
    if stale:
        for module, target in stale:
            print(f'FAIL: stale classification {module} {format_address(target)}')
        failures = True
    if entry_classifications:
        for module, target in entry_classifications:
            print('FAIL: classification duplicates function entry '
                  f'{module} {format_address(target)}')
        failures = True
    if args.require_classified and failures:
        return 1
    if failures:
        return 0
    print('PASS: recovered code-target audit is complete')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
