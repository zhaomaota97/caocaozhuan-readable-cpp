#!/usr/bin/env python3
"""Generate the recovered caller-frame cleanup action tables."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / 'reference' / 'recovered' / 'Ekd5' / 'text.asm'
FUNCTIONS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'functions.tsv'
TRANSLATIONS = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
MANIFEST = ROOT / 'reference' / 'manifests' / 'exception-unwind-actions.tsv'
TARGET_MANIFEST = ROOT / 'reference' / 'manifests' / 'exception-unwind-targets.tsv'
OBJECT_TABLE = ROOT / 'src' / 'native' / 'exception_unwind_object_actions.inc'
VALUE_TABLE = ROOT / 'src' / 'native' / 'exception_unwind_value_actions.inc'
TARGET_TABLE = ROOT / 'src' / 'native' / 'exception_unwind_target_addresses.inc'

TARGET_NAMES = {
    0x004032D0: 'destroy_action_record',
    0x0040B890: 'destroy_surface',
    0x0040DF20: 'destroy_text_window_components',
    0x0040DF90: 'cleanup_subobject_forwarder',
    0x0040E120: 'destroy_text_window_object',
    0x0040E1F0: 'destroy_subobject',
    0x0040E460: 'cleanup_subobject',
    0x00418B40: 'destroy_sequence_storage',
    0x00418F49: 'release_owned_handle',
    0x0041C290: 'destroy_window_control_subobject',
    0x0042B510: 'empty_object_destructor',
    0x0042FA20: 'destroy_nested_records',
    0x0043E3A0: 'destroy_composite_subobjects',
    0x0046279F: 'destroy_base_object',
    0x00463C83: 'destroy_layout_object',
    0x00472600: 'destroy_window_image_roots',
    0x00472660: 'destroy_windows_object_adapter',
    0x00472680: 'destroy_window_image_range_adapter',
    0x004726A0: 'destroy_window_image_range',
    0x004726D0: 'destroy_nested_windows',
    0x00472750: 'destroy_nested_subobjects',
    0x004729C0: 'destroy_window_base',
    0x00472B80: 'destroy_layout_windows',
    0x00472DE0: 'destroy_nested_text_layout',
    0x00472EF0: 'destroy_lambda',
    0x00472F10: 'destroy_lambda_members',
    0x004756A0: 'destroy_text_composite_object',
    0x00475730: 'destroy_layout_object_invoke',
    0x00475790: 'destroy_windows_object',
    0x00475830: 'destroy_vtable_object',
    0x0047B120: 'destroy_surface_holder',
    0x0047B170: 'destroy_small_surface_holder',
    0x00481020: 'free_heap_block',
}

ASM_LINE = re.compile(
    r'^\s*DB\s+([^;]+);\s+([0-9A-Fa-f]{8})\s+(.+)$')
FRAME_SLOT = re.compile(r'\[ebp - 0x([0-9A-Fa-f]+)\]')
DIRECT_CALL = re.compile(r'^call 0x([0-9A-Fa-f]+)$')


def load_instructions() -> dict[int, tuple[int, str]]:
    result: dict[int, tuple[int, str]] = {}
    for line in ASM.read_text(encoding='utf-8').splitlines():
        match = ASM_LINE.match(line)
        if match is None:
            continue
        address = int(match.group(2), 16)
        byte_count = len(match.group(1).split(','))
        result[address] = (byte_count, match.group(3).strip())
    return result


def translated_addresses() -> set[int]:
    with TRANSLATIONS.open(encoding='utf-8', newline='') as stream:
        return {
            int(row['address'], 16)
            for row in csv.DictReader(stream, delimiter='\t')
        }


def function_instructions(
        address: int, byte_count: int,
        instructions: dict[int, tuple[int, str]]) -> list[str]:
    cursor = address - 0x400000
    remaining = byte_count
    result: list[str] = []
    while remaining > 0:
        instruction = instructions.get(cursor)
        if instruction is None:
            raise ValueError(f'0x{address:08X}: missing instruction')
        count, text = instruction
        result.append(text)
        cursor += count
        remaining -= count
    if remaining != 0:
        raise ValueError(f'0x{address:08X}: instruction overrun')
    return result


def target_address(text: str) -> int:
    match = DIRECT_CALL.fullmatch(text)
    if match is None:
        raise ValueError(f'not a direct call: {text}')
    return int(match.group(1), 16) + 0x400000


def target_name(address: int) -> str:
    try:
        return TARGET_NAMES[address]
    except KeyError as error:
        raise ValueError(f'unmapped cleanup target 0x{address:08X}') from error


def recover_action(address: int, instructions: list[str]):
    if len(instructions) == 3 and instructions[0].startswith('lea ecx, '):
        slot = FRAME_SLOT.search(instructions[0])
        if slot is None:
            return None
        return ('slot_address', int(slot.group(1), 16), 0,
                target_address(instructions[1]))
    if (len(instructions) == 3 and
            instructions[0].startswith('mov ecx, dword ptr ')):
        slot = FRAME_SLOT.search(instructions[0])
        if slot is None:
            return None
        return ('stored_pointer', int(slot.group(1), 16), 0,
                target_address(instructions[1]))
    if (len(instructions) == 4 and
            instructions[0].startswith('mov ecx, dword ptr ') and
            instructions[1].startswith('add ecx, ')):
        slot = FRAME_SLOT.search(instructions[0])
        if slot is None:
            return None
        adjustment_text = instructions[1].split(',', 1)[1].strip()
        adjustment = int(adjustment_text, 0)
        return ('adjusted_pointer', int(slot.group(1), 16), adjustment,
                target_address(instructions[2]))
    if (len(instructions) == 5 and
            instructions[0].startswith('mov eax, dword ptr ') and
            instructions[1] == 'push eax' and instructions[3] == 'pop ecx'):
        slot = FRAME_SLOT.search(instructions[0])
        if slot is None:
            return None
        return ('stored_value', int(slot.group(1), 16), 0,
                target_address(instructions[2]))
    if (len(instructions) == 10 and
            instructions[0].startswith('cmp dword ptr ') and
            instructions[1].startswith('je ') and
            instructions[2].startswith('mov eax, dword ptr ') and
            instructions[3].startswith('add eax, 0x') and
            instructions[4].startswith('mov dword ptr ') and
            instructions[5].startswith('jmp ') and
            instructions[6].startswith('mov dword ptr ') and
            instructions[7].startswith('mov ecx, dword ptr ') and
            instructions[9] == 'ret'):
        slot = FRAME_SLOT.search(instructions[0])
        if slot is None:
            return None
        adjustment = int(instructions[3].split(',', 1)[1].strip(), 0)
        return ('conditional_adjusted_pointer', int(slot.group(1), 16),
                adjustment, target_address(instructions[8]))
    return None


def recover_actions():
    instructions = load_instructions()
    translated = translated_addresses()
    actions = []
    excluded = []
    with FUNCTIONS.open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            address = int(row['address'], 16)
            if (row['external'] != 'false' or
                    row['thunk'] != 'false' or
                    not row['name'].startswith('Unwind@')):
                continue
            body = function_instructions(address, int(row['bytes']), instructions)
            action = recover_action(address, body)
            if action is None:
                excluded.append((address, body))
            else:
                actions.append((address, *action))
    actions.sort()
    return actions, excluded


def write_outputs(actions) -> None:
    MANIFEST.parent.mkdir(parents=True, exist_ok=True)
    manifest_lines = [
        'entry\tmode\tframe_offset\tpointer_adjustment\ttarget']
    object_lines = [
        '// Generated by tools/generate_exception_unwind_actions.py.',
    ]
    value_lines = [
        '// Generated by tools/generate_exception_unwind_actions.py.',
    ]
    target_manifest_lines = ['address\tname\tenumeration']
    target_table_lines = [
        '// Generated by tools/generate_exception_unwind_actions.py.',
    ]
    for address, name in sorted(TARGET_NAMES.items()):
        target_manifest_lines.append(
            f'0X{address:08X}\t{name}\tCallerFrameCleanupTarget::{name}')
        target_table_lines.append(
            f'    {{CallerFrameCleanupTarget::{name}, 0x{address:08X}U}},')
    for address, mode, offset, adjustment, target in actions:
        manifest_lines.append(
            f'0X{address:08X}\t{mode}\t{offset:08X}\t'
            f'{adjustment:08X}\t0X{target:08X}')
        if mode == 'stored_value':
            value_lines.append(
                f'    {{0x{address:08X}U, 0x{offset:08X}U, '
                f'CallerFrameCleanupTarget::{target_name(target)}}},')
        else:
            object_lines.append(
                f'    {{0x{address:08X}U, CallerFrameObjectSource::{mode}, '
                f'0x{offset:08X}U, 0x{adjustment:08X}U, '
                f'CallerFrameCleanupTarget::{target_name(target)}}},')
    MANIFEST.write_text('\n'.join(manifest_lines) + '\n', encoding='utf-8',
                        newline='\n')
    OBJECT_TABLE.write_text('\n'.join(object_lines) + '\n', encoding='utf-8',
                            newline='\n')
    VALUE_TABLE.write_text('\n'.join(value_lines) + '\n', encoding='utf-8',
                           newline='\n')
    TARGET_MANIFEST.write_text(
        '\n'.join(target_manifest_lines) + '\n', encoding='utf-8', newline='\n')
    TARGET_TABLE.write_text('\n'.join(target_table_lines) + '\n',
                            encoding='utf-8', newline='\n')


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    actions, excluded = recover_actions()
    if len(actions) != 168:
        raise ValueError(f'expected 168 unwind actions, got {len(actions)}')
    if excluded:
        raise ValueError(f'expected no unrecognized unwind actions, got {len(excluded)}')
    before = {
        path: path.read_text(encoding='utf-8') if path.exists() else None
        for path in (
            MANIFEST, TARGET_MANIFEST, OBJECT_TABLE, VALUE_TABLE, TARGET_TABLE)
    }
    write_outputs(actions)
    if args.check:
        changed = [
            path.relative_to(ROOT).as_posix()
            for path in before if before[path] != path.read_text(encoding='utf-8')
        ]
        if changed:
            raise ValueError('stale generated files: ' + ', '.join(changed))
    object_count = sum(action[1] != 'stored_value' for action in actions)
    value_count = len(actions) - object_count
    print(f'PASS: recovered {object_count} object and {value_count} value '
          f'caller-frame cleanup actions across {len(TARGET_NAMES)} targets')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
