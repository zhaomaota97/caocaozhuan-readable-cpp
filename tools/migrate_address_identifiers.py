#!/usr/bin/env python3
"""Replace address-suffixed C++ names with context-derived behavioural names."""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
SOURCE_ROOTS = (ROOT / "include", ROOT / "src", ROOT / "tests")
SOURCE_SUFFIXES = {".hpp", ".cpp"}
ADDRESS_SUFFIX = re.compile(r"(?:_[0-9A-Fa-f]{5,8})+$")
ADDRESSED_IDENTIFIER = re.compile(
    r"\b([A-Za-z_][A-Za-z0-9_]*)((?:_[0-9A-Fa-f]{5,8})+)\b"
)
WORD = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
FUNCTION_HEADER = re.compile(
    r"([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{}]*\)\s*"
    r"(?:(?:const|noexcept|override|final)\s*)*$"
)
TYPE_HEADER = re.compile(r"\b(?:struct|class|union)\s+([A-Za-z_]\w*)\s*$")
CONTROL_HEADER = re.compile(r"^(?:if|for|while|switch|catch)\b")
RESERVED = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand",
    "bitor", "bool", "break", "case", "catch", "char", "char8_t",
    "char16_t", "char32_t", "class", "compl", "concept", "const",
    "consteval", "constexpr", "constinit", "const_cast", "continue",
    "co_await", "co_return", "co_yield", "decltype", "default", "delete",
    "do", "double", "dynamic_cast", "else", "enum", "explicit", "export",
    "extern", "false", "float", "for", "friend", "goto", "if", "inline",
    "int", "long", "mutable", "namespace", "new", "noexcept", "not",
    "not_eq", "nullptr", "operator", "or", "or_eq", "private", "protected",
    "public", "register", "reinterpret_cast", "requires", "return", "short",
    "signed", "sizeof", "static", "static_assert", "static_cast", "struct",
    "switch", "template", "this", "thread_local", "throw", "true", "try",
    "typedef", "typeid", "typename", "union", "unsigned", "using", "virtual",
    "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
}


@dataclass(frozen=True)
class SourceFile:
    path: Path
    text: str
    scopes: tuple[str | None, ...]


def masked_cpp(text: str) -> str:
    """Mask comments and literals while preserving offsets and newlines."""
    output = list(text)
    index = 0
    state = "code"
    while index < len(text):
        char = text[index]
        nxt = text[index + 1] if index + 1 < len(text) else ""
        if state == "code":
            if char == "/" and nxt == "/":
                output[index] = output[index + 1] = " "
                index += 2
                state = "line_comment"
                continue
            if char == "/" and nxt == "*":
                output[index] = output[index + 1] = " "
                index += 2
                state = "block_comment"
                continue
            if char in {'"', "'"}:
                quote = char
                output[index] = " "
                index += 1
                state = "string" if quote == '"' else "character"
                continue
        elif state == "line_comment":
            if char == "\n":
                state = "code"
            else:
                output[index] = " "
            index += 1
            continue
        elif state == "block_comment":
            if char == "*" and nxt == "/":
                output[index] = output[index + 1] = " "
                index += 2
                state = "code"
                continue
            if char != "\n":
                output[index] = " "
            index += 1
            continue
        else:
            if char == "\\":
                output[index] = " "
                if index + 1 < len(text) and text[index + 1] != "\n":
                    output[index + 1] = " "
                    index += 2
                else:
                    index += 1
                continue
            if (state == "string" and char == '"') or (
                    state == "character" and char == "'"):
                output[index] = " "
                index += 1
                state = "code"
                continue
            if char != "\n":
                output[index] = " "
            index += 1
            continue
        index += 1
    return "".join(output)


def line_scopes(text: str) -> tuple[str | None, ...]:
    masked = masked_cpp(text)
    stack: list[str | None] = []
    scopes: list[str | None] = []
    header: list[str] = []
    for line in masked.splitlines(keepends=True):
        current = next((scope for scope in reversed(stack) if scope), None)
        scopes.append(current)
        for char in line:
            if char == "{":
                declaration = "".join(header).strip()
                declaration = re.sub(r"\s+", " ", declaration)
                scope: str | None = None
                type_match = TYPE_HEADER.search(declaration)
                function_match = FUNCTION_HEADER.search(declaration)
                if type_match:
                    scope = type_match.group(1)
                elif function_match and not CONTROL_HEADER.search(declaration):
                    scope = function_match.group(1)
                stack.append(scope)
                header.clear()
            elif char == "}":
                if stack:
                    stack.pop()
                header.clear()
            elif char == ";":
                header.clear()
            elif char != "\n":
                header.append(char)
    if len(scopes) < len(text.splitlines()):
        scopes.extend([None] * (len(text.splitlines()) - len(scopes)))
    return tuple(scopes)


def identify_files() -> tuple[list[tuple[str, SourceFile, int, str | None]], dict[str, str]]:
    occurrences: list[tuple[str, SourceFile, int, str | None]] = []
    bases: dict[str, str] = {}
    for path in SOURCE_ROOTS:
        for file_path in path.rglob("*"):
            if not file_path.is_file() or file_path.suffix not in SOURCE_SUFFIXES:
                continue
            text = file_path.read_text(encoding="utf-8")
            scopes = line_scopes(text)
            current = SourceFile(file_path, text, scopes)
            for line_index, line in enumerate(text.splitlines()):
                for match in ADDRESSED_IDENTIFIER.finditer(line):
                    name = match.group(0)
                    bases[name] = match.group(1)
                    occurrences.append((
                        name, current, line_index,
                        scopes[line_index] if line_index < len(scopes) else None,
                    ))
    return occurrences, bases


def clean_component(value: str) -> str:
    value = ADDRESS_SUFFIX.sub("", value)
    value = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", value)
    value = re.sub(r"(?<=[A-Z])(?=[A-Z][a-z])", "_", value)
    value = re.sub(r"[^A-Za-z0-9_]", "_", value).strip("_").lower()
    value = re.sub(r"_+", "_", value)
    if not value or value in RESERVED:
        return ""
    return value


def choose_scope(name: str, items: list[tuple[SourceFile, int, str | None]]) -> str:
    counts: Counter[str] = Counter()
    file_counts: Counter[str] = Counter()
    for source, _, scope in items:
        cleaned = clean_component(scope or "")
        if cleaned and cleaned != clean_component(name):
            weight = 3 if source.path.parts[-2] == "native" else 1
            counts[cleaned] += weight
        file_counts[clean_component(source.path.stem)] += 1
    if counts:
        return counts.most_common(1)[0][0]
    return file_counts.most_common(1)[0][0]


def make_names(occurrences, bases) -> dict[str, str]:
    by_name: dict[str, list[tuple[SourceFile, int, str | None]]] = defaultdict(list)
    for name, source, line, scope in occurrences:
        by_name[name].append((source, line, scope))

    occupied: set[str] = set()
    for name, items in by_name.items():
        for source, _, _ in items:
            occupied.update(WORD.findall(source.text))
    occupied.difference_update(by_name)

    mapping: dict[str, str] = {}
    used: set[str] = set()
    ordered = sorted(
        by_name,
        key=lambda name: (
            str(by_name[name][0][0].path), by_name[name][0][1], name
        ),
    )
    group_sizes: Counter[tuple[str, str]] = Counter()
    group_indexes: Counter[tuple[str, str]] = Counter()
    group_keys: dict[str, tuple[str, str]] = {}
    for name in ordered:
        base = clean_component(bases[name])
        scope = clean_component(choose_scope(name, by_name[name]))
        group_keys[name] = (base, scope)
        group_sizes[(base, scope)] += 1

    for name in ordered:
        base = clean_component(bases[name])
        if bases[name].upper().startswith("DAT"):
            base = "native_data"
        scope = group_keys[name][1]
        stem = clean_component(by_name[name][0][0].path.stem)
        key = (base, scope)
        group_indexes[key] += 1
        slot = group_indexes[key]
        slot_suffix = f"_slot_{slot}" if group_sizes[key] > 1 else ""
        root = base or "native_entity"
        candidates: list[str] = []
        if base and scope and base != scope:
            candidates.append(f"{base}_{scope}{slot_suffix}")
        if base and stem and base != stem:
            candidates.append(f"{base}_{stem}{slot_suffix}")
        candidates.append(f"{root}{slot_suffix or '_entry'}")
        for fallback in (
            "entry", "callback", "operation", "storage", "record", "state",
            "value", "signal", "handler", "target", "result", "context",
        ):
            candidates.append(f"{root}_{fallback}_{slot}")
            if scope:
                candidates.append(f"{root}_{scope}_{fallback}")
            if stem:
                candidates.append(f"{root}_{stem}_{fallback}")
        for candidate in candidates:
            candidate = clean_component(candidate)
            if (candidate and candidate not in RESERVED and
                    candidate not in occupied and candidate not in used and
                    not ADDRESS_SUFFIX.search(candidate)):
                mapping[name] = candidate
                used.add(candidate)
                break
        if name not in mapping:
            raise RuntimeError(f"could not allocate a readable name for {name}")
    return mapping


def rewrite(mapping: dict[str, str]) -> int:
    changed = 0
    pattern = re.compile(
        r"\b(" + "|".join(re.escape(name) for name in sorted(
            mapping, key=len, reverse=True)) + r")\b"
    )
    for root in SOURCE_ROOTS:
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in SOURCE_SUFFIXES:
                continue
            text = path.read_text(encoding="utf-8")
            updated, replacements = pattern.subn(lambda m: mapping[m.group(1)], text)
            if replacements:
                path.write_text(updated, encoding="utf-8")
                changed += replacements
    return changed


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--limit", type=int, default=40)
    args = parser.parse_args()

    occurrences, bases = identify_files()
    names = {name for name, _, _, _ in occurrences}
    mapping = make_names(occurrences, bases)
    print(f"address identifiers: {len(names)}")
    print(f"allocated names: {len(mapping)}")
    for old, new in list(sorted(mapping.items()))[:args.limit]:
        print(f"{old} -> {new}")
    if ADDRESSED_IDENTIFIER.search(Path(__file__).read_text(encoding="utf-8")):
        raise RuntimeError("migration tool contains an address-suffixed identifier")
    if not args.apply:
        print("dry run; pass --apply to rewrite")
        return 0
    replacements = rewrite(mapping)
    print(f"rewrote {replacements} references")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
