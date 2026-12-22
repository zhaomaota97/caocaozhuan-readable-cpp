#!/usr/bin/env python3
"""Replace native function addresses in source comments with behaviour names."""
from __future__ import annotations

import argparse
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
FUNCTION_LEDGER = ROOT / "docs" / "function-ledger.md"
SOURCE_ROOTS = (ROOT / "include", ROOT / "src")
SOURCE_SUFFIXES = {".h", ".hpp", ".c", ".cc", ".cpp", ".cxx"}
FUNCTION_LEDGER_ROW = re.compile(
    r"^\| `(0x[0-9A-Fa-f]{8})` \|.*\| `([^`]+)` \| `([^`]+)` \|$",
    re.MULTILINE,
)
ADDRESS_SUFFIX = re.compile(r"(?:_[0-9A-Fa-f]{5,8})+$")


def behaviour_name(name: str) -> str:
    """Strip historical address disambiguation from a ledger implementation name."""
    return ADDRESS_SUFFIX.sub("", name)


def load_mapping() -> dict[str, str]:
    text = FUNCTION_LEDGER.read_text(encoding="utf-8")
    mapping: dict[str, str] = {}
    for address, name, _ in FUNCTION_LEDGER_ROW.findall(text):
        mapping.setdefault(address, behaviour_name(name))
    return mapping


def rewrite_line(line: str, address_pattern: re.Pattern[str],
                 mapping: dict[str, str]) -> tuple[str, int]:
    marker = line.find("//")
    if marker < 0:
        return line, 0
    code, comment = line[:marker], line[marker:]
    replacements = 0

    def replace(match: re.Match[str]) -> str:
        nonlocal replacements
        address = match.group(0)
        name = mapping.get(address)
        if name is None:
            return address
        replacements += 1
        return name

    return code + address_pattern.sub(replace, comment), replacements


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    mapping = load_mapping()
    address_pattern = re.compile(
        r"\b(?:" + "|".join(
            re.escape(address) for address in sorted(mapping, key=len, reverse=True)
        ) + r")\b"
    )
    changed_files = 0
    replacements = 0
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            original = path.read_text(encoding="utf-8")
            lines = original.splitlines(keepends=True)
            updated_lines: list[str] = []
            file_replacements = 0
            for line in lines:
                updated, line_replacements = rewrite_line(
                    line, address_pattern, mapping)
                file_replacements += line_replacements
                updated_lines.append(updated)
            updated = "".join(updated_lines)
            if updated == original:
                continue
            changed_files += 1
            replacements += file_replacements
            if args.apply:
                path.write_text(updated, encoding="utf-8")
    action = "rewrote" if args.apply else "would rewrite"
    print(f"{action} {replacements} references in {changed_files} files")
    if not args.apply:
        print("dry run; pass --apply to rewrite")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
