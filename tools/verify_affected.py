#!/usr/bin/env python3
"""Verify the smallest evidence slice affected by a change.

The default profile keeps the edit loop fast: one source file selects its
focused test and exact native address without rebuilding the product, while a
multi-source group builds its focused targets once. ``--profile release`` is
the handoff gate that also rebuilds the user-facing launcher and host DLL.
Successful evidence is content-addressed, so repeating the same verification
is cheap.
"""

from __future__ import annotations

import argparse
import csv
from concurrent.futures import ThreadPoolExecutor, as_completed
from functools import lru_cache
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build-win32"
NINJA_BUILD = ROOT / "build-win32-ninja"
# Ninja avoids loading the 800-project Visual Studio solution on every focused
# receipt. The verifier configures it on first use and never mutates the
# developer's existing Visual Studio build directory.
ACCEPTANCE_BUILD = NINJA_BUILD
NATIVE = Path(r"C:\Users\40902\Desktop\sanguozhi")
CACHE_SCHEMA = 9
PLAN_CACHE_SCHEMA = 5
SUITE_INDEX_SCHEMA = 2
FILE_RECEIPT_SCHEMA = 2
CODE_AUDIT_CACHE_SCHEMA = 3

SOURCE_SUITE_ALIASES = {
    # sequence_runtime_test and its probe exercise the production dispatcher
    # directly even though the source file itself has no same-named target.
    'sequence_command_dispatch': 'sequence_runtime',
}

CODE_SUFFIXES = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx"}
HEADER_SUFFIXES = {".h", ".hh", ".hpp", ".hxx"}


@dataclass
class Plan:
    changed: list[str] = field(default_factory=list)
    tests: list[str] = field(default_factory=list)
    probes: list[str] = field(default_factory=list)
    differentials: list[Path] = field(default_factory=list)
    build_targets: list[str] = field(default_factory=list)
    relevant_files: list[str] = field(default_factory=list)
    uncovered: list[str] = field(default_factory=list)
    non_product: list[str] = field(default_factory=list)
    symbol_mapped: dict[str, list[str]] = field(default_factory=dict)
    changed_symbols: dict[str, list[str]] = field(default_factory=dict)
    structural_files: list[str] = field(default_factory=list)
    differential_addresses: dict[str, list[str]] = field(
        default_factory=dict
    )
    full_differentials: list[str] = field(default_factory=list)


_ABSOLUTE_NATIVE_MOVE = re.compile(
    r'\bmov\s+(eax|ecx|edx|ebx|esi|edi)\s*,\s*0x004[0-9a-f]{5}\b',
    re.IGNORECASE,
)
_ABSOLUTE_NATIVE_BRANCH = re.compile(
    r'\b(?:call|jmp)\s+(?:0x)?004[0-9a-f]{5}\b',
    re.IGNORECASE,
)
_HOST_CRT_ALLOCATION = re.compile(
    r'(?<![\w:.>])(?:::)?(?:std::)?'
    r'(malloc|calloc|realloc|free)\s*\(',
    re.IGNORECASE,
)
_HOST_DYNAMIC_STL = re.compile(
    r'\bstd::(string|vector|map|unordered_map|unordered_set|deque|list|'
    r'unique_ptr|shared_ptr|function)\b',
)


def audit_code_only_reentry(cache_path: Path | None = None) -> dict[str, int]:
    """Audit source files, reusing results for byte-identical files.

    The audit is intentionally source-wide, but its expensive regular
    expressions only need to run when a file's contents change.  The cache is
    written only after a complete successful audit, so a cached file is always
    known to have passed this exact audit schema.
    """
    previous: dict[str, dict[str, object]] = {}
    if cache_path is not None and cache_path.is_file():
        try:
            document = json.loads(cache_path.read_text(encoding='utf-8'))
            if (
                document.get('schemaVersion') == CODE_AUDIT_CACHE_SCHEMA
                and document.get('audit') == 'code-only-reentry'
            ):
                previous = {
                    str(entry['path']): dict(entry)
                    for entry in document.get('files', [])
                    if isinstance(entry, dict) and entry.get('path')
                }
        except (OSError, TypeError, ValueError, json.JSONDecodeError):
            previous = {}

    issues: list[str] = []
    current: list[dict[str, object]] = []
    scanned = 0
    reused = 0
    for path in sorted((ROOT / 'src').rglob('*')):
        if path.suffix.lower() not in CODE_SUFFIXES or not path.is_file():
            continue
        relative = path.relative_to(ROOT).as_posix()
        status = path.stat()
        prior = previous.get(relative)
        if (
            prior is not None
            and prior.get('size') == status.st_size
            and prior.get('mtime') == status.st_mtime_ns
            and isinstance(prior.get('sha256'), str)
        ):
            current.append(prior)
            reused += 1
            continue

        data = path.read_bytes()
        digest = hashlib.sha256(data).hexdigest()
        current.append({
            'path': relative,
            'size': status.st_size,
            'mtime': status.st_mtime_ns,
            'sha256': digest,
        })
        scanned += 1
        source = data.decode('utf-8', errors='replace')
        for match in _ABSOLUTE_NATIVE_MOVE.finditer(source):
            register = match.group(1)
            tail = source[match.end():match.end() + 512]
            branch = re.search(
                rf'\b(?:call|jmp)\s+{re.escape(register)}\b',
                tail,
                re.IGNORECASE,
            )
            if branch is None:
                continue
            line = source.count('\n', 0, match.start()) + 1
            relative = path.relative_to(ROOT).as_posix()
            issues.append(
                f'{relative}:{line}: absolute native branch via {register}'
            )
        for match in _ABSOLUTE_NATIVE_BRANCH.finditer(source):
            line = source.count('\n', 0, match.start()) + 1
            relative = path.relative_to(ROOT).as_posix()
            issues.append(
                f'{relative}:{line}: direct native branch {match.group(0)}'
            )
        for match in _HOST_CRT_ALLOCATION.finditer(source):
            line = source.count('\n', 0, match.start()) + 1
            relative = path.relative_to(ROOT).as_posix()
            issues.append(
                f'{relative}:{line}: host CRT allocation '
                f'{match.group(1).lower()}'
            )
        for match in _HOST_DYNAMIC_STL.finditer(source):
            line = source.count('\n', 0, match.start()) + 1
            relative = path.relative_to(ROOT).as_posix()
            issues.append(
                f'{relative}:{line}: host dynamic STL storage '
                f'{match.group(1)}'
            )
    if issues:
        raise RuntimeError(
            'code-only re-entry audit failed:\n' + '\n'.join(issues)
        )
    if cache_path is not None:
        try:
            cache_path.parent.mkdir(parents=True, exist_ok=True)
            temporary = cache_path.with_suffix(cache_path.suffix + '.tmp')
            temporary.write_text(
                json.dumps(
                    {
                        'schemaVersion': CODE_AUDIT_CACHE_SCHEMA,
                        'audit': 'code-only-reentry',
                        'files': current,
                    },
                    indent=2,
                ) + '\n',
                encoding='utf-8',
            )
            temporary.replace(cache_path)
        except OSError:
            # A cache write failure cannot turn a successful audit into a
            # failed verification.
            pass
    return {'files': len(current), 'reused': reused, 'scanned': scanned}


def plan_cache_key(files: list[str]) -> str:
    """Fingerprint the inputs that can change plan construction."""
    digest = hashlib.sha256()
    digest.update(f"plan-schema:{PLAN_CACHE_SCHEMA}\0".encode())
    digest.update(file_sha256(Path(__file__)).encode())
    digest.update(f"python:{sys.version}\0".encode())
    digest.update(f"platform:{sys.platform}\0".encode())
    for relative in files:
        path = ROOT / relative
        digest.update(f"changed:{relative}\0".encode())
        if path.is_file():
            digest.update(path.read_bytes())
            digest.update(b"\0")
    fixed = (
        ROOT / "CMakeLists.txt",
        ROOT / "translations" / "implementations.tsv",
        ROOT / "reference" / "manifests" / "function-prose-names.tsv",
        ROOT / "reference" / "manifests" / "translation-ledger.tsv",
    )
    for path in fixed:
        digest.update(f"fixed:{path.relative_to(ROOT).as_posix()}\0".encode())
        if path.is_file():
            digest.update(path.read_bytes())
        digest.update(b"\0")
    # os.walk avoids constructing a Path object and resolving a relative path
    # for every one of the thousands of source-tree files on each fast run.
    for directory_name in ("include", "src", "tests", "tools"):
        directory = ROOT / directory_name
        for current_root, directories, file_names in os.walk(directory):
            directories.sort()
            for file_name in sorted(file_names):
                path = os.path.join(current_root, file_name)
                try:
                    status = os.stat(path)
                except OSError:
                    continue
                relative = os.path.relpath(path, ROOT).replace(os.sep, "/")
                digest.update(
                    f"tree:{relative}\0{status.st_size}\0"
                    f"{status.st_mtime_ns}\0".encode()
                )
    return digest.hexdigest()


def plan_to_document(plan: Plan) -> dict[str, object]:
    return {
        "changed": plan.changed,
        "tests": plan.tests,
        "probes": plan.probes,
        "differentials": [
            path.relative_to(ROOT).as_posix() for path in plan.differentials
        ],
        "build_targets": plan.build_targets,
        "relevant_files": plan.relevant_files,
        "uncovered": plan.uncovered,
        "non_product": plan.non_product,
        "symbol_mapped": plan.symbol_mapped,
        "changed_symbols": plan.changed_symbols,
        "structural_files": plan.structural_files,
        "differential_addresses": plan.differential_addresses,
        "full_differentials": plan.full_differentials,
    }


def plan_from_document(document: dict[str, object]) -> Plan:
    return Plan(
        changed=list(document["changed"]),
        tests=list(document["tests"]),
        probes=list(document["probes"]),
        differentials=[ROOT / value for value in document["differentials"]],
        build_targets=list(document["build_targets"]),
        relevant_files=list(document["relevant_files"]),
        uncovered=list(document["uncovered"]),
        non_product=list(document["non_product"]),
        symbol_mapped=dict(document["symbol_mapped"]),
        changed_symbols=dict(document.get("changed_symbols", {})),
        structural_files=list(document.get("structural_files", [])),
        differential_addresses=dict(document["differential_addresses"]),
        full_differentials=list(document["full_differentials"]),
    )


def call(
    command: list[str], timeout: int = 900, *, echo: bool = True
) -> subprocess.CompletedProcess[str]:
    if echo:
        print("+", subprocess.list2cmdline(command), flush=True)
    result = subprocess.run(
        command,
        cwd=ROOT,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        timeout=timeout,
    )
    if result.stdout:
        print(result.stdout, end="" if result.stdout.endswith("\n") else "\n")
    if result.stderr:
        print(
            result.stderr,
            end="" if result.stderr.endswith("\n") else "\n",
            file=sys.stderr,
        )
    if result.returncode:
        raise RuntimeError(f"command failed ({result.returncode})")
    return result


def call_captured(
    command: list[str], timeout: int = 900
) -> subprocess.CompletedProcess[str]:
    """Run a focused differential without interleaving its process output."""
    return subprocess.run(
        command,
        cwd=ROOT,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        timeout=timeout,
    )


def text(command: list[str]) -> str:
    return subprocess.run(
        command,
        cwd=ROOT,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        check=True,
    ).stdout


def changed_files(base: str | None, explicit: list[str]) -> list[str]:
    if explicit:
        values = set(explicit)
    else:
        commands = (
            [
                ["git", "diff", "--name-only", f"{base}...HEAD"],
                ["git", "diff", "--name-only", base],
            ]
            if base
            else [["git", "diff", "--name-only", "HEAD"]]
        )
        values = {
            line.strip()
            for command in commands
            for line in text(command).splitlines()
            if line.strip()
        }
        values.update(
            line.strip()
            for line in text(
                ["git", "ls-files", "--others", "--exclude-standard"]
            ).splitlines()
            if line.strip()
        )
    normalized = []
    for value in values:
        path = Path(value)
        try:
            normalized.append(path.resolve().relative_to(ROOT).as_posix())
        except ValueError as error:
            raise ValueError(
                f"changed path is outside the repository: {value}"
            ) from error
    return sorted(normalized)


def repository_code_files() -> list[Path]:
    files: list[Path] = []
    for directory_name in ("include", "src", "tests"):
        directory = ROOT / directory_name
        if not directory.is_dir():
            continue
        files.extend(
            path for path in directory.rglob("*")
            if path.is_file() and path.suffix.lower() in CODE_SUFFIXES
        )
    return sorted(files)


INCLUDE_PATTERN = re.compile(
    r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.MULTILINE
)


def resolve_include(owner: Path, token: str, known: set[Path]) -> Path | None:
    token_path = Path(token.replace("\\", "/"))
    candidates = [
        owner.parent / token_path,
        ROOT / "include" / token_path,
        ROOT / "src" / token_path,
        ROOT / "tests" / token_path,
        ROOT / token_path,
    ]
    for candidate in candidates:
        # Resolving every candidate hits the Windows filesystem several times
        # per include directive. Repository paths are already absolute and use
        # lexical parent traversal, so normalisation is sufficient here.
        candidate = Path(os.path.normpath(candidate))
        if candidate in known:
            return candidate
    return None


def affected_code_files(changed: list[str]) -> set[Path]:
    changed_paths = {
        (ROOT / relative).absolute()
        for relative in changed
        if (ROOT / relative).is_file()
        and (ROOT / relative).suffix.lower() in CODE_SUFFIXES
    }
    changed_headers = {
        path for path in changed_paths
        if path.suffix.lower() in HEADER_SUFFIXES
    }
    if not changed_headers:
        return changed_paths

    code_files = repository_code_files()
    known = {path.absolute() for path in code_files}
    reverse: dict[Path, set[Path]] = {}
    for path in code_files:
        source = path.read_text(encoding="utf-8", errors="replace")
        for token in INCLUDE_PATTERN.findall(source):
            dependency = resolve_include(path, token, known)
            if dependency is not None:
                reverse.setdefault(dependency, set()).add(path.absolute())

    affected = set(changed_paths)
    queue = [
        path for path in affected if path.suffix.lower() in HEADER_SUFFIXES
    ]
    while queue:
        dependency = queue.pop()
        for consumer in reverse.get(dependency, set()):
            if consumer in affected:
                continue
            affected.add(consumer)
            if consumer.suffix.lower() in HEADER_SUFFIXES:
                queue.append(consumer)
    return affected


def cmake_targets() -> tuple[set[str], set[str]]:
    cmake = (ROOT / "CMakeLists.txt").read_text(
        encoding="utf-8", errors="replace"
    )
    tests = set(re.findall(r"add_test\s*\(\s*NAME\s+([^\s\)]+)", cmake))
    targets = set(re.findall(r"add_executable\s*\(\s*([^\s\)]+)", cmake))
    return tests, targets


def suite_for_code(path: Path) -> str | None:
    stem = path.stem
    stem = SOURCE_SUITE_ALIASES.get(stem, stem)
    for suffix in ("_test", "_probe", "_fixture"):
        if stem.endswith(suffix):
            return stem[: -len(suffix)]
    return stem


def differential_vector_path(runner: Path) -> Path | None:
    source = runner.read_text(encoding="utf-8", errors="replace")
    match = re.search(
        r"DEFAULT_VECTORS\s*=\s*ROOT\s*/\s*['\"]tests['\"]\s*/"
        r"\s*['\"]vectors['\"]\s*/\s*['\"]([^'\"]+)['\"]",
        source,
    )
    if not match:
        return None
    vector = ROOT / "tests" / "vectors" / match.group(1)
    return vector if vector.is_file() else None


def add_suite(
    plan: Plan,
    suite: str,
    tests: set[str],
    targets: set[str],
    *,
    full_differential: bool = False,
) -> bool:
    found = False
    if suite in tests:
        plan.tests.append(suite)
        if f"{suite}_test" in targets:
            plan.build_targets.append(f"{suite}_test")
        found = True
    runner = ROOT / "tools" / f"run_{suite}_differential.py"
    if runner.is_file():
        plan.differentials.append(runner)
        if full_differential:
            plan.full_differentials.append(suite)
        vectors = differential_vector_path(runner)
        if vectors is not None:
            plan.relevant_files.append(
                vectors.relative_to(ROOT).as_posix()
            )
        probe_target = f"{suite}_probe"
        if probe_target not in targets:
            # Some older focused tests expose their differential snapshot with
            # a --probe flag instead of maintaining a separate probe binary.
            runner_source = runner.read_text(
                encoding="utf-8", errors="replace"
            )
            if "--probe" in runner_source and f"{suite}_test" in targets:
                probe_target = f"{suite}_test"
            else:
                probe_target = ""
        if probe_target:
            plan.probes.append(probe_target)
            plan.build_targets.append(probe_target)
        else:
            plan.uncovered.append(
                f"missing probe target for {runner.as_posix()}"
            )
        found = True
    return found


_SUITE_REFERENCE_TOKENS: dict[str, set[str]] | None = None


def behavior_symbols_by_source(
    files: list[str] | None = None,
) -> dict[str, set[str]]:
    """Map readable implementations, including prose-only names, to sources."""
    return _behavior_symbols_by_source(ROOT, tuple(files or ()))


@lru_cache(maxsize=8)
def _behavior_symbols_by_source(
    root: Path, files: tuple[str, ...]
) -> dict[str, set[str]]:
    ledger = root / "translations" / "implementations.tsv"
    symbols: dict[str, set[str]] = {}
    if ledger.is_file():
        with ledger.open(encoding="utf-8", newline="") as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                source = row.get("source", "").strip()
                implementation = row.get("implementation", "").strip()
                if not source or not implementation:
                    continue
                symbols.setdefault(source, set()).add(
                    implementation.rsplit("::", 1)[-1]
                )

    # Some verified recovery names have an assembly/prose ledger entry but no
    # public implementation-ledger row yet. Resolve those names by their unique
    # C++ definition so an edit still selects the exact native address rather
    # than falling back to the whole translation unit.
    prose_path = root / "reference" / "manifests" / "function-prose-names.tsv"
    if not prose_path.is_file():
        return symbols
    with prose_path.open(encoding="utf-8", newline="") as stream:
        prose_names = {
            row.get("name", "").strip()
            for row in csv.DictReader(stream, delimiter="\t")
            if row.get("name", "").strip()
        }
    known_names = {
        name for source_symbols in symbols.values() for name in source_symbols
    }
    missing = prose_names - known_names
    if not missing:
        return symbols

    definitions: dict[str, set[str]] = {}
    token_pattern = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
    if files:
        source_paths = [root / relative for relative in files]
    else:
        source_paths = sorted((root / "src").rglob("*"))
    for path in source_paths:
        if (
            not path.is_file()
            or path.suffix.lower() not in {".c", ".cc", ".cpp", ".cxx"}
        ):
            continue
        source = path.read_text(encoding="utf-8", errors="replace")
        candidates = missing & set(token_pattern.findall(source))
        if not candidates:
            continue
        relative = path.relative_to(root).as_posix()
        for name in implementation_line_ranges(source, candidates):
            definitions.setdefault(name, set()).add(relative)
    for name, sources in definitions.items():
        if len(sources) == 1:
            symbols.setdefault(next(iter(sources)), set()).add(name)
    return symbols


@dataclass(frozen=True)
class DiffHunk:
    old_start: int
    old_count: int
    new_start: int
    new_count: int
    changed_lines: tuple[str, ...] = ()


def mask_cpp_non_code(source: str) -> str:
    """Blank comments and literals while preserving offsets and newlines."""
    masked = list(source)

    def blank(start: int, end: int) -> None:
        for index in range(start, end):
            if masked[index] not in "\r\n":
                masked[index] = " "

    index = 0
    while index < len(source):
        raw_prefix = next(
            (
                prefix
                for prefix in ("u8R\"", "uR\"", "UR\"", "LR\"", "R\"")
                if source.startswith(prefix, index)
            ),
            None,
        )
        if raw_prefix is not None:
            delimiter_start = index + len(raw_prefix)
            delimiter_end = source.find("(", delimiter_start)
            if delimiter_end < 0:
                break
            terminator = ")" + source[delimiter_start:delimiter_end] + "\""
            end = source.find(terminator, delimiter_end + 1)
            end = len(source) if end < 0 else end + len(terminator)
            blank(index, end)
            index = end
            continue
        if source.startswith("//", index):
            end = source.find("\n", index + 2)
            if end < 0:
                end = len(source)
            blank(index, end)
            index = end
            continue
        if source.startswith("/*", index):
            end = source.find("*/", index + 2)
            end = len(source) if end < 0 else end + 2
            blank(index, end)
            index = end
            continue
        if source[index] in "'\"":
            quote = source[index]
            end = index + 1
            while end < len(source):
                if source[end] == "\\":
                    end += 2
                    continue
                if source[end] == quote:
                    end += 1
                    break
                end += 1
            blank(index, end)
            index = end
            continue
        index += 1
    return "".join(masked)


_FUNCTION_LIKE_KEYWORDS = {
    "if", "for", "while", "switch", "catch", "return", "sizeof",
    "alignof", "decltype", "noexcept", "static_assert", "do", "else",
    "try", "throw",
}
_CALLABLE_NAME = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
_POST_PARAMETER_KEYWORDS = {
    "const",
    "final",
    "noexcept",
    "override",
    "requires",
    "try",
    "volatile",
}


def function_body_after_parameters(source: str, close_paren: int) -> int:
    """Return the opening brace of a definition, excluding calls in expressions."""
    cursor = close_paren + 1
    while cursor < len(source) and source[cursor].isspace():
        cursor += 1
    if cursor >= len(source):
        return -1
    if source[cursor] == "{":
        return cursor
    if source.startswith("[[", cursor):
        pass
    elif source.startswith("->", cursor) or source[cursor] in ":&":
        pass
    else:
        token = re.match(r"[A-Za-z_][A-Za-z0-9_]*", source[cursor:])
        if token is None or token.group(0) not in _POST_PARAMETER_KEYWORDS:
            return -1
    while cursor < len(source) and source[cursor] not in "{;":
        cursor += 1
    return cursor if cursor < len(source) and source[cursor] == "{" else -1


def matching_delimiter(source: str, start: int, opening: str, closing: str) -> int:
    depth = 0
    for index in range(start, len(source)):
        character = source[index]
        if character == opening:
            depth += 1
        elif character == closing:
            depth -= 1
            if depth == 0:
                return index
    return -1


def implementation_line_ranges(
    source: str, names: set[str]
) -> dict[str, list[tuple[int, int]]]:
    """Return the line range of each named function body in one source file."""
    if not names:
        return {}
    masked = mask_cpp_non_code(source)
    pattern = re.compile(
        r"\b(" + "|".join(
            re.escape(name) for name in sorted(names, key=len, reverse=True)
        ) + r")\b"
    )
    ranges: dict[str, list[tuple[int, int]]] = {}
    for match in pattern.finditer(masked):
        open_paren = match.end()
        while open_paren < len(masked) and masked[open_paren].isspace():
            open_paren += 1
        if open_paren >= len(masked) or masked[open_paren] != "(":
            continue
        close_paren = matching_delimiter(masked, open_paren, "(", ")")
        if close_paren < 0:
            continue
        cursor = function_body_after_parameters(masked, close_paren)
        if cursor < 0:
            continue
        close_brace = matching_delimiter(masked, cursor, "{", "}")
        if close_brace < 0:
            continue
        start_line = masked.count("\n", 0, match.start()) + 1
        end_line = masked.count("\n", 0, close_brace) + 1
        ranges.setdefault(match.group(1), []).append((start_line, end_line))
    return ranges


def possible_function_names(source: str) -> set[str]:
    # Identifiers that could head a definition in this source file.
    masked = mask_cpp_non_code(source)
    return {
        match.group(1)
        for match in _CALLABLE_NAME.finditer(masked)
    } - _FUNCTION_LIKE_KEYWORDS


def git_text(arguments: list[str]) -> str | None:
    result = subprocess.run(
        ["git", *arguments],
        cwd=ROOT,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
    )
    return result.stdout if result.returncode == 0 else None


def git_diff_hunks(relative: str) -> list[DiffHunk]:
    diff = git_text(
        [
            "diff",
            "--unified=0",
            "--no-ext-diff",
            "--no-renames",
            "HEAD",
            "--",
            relative,
        ]
    )
    if not diff:
        return []
    pattern = re.compile(
        r"^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@",
        re.MULTILINE,
    )
    matches = list(pattern.finditer(diff))
    hunks: list[DiffHunk] = []
    for index, match in enumerate(matches):
        end = matches[index + 1].start() if index + 1 < len(matches) else len(diff)
        changed_lines = tuple(
            line[1:]
            for line in diff[match.end():end].splitlines()
            if (
                len(line) > 1
                and line[0] in "+-"
                and not line.startswith(("+++", "---"))
            )
        )
        hunks.append(
            DiffHunk(
                old_start=int(match.group(1)),
                old_count=int(match.group(2) or 1),
                new_start=int(match.group(3)),
                new_count=int(match.group(4) or 1),
                changed_lines=changed_lines,
            )
        )
    return hunks


def symbols_for_lines(
    ranges: dict[str, list[tuple[int, int]]],
    start: int,
    count: int,
) -> set[str]:
    if count <= 0:
        return set()
    end = start + count - 1
    return {
        symbol
        for symbol, symbol_ranges in ranges.items()
        if any(
            symbol_start <= end and start <= symbol_end
            for symbol_start, symbol_end in symbol_ranges
        )
    }


def exact_changed_symbols(
    files: list[str],
) -> tuple[dict[str, set[str]], set[str]]:
    """Resolve Git hunks to implementation bodies, with structural fallback."""
    symbols_by_source = behavior_symbols_by_source(files)
    exact: dict[str, set[str]] = {}
    structural: set[str] = set()
    for relative in files:
        path = ROOT / relative
        suffix = path.suffix.lower()
        if (
            suffix not in CODE_SUFFIXES
            or not path.is_file()
        ):
            continue
        symbols = symbols_by_source.get(relative, set())
        hunks = git_diff_hunks(relative)
        if not symbols or not hunks:
            structural.add(relative)
            continue
        current_source = path.read_text(encoding="utf-8", errors="replace")
        base_source = git_text(["show", f"HEAD:{relative}"]) or ""
        current_ranges = implementation_line_ranges(
            current_source, symbols | possible_function_names(current_source)
        )
        base_ranges = implementation_line_ranges(
            base_source, symbols | possible_function_names(base_source)
        )
        touched: set[str] = set()
        covered = True
        for hunk in hunks:
            hunk_touched = set()
            hunk_touched.update(
                symbols_for_lines(
                    current_ranges, hunk.new_start, hunk.new_count
                )
            )
            hunk_touched.update(
                symbols_for_lines(base_ranges, hunk.old_start, hunk.old_count)
            )
            if hunk_touched:
                touched.update(hunk_touched)
            elif hunk.changed_lines and all(
                not line.strip() or line.lstrip().startswith("#include")
                for line in hunk.changed_lines
            ):
                # Includes accompany their body edits. A changed body hunk
                # identifies the only functions that can use the new include.
                # Do not widen that evidence to every function in the file.
                # A standalone include edit has no such owner and therefore
                # falls through to the safer structural fallback below.
                pass
            else:
                covered = False
                break
        if covered and touched:
            exact[relative] = touched
        else:
            structural.add(relative)
    return exact, structural


def translated_addresses_by_source() -> dict[str, set[str]]:
    """Read native provenance for the source files selected by behaviour."""
    ledger = ROOT / "reference" / "manifests" / "translation-ledger.tsv"
    if not ledger.is_file():
        return {}
    addresses: dict[str, set[str]] = {}
    with ledger.open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            source = row.get("source", "").strip()
            address = row.get("address", "").strip().lower()
            if source and address:
                addresses.setdefault(source, set()).add(address)
    return addresses


def translated_addresses_by_behaviour() -> dict[str, set[str]]:
    """Map readable implementation names to their native entry addresses.

    The two provenance tables deliberately carry the same behaviour sentence.
    Using that sentence as the join key lets a function-level diff select only
    its own native vectors instead of every vector owned by the source file.
    Missing joins fall back to the source-level mapping below.
    """
    implementations = ROOT / "translations" / "implementations.tsv"
    ledger = ROOT / "reference" / "manifests" / "translation-ledger.tsv"
    if not ledger.is_file():
        return {}

    addresses_by_behaviour: dict[str, set[str]] = {}
    with ledger.open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            address = row.get("address", "").strip().lower()
            behaviour = row.get("behaviour", "").strip()
            if address and behaviour:
                addresses_by_behaviour.setdefault(behaviour, set()).add(
                    address
                )

    addresses_by_symbol: dict[str, set[str]] = {}
    if implementations.is_file():
        with implementations.open(encoding="utf-8", newline="") as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                implementation = row.get("implementation", "").strip()
                behaviour = row.get("behaviour", "").strip()
                symbol = implementation.rsplit("::", 1)[-1]
                if symbol and behaviour in addresses_by_behaviour:
                    addresses_by_symbol.setdefault(symbol, set()).update(
                        addresses_by_behaviour[behaviour]
                    )

    prose = ROOT / "reference" / "manifests" / "function-prose-names.tsv"
    if prose.is_file():
        with prose.open(encoding="utf-8", newline="") as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                symbol = row.get("name", "").strip()
                address = row.get("address", "").strip().lower()
                if symbol and address:
                    addresses_by_symbol.setdefault(symbol, set()).add(address)
    return addresses_by_symbol


_RUNNER_ADDRESSES: dict[Path, set[str]] = {}


def canonical_address(value: str) -> str:
    text = value.strip().lower()
    try:
        return f"0x{int(text, 16):08x}"
    except ValueError:
        return text


def runner_supported_addresses(runner: Path) -> set[str]:
    """Return vectors addressable through a runner's precise selector."""
    if runner in _RUNNER_ADDRESSES:
        return _RUNNER_ADDRESSES[runner]
    source = runner.read_text(encoding="utf-8", errors="replace")
    if "--address" not in source:
        _RUNNER_ADDRESSES[runner] = set()
        return set()
    vector = differential_vector_path(runner)
    if vector is None:
        _RUNNER_ADDRESSES[runner] = set()
        return set()
    with vector.open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        address_field = next(
            (
                field for field in ("address", "operation")
                if reader.fieldnames and field in reader.fieldnames
            ),
            None,
        )
        if address_field is None:
            _RUNNER_ADDRESSES[runner] = set()
            return set()
        addresses = {
            canonical_address(row[address_field])
            for row in reader
            if row.get(address_field, "").strip()
        }
    _RUNNER_ADDRESSES[runner] = addresses
    return addresses


def source_token_closure(path: Path, known: set[Path]) -> set[Path]:
    """Return a test source file and repository headers it includes."""
    seen: set[Path] = set()
    pending = [path.absolute()]
    while pending:
        current = pending.pop()
        if current in seen or current not in known:
            continue
        seen.add(current)
        source = current.read_text(encoding="utf-8", errors="replace")
        for token in INCLUDE_PATTERN.findall(source):
            dependency = resolve_include(current, token, known)
            if dependency is not None:
                pending.append(dependency.absolute())
    return seen


def support_file_belongs_to_suite(path: Path, suite: str) -> bool:
    """Exclude generic mega-fixtures from unrelated suite token indexes.

    Many focused tests include ``small_forwarder_variants_fixture.hpp`` only
    to reuse ``run`` and one vector parser. Indexing the whole fixture for
    every consumer makes each symbol appear to affect every such test. A
    support fixture is a direct reference only for the suite named by its
    filename prefix; the owning differential still covers the generic
    forwarder itself.
    """
    if path.parent != ROOT / "tests" / "support":
        return True
    return path.stem.startswith(f"{suite}_")


def suite_reference_tokens() -> dict[str, set[str]]:
    """Index identifiers referenced by each focused C++ test and probe."""
    global _SUITE_REFERENCE_TOKENS
    if _SUITE_REFERENCE_TOKENS is not None:
        return _SUITE_REFERENCE_TOKENS

    # The index describes test sources and runner names, not the verifier
    # implementation. Bump SUITE_INDEX_SCHEMA when index construction changes
    # so unrelated verifier edits do not rebuild this multi-megabyte index.
    index_schema = f"schema:{SUITE_INDEX_SCHEMA}\0"
    index_key = hashlib.sha256(index_schema.encode()).hexdigest()
    tests_directory = ROOT / "tests"
    for current_root, directories, file_names in os.walk(tests_directory):
        directories.sort()
        for file_name in sorted(file_names):
            path = Path(current_root) / file_name
            try:
                status = path.stat()
            except OSError:
                continue
            relative = path.relative_to(ROOT).as_posix()
            index_key = hashlib.sha256(
                (
                    index_key
                    + f"\0{relative}:{status.st_size}:{status.st_mtime_ns}"
                ).encode()
            ).hexdigest()
    index_key = hashlib.sha256(
        (
            index_key
            + "\0cmake:"
            + file_sha256(ROOT / "CMakeLists.txt")
            + "\0runners:"
            + ",".join(
                sorted(
                    path.name
                    for path in (ROOT / "tools").glob(
                        "run_*_differential.py"
                    )
                )
            )
        ).encode()
    ).hexdigest()
    index_path = (
        ACCEPTANCE_BUILD
        / ".affected-index"
        / "suite-reference-tokens.json"
    )
    if index_path.is_file():
        try:
            cached_index = json.loads(index_path.read_text(encoding="utf-8"))
            if (
                cached_index.get("schema") == SUITE_INDEX_SCHEMA
                and cached_index.get("key") == index_key
            ):
                _SUITE_REFERENCE_TOKENS = {
                    suite: set(tokens)
                    for suite, tokens in cached_index["suites"].items()
                }
                return _SUITE_REFERENCE_TOKENS
        except (OSError, KeyError, TypeError, json.JSONDecodeError):
            pass

    tests, _ = cmake_targets()
    differential_suites = {
        path.stem.removeprefix("run_").removesuffix("_differential")
        for path in (ROOT / "tools").glob("run_*_differential.py")
    }
    code_files = repository_code_files()
    known = {path.absolute() for path in code_files}
    token_pattern = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
    index: dict[str, set[str]] = {}
    for suite in sorted(tests | differential_suites):
        roots = [
            path
            for path in (
                ROOT / "tests" / f"{suite}_test.cpp",
                ROOT / "tests" / "support" / f"{suite}_probe.cpp",
            )
            if path.is_file()
        ]
        closure: set[Path] = set()
        for root in roots:
            closure.update(source_token_closure(root, known))
        tokens: set[str] = set()
        for path in closure:
            # Production headers contain declarations for many unrelated
            # implementations. Including their identifiers would make every
            # test that includes a public header appear to cover every
            # function declared by it. The executable test code and its local
            # support fixtures are the actual references we can map safely.
            if (
                not path.is_relative_to(ROOT / "tests")
                or not support_file_belongs_to_suite(path, suite)
            ):
                continue
            tokens.update(
                token_pattern.findall(
                    path.read_text(encoding="utf-8", errors="replace")
                )
            )
        index[suite] = tokens
    _SUITE_REFERENCE_TOKENS = index
    try:
        index_path.parent.mkdir(parents=True, exist_ok=True)
        index_path.write_text(
            json.dumps(
                {
                    "schema": SUITE_INDEX_SCHEMA,
                    "key": index_key,
                    "suites": {
                        suite: sorted(tokens)
                        for suite, tokens in index.items()
                    },
                }
            )
            + "\n",
            encoding="utf-8",
        )
    except OSError:
        pass
    return index


def suites_referencing_symbols(symbols: set[str]) -> list[str]:
    if not symbols:
        return []
    return sorted(
        suite
        for suite, tokens in suite_reference_tokens().items()
        if symbols & tokens
    )


def make_plan(files: list[str]) -> Plan:
    plan = Plan(changed=files)
    tests, targets = cmake_targets()
    affected = affected_code_files(files)
    exact_symbols, structural_files = exact_changed_symbols(files)
    affected_relatives = {
        path.relative_to(ROOT).as_posix() for path in affected
    }

    for relative in files:
        path = Path(relative)
        suffix = path.suffix.lower()
        if relative in affected_relatives:
            continue
        if relative.startswith("tests/vectors/") and suffix in {
            ".tsv", ".csv", ".json"
        }:
            add_suite(
                plan,
                path.stem,
                tests,
                targets,
                full_differential=True,
            )
            plan.relevant_files.append(relative)
            continue
        if relative.startswith("tests/") and suffix == ".py":
            suite = suite_for_code(path)
            if suite is not None:
                add_suite(plan, suite, tests, targets)
            plan.non_product.append(relative)
            continue
        runner_match = re.fullmatch(
            r"tools/run_(.+)_differential\.py", relative
        )
        if runner_match:
            add_suite(
                plan,
                runner_match.group(1),
                tests,
                targets,
                full_differential=True,
            )
            plan.relevant_files.append(relative)
            continue
        native_match = re.fullmatch(r"tools/(.+)_native\.js", relative)
        if native_match:
            add_suite(
                plan,
                native_match.group(1),
                tests,
                targets,
                full_differential=True,
            )
            plan.relevant_files.append(relative)
            continue
        if suffix in CODE_SUFFIXES:
            plan.uncovered.append(relative)
        else:
            plan.non_product.append(relative)

    waiting_for_symbol_mapping: list[Path] = []
    for path in affected:
        relative = path.relative_to(ROOT).as_posix()
        suite = suite_for_code(path)
        suite_added = suite is not None and add_suite(
            plan,
            suite,
            tests,
            targets,
        )
        if (
            relative in exact_symbols
            or relative in structural_files
            or not suite_added
        ):
            waiting_for_symbol_mapping.append(path)
        plan.relevant_files.append(relative)

    if waiting_for_symbol_mapping:
        mapped_files = [
            path.relative_to(ROOT).as_posix() for path in affected
        ]
        symbols_by_source = behavior_symbols_by_source(mapped_files)
        addresses_by_source = translated_addresses_by_source()
        addresses_by_symbol = translated_addresses_by_behaviour()
        mapped_any = False
        for path in waiting_for_symbol_mapping:
            relative = path.relative_to(ROOT).as_posix()
            suite = suite_for_code(path)
            selected_symbols = exact_symbols.get(relative)
            if selected_symbols is None:
                selected_symbols = symbols_by_source.get(relative, set())
            suites = suites_referencing_symbols(selected_symbols)
            related_suites = set(suites)
            if suite is not None and suite in plan.tests:
                related_suites.add(suite)
            for suite in sorted(related_suites):
                mapped_any = add_suite(plan, suite, tests, targets) or mapped_any
                if suite in plan.full_differentials:
                    continue
                runner = (
                    ROOT / "tools" / f"run_{suite}_differential.py"
                )
                if not runner.is_file():
                    continue
                precise_addresses: set[str] = set()
                if relative in exact_symbols:
                    for symbol in exact_symbols[relative]:
                        precise_addresses.update(
                            addresses_by_symbol.get(symbol, set())
                        )
                source_addresses = addresses_by_source.get(relative, set())
                addresses = (
                    (precise_addresses or source_addresses)
                    & runner_supported_addresses(runner)
                )
                if addresses:
                    plan.differential_addresses.setdefault(
                        suite, set()
                    ).update(addresses)
                else:
                    plan.full_differentials.append(suite)
            if suites:
                plan.symbol_mapped[relative] = suites
            elif (
                relative.startswith(("src/", "include/", "tests/"))
                and (suite is None or suite not in plan.tests)
            ):
                plan.uncovered.append(relative)
        plan.uncovered = [
            relative
            for relative in plan.uncovered
            if (
                not relative.startswith('tests/')
                or suite_for_code(Path(relative)) not in plan.tests
            )
        ]
        if mapped_any:
            plan.relevant_files.append("translations/implementations.tsv")
            plan.relevant_files.append(
                "reference/manifests/translation-ledger.tsv"
            )

    plan.tests = sorted(set(plan.tests))
    plan.probes = sorted(set(plan.probes))
    plan.differentials = sorted(set(plan.differentials))
    plan.build_targets = sorted(set(plan.build_targets))
    plan.relevant_files = sorted(set(plan.relevant_files))
    plan.uncovered = sorted(set(plan.uncovered))
    plan.non_product = sorted(set(plan.non_product))
    plan.symbol_mapped = {
        relative: suites
        for relative, suites in sorted(plan.symbol_mapped.items())
    }
    plan.changed_symbols = {
        relative: sorted(symbols)
        for relative, symbols in sorted(exact_symbols.items())
    }
    plan.structural_files = sorted(structural_files)
    plan.differential_addresses = {
        suite: sorted(addresses)
        for suite, addresses in sorted(
            plan.differential_addresses.items()
        )
    }
    plan.full_differentials = sorted(set(plan.full_differentials))
    return plan


def ctest_total(build: Path) -> int | None:
    try:
        result = text(["ctest", "--test-dir", str(build), "-N"])
    except (OSError, subprocess.CalledProcessError):
        return None
    match = re.search(r"Total Tests:\s*(\d+)", result)
    return int(match.group(1)) if match else None


def check_scripts(files: list[str]) -> None:
    powershell_files = [
        path for path in files if path.lower().endswith(".ps1")
    ]
    if powershell_files:
        quoted = ",".join(repr(path) for path in powershell_files)
        command = (
            f"$paths=@({quoted});foreach($p in $paths){{"
            "$t=$null;$e=$null;"
            "[void][System.Management.Automation.Language.Parser]::ParseFile("
            "(Resolve-Path -LiteralPath $p),[ref]$t,[ref]$e);"
            "if($e.Count){exit 1}}"
        )
        call(
            [
                "powershell",
                "-NoProfile",
                "-NonInteractive",
                "-Command",
                command,
            ],
            60,
        )

    for relative in files:
        if not relative.lower().endswith(".py"):
            continue
        source = (ROOT / relative).read_text(
            encoding="utf-8", errors="strict"
        )
        compile(source, relative, "exec")


def file_sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def git_head() -> str:
    return text(['git', 'rev-parse', 'HEAD']).strip()


def file_receipt_sources(changed: list[str]) -> list[str]:
    suffixes = {'.c', '.cc', '.cpp', '.cxx'}
    return [
        relative for relative in changed
        if relative.startswith('src/')
        and (ROOT / relative).suffix.lower() in suffixes
        and (ROOT / relative).is_file()
    ]


def file_receipt_neutral(relative: str) -> bool:
    if relative.startswith('verification/') or relative.startswith('docs/'):
        return True
    if not relative.startswith('tools/'):
        return False
    return (
        re.fullmatch(r'tools/run_.+_differential\.py', relative) is None
        and re.fullmatch(r'tools/.+_native\.js', relative) is None
    )


def file_receipt_eligible(
    changed: list[str], requested_profile: str, no_cache: bool
) -> bool:
    sources = file_receipt_sources(changed)
    if no_cache or requested_profile != 'auto' or len(sources) <= 1:
        return False
    source_set = set(sources)
    return all(
        relative in source_set or file_receipt_neutral(relative)
        for relative in changed
    )


def file_receipt_key(
    relative: str, build: Path, native_executable: Path
) -> str:
    digest = hashlib.sha256()
    digest.update(f'receipt-schema:{FILE_RECEIPT_SCHEMA}\0'.encode())
    digest.update(f'source:{relative}\0'.encode())
    source = ROOT / relative
    if source.is_file():
        digest.update(file_sha256(source).encode('ascii'))
    else:
        digest.update(b'<deleted>')
    digest.update(b'\0')
    digest.update(b'verifier:' + file_sha256(Path(__file__)).encode() + b'\0')
    digest.update(f'python:{sys.version}\0'.encode())
    digest.update(f'platform:{sys.platform}\0'.encode())
    for path in (build / 'CMakeCache.txt', native_executable):
        digest.update(str(path).encode('utf-8') + b'\0')
        if path.is_file():
            digest.update(file_sha256(path).encode('ascii'))
        else:
            digest.update(b'<missing>')
        digest.update(b'\0')
    return digest.hexdigest()


def file_receipt_path(relative: str, build: Path, key: str) -> Path:
    return build / '.affected-file-receipts' / f'{key}.json'


def file_receipt_hit(
    relative: str,
    build: Path,
    native_executable: Path,
) -> dict[str, object] | None:
    key = file_receipt_key(relative, build, native_executable)
    path = file_receipt_path(relative, build, key)
    if not path.is_file():
        return None
    try:
        receipt = json.loads(path.read_text(encoding='utf-8'))
        if (
            receipt.get('receiptSchema') != FILE_RECEIPT_SCHEMA
            or receipt.get('key') != key
            or receipt.get('source') != relative
        ):
            return None
        plan = plan_from_document(receipt['plan'])
        summary = receipt['summary']
        evidence = receipt.get('differentialEvidence', [])
    except (OSError, KeyError, TypeError, ValueError, json.JSONDecodeError):
        return None
    if plan.changed != [relative] or plan.uncovered:
        return None
    if not isinstance(summary, dict) or summary.get('pass') is not True:
        return None
    if not isinstance(evidence, list):
        return None
    artifact_hashes = receipt.get('artifactHashes')
    input_hashes = receipt.get('inputHashes')
    if not isinstance(artifact_hashes, dict) or not isinstance(
        input_hashes, dict
    ):
        return None
    for artifact in artifact_paths(plan, build, False):
        if not artifact.is_file():
            return None
        artifact_key = artifact.resolve().as_posix()
        if artifact_hashes.get(artifact_key) != file_sha256(artifact):
            return None
    for input_path, expected_hash in input_hashes.items():
        path = ROOT / str(input_path)
        actual_hash = file_sha256(path) if path.is_file() else '<missing>'
        if expected_hash != actual_hash:
            return None
    for relative_evidence in evidence:
        if not (ROOT / str(relative_evidence)).is_file():
            return None
    return receipt


def write_file_receipts(
    files: list[str],
    build: Path,
    native_executable: Path,
    head: str,
    plan: Plan,
    summary: dict[str, object],
    differential_evidence: list[str],
) -> None:
    for relative in files:
        key = file_receipt_key(relative, build, native_executable)
        path = file_receipt_path(relative, build, key)
        path.parent.mkdir(parents=True, exist_ok=True)
        per_file_plan = Plan(
            changed=[relative],
            tests=plan.tests,
            probes=plan.probes,
            differentials=plan.differentials,
            build_targets=plan.build_targets,
            relevant_files=plan.relevant_files,
            uncovered=plan.uncovered,
            non_product=plan.non_product,
            symbol_mapped=plan.symbol_mapped,
            changed_symbols={
                source: symbols
                for source, symbols in plan.changed_symbols.items()
                if source == relative
            },
            structural_files=[
                source for source in plan.structural_files
                if source == relative
            ],
            differential_addresses=plan.differential_addresses,
            full_differentials=plan.full_differentials,
        )
        artifact_hashes = {
            path.resolve().as_posix(): file_sha256(path)
            for path in artifact_paths(per_file_plan, build, False)
            if path.is_file()
        }
        input_paths = set(per_file_plan.relevant_files)
        input_paths.add('CMakeLists.txt')
        input_paths.update(
            path.relative_to(ROOT).as_posix()
            for path in per_file_plan.differentials
            if path.is_relative_to(ROOT)
        )
        input_hashes = {
            relative: (
                file_sha256(ROOT / relative)
                if (ROOT / relative).is_file()
                else '<missing>'
            )
            for relative in sorted(input_paths)
        }
        receipt = {
            'receiptSchema': FILE_RECEIPT_SCHEMA,
            'key': key,
            'source': relative,
            'head': head,
            'plan': plan_to_document(per_file_plan),
            'summary': summary,
            'differentialEvidence': differential_evidence,
            'artifactHashes': artifact_hashes,
            'inputHashes': input_hashes,
        }
        path.write_text(
            json.dumps(receipt, indent=2) + '\n', encoding='utf-8'
        )


def verification_key(
    plan: Plan,
    build: Path,
    native_executable: Path,
    include_product: bool,
    profile: str,
) -> str:
    digest = hashlib.sha256()
    digest.update(f"cache-schema:{CACHE_SCHEMA}\0".encode())
    digest.update(b"verifier:" + file_sha256(Path(__file__)).encode() + b"\0")
    digest.update(f"python:{sys.version}\0".encode())
    digest.update(f"platform:{sys.platform}\0".encode())
    digest.update(f"include-product:{include_product}\0".encode())
    digest.update(f"verification-profile:{profile}\0".encode())
    for selection_name, selection in (
        ("tests", plan.tests),
        ("probes", plan.probes),
        (
            "differentials",
            sorted(
                path.relative_to(ROOT).as_posix()
                for path in plan.differentials
            ),
        ),
        ("build-targets", plan.build_targets),
    ):
        digest.update(f"selection:{selection_name}\0".encode())
        for value in selection:
            digest.update(str(value).encode("utf-8") + b"\0")
    relevant = set(plan.changed + plan.relevant_files)
    relevant.add("CMakeLists.txt")
    relevant.add("tools/verify_affected.py")
    for relative in sorted(relevant):
        path = ROOT / relative
        digest.update(relative.encode("utf-8") + b"\0")
        if path.is_file():
            digest.update(file_sha256(path).encode("ascii"))
        else:
            digest.update(b"<deleted>")
        digest.update(b"\0")
    cache_file = build / "CMakeCache.txt"
    if cache_file.is_file():
        digest.update(
            b"CMakeCache\0" + file_sha256(cache_file).encode("ascii")
        )
    if native_executable.is_file():
        digest.update(
            b"native-executable\0"
            + file_sha256(native_executable).encode("ascii")
        )
    return digest.hexdigest()


def artifact_paths(
    plan: Plan, build: Path, include_product: bool
) -> list[Path]:
    output = release_directory(build)
    artifacts = [
        output / f"{target}.exe" for target in plan.build_targets
    ]
    if include_product:
        artifacts.append(output / "caocao_readable_remake.exe")
        # The small launcher delegates the recovered implementation to this
        # host DLL. Hashing only the launcher would allow stale product code
        # to reuse a successful receipt.
        artifacts.append(output / "caocao_readable_host.dll")
    return artifacts


def cache_hit(
    cache_path: Path, key: str, artifacts: list[Path]
) -> dict[str, object] | None:
    if not cache_path.is_file():
        return None
    try:
        cached = json.loads(cache_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None
    if cached.get("cacheSchema") != CACHE_SCHEMA or cached.get("key") != key:
        return None
    recorded_artifacts = cached.get("artifacts", {})
    if not isinstance(recorded_artifacts, dict):
        return None
    for artifact in artifacts:
        relative = artifact.relative_to(ROOT).as_posix()
        expected = recorded_artifacts.get(relative)
        if not artifact.is_file() or expected != file_sha256(artifact):
            return None
    for evidence in cached.get("differentialEvidence", []):
        if not (ROOT / str(evidence)).is_file():
            return None
    summary = cached.get("summary")
    return summary if isinstance(summary, dict) else None


def build_generator(build: Path) -> str:
    cache_file = build / "CMakeCache.txt"
    if not cache_file.is_file():
        return ""
    match = re.search(
        r"^CMAKE_GENERATOR:INTERNAL=(.+)$",
        cache_file.read_text(encoding="utf-8", errors="replace"),
        re.MULTILINE,
    )
    return match.group(1).strip() if match else ""


def is_multi_config(build: Path) -> bool:
    generator = build_generator(build)
    return generator.startswith(("Visual Studio", "Xcode")) or "Multi-Config" in generator


def release_directory(build: Path) -> Path:
    return build / "Release" if is_multi_config(build) else build


def find_msbuild() -> Path | None:
    if os.name != "nt":
        return None
    vswhere = Path(
        r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
    )
    if not vswhere.is_file():
        return None
    result = subprocess.run(
        [
            str(vswhere),
            "-latest",
            "-products",
            "*",
            "-requires",
            "Microsoft.Component.MSBuild",
            "-find",
            r"MSBuild\**\Bin\MSBuild.exe",
        ],
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        check=False,
    )
    lines = [
        line.strip() for line in result.stdout.splitlines() if line.strip()
    ]
    return Path(lines[0]) if result.returncode == 0 and lines else None


_MSVC_ENVIRONMENT_READY = False
_MSVC_ENVIRONMENT_NAMES = {
    "PATH",
    "INCLUDE",
    "LIB",
    "LIBPATH",
    "VCINSTALLDIR",
    "VCToolsInstallDir",
    "VCToolsVersion",
    "WindowsSdkDir",
    "WindowsSDKVersion",
    "UCRTVersion",
    "UniversalCRTSdkDir",
    "VSINSTALLDIR",
    "Platform",
}


def cached_msvc_environment(build: Path, vcvars: Path) -> dict[str, str] | None:
    cache_path = build / ".msvc-x86-environment.json"
    if not cache_path.is_file():
        return None
    try:
        document = json.loads(cache_path.read_text(encoding="utf-8"))
        stat = vcvars.stat()
        if (
            document.get("vcvars") != str(vcvars)
            or document.get("mtimeNs") != stat.st_mtime_ns
            or document.get("size") != stat.st_size
        ):
            return None
        environment = document.get("environment")
        if not isinstance(environment, dict) or not all(
            isinstance(name, str) and isinstance(value, str)
            for name, value in environment.items()
        ):
            return None
        return environment
    except (OSError, ValueError, json.JSONDecodeError):
        return None


def store_msvc_environment(
    build: Path, vcvars: Path, environment: dict[str, str]
) -> None:
    names = _MSVC_ENVIRONMENT_NAMES
    selected = {
        name: value
        for name, value in environment.items()
        if name in names or name.startswith("VSCMD_ARG_")
    }
    stat = vcvars.stat()
    payload = {
        "vcvars": str(vcvars),
        "mtimeNs": stat.st_mtime_ns,
        "size": stat.st_size,
        "environment": selected,
    }
    cache_path = build / ".msvc-x86-environment.json"
    cache_path.parent.mkdir(parents=True, exist_ok=True)
    temporary = cache_path.with_suffix(".tmp")
    temporary.write_text(json.dumps(payload) + "\n", encoding="utf-8")
    temporary.replace(cache_path)


def prepare_msvc_environment(build: Path) -> None:
    """Import the x86 MSVC toolchain environment for a Ninja build."""
    global _MSVC_ENVIRONMENT_READY
    if _MSVC_ENVIRONMENT_READY or build_generator(build).startswith("Visual Studio"):
        return
    vswhere = Path(
        r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
    )
    if not vswhere.is_file():
        return
    result = subprocess.run(
        [str(vswhere), "-latest", "-products", "*", "-property", "installationPath"],
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        check=False,
    )
    install = result.stdout.strip().splitlines()
    if result.returncode or not install:
        return
    vcvars = Path(install[0]) / "VC" / "Auxiliary" / "Build" / "vcvarsall.bat"
    if not vcvars.is_file():
        return
    cached = cached_msvc_environment(build, vcvars)
    if cached is not None:
        os.environ.update(cached)
        _MSVC_ENVIRONMENT_READY = True
        return
    command = f'call "{vcvars}" x86 >nul && set'
    environment = subprocess.run(
        command,
        shell=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        capture_output=True,
        check=False,
    )
    if environment.returncode:
        raise RuntimeError("failed to initialise the x86 MSVC environment")
    imported: dict[str, str] = {}
    for line in environment.stdout.splitlines():
        if "=" not in line:
            continue
        name, value = line.split("=", 1)
        os.environ[name] = value
        imported[name] = value
    try:
        store_msvc_environment(build, vcvars, imported)
    except OSError:
        pass
    _MSVC_ENVIRONMENT_READY = True


def ninja_build_has_work(build: Path, targets: list[str]) -> bool:
    """Ask Ninja whether the selected targets are already up to date."""
    command = ["cmake", "--build", str(build)]
    if is_multi_config(build):
        command.extend(["--config", "Release"])
    command.extend(["--target", *targets, "--", "-n"])
    result = call_captured(command, 60)
    if result.returncode:
        return True
    output = result.stdout + result.stderr
    return "no work to do" not in output.lower()


def build_affected(
    build: Path, targets: list[str], jobs: int, include_product: bool
) -> None:
    if not targets and not include_product:
        return
    requested = list(targets)
    if include_product:
        requested.append("caocao_readable_remake")
    if any(
        "autodll" in target or "koeicda" in target
        for target in requested
    ):
        requested.append("dll_module_host")
    requested = sorted(set(requested))

    if not (build / "CMakeCache.txt").is_file():
        prepare_msvc_environment(build)
        call(
            [
                "cmake",
                "-S",
                str(ROOT),
                "-B",
                str(build),
                "-G",
                "Ninja",
                "-DCMAKE_BUILD_TYPE=Release",
            ],
            1800,
        )
    generator = build_generator(build)
    solutions = sorted(build.glob("*.sln"))
    msbuild = find_msbuild() if "Visual Studio" in generator else None
    if solutions and msbuild is not None:
        call(
            [
                str(msbuild),
                str(solutions[0]),
                f"/m:{jobs}",
                "/p:Configuration=Release",
                "/p:Platform=Win32",
                "/t:" + ";".join(requested),
                "/nologo",
                "/verbosity:minimal",
            ],
            1800,
        )
        return
    if "Ninja" in generator and not ninja_build_has_work(build, requested):
        return
    prepare_msvc_environment(build)
    command = [
        "cmake",
        "--build",
        str(build),
        "--target",
        *requested,
        "--parallel",
        str(jobs),
    ]
    if is_multi_config(build):
        command[3:3] = ["--config", "Release"]
    call(command, 1800)


def run_differential(
    runner: Path,
    stem: str,
    probe: Path,
    executable: Path,
    native: Path,
    evidence: Path,
    address: str | None = None,
) -> dict[str, object]:
    start = time.monotonic()
    runner_source = runner.read_text(encoding="utf-8", errors="replace")
    if "--dll" in runner_source and "--host" in runner_source:
        if stem.startswith("koeicda"):
            image_name = "Koeicda.dll"
        elif stem.startswith("autodll"):
            image_name = "AutoDLL.dll"
        else:
            raise RuntimeError(
                f"no native image mapping for differential {stem}"
            )
        command = [
            sys.executable,
            str(runner),
            "--dll",
            str(native / image_name),
            "--host",
            str(probe.parent / "dll_module_host.exe"),
            "--cxx-probe",
            str(probe),
            "--output",
            str(evidence),
        ]
    else:
        command = [
            sys.executable,
            str(runner),
            "--exe",
            str(executable),
            "--working-directory",
            str(native),
            "--cxx-probe",
            str(probe),
            "--output",
            str(evidence),
        ]
        if address is not None:
            command.extend(["--address", address])
    result = call_captured(
        command
    )
    if result.returncode:
        output = "\n".join(
            value.rstrip()
            for value in (result.stdout, result.stderr)
            if value
        )
        raise RuntimeError(
            f"differential {stem} failed ({result.returncode})\n{output}"
        )
    return {
        "suite": f"{stem}@{address}" if address is not None else stem,
        "evidence": evidence.relative_to(ROOT).as_posix(),
        "elapsedSeconds": round(time.monotonic() - start, 3),
        "stdout": result.stdout,
        "stderr": result.stderr,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--base")
    parser.add_argument(
        "--files",
        nargs="+",
        default=[],
        help="verify these repository-relative files instead of reading Git",
    )
    parser.add_argument("--build-directory", type=Path, default=ACCEPTANCE_BUILD)
    parser.add_argument("--native-directory", type=Path, default=NATIVE)
    parser.add_argument("--executable", type=Path)
    parser.add_argument(
        "--jobs",
        type=int,
        default=max(4, min(16, os.cpu_count() or 4)),
    )
    parser.add_argument(
        "--differential-jobs",
        type=int,
        default=4,
        help="maximum independent native differentials to run in parallel",
    )
    parser.add_argument(
        "--include-product",
        action="store_true",
        help=argparse.SUPPRESS,
    )
    parser.add_argument(
        "--profile",
        choices=("auto", "function", "group", "release"),
        default="auto",
        help=(
            "auto: one source is function, several are group; release also "
            "rebuilds the user-facing product (default: auto)"
        ),
    )
    parser.add_argument(
        "--release",
        dest="profile",
        action="store_const",
        const="release",
        help="run the handoff gate, including product launcher and host DLL",
    )
    parser.add_argument(
        "--fast-no-product",
        dest="profile",
        action="store_const",
        const="function",
        help=argparse.SUPPRESS,
    )
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--no-cache", action="store_true")
    parser.add_argument(
        "--output",
        type=Path,
        default=ACCEPTANCE_BUILD / "affected-verification.json",
    )
    args = parser.parse_args()
    started = time.monotonic()
    changed = changed_files(args.base, args.files)
    all_changed = list(changed)
    requested_profile = args.profile
    receipt_files = (
        file_receipt_sources(changed)
        if file_receipt_eligible(changed, requested_profile, args.no_cache)
        else []
    )
    receipt_head = git_head() if receipt_files else None
    receipt_hits: dict[str, dict[str, object]] = {}
    if receipt_head is not None:
        build_for_receipts = args.build_directory.resolve()
        native_for_receipts = args.native_directory.resolve()
        executable_for_receipts = (
            args.executable or native_for_receipts / 'Ekd5.exe'
        ).resolve()
        for relative in receipt_files:
            receipt = file_receipt_hit(
                relative,
                build_for_receipts,
                executable_for_receipts,
            )
            if receipt is not None:
                receipt_hits[relative] = receipt
        changed = [
            relative for relative in changed
            if relative not in receipt_hits
        ]
    if receipt_hits:
        print('file-receipt hits:', ', '.join(sorted(receipt_hits)))
    if (
        receipt_files
        and len(receipt_hits) == len(receipt_files)
        and set(receipt_files) == set(all_changed)
    ):
        cached_tests = sorted({
            str(test)
            for receipt in receipt_hits.values()
            for test in receipt['plan'].get('tests', [])
        })
        cached_evidence = sorted({
            str(evidence)
            for receipt in receipt_hits.values()
            for evidence in receipt.get('differentialEvidence', [])
        })
        summary = {
            'schemaVersion': 6,
            'suite': 'affected-change-verification',
            'verificationProfile': 'auto',
            'verificationMode': 'file-receipt-cache',
            'changedFiles': all_changed,
            'plannedFiles': [],
            'fileReceiptHitFiles': sorted(receipt_hits),
            'fileReceiptMissFiles': [],
            'cachedTests': cached_tests,
            'cachedDifferentialEvidence': cached_evidence,
            'elapsedSeconds': round(time.monotonic() - started, 3),
            'cacheHit': True,
            'planCacheHit': False,
            'pass': True,
        }
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(
            json.dumps(summary, indent=2) + '\n', encoding='utf-8'
        )
        print(json.dumps(summary, indent=2))
        return 0
    changed_sources = [
        relative
        for relative in changed
        if (ROOT / relative).suffix.lower() in CODE_SUFFIXES
    ]
    profile = args.profile
    if args.include_product:
        profile = "release"
    if profile == "auto":
        profile = "function" if len(changed_sources) <= 1 else "group"
    args.profile = profile
    args.build_product = profile == "release"

    plan_started = started
    build = args.build_directory.resolve()
    native = args.native_directory.resolve()
    executable = (args.executable or native / "Ekd5.exe").resolve()
    plan_key = plan_cache_key(changed)
    plan_cache = build / ".affected-plan-cache" / f"{plan_key}.json"
    plan_cache_hit = False
    plan = None
    if not args.no_cache and plan_cache.is_file():
        try:
            cached_plan = json.loads(plan_cache.read_text(encoding="utf-8"))
            if (
                cached_plan.get("planCacheSchema") == PLAN_CACHE_SCHEMA
                and cached_plan.get("key") == plan_key
                and cached_plan.get("plan", {}).get("changed") == changed
            ):
                plan = plan_from_document(cached_plan["plan"])
                plan_cache_hit = True
        except (OSError, KeyError, TypeError, ValueError, json.JSONDecodeError):
            plan = None
    if plan is None:
        plan = make_plan(changed)
    phase_seconds = {
        "plan": round(time.monotonic() - plan_started, 3),
        "planCacheHit": plan_cache_hit,
    }
    code_audit_stats: dict[str, int] | None = None
    if not plan_cache_hit:
        audit_started = time.monotonic()
        audit_cache = build / '.affected-code-audit.json'
        code_audit_stats = audit_code_only_reentry(audit_cache)
        phase_seconds["codeAudit"] = round(
            time.monotonic() - audit_started, 3
        )
        # Do not make an invalid plan reusable: a failed source-wide audit must
        # fail again until the audited source tree changes or is fixed.
        plan_cache.parent.mkdir(parents=True, exist_ok=True)
        plan_cache.write_text(
            json.dumps(
                {
                    "planCacheSchema": PLAN_CACHE_SCHEMA,
                    "key": plan_key,
                    "plan": plan_to_document(plan),
                },
                indent=2,
            )
            + "\n",
            encoding="utf-8",
        )
    key = verification_key(
        plan, build, executable, args.build_product, profile
    )

    print(
        f"profile={profile} changed={len(plan.changed)} tests={len(plan.tests)} "
        f"differentials={len(plan.differentials)} "
        f"uncovered={len(plan.uncovered)}"
    )
    print("affected tests:", ", ".join(plan.tests) or "none")
    if plan.changed_symbols:
        print(
            "changed functions:",
            "; ".join(
                f"{source}: {', '.join(symbols)}"
                for source, symbols in plan.changed_symbols.items()
            ),
        )
    if plan.structural_files:
        print("structural fallback:", ", ".join(plan.structural_files))
    if plan.symbol_mapped:
        print(
            "symbol-mapped sources:",
            ", ".join(sorted(plan.symbol_mapped)),
        )
    if plan.uncovered:
        print("uncovered:", ", ".join(plan.uncovered))
    if args.dry_run:
        return int(bool(plan.uncovered))

    checks_started = time.monotonic()
    call(["git", "diff", "--check", "HEAD"], 60)
    check_scripts(plan.non_product)
    phase_seconds["checks"] = round(
        time.monotonic() - checks_started, 3
    )

    cache_started = time.monotonic()
    artifacts = artifact_paths(plan, build, args.build_product)
    active_cache = build / ".affected-cache" / f"{key}.json"
    if not args.no_cache:
        cached_summary = cache_hit(active_cache, key, artifacts)
        if cached_summary is not None and not plan.uncovered:
            summary = dict(cached_summary)
            summary["cacheHit"] = True
            summary["planCacheHit"] = plan_cache_hit
            summary["elapsedSeconds"] = round(
                time.monotonic() - started, 3
            )
            budget = summary.get("feedbackBudgetSeconds")
            summary["withinFeedbackBudget"] = (
                summary["elapsedSeconds"] <= budget
                if isinstance(budget, (int, float))
                else None
            )
            summary["phaseSeconds"] = {
                **phase_seconds,
                "cacheLookup": round(
                    time.monotonic() - cache_started, 3
                ),
                "total": summary["elapsedSeconds"],
            }
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(
                json.dumps(summary, indent=2) + "\n", encoding="utf-8"
            )
            print(json.dumps(summary, indent=2))
            return 0
    phase_seconds["cacheLookup"] = round(
        time.monotonic() - cache_started, 3
    )

    build_started = time.monotonic()
    # Enumerating all 805 tests is useful release metadata, but it is pure
    # overhead in the function/group edit loop.
    total = ctest_total(build) if profile == "release" else None
    build_affected(
        build, plan.build_targets, args.jobs, args.build_product
    )
    phase_seconds["build"] = round(
        time.monotonic() - build_started, 3
    )

    tests_started = time.monotonic()
    if plan.tests:
        regex = (
            "^(" + "|".join(re.escape(name) for name in plan.tests) + ")$"
        )
        call(
            [
                "ctest",
                "--test-dir",
                str(build),
                "-C",
                "Release",
                "--output-on-failure",
                "--parallel",
                str(min(args.jobs, len(plan.tests))),
                "-R",
                regex,
            ],
            900,
        )
    phase_seconds["tests"] = round(
        time.monotonic() - tests_started, 3
    )

    differentials_started = time.monotonic()
    differential_jobs = []
    for runner in plan.differentials:
        stem = runner.stem.removeprefix("run_").removesuffix(
            "_differential"
        )
        probe_target = (
            f"{stem}_probe" if f"{stem}_probe" in plan.probes
            else f"{stem}_test"
        )
        probe = release_directory(build) / f"{probe_target}.exe"
        if not probe.is_file():
            raise RuntimeError(f"missing probe: {probe}")
        addresses = (
            []
            if stem in plan.full_differentials
            else plan.differential_addresses.get(stem, [])
        )
        for address in addresses or [None]:
            suffix = (
                ""
                if address is None
                else "-" + address.removeprefix("0x")
            )
            evidence = (
                build
                / "affected-differentials"
                / f"{stem}-differential{suffix}.json"
            )
            differential_jobs.append(
                (runner, stem, probe, evidence, address)
            )

    differentials = []
    parallel_jobs = max(1, min(args.differential_jobs, len(differential_jobs)))
    with ThreadPoolExecutor(max_workers=parallel_jobs) as executor:
        pending = {
            executor.submit(
                run_differential,
                runner,
                stem,
                probe,
                executable,
                native,
                evidence,
                address,
            ): stem
            for runner, stem, probe, evidence, address in differential_jobs
        }
        for future in as_completed(pending):
            result = future.result()
            stdout = str(result.pop("stdout", ""))
            stderr = str(result.pop("stderr", ""))
            if stdout:
                print(stdout, end="" if stdout.endswith("\n") else "\n")
            if stderr:
                print(
                    stderr,
                    end="" if stderr.endswith("\n") else "\n",
                    file=sys.stderr,
                )
            differentials.append(result)
    differentials.sort(key=lambda item: str(item["suite"]))
    differential_evidence = [
        str(item["evidence"]) for item in differentials
    ]
    phase_seconds["differentials"] = round(
        time.monotonic() - differentials_started, 3
    )

    elapsed_seconds = round(time.monotonic() - started, 3)
    phase_seconds["total"] = elapsed_seconds
    summary = {
        "schemaVersion": 5,
        "suite": "affected-change-verification",
        "verificationProfile": profile,
        "verificationMode": f"{profile}-affected",
        "changedFiles": plan.changed,
        "selectedTestCount": len(plan.tests),
        "totalConfiguredTestCount": total,
        "deselectedTestCount": (
            total - len(plan.tests) if total is not None else None
        ),
        "tests": plan.tests,
        "symbolMappedSources": plan.symbol_mapped,
        "changedFunctions": plan.changed_symbols,
        "structuralFallbackFiles": plan.structural_files,
        "fullDifferentials": plan.full_differentials,
        "filteredDifferentials": plan.differential_addresses,
        "differentials": differentials,
        "differentialJobs": parallel_jobs,
        "buildTargets": plan.build_targets,
        "productBuilt": args.build_product,
        "uncoveredSourceChanges": plan.uncovered,
        "elapsedSeconds": elapsed_seconds,
        "phaseSeconds": phase_seconds,
        "codeAudit": code_audit_stats,
        "feedbackBudgetSeconds": (
            3.0 if profile == "function" else 30.0 if profile == "group" else None
        ),
        "withinFeedbackBudget": (
            elapsed_seconds <= 3.0
            if profile == "function"
            else elapsed_seconds <= 30.0
            if profile == "group"
            else None
        ),
        "planCacheHit": plan_cache_hit,
        "cacheHit": False,
        "verificationKey": key,
        "pass": not plan.uncovered,
    }

    summary['schemaVersion'] = 6
    summary['changedFiles'] = all_changed
    summary['plannedFiles'] = plan.changed
    summary['fileReceiptHitFiles'] = sorted(receipt_hits)
    summary['fileReceiptMissFiles'] = sorted(
        relative for relative in receipt_files
        if relative not in receipt_hits
    )
    if summary['pass'] and receipt_files and receipt_head is not None:
        receipt_targets = [
            relative for relative in receipt_files
            if relative not in receipt_hits
        ]
        write_file_receipts(
            receipt_targets,
            build,
            executable,
            receipt_head,
            plan,
            summary,
            differential_evidence,
        )
        summary['fileReceiptsWritten'] = receipt_targets

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(
        json.dumps(summary, indent=2) + "\n", encoding="utf-8"
    )
    if summary["pass"]:
        active_cache.parent.mkdir(parents=True, exist_ok=True)
        cache_payload = {
            "cacheSchema": CACHE_SCHEMA,
            "key": key,
            "summary": summary,
            "artifacts": {
                path.relative_to(ROOT).as_posix(): file_sha256(path)
                for path in artifacts
                if path.is_file()
            },
            "differentialEvidence": differential_evidence,
        }
        active_cache.write_text(
            json.dumps(cache_payload, indent=2) + "\n",
            encoding="utf-8",
        )
    print(json.dumps(summary, indent=2))
    return int(not summary["pass"])


if __name__ == "__main__":
    raise SystemExit(main())
