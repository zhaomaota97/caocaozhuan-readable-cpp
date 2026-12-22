#!/usr/bin/env python3
"""Remove six-digit native address suffixes from all readable source names."""
from __future__ import annotations

import argparse
from collections import defaultdict
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
SOURCE_ROOTS = (ROOT / "include", ROOT / "src")
SOURCE_SUFFIXES = {".h", ".hpp", ".c", ".cc", ".cpp", ".cxx"}
IDENTIFIER = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
ADDRESS_SUFFIX = re.compile(r"^(.+?)([0-9A-Fa-f]{6})$")
EXPLICIT_NAMES = {
    "Callback403380": "RepeatingCallback",
    "Callback480580": "OptionalCallback",
    "kGameObjectVtable473010": "kGameObjectPrimaryVtable",
    "kGameObjectVtable4730b0": "kGameObjectSecondaryVtable",
}


def source_files() -> list[Path]:
    return [
        path
        for root in SOURCE_ROOTS
        for path in root.rglob("*")
        if path.is_file() and path.suffix in SOURCE_SUFFIXES
    ]


def collect_names() -> dict[Path, list[tuple[int, str]]]:
    result: dict[Path, list[tuple[int, str]]] = {}
    for path in source_files():
        found: list[tuple[int, str]] = []
        for line_number, line in enumerate(
                path.read_text(encoding="utf-8").splitlines(), 1):
            for name in IDENTIFIER.findall(line):
                match = ADDRESS_SUFFIX.fullmatch(name)
                if match is not None and any(
                        character.isdigit() for character in match.group(2)):
                    found.append((line_number, name))
        if found:
            result[path] = found
    return result


def make_mapping(found: dict[Path, list[tuple[int, str]]]) -> dict[str, str]:
    mapping = dict(EXPLICIT_NAMES)
    groups: dict[tuple[Path, str], list[tuple[int, str]]] = defaultdict(list)
    for path, occurrences in found.items():
        for line_number, name in occurrences:
            if name in mapping:
                continue
            match = ADDRESS_SUFFIX.fullmatch(name)
            assert match is not None
            groups[(path, match.group(1))].append((line_number, name))

    for (path, base), occurrences in groups.items():
        names = list(dict.fromkeys(name for _, name in occurrences))
        if len(names) == 1:
            mapping[names[0]] = base
            continue
        first_line_by_name: dict[str, int] = {}
        for line, name in sorted(occurrences):
            first_line_by_name.setdefault(name, line)
        ordered_names = list(first_line_by_name)
        if base == "kText":
            for index, name in enumerate(ordered_names, 1):
                mapping[name] = f"kTextLine{index:02d}"
            continue
        if base == "kGlobalObjectSize":
            for index, name in enumerate(ordered_names, 1):
                mapping[name] = f"kGlobalObjectSizeSlot{index}"
            continue
        raise RuntimeError(
            f"add a behavioural name for collision {base} in {path}: {names}")
    return mapping


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--limit", type=int, default=40)
    args = parser.parse_args()

    found = collect_names()
    mapping = make_mapping(found)
    pattern = re.compile(
        r"\b(?:" + "|".join(
            re.escape(name) for name in sorted(mapping, key=len, reverse=True)
        ) + r")\b"
    )
    print(f"address-suffixed source names: {len(mapping)}")
    for old, new in list(sorted(mapping.items()))[:args.limit]:
        print(f"{old} -> {new}")
    if len(mapping) > args.limit:
        print(f"... {len(mapping) - args.limit} more")

    if args.apply:
        replacements = 0
        for path in source_files():
            original = path.read_text(encoding="utf-8")
            updated, count = pattern.subn(lambda match: mapping[match.group(0)],
                                          original)
            if count:
                path.write_text(updated, encoding="utf-8")
                replacements += count
        print(f"rewrote {replacements} references")
    else:
        print("dry run; pass --apply to rewrite")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
