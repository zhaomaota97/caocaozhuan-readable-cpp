#!/usr/bin/env python3
"""Audit native battle-side snapshots for movement and active-unit overlap."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
from collections import Counter, defaultdict
from pathlib import Path
from typing import Any


START_PATTERN = re.compile(
    r"^battle-side-unit-snapshot-start boundary=(?P<boundary>\w+)\r?$"
)
END_PATTERN = re.compile(
    r"^battle-side-unit-snapshot-end boundary=(?P<boundary>\w+)\r?$"
)
ROW_PATTERN = re.compile(
    r"^battle-side-unit-snapshot boundary=(?P<boundary>\w+) "
    r"unit=(?P<unit>\d+) x=(?P<x>\d+) y=(?P<y>\d+) "
    r"config=(?P<config>\d+) action_state=(?P<action_state>\d+) "
    r"flags=(?P<flags>\d+) status=(?P<status>\d+) "
    r"attack=(?P<attack>\d+)\r?$"
)
OCCUPANCY_PATTERN = re.compile(
    r"^battle-side-occupancy-mismatch\b.*\r?$", re.MULTILINE
)
OVERLAP_PATTERN = re.compile(r"^battle-side-overlap\b.*\r?$", re.MULTILINE)
ENEMY_FIRST = 0x23


def is_active(row: dict[str, int]) -> bool:
    """Apply the native visibility predicate used while checking overlap."""
    return not (
        (row["x"] == 0xFF and row["y"] == 0xFF)
        or row["action_state"] == 3
        or row["status"] == 7
    )


def trace_digest(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def audit_trace_text(text: str, minimum_enemy_moves: int = 1) -> dict[str, Any]:
    """Parse complete snapshots and reject active collisions or inert rounds."""
    if minimum_enemy_moves < 0:
        raise ValueError("minimum_enemy_moves must be non-negative")

    snapshots: list[dict[str, Any]] = []
    parse_issues: list[str] = []
    current: dict[str, Any] | None = None
    incomplete_count = 0
    unexpected_end_count = 0

    for line_number, line in enumerate(text.splitlines(), start=1):
        start = START_PATTERN.fullmatch(line)
        if start:
            if current is not None:
                incomplete_count += 1
                parse_issues.append(
                    f"line {current['line']}: snapshot {current['boundary']!r} "
                    "has no end marker"
                )
            current = {
                "boundary": start.group("boundary"),
                "line": line_number,
                "rows": [],
            }
            continue

        end = END_PATTERN.fullmatch(line)
        if end:
            boundary = end.group("boundary")
            if current is None:
                unexpected_end_count += 1
                parse_issues.append(
                    f"line {line_number}: end marker {boundary!r} has no start"
                )
            elif current["boundary"] != boundary:
                incomplete_count += 1
                parse_issues.append(
                    f"line {line_number}: end boundary {boundary!r} does not "
                    f"match start boundary {current['boundary']!r}"
                )
                current = None
            else:
                snapshots.append(current)
                current = None
            continue

        row_match = ROW_PATTERN.fullmatch(line)
        if row_match:
            if current is None:
                parse_issues.append(
                    f"line {line_number}: snapshot row has no start marker"
                )
                continue
            boundary = row_match.group("boundary")
            if boundary != current["boundary"]:
                parse_issues.append(
                    f"line {line_number}: row boundary {boundary!r} does not "
                    f"match start boundary {current['boundary']!r}"
                )
                continue
            current["rows"].append(
                {
                    "unit": int(row_match.group("unit")),
                    "x": int(row_match.group("x")),
                    "y": int(row_match.group("y")),
                    "config": int(row_match.group("config")),
                    "action_state": int(row_match.group("action_state")),
                    "flags": int(row_match.group("flags")),
                    "status": int(row_match.group("status")),
                    "attack": int(row_match.group("attack")),
                }
            )
            continue

        if line.startswith("battle-side-unit-snapshot"):
            parse_issues.append(f"line {line_number}: malformed snapshot marker or row")

    if current is not None:
        incomplete_count += 1
        parse_issues.append(
            f"line {current['line']}: snapshot {current['boundary']!r} "
            "has no end marker"
        )

    active_row_count = 0
    duplicate_active_tiles: list[dict[str, Any]] = []
    ignored_inactive_duplicate_rows = 0
    previous_by_boundary: dict[str, dict[int, dict[str, int]]] = {}
    changed_units: set[int] = set()
    enemy_moved_units: set[int] = set()
    movement_transition_count = 0

    for snapshot in snapshots:
        rows = snapshot["rows"]
        active_rows = [row for row in rows if is_active(row)]
        active_row_count += len(active_rows)

        by_tile: dict[tuple[int, int], list[dict[str, int]]] = defaultdict(list)
        for row in rows:
            by_tile[(row["x"], row["y"])].append(row)
        for (x, y), occupants in by_tile.items():
            if len(occupants) < 2:
                continue
            active_occupants = [row for row in occupants if is_active(row)]
            if len(active_occupants) >= 2:
                duplicate_active_tiles.append(
                    {
                        "boundary": snapshot["boundary"],
                        "line": snapshot["line"],
                        "x": x,
                        "y": y,
                        "units": [row["unit"] for row in active_occupants],
                    }
                )
            else:
                ignored_inactive_duplicate_rows += sum(
                    not is_active(row) for row in occupants
                )

        previous = previous_by_boundary.get(snapshot["boundary"], {})
        current_by_unit = {row["unit"]: row for row in active_rows}
        for unit, row in current_by_unit.items():
            old = previous.get(unit)
            if old is None or (old["x"], old["y"]) == (row["x"], row["y"]):
                continue
            movement_transition_count += 1
            changed_units.add(unit)
            if unit >= ENEMY_FIRST:
                enemy_moved_units.add(unit)
        previous_by_boundary[snapshot["boundary"]] = current_by_unit

    occupancy_mismatches = OCCUPANCY_PATTERN.findall(text)
    explicit_overlaps = OVERLAP_PATTERN.findall(text)
    failures: list[str] = []
    if not snapshots:
        failures.append("no complete battle-side snapshots were found")
    if incomplete_count:
        failures.append(f"{incomplete_count} snapshot(s) have no matching end marker")
    if unexpected_end_count:
        failures.append(f"{unexpected_end_count} end marker(s) have no start")
    if parse_issues:
        failures.append(f"{len(parse_issues)} malformed or orphan snapshot record(s)")
    if duplicate_active_tiles:
        failures.append(
            f"{len(duplicate_active_tiles)} active tile collision(s) were found"
        )
    if explicit_overlaps:
        failures.append(f"{len(explicit_overlaps)} native overlap record(s) were found")
    if occupancy_mismatches:
        failures.append(
            f"{len(occupancy_mismatches)} native occupancy mismatch record(s) were found"
        )
    if len(enemy_moved_units) < minimum_enemy_moves:
        failures.append(
            f"only {len(enemy_moved_units)} enemy unit(s) moved; "
            f"at least {minimum_enemy_moves} required"
        )

    return {
        "schemaVersion": 1,
        "result": "pass" if not failures else "fail",
        "failureReasons": failures,
        "minimumEnemyMoves": minimum_enemy_moves,
        "snapshotCount": len(snapshots),
        "incompleteSnapshotCount": incomplete_count,
        "unexpectedEndCount": unexpected_end_count,
        "boundaryCounts": dict(Counter(row["boundary"] for row in snapshots)),
        "rowCount": sum(len(row["rows"]) for row in snapshots),
        "activeRowCount": active_row_count,
        "duplicateActiveTileCount": len(duplicate_active_tiles),
        "duplicateActiveTiles": duplicate_active_tiles,
        "ignoredInactiveDuplicateRowCount": ignored_inactive_duplicate_rows,
        "explicitOverlapCount": len(explicit_overlaps),
        "occupancyMismatchCount": len(occupancy_mismatches),
        "movement": {
            "transitionCount": movement_transition_count,
            "changedUnitCount": len(changed_units),
            "changedUnits": sorted(changed_units),
            "enemyMovedUnitCount": len(enemy_moved_units),
            "enemyMovedUnits": sorted(enemy_moved_units),
        },
        "parseIssues": parse_issues[:20],
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--trace", type=Path, required=True)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--minimum-enemy-moves", type=int, default=1)
    args = parser.parse_args()

    trace = args.trace.resolve()
    text = trace.read_text(encoding="utf-8", errors="replace")
    report = audit_trace_text(text, args.minimum_enemy_moves)
    report["trace"] = {
        "path": str(trace),
        "size": trace.stat().st_size,
        "sha256": trace_digest(trace),
    }
    rendered = json.dumps(report, ensure_ascii=False, indent=2) + "\n"
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(rendered, encoding="utf-8")
    print(rendered, end="")
    return 0 if report["result"] == "pass" else 1


if __name__ == "__main__":
    raise SystemExit(main())
