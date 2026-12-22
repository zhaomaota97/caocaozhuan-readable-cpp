#!/usr/bin/env python3
"""Ratchet C++ source names away from native image addresses."""
from __future__ import annotations

import argparse
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
BASELINE = ROOT / "tools" / "readable_identifier_baseline.txt"
SOURCE_ROOTS = (ROOT / "include", ROOT / "src")
SOURCE_SUFFIXES = {".h", ".hpp", ".c", ".cc", ".cpp", ".cxx"}
ADDRESSED_IDENTIFIER = re.compile(
    r"\b(?:[A-Za-z_][A-Za-z0-9_]*)"
    r"(?:_[0-9A-Fa-f]{5,8})+\b"
)
NATIVE_ADDRESS_LABEL = re.compile(
    r"\bNative functions?\s+0x[0-9A-Fa-f]{5,8}\b", re.IGNORECASE
)


def current_identifiers() -> set[str]:
    result: set[str] = set()
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            result.update(ADDRESSED_IDENTIFIER.findall(
                path.read_text(encoding="utf-8")))
    return result


def current_native_address_labels() -> list[str]:
    result: list[str] = []
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            relative = path.relative_to(ROOT).as_posix()
            text = path.read_text(encoding="utf-8")
            result.extend(
                f"{relative}: {match.group(0)}"
                for match in NATIVE_ADDRESS_LABEL.finditer(text)
            )
    return result


def load_baseline() -> set[str]:
    if not BASELINE.exists():
        return set()
    return {
        line.strip() for line in BASELINE.read_text(encoding="utf-8").splitlines()
        if line.strip() and not line.startswith("#")
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--write-baseline", action="store_true")
    parser.add_argument(
        "--require-zero",
        action="store_true",
        help="fail while any address-suffixed C++ identifier remains",
    )
    args = parser.parse_args()

    current = current_identifiers()
    address_labels = current_native_address_labels()
    if args.write_baseline:
        BASELINE.write_text(
            "# Temporary inventory of address-suffixed C++ identifiers.\n"
            "# Remove entries only by renaming the source identifier.\n"
            + "\n".join(sorted(current)) + "\n",
            encoding="utf-8",
        )
        print(f"wrote {len(current)} legacy identifiers to {BASELINE.name}")
        return 0

    baseline = load_baseline()
    introduced = sorted(current - baseline)
    removed = sorted(baseline - current)
    if introduced:
        for name in introduced:
            print(f"new address-suffixed identifier: {name}")
        print("Use a behavioural name; the address belongs in the ledger.")
    if removed:
        for name in removed:
            print(f"renamed or removed identifier still in baseline: {name}")
        print("After verifying the rename, regenerate the shrinking baseline.")
    if introduced or removed:
        return 1
    if address_labels:
        for label in address_labels:
            print(f"native address used as a source label: {label}")
        print("Describe behaviour in source; keep the address in the ledger.")
        return 1
    print(f"PASS: no new identifier debt; {len(current)} legacy names remain")
    if args.require_zero and current:
        print("FAIL: readability migration is incomplete")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
