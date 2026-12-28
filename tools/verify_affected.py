#!/usr/bin/env python3
"""Verify only the tests and native differentials affected by changed files.

The fast gate deliberately separates compilation/function checks from the
release executable. Pass ``--include-product`` when validating a handoff or
release build. Successful evidence is content-addressed in the build tree, so
running the same verification twice does not rebuild or relaunch native code.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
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
NATIVE = Path(r"C:\Users\40902\Desktop\sanguozhi")
CACHE_SCHEMA = 3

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


def add_suite(
    plan: Plan, suite: str, tests: set[str], targets: set[str]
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


def make_plan(files: list[str]) -> Plan:
    plan = Plan(changed=files)
    tests, targets = cmake_targets()
    affected = affected_code_files(files)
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
            add_suite(plan, path.stem, tests, targets)
            plan.relevant_files.append(relative)
            continue
        runner_match = re.fullmatch(
            r"tools/run_(.+)_differential\.py", relative
        )
        if runner_match:
            add_suite(plan, runner_match.group(1), tests, targets)
            plan.relevant_files.append(relative)
            continue
        native_match = re.fullmatch(r"tools/(.+)_native\.js", relative)
        if native_match:
            add_suite(plan, native_match.group(1), tests, targets)
            plan.relevant_files.append(relative)
            continue
        if suffix in CODE_SUFFIXES:
            plan.uncovered.append(relative)
        else:
            plan.non_product.append(relative)

    for path in affected:
        relative = path.relative_to(ROOT).as_posix()
        suite = suite_for_code(path)
        if suite is None or not add_suite(plan, suite, tests, targets):
            if relative.startswith(("src/", "include/", "tests/")):
                plan.uncovered.append(relative)
        plan.relevant_files.append(relative)

    plan.tests = sorted(set(plan.tests))
    plan.probes = sorted(set(plan.probes))
    plan.differentials = sorted(set(plan.differentials))
    plan.build_targets = sorted(set(plan.build_targets))
    plan.relevant_files = sorted(set(plan.relevant_files))
    plan.uncovered = sorted(set(plan.uncovered))
    plan.non_product = sorted(set(plan.non_product))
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


def verification_key(
    plan: Plan, build: Path, native_executable: Path, include_product: bool
) -> str:
    digest = hashlib.sha256()
    digest.update(f"cache-schema:{CACHE_SCHEMA}\0".encode())
    digest.update(f"python:{sys.version}\0".encode())
    digest.update(f"platform:{sys.platform}\0".encode())
    digest.update(f"include-product:{include_product}\0".encode())
    relevant = set(plan.changed + plan.relevant_files)
    relevant.add("CMakeLists.txt")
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
    artifacts = [
        build / "Release" / f"{target}.exe" for target in plan.build_targets
    ]
    if include_product:
        artifacts.append(build / "Release" / "caocao_readable_remake.exe")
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


def build_affected(
    build: Path, targets: list[str], jobs: int, include_product: bool
) -> None:
    if not targets and not include_product:
        return
    requested = list(targets)
    if include_product:
        requested.append("caocao_readable_remake")
    requested = sorted(set(requested))

    generator = ""
    cache_file = build / "CMakeCache.txt"
    if cache_file.is_file():
        match = re.search(
            r"^CMAKE_GENERATOR:INTERNAL=(.+)$",
            cache_file.read_text(encoding="utf-8", errors="replace"),
            re.MULTILINE,
        )
        if match:
            generator = match.group(1).strip()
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
    call(
        [
            "cmake",
            "--build",
            str(build),
            "--config",
            "Release",
            "--target",
            *requested,
            "--parallel",
            str(jobs),
        ],
        1800,
    )


def run_differential(
    runner: Path,
    stem: str,
    probe: Path,
    executable: Path,
    native: Path,
    evidence: Path,
) -> dict[str, object]:
    start = time.monotonic()
    result = call_captured(
        [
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
        "suite": stem,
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
    parser.add_argument("--build-directory", type=Path, default=BUILD)
    parser.add_argument("--native-directory", type=Path, default=NATIVE)
    parser.add_argument("--executable", type=Path)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument(
        "--differential-jobs",
        type=int,
        default=4,
        help="maximum independent native differentials to run in parallel",
    )
    parser.add_argument("--include-product", action="store_true")
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--no-cache", action="store_true")
    parser.add_argument(
        "--output", type=Path, default=BUILD / "affected-verification.json"
    )
    args = parser.parse_args()

    started = time.monotonic()
    plan_started = started
    build = args.build_directory.resolve()
    native = args.native_directory.resolve()
    executable = (args.executable or native / "Ekd5.exe").resolve()
    plan = make_plan(changed_files(args.base, args.files))
    key = verification_key(
        plan, build, executable, args.include_product
    )
    phase_seconds = {
        "plan": round(time.monotonic() - plan_started, 3),
    }

    print(
        f"changed={len(plan.changed)} tests={len(plan.tests)} "
        f"differentials={len(plan.differentials)} "
        f"uncovered={len(plan.uncovered)}"
    )
    print("affected tests:", ", ".join(plan.tests) or "none")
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
    artifacts = artifact_paths(plan, build, args.include_product)
    active_cache = build / ".affected-cache" / f"{key}.json"
    if not args.no_cache:
        cached_summary = cache_hit(active_cache, key, artifacts)
        if cached_summary is not None and not plan.uncovered:
            summary = dict(cached_summary)
            summary["cacheHit"] = True
            summary["elapsedSeconds"] = round(
                time.monotonic() - started, 3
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
    total = ctest_total(build)
    build_affected(
        build, plan.build_targets, args.jobs, args.include_product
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
        probe = build / "Release" / f"{probe_target}.exe"
        if not probe.is_file():
            raise RuntimeError(f"missing probe: {probe}")
        evidence = (
            build
            / "affected-differentials"
            / f"{stem}-differential.json"
        )
        differential_jobs.append((runner, stem, probe, evidence))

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
            ): stem
            for runner, stem, probe, evidence in differential_jobs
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
        "schemaVersion": 3,
        "suite": "affected-change-verification",
        "verificationMode": (
            "release" if args.include_product else "fast-affected"
        ),
        "changedFiles": plan.changed,
        "selectedTestCount": len(plan.tests),
        "totalConfiguredTestCount": total,
        "deselectedTestCount": (
            total - len(plan.tests) if total is not None else None
        ),
        "tests": plan.tests,
        "differentials": differentials,
        "differentialJobs": parallel_jobs,
        "buildTargets": plan.build_targets,
        "productBuilt": args.include_product,
        "uncoveredSourceChanges": plan.uncovered,
        "elapsedSeconds": elapsed_seconds,
        "phaseSeconds": phase_seconds,
        "cacheHit": False,
        "verificationKey": key,
        "pass": not plan.uncovered,
    }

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
