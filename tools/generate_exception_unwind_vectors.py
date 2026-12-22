#!/usr/bin/env python3
"""Generate deterministic vectors for every recovered unwind action."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
ACTIONS = ROOT / 'reference' / 'manifests' / 'exception-unwind-actions.tsv'
OUTPUT = ROOT / 'tests' / 'vectors' / 'exception_unwind_actions.tsv'
COLUMNS = (
    'case', 'entry', 'mode', 'frame_offset', 'pointer_adjustment', 'target',
    'variant', 'stored_value', 'return_result',
)


def mask32(value: int) -> int:
    return value & 0xFFFFFFFF


def render() -> str:
    lines = ['\t'.join(COLUMNS)]
    with ACTIONS.open(encoding='utf-8', newline='') as stream:
        actions = list(csv.DictReader(stream, delimiter='\t'))
    for action in actions:
        entry = int(action['entry'], 16)
        target = int(action['target'], 16)
        if action['mode'] == 'stored_value':
            variants = ('pattern', 'zero')
        elif action['mode'] == 'conditional_adjusted_pointer':
            variants = ('relative', 'zero', 'wrapped')
        else:
            variants = ('relative', 'wrapped')
        for variant in variants:
            stored_value = 0
            if variant == 'pattern':
                stored_value = mask32(entry ^ target ^ 0xA5C35A5A)
            elif variant == 'relative':
                stored_value = 0x1234
            elif variant == 'wrapped':
                stored_value = 0xFFFFFFF8
            result = mask32(entry * 0x01000193 + target + stored_value)
            lines.append('\t'.join((
                f'{entry:08x}-{variant}',
                f'0X{entry:08X}',
                action['mode'],
                action['frame_offset'],
                action['pointer_adjustment'],
                f'0X{target:08X}',
                variant,
                f'{stored_value:08X}',
                f'{result:08X}',
            )))
    return '\n'.join(lines) + '\n'


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    rendered = render()
    existing = OUTPUT.read_text(encoding='utf-8') if OUTPUT.exists() else None
    if args.check:
        if existing != rendered:
            print(f'FAIL: {OUTPUT.relative_to(ROOT).as_posix()} is stale')
            return 1
        print('PASS: exception unwind vectors are current')
        return 0
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT.write_text(rendered, encoding='utf-8', newline='\n')
    print(f'wrote {rendered.count(chr(10)) - 1} exception unwind vectors')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
