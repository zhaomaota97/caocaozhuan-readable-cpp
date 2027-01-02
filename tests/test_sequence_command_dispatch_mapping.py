#!/usr/bin/env python3
"""Verify every recovered sequence command code reaches its native handler."""

import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]

# Names that the manifests either omit or describe with an older synonym.
ADDRESS_ALIASES = {
    "004112df": "sequence_command_continue_without_operand",
    "00415c46": "consume_global",
    "00415b0f": "apply_sequence_delay",
    "00415ad7": "clear_sequence_indexed_values",
    "004143a4": "constant_invoke_slot_6",
    "0041590d": "render_campaign_transition_flow_and_return_one",
    "00413ef1": "constant_invoke_slot_5",
}


def recovered_switch_handlers() -> dict[int, str]:
    pseudocode = (ROOT / "reference/ghidra/Ekd5/pseudocode/004109ef.c").read_text(
        encoding="utf-8", errors="replace"
    )
    cases: dict[int, str] = {}
    for match in re.finditer(r"case\s+(0x[0-9a-fA-F]+|\d+):", pseudocode):
        code = int(match.group(1), 0)
        remainder = pseudocode[match.end() :]
        next_case = re.search(r"\n\s*(?:case\s+|default:)", remainder)
        body = remainder[: next_case.start()] if next_case else remainder
        function = re.search(r"FUN_([0-9a-fA-F]{8})", body)
        if function:
            cases[code] = function.group(1).lower()

    names: dict[str, str] = {}
    for relative in (
        "reference/manifests/function-prose-names.tsv",
        "reference/manifests/readable-function-addresses.tsv",
    ):
        for line in (ROOT / relative).read_text(
            encoding="utf-8", errors="replace"
        ).splitlines():
            fields = line.split("\t")
            if len(fields) >= 2 and re.fullmatch(
                r"0[xX][0-9A-Fa-f]{8}", fields[0]
            ):
                names.setdefault(fields[0][2:].lower(), fields[1])
    names.update(ADDRESS_ALIASES)

    expected = {}
    for code, address in cases.items():
        if 0x02 <= code <= 0x6B:
            expected[code] = names.get(address, f"FUN_{address}")
    return expected


def implemented_dispatch_handlers() -> dict[int, str]:
    source = (ROOT / "src/native/sequence_command_dispatch.cpp").read_text(
        encoding="utf-8"
    )
    pattern = re.compile(
        r"target\.handlers\[(0x[0-9a-fA-F]+)U\s*-\s*2U\]\s*=\s*(.*?);",
        re.S,
    )
    handlers: dict[int, str] = {}
    for match in pattern.finditer(source):
        symbols = re.findall(r"&([A-Za-z_][A-Za-z0-9_]*)", match.group(2))
        if symbols:
            handlers[int(match.group(1), 16)] = symbols[-1]
    return handlers


class SequenceCommandDispatchMappingTest(unittest.TestCase):
    def test_every_recovered_command_is_wired_to_its_expected_handler(self):
        expected = recovered_switch_handlers()
        actual = implemented_dispatch_handlers()
        self.assertEqual(set(expected), set(range(0x02, 0x6C)))
        mismatches = {
            f"0x{code:02X}": (expected.get(code), actual.get(code))
            for code in range(0x02, 0x6C)
            if expected.get(code) != actual.get(code)
        }
        self.assertEqual(mismatches, {})


if __name__ == "__main__":
    unittest.main()
