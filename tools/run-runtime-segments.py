#!/usr/bin/env python3
"""Run short native-checkpoint runtime segments.

Each catalog entry starts from an existing native checkpoint, exercises one
state boundary, and must finish inside a small wall-clock budget. Full battle
playthroughs are intentionally outside this development feedback loop.
"""

from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools" / "test-code-only-runtime.ps1"
DEFAULT_MANIFEST = ROOT / "tools" / "runtime-segments.json"


def repository_path(value: str) -> Path:
    path = Path(value)
    return path if path.is_absolute() else ROOT / path


def load_manifest(path: Path) -> dict[str, Any]:
    with path.open("r", encoding="utf-8") as stream:
        document = json.load(stream)
    segments = document.get("segments")
    if document.get("schemaVersion") != 1 or not isinstance(segments, list):
        raise ValueError(f"unsupported runtime segment manifest: {path}")
    names: set[str] = set()
    for segment in segments:
        name = segment.get("name")
        if not isinstance(name, str) or not name or name in names:
            raise ValueError(f"invalid or duplicate segment name: {name!r}")
        names.add(name)
        for field in ("nativeDirectory", "arguments", "evidence", "budgetSeconds"):
            if field not in segment:
                raise ValueError(f"segment {name} is missing {field}")
    return document


def select_segments(
    document: dict[str, Any], requested: list[str], select_all: bool = False
) -> list[dict[str, Any]]:
    segments = document["segments"]
    if select_all and requested:
        raise ValueError("--all and --segment are mutually exclusive")
    if select_all:
        selected = list(segments)
    elif not requested:
        selected = [segment for segment in segments if segment.get("default", True)]
    else:
        by_name = {segment["name"]: segment for segment in segments}
        unknown = [name for name in requested if name not in by_name]
        if unknown:
            raise ValueError(f"unknown segment(s): {', '.join(unknown)}")
        selected = [by_name[name] for name in requested]
    if not selected:
        raise ValueError("the manifest selected no segments")
    return selected


def run_segment(
    document: dict[str, Any],
    segment: dict[str, Any],
    executable: str | None,
    native_directory: str | None,
    verbose: bool,
) -> dict[str, Any]:
    executable_path = repository_path(executable or document["executable"])
    native_path = repository_path(native_directory or segment["nativeDirectory"])
    evidence_path = repository_path(segment["evidence"])
    command = [
        "powershell.exe",
        "-NoProfile",
        "-ExecutionPolicy",
        "Bypass",
        "-File",
        str(SCRIPT),
        "-Executable",
        str(executable_path),
        "-NativeDirectory",
        str(native_path),
        *segment["arguments"],
        "-EvidenceOutput",
        str(evidence_path),
    ]

    started = time.monotonic()
    environment = os.environ.copy()
    # The desktop test host is Windows PowerShell. When this runner is itself
    # launched from PowerShell 7, the inherited module path can hide the
    # Windows PowerShell utility modules (including Get-FileHash).
    environment["PSModulePath"] = os.pathsep.join(
        [
            r"C:\Program Files\WindowsPowerShell\Modules",
            r"C:\WINDOWS\system32\WindowsPowerShell\v1.0\Modules",
        ]
    )
    completed = subprocess.run(
        command,
        cwd=ROOT,
        env=environment,
        text=True,
        capture_output=True,
        encoding="utf-8",
        errors="replace",
        check=False,
    )
    elapsed = round(time.monotonic() - started, 3)
    evidence: dict[str, Any] | None = None
    evidence_error: str | None = None
    try:
        with evidence_path.open("r", encoding="utf-8") as stream:
            evidence = json.load(stream)
    except (OSError, ValueError) as error:
        evidence_error = str(error)

    passed = (
        completed.returncode == 0
        and isinstance(evidence, dict)
        and evidence.get("result") == "pass"
        and elapsed <= float(segment["budgetSeconds"])
    )
    if verbose and not passed:
        if completed.stdout:
            print(completed.stdout, end="", file=sys.stderr)
        if completed.stderr:
            print(completed.stderr, end="", file=sys.stderr)
    return {
        "name": segment["name"],
        "scenario": segment.get("scenario"),
        "boundary": segment.get("boundary"),
        "pass": passed,
        "returnCode": completed.returncode,
        "elapsedSeconds": elapsed,
        "budgetSeconds": segment["budgetSeconds"],
        "evidence": str(evidence_path.relative_to(ROOT)),
        "evidenceResult": evidence.get("result") if isinstance(evidence, dict) else None,
        "evidenceError": evidence_error,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--manifest", type=Path, default=DEFAULT_MANIFEST)
    parser.add_argument("--segment", action="append", default=[])
    parser.add_argument("--all", action="store_true")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--executable")
    parser.add_argument("--native-directory")
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()

    try:
        document = load_manifest(args.manifest.resolve())
        if args.list:
            for segment in document["segments"]:
                print(
                    f"{segment['name']}: scenario={segment.get('scenario')} "
                    f"boundary={segment.get('boundary')} "
                    f"budget={segment['budgetSeconds']}s"
                )
            return 0
        selected = select_segments(document, args.segment, args.all)
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 2

    results = [
        run_segment(
            document,
            segment,
            args.executable,
            args.native_directory,
            args.verbose,
        )
        for segment in selected
    ]
    if args.json:
        print(json.dumps({"results": results, "pass": all(r["pass"] for r in results)}, indent=2))
    else:
        for result in results:
            status = "PASS" if result["pass"] else "FAIL"
            print(
                f"[{status}] {result['name']} {result['elapsedSeconds']:.1f}s "
                f"(budget {result['budgetSeconds']}s)"
            )
            if not result["pass"] and result["evidenceError"]:
                print(f"       evidence: {result['evidenceError']}", file=sys.stderr)
    return 0 if all(result["pass"] for result in results) else 1


if __name__ == "__main__":
    raise SystemExit(main())
