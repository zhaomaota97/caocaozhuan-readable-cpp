#!/usr/bin/env python3
"""Ratchet C++ source names away from native image addresses."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
BASELINE = ROOT / "tools" / "readable_identifier_baseline.txt"
FUNCTION_ADDRESS_MAP = (
    ROOT / "reference" / "manifests" / "readable-function-addresses.tsv")
SOURCE_ROOTS = (ROOT / "include", ROOT / "src")
SOURCE_SUFFIXES = {".h", ".hpp", ".c", ".cc", ".cpp", ".cxx"}
IDENTIFIER = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
HEX_ADDRESS_SEGMENT = re.compile(r"(?:^|_)([0-9A-Fa-f]{5,8})(?=_|$)")
EMBEDDED_ADDRESS_SUFFIX = re.compile(r"^(.+?)([0-9A-Fa-f]{6})$")
NATIVE_ADDRESS_LABEL = re.compile(
    r"\bNative functions?\s+0x[0-9A-Fa-f]{5,8}\b", re.IGNORECASE
)
LINE_COMMENT_ADDRESS = re.compile(r"//.*?\b(0x[0-9A-Fa-f]{8})\b")


def recovered_function_addresses() -> set[str]:
    """Return native addresses whose readable C++ implementation is in the ledger."""
    with FUNCTION_ADDRESS_MAP.open(encoding="utf-8", newline="") as stream:
        rows = csv.DictReader(stream, delimiter="\t")
        if rows.fieldnames != ["address", "name"]:
            raise ValueError(
                f"{FUNCTION_ADDRESS_MAP.relative_to(ROOT)}: expected "
                "address/name columns")
        return {row["address"].upper() for row in rows}


def current_identifiers() -> set[str]:
    result: set[str] = set()
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            text = path.read_text(encoding="utf-8")
            for identifier in IDENTIFIER.findall(text):
                matches = HEX_ADDRESS_SEGMENT.finditer(identifier)
                if any(any(character.isdigit() for character in match.group(1))
                       for match in matches):
                    result.add(identifier)
    return result


def current_embedded_address_identifiers() -> set[str]:
    """Find names such as aState4b750c with a native address glued to the name."""
    result: set[str] = set()
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            text = path.read_text(encoding="utf-8")
            for identifier in IDENTIFIER.findall(text):
                match = EMBEDDED_ADDRESS_SUFFIX.fullmatch(identifier)
                if match is not None and any(
                        character.isdigit() for character in match.group(2)):
                    result.add(identifier)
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


def current_function_address_comments() -> list[str]:
    """Find native function addresses used as prose labels in source comments."""
    known = recovered_function_addresses()
    result: list[str] = []
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            relative = path.relative_to(ROOT).as_posix()
            for line_number, line in enumerate(
                    path.read_text(encoding="utf-8").splitlines(), 1):
                result.extend(
                    f"{relative}:{line_number}: {address}"
                    for address in LINE_COMMENT_ADDRESS.findall(line)
                    if address in known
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
    embedded_address_identifiers = current_embedded_address_identifiers()
    address_labels = current_native_address_labels()
    function_address_comments = current_function_address_comments()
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
    if embedded_address_identifiers:
        for name in sorted(embedded_address_identifiers):
            print(f"native address embedded in source identifier: {name}")
        print("Use a behavioural name; the address belongs in the ledger.")
        return 1
    if address_labels:
        for label in address_labels:
            print(f"native address used as a source label: {label}")
        print("Describe behaviour in source; keep the address in the ledger.")
        return 1
    if function_address_comments:
        for reference in function_address_comments:
            print(f"native function address used in source comment: {reference}")
        print("Use the recovered C++ behaviour name; keep addresses in the ledger.")
        return 1
    print(f"PASS: no new identifier debt; {len(current)} legacy names remain")
    if args.require_zero and current:
        print("FAIL: readability migration is incomplete")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
