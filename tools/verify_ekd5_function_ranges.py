#!/usr/bin/env python3
"""Verify reachable Ekd5 function bodies from the canonical PE image."""
from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import struct
from dataclasses import dataclass
from pathlib import Path

from capstone import (
    CS_ARCH_X86, CS_GRP_CALL, CS_GRP_INT, CS_GRP_JUMP, CS_GRP_RET,
    CS_MODE_32, Cs,
)
from capstone.x86 import X86_INS_HLT, X86_INS_INT3, X86_INS_JMP, X86_OP_IMM, X86_OP_MEM


ROOT = Path(__file__).resolve().parents[1]
LEDGER = ROOT / "reference" / "manifests" / "function-ledger.json"
IMAGE = ROOT / "build" / "native-image" / "Ekd5.image.bin"
IMAGE_MANIFEST = ROOT / "build" / "native-image" / "Ekd5.image.json"
EVIDENCE = ROOT / "reference" / "manifests" / "ekd5-function-ranges.json"
NONRETURNING_IMPORTS = {"ExitProcess", "ExitThread"}
NONRETURNING_FUNCTIONS = {"__exit", "_exit", "_abort"}


@dataclass(frozen=True)
class Function:
    address: int
    size: int
    name: str


def addr(value: int) -> str:
    return f"0x{value:08x}"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_functions() -> list[Function]:
    ledger = json.loads(LEDGER.read_text(encoding="utf-8"))
    return sorted(
        (
            Function(int(row["address"], 16), int(row["bytes"]), row["name"])
            for row in ledger["mainModule"]["functions"]
        ),
        key=lambda row: row.address,
    )


def load_image() -> tuple[bytes, dict, int, int, dict[int, str]]:
    image = IMAGE.read_bytes()
    manifest = json.loads(IMAGE_MANIFEST.read_text(encoding="utf-8"))
    base = int(manifest["image"]["preferredBase"])
    text = next(row for row in manifest["sections"] if row["name"] == ".text")
    start = base + int(text["rva"])
    end = start + int(text["virtualSize"])
    nonreturning = {}
    for module in manifest["imports"]:
        thunk = base + int(module["firstThunkRva"])
        for index, symbol in enumerate(module["symbols"]):
            if symbol.get("name") in NONRETURNING_IMPORTS:
                nonreturning[thunk + index * 4] = symbol["name"]
    if not nonreturning:
        raise ValueError("no non-returning native termination import")
    return image, manifest, start, end, nonreturning


def call_target(instruction) -> int | None:
    if not instruction.operands:
        return None
    operand = instruction.operands[0]
    if operand.type == X86_OP_IMM:
        return int(operand.imm)
    if operand.type == X86_OP_MEM and operand.mem.base == 0 and operand.mem.index == 0:
        return int(operand.mem.disp) & 0xFFFFFFFF
    return None


def other_body(value: int, owner: int, intervals: list[tuple[int, int, int]], starts: list[int]) -> bool:
    index = bisect.bisect_right(starts, value) - 1
    if index < 0:
        return False
    start, end, function_start = intervals[index]
    return function_start != owner and start <= value < end


def recover(
    decoder: Cs,
    image: bytes,
    base: int,
    text_start: int,
    text_end: int,
    function: Function,
    entries: set[int],
    intervals: list[tuple[int, int, int]],
    starts: list[int],
    nonreturning: dict[int, str],
    function_names: dict[int, str],
) -> tuple[int, str, bool]:
    pending = [function.address]
    visited = set()
    maximum = function.address
    terminal = ""
    indirect = False
    while pending:
        current = pending.pop()
        if current in visited or not text_start <= current < text_end:
            continue
        if other_body(current, function.address, intervals, starts):
            continue
        decoded = list(decoder.disasm(image[current - base:current - base + 16], current, 1))
        if not decoded:
            continue
        instruction = decoded[0]
        visited.add(current)
        maximum = max(maximum, current + instruction.size)
        following = current + instruction.size
        groups = set(instruction.groups)
        terminal = f"{instruction.mnemonic} {instruction.op_str}".strip()
        if CS_GRP_RET in groups or CS_GRP_INT in groups or instruction.id in {X86_INS_HLT, X86_INS_INT3}:
            continue
        if CS_GRP_CALL in groups:
            target = call_target(instruction)
            if target in nonreturning:
                continue
            if target in function_names and function_names[target] in NONRETURNING_FUNCTIONS:
                continue
            if target is not None and base <= target <= base + len(image) - 4:
                pointed = struct.unpack_from("<I", image, target - base)[0]
                if function_names.get(pointed) in NONRETURNING_FUNCTIONS:
                    continue
            if not other_body(following, function.address, intervals, starts):
                pending.append(following)
            continue
        if CS_GRP_JUMP in groups:
            target = None
            if instruction.operands and instruction.operands[0].type == X86_OP_IMM:
                target = int(instruction.operands[0].imm)
            if instruction.id == X86_INS_JMP:
                if target is None:
                    indirect = True
                elif (target not in entries or target == function.address) and not other_body(
                    target, function.address, intervals, starts
                ):
                    pending.append(target)
            else:
                if target is not None and target not in entries and not other_body(
                    target, function.address, intervals, starts
                ):
                    pending.append(target)
                if not other_body(following, function.address, intervals, starts):
                    pending.append(following)
            continue
        if not other_body(following, function.address, intervals, starts):
            pending.append(following)
    if maximum == function.address:
        raise ValueError(f"{addr(function.address)} is not decodable")
    if indirect or maximum - function.address < function.size:
        # Never shrink a recorded body because of an unresolved indirect edge
        # or an exception-cleanup region without a visible predecessor.
        maximum = function.address + function.size
    return maximum, terminal, indirect


def build() -> tuple[dict, dict]:
    functions = load_functions()
    image, manifest, text_start, text_end, nonreturning = load_image()
    base = int(manifest["image"]["preferredBase"])
    entries = {row.address for row in functions}
    function_names = {row.address: row.name for row in functions}
    intervals = sorted((row.address, row.address + row.size, row.address) for row in functions)
    starts = [row[0] for row in intervals]
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    ranges = []
    exact = {}
    mismatches = []
    for function in functions:
        end, terminal, indirect = recover(
            decoder, image, base, text_start, text_end, function, entries,
            intervals, starts, nonreturning, function_names,
        )
        size = end - function.address
        exact[function.address] = size
        body = image[function.address - base:end - base]
        ranges.append({
            "address": addr(function.address),
            "bodyEndAddress": addr(end),
            "bytes": size,
            "name": function.name,
            "sha256": digest(body),
            "terminalInstruction": terminal,
            "indirectJump": indirect,
        })
        if size != function.size:
            mismatches.append({
                "address": addr(function.address),
                "directoryBytes": function.size,
                "reachableBytes": size,
            })
    evidence = {
        "schemaVersion": 1,
        "kind": "exact-ekd5-function-ranges",
        "authority": "canonical-mapped-image-and-reachable-control-flow",
        "module": "Ekd5.exe",
        "inputs": {
            "image": IMAGE.relative_to(ROOT).as_posix(),
            "imageSha256": digest(image),
            "imageManifest": IMAGE_MANIFEST.relative_to(ROOT).as_posix(),
            "imageManifestSha256": digest(IMAGE_MANIFEST.read_bytes()),
            "nonReturningImports": {addr(key): value for key, value in sorted(nonreturning.items())},
        },
        "functionCount": len(ranges),
        "bodyBytes": sum(row["bytes"] for row in ranges),
        "functions": ranges,
    }
    return evidence, {"exact": exact, "mismatches": mismatches}


def region_audit_errors(evidence: dict) -> list[str]:
    audit = json.loads(LEDGER.read_text(encoding="utf-8"))["codeRegionAudit"]
    gaps = audit["openGaps"]
    ranges = sorted(
        (int(row["address"], 16), int(row["bodyEndAddress"], 16))
        for row in evidence["functions"]
    )
    errors = []
    if audit["openGapCount"] != len(gaps):
        errors.append("openGapCount does not match openGaps")
    for gap in gaps:
        start = int(gap["address"], 16)
        end = int(gap["endAddress"], 16)
        if end - start != gap["bytes"]:
            errors.append(f"{gap['address']}: inconsistent gap length")
        if any(max(start, left) < min(end, right) for left, right in ranges):
            errors.append(f"{gap['address']}: gap overlaps a function body")
    summary = audit["summary"]
    covered = sum(row["bytes"] for row in evidence["functions"])
    if summary["coveredBytes"] != covered:
        errors.append("summary coveredBytes does not match function bodies")
    if summary["unassignedBytes"] != summary["fileBackedBytes"] - covered:
        errors.append("summary unassignedBytes is inconsistent")
    expected_percent = round(covered * 100.0 / summary["fileBackedBytes"], 4)
    if summary["coveragePercent"] != expected_percent:
        errors.append("summary coveragePercent is stale")
    classified_gaps = audit["openGapCount"] + summary["classifications"]["fill"]
    if summary["gapCount"] != classified_gaps:
        errors.append("summary gapCount is inconsistent")
    return errors


def repair_ledger(exact: dict[int, int]) -> int:
    ledger = json.loads(LEDGER.read_text(encoding="utf-8"))
    changed = 0
    for function in ledger["mainModule"]["functions"]:
        start = int(function["address"], 16)
        if int(function["bytes"]) != exact[start]:
            function["bytes"] = exact[start]
            changed += 1
    LEDGER.write_text(json.dumps(ledger, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    return changed


def main() -> int:
    parser = argparse.ArgumentParser()
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument("--check", action="store_true")
    modes.add_argument("--write", action="store_true")
    modes.add_argument("--repair-ledger", action="store_true")
    modes.add_argument("--list-mismatches", action="store_true")
    args = parser.parse_args()
    evidence, result = build()
    mismatches = result["mismatches"]
    if args.list_mismatches:
        for row in mismatches:
            print("{address}: directory {directoryBytes}, reachable {reachableBytes}".format(**row))
        print(f"mismatches: {len(mismatches)}")
        return 0
    if args.repair_ledger:
        print(f"PASS: repaired {repair_ledger(result['exact'])} Ekd5 function lengths")
        return 0
    if args.check:
        for row in mismatches:
            print("ERROR: {address}: directory {directoryBytes}, reachable {reachableBytes}".format(**row))
        if mismatches:
            return 1
        audit_errors = region_audit_errors(evidence)
        for error in audit_errors:
            print(f"ERROR: {error}")
        if audit_errors:
            return 1
        expected = json.dumps(evidence, indent=2, sort_keys=True) + "\n"
        if not EVIDENCE.is_file() or EVIDENCE.read_text(encoding="utf-8") != expected:
            print("ERROR: missing or stale exact Ekd5 function range evidence")
            return 1
        print("PASS: exact Ekd5 function ranges match the mapped image")
        return 0
    EVIDENCE.write_text(json.dumps(evidence, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"PASS: wrote exact ranges for {evidence['functionCount']} Ekd5 functions")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
