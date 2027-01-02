#!/usr/bin/env python3
"""Audit the committed runtime evidence without treating partial gates as completion."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VERIFICATION = ROOT / "verification"
DEFAULT_SLOT_MAP = ROOT / "docs" / "native-save-slot-sequence-map.json"


SCENARIO_COUNT = 58


def digest(path: Path) -> str:
    result = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(chunk)
    return result.hexdigest()


def load_evidence(directory: Path, name: str) -> dict[str, Any]:
    path = directory / name
    if not path.is_file():
        raise ValueError(f"missing evidence: {path}")
    value = json.loads(path.read_text(encoding="utf-8-sig"))
    if not isinstance(value, dict):
        raise ValueError(f"evidence is not an object: {path}")
    return value


def checked(evidence: dict[str, Any], predicate: bool, reason: str) -> list[str]:
    return [] if predicate else [reason]


def audit_gate(
    directory: Path, name: str, predicates: list[tuple[bool, str]]
) -> tuple[dict[str, Any], list[str]]:
    try:
        evidence = load_evidence(directory, name)
    except (OSError, ValueError, json.JSONDecodeError) as error:
        return {"file": name, "pass": False}, [str(error)]

    failures: list[str] = []
    failures += checked(evidence, evidence.get("result") == "pass", "result is not pass")
    failures += checked(evidence, evidence.get("muteEnforced") is True, "mute not enforced")
    failures += checked(
        evidence,
        evidence.get("nativeExecutableSectionsReadOnly") is True,
        "native executable sections were not protected",
    )
    failures += checked(
        evidence, evidence.get("tracingStable") is True, "trace was not stable"
    )
    failures += checked(
        evidence,
        evidence.get("audioSessionAbsentOrMuted") is True,
        "audio session was active and unmuted",
    )
    failures += checked(
        evidence,
        evidence.get("musicHelperStarted") is False,
        "music helper was started",
    )
    for predicate, reason in predicates:
        failures += checked(evidence, predicate, reason)

    return {
        "file": name,
        "pass": not failures,
        "elapsedSeconds": evidence.get("elapsedSeconds"),
        "sourceRevision": evidence.get("sourceRevision"),
        "executableSha256": evidence.get("executableSha256"),
        "hostLibrarySha256": evidence.get("hostLibrarySha256"),
        "imageSha256": evidence.get("imageSha256"),
        "nativeExecutableSha256": evidence.get("nativeExecutableSha256"),
    }, failures


def exercise(evidence_name: str, directory: Path) -> dict[str, Any]:
    return load_evidence(directory, evidence_name).get("exercise", {})


def terminal_is_accepted(playthrough: dict[str, Any]) -> bool:
    terminal_state = playthrough.get('terminalState')
    terminal_event = playthrough.get('terminalEvent')
    return (terminal_state == 5 and terminal_event == 'state-five-return') or (
        terminal_state == 2
        and terminal_event == 'return'
        and playthrough.get('postEncounterCompleted') is True
    )


def playthrough_specifications(
    directory: Path,
) -> tuple[
    dict[str, tuple[str, list[tuple[bool, str]]]],
    dict[str, list[str]],
    dict[int, str],
]:
    """Return full-playthrough gates found in the evidence set."""
    specifications = {}
    failures = {}
    scenarios: dict[int, str] = {}
    for path in sorted(directory.glob("*playthrough-runtime.json")):
        try:
            evidence = load_evidence(directory, path.name)
            playthrough = evidence.get("playthrough")
            if not isinstance(playthrough, dict):
                raise ValueError("playthrough object is missing")
            scenario = playthrough.get("scenario")
            if (
                not isinstance(scenario, int)
                or scenario < 0
                or scenario >= SCENARIO_COUNT
            ):
                raise ValueError("playthrough scenario index is invalid")
        except (OSError, ValueError, json.JSONDecodeError) as error:
            failures[path.name] = [str(error)]
            continue

        if scenario in scenarios:
            failures.setdefault("playthrough-duplicates", []).append(
                f"scenario {scenario} is covered by {scenarios[scenario]} and {path.name}"
            )
            continue
        scenarios[scenario] = path.name
        exercise_value = evidence.get("exercise", {})
        terminal_state = playthrough.get("terminalState")
        terminal_event = playthrough.get("terminalEvent")
        native_terminal_accepted = (
            terminal_state == 5 and terminal_event == "state-five-return"
        ) or (
            terminal_state == 2
            and terminal_event == "return"
            and playthrough.get("postEncounterCompleted") is True
        )
        predicates = [
            (
                exercise_value.get("playthrough") is True
                or exercise_value.get("loadedBattle") is True,
                "playthrough exercise absent",
            ),
            (terminal_state in (2, 3, 5), "terminal battle state absent"),
            (
                isinstance(playthrough.get("attackCount"), int)
                and playthrough["attackCount"] >= 1,
                "playthrough contains no real attack",
            ),
            (
                isinstance(playthrough.get("playerActions"), int)
                and playthrough["playerActions"] >= 1,
                "playthrough contains no player action",
            ),
        ]
        predicates.extend([
            (
                native_terminal_accepted,
                'authoritative native battle return absent',
            ),
            (
                isinstance(playthrough.get('objectiveUnits'), list)
                and len(playthrough.get('objectiveUnits')) > 0
                and isinstance(playthrough.get('defeatedObjectiveUnits'), list)
                and all(
                    unit in playthrough.get('defeatedObjectiveUnits')
                    for unit in playthrough.get('objectiveUnits')
                )
                and playthrough.get('objectivesSatisfied') is True,
                'scenario objectives were not all defeated',
            ),
        ])
        specifications[f"playthrough-scenario-{scenario}"] = (path.name, predicates)
    return specifications, failures, scenarios


def scenario_coverage(
    directory: Path,
    scenario_files: dict[int, str],
    gates: dict[str, Any],
) -> tuple[list[dict[str, Any]], dict[str, list[int]]]:
    rows: list[dict[str, Any]] = []
    missing: list[int] = []
    invalid: list[int] = []
    failed: list[int] = []
    for scenario in range(SCENARIO_COUNT):
        name = scenario_files.get(scenario)
        gate = gates.get(f'playthrough-scenario-{scenario}', {})
        if name is None:
            missing.append(scenario)
            rows.append({
                'scenario': scenario,
                'state': 'missing',
                'evidence': None,
                'gatePass': False,
            })
            continue
        try:
            evidence = load_evidence(directory, name)
            playthrough = evidence.get('playthrough', {})
            exercise_value = evidence.get('exercise', {})
            state = 'verified' if gate.get('pass') is True else 'failed'
            rows.append({
                'scenario': scenario,
                'state': state,
                'evidence': name,
                'gatePass': state == 'verified',
                'story': exercise_value.get('story') is True,
                'battle': exercise_value.get('playthrough') is True,
                'terminal': terminal_is_accepted(playthrough),
                'realAttack': (
                    isinstance(playthrough.get('attackCount'), int)
                    and playthrough['attackCount'] >= 1
                ),
                'playerAction': (
                    isinstance(playthrough.get('playerActions'), int)
                    and playthrough['playerActions'] >= 1
                ),
                'objectives': playthrough.get('objectivesSatisfied') is True,
            })
            if state == 'failed':
                failed.append(scenario)
        except (OSError, ValueError, json.JSONDecodeError):
            invalid.append(scenario)
            rows.append({
                'scenario': scenario,
                'state': 'invalid',
                'evidence': name,
                'gatePass': False,
            })
    return rows, {
        'missing': missing,
        'invalid': invalid,
        'failed': failed,
    }


def identity_groups(gates: dict[str, Any]) -> tuple[dict[str, Any], list[str]]:
    '''Validate binary identity per source revision, not across history.'''
    revisions: dict[str, list[tuple[str, dict[str, Any]]]] = {}
    for gate, summary in gates.items():
        revision = summary.get('sourceRevision')
        key = revision if isinstance(revision, str) and revision else '<unknown>'
        revisions.setdefault(key, []).append((gate, summary))

    fields = (
        ('executableSha256', 'readable executable'),
        ('hostLibrarySha256', 'readable host library'),
        ('imageSha256', 'mapped image'),
        ('nativeExecutableSha256', 'native executable'),
    )
    groups: dict[str, Any] = {}
    failures: list[str] = []
    for revision in sorted(revisions):
        rows = revisions[revision]
        group: dict[str, Any] = {'gates': [gate for gate, _ in rows]}
        for field, label in fields:
            hashes = {summary.get(field) for _, summary in rows}
            if None in hashes:
                missing = sorted(
                    gate for gate, summary in rows if not summary.get(field)
                )
                missed = ', '.join(missing)
                failures.append(
                    f'{revision}: {label} hash is missing from {missed}'
                )
            values = {value for value in hashes if isinstance(value, str) and value}
            if len(values) > 1:
                failures.append(f'{revision}: {label} hashes differ')
            group[field] = (
                next(iter(values)) if len(values) == 1 and None not in hashes else None
            )
        groups[revision] = group
    return groups, failures


def checkpoint_slots_by_scenario(slot_map: dict[str, Any]) -> dict[int, list[int]]:
    result: dict[int, list[int]] = {}
    slots = slot_map.get('slots')
    if not isinstance(slots, list):
        raise ValueError('slot map has no slots list')
    for row in slots:
        if not isinstance(row, dict):
            raise ValueError('slot map row is not an object')
        scenario = row.get('sequenceIndex')
        ui_slot = row.get('uiSlot')
        if not isinstance(scenario, int) or not 0 <= scenario < SCENARIO_COUNT:
            raise ValueError('slot map sequence index is invalid')
        if not isinstance(ui_slot, int) or ui_slot < 1:
            raise ValueError('slot map UI slot is invalid')
        result.setdefault(scenario, []).append(ui_slot)
    for ui_slots in result.values():
        ui_slots.sort()
    return result


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--native-directory", type=Path, required=True)
    parser.add_argument("--verification-directory", type=Path, default=DEFAULT_VERIFICATION)
    parser.add_argument("--slot-map", type=Path, default=DEFAULT_SLOT_MAP)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()

    verification = args.verification_directory.resolve()
    native_directory = args.native_directory.resolve()
    failures: dict[str, list[str]] = {}
    gates: dict[str, Any] = {}

    app_exercise = exercise("application-menu-extensions-runtime.json", verification)
    attack_exercise = exercise("first-scenario-attack-runtime.json", verification)
    movement_exercise = exercise(
        "first-scenario-movement-cancel-runtime.json", verification
    )
    environment_exercise = exercise("environment-dialog-runtime.json", verification)
    persistence_exercise = exercise("save-load-information-runtime.json", verification)
    audio_evidence = load_evidence(verification, "first-scenario-audio-runtime.json")
    audio_requests = audio_evidence.get("audioRequests", {})

    specifications = {
        "application-menu-extensions": (
            "application-menu-extensions-runtime.json",
            [(app_exercise.get("applicationMenuExtensions") is True, "extension gate absent")],
        ),
        "first-scenario-attack": (
            "first-scenario-attack-runtime.json",
            [
                (attack_exercise.get("story") is True, "story gate absent"),
                (attack_exercise.get("unitAction") is True, "unit action gate absent"),
                (attack_exercise.get("attack") is True, "attack gate absent"),
            ],
        ),
        "first-scenario-movement-cancel": (
            "first-scenario-movement-cancel-runtime.json",
            [
                (movement_exercise.get("movement") is True, "movement gate absent"),
                (
                    movement_exercise.get("movementCancel") is True,
                    "movement cancellation gate absent",
                ),
            ],
        ),
        "first-scenario-audio": (
            "first-scenario-audio-runtime.json",
            [
                (
                    isinstance(audio_requests.get("eventCount"), int)
                    and audio_requests["eventCount"] > 0,
                    "audio request trace absent",
                ),
                (
                    isinstance(audio_requests.get("soundRequestCount"), int)
                    and audio_requests["soundRequestCount"] > 0,
                    "sound requests absent",
                ),
                (
                    isinstance(audio_requests.get("cdPlayTracks"), list)
                    and len(audio_requests["cdPlayTracks"]) > 0,
                    "CD playback requests absent",
                ),
                (
                    isinstance(audio_requests.get("mciRequestCount"), int)
                    and audio_requests["mciRequestCount"] > 0,
                    "MCI requests absent",
                ),
                (
                    audio_requests.get("everyRequestMuted") is True,
                    "an audio request escaped mute",
                ),
            ],
        ),
        "environment-dialog": (
            "environment-dialog-runtime.json",
            [
                (
                    environment_exercise.get("environmentStateApplied") is True,
                    "environment state was not applied",
                ),
                (
                    environment_exercise.get("environmentStateRestored") is True,
                    "environment state was not restored",
                ),
            ],
        ),
        "save-load-information": (
            "save-load-information-runtime.json",
            [
                (persistence_exercise.get("loadProgressDialog") is True, "load dialog absent"),
                (persistence_exercise.get("loadGame") is True, "load gate absent"),
                (persistence_exercise.get("saveGame") is True, "save gate absent"),
                (
                    isinstance(persistence_exercise.get("informationMenus"), int)
                    and persistence_exercise["informationMenus"] >= 7,
                    "information menu coverage below seven commands",
                ),
            ],
        ),
    }

    for slot in range(10):
        name = f"load-slot-{slot}-runtime.json"
        slot_exercise = exercise(name, verification)
        specifications[f"save-slot-{slot + 1}"] = (
            name,
            [
                (slot_exercise.get("loadGame") is True, "slot was not loaded"),
                (slot_exercise.get("loadSlotIndex") == slot, "slot index mismatch"),
            ],
        )

    playthrough_gates, playthrough_failures, scenario_files = playthrough_specifications(
        verification
    )
    specifications.update(playthrough_gates)
    failures.update(playthrough_failures)

    for gate, (name, predicates) in specifications.items():
        summary, gate_failures = audit_gate(verification, name, predicates)
        gates[gate] = summary
        if gate_failures:
            failures[gate] = gate_failures

    identities, identity_failures = identity_groups(gates)
    if identity_failures:
        failures["binary-identity"] = identity_failures

    stage_maps: list[dict[str, str]] = []
    if not native_directory.is_dir():
        failures.setdefault("native-assets", []).append("native directory is missing")
    else:
        for path in sorted(native_directory.iterdir()):
            match = re.fullmatch(r"(?i)hm(\d{2})\.e5", path.name)
            if match and path.is_file():
                stage_maps.append({"index": str(int(match.group(1))), "file": path.name})
        if len(stage_maps) != 58:
            failures.setdefault("native-assets", []).append(
                f"expected 58 HM stage maps, found {len(stage_maps)}"
            )

    scenarios, scenario_summary = scenario_coverage(
        verification, scenario_files, gates
    )
    checkpoint_sources: dict[int, list[int]] = {}
    try:
        slot_map_path = args.slot_map.resolve()
        slot_map = load_evidence(slot_map_path.parent, slot_map_path.name)
        checkpoint_sources = checkpoint_slots_by_scenario(slot_map)
    except (OSError, ValueError, json.JSONDecodeError) as error:
        failures.setdefault('native-checkpoints', []).append(str(error))
    for row in scenarios:
        row['nativeCheckpointSlots'] = checkpoint_sources.get(
            row['scenario'], []
        )
    report = {
        'coverage': {
            'scenarioCount': SCENARIO_COUNT,
            'verifiedScenarioCount': sum(
                row['state'] == 'verified' for row in scenarios
            ),
            'missingScenarioCount': len(scenario_summary['missing']),
            'invalidScenarioCount': len(scenario_summary['invalid']),
            'failedScenarioCount': len(scenario_summary['failed']),
            'missingScenarios': scenario_summary['missing'],
            'invalidScenarios': scenario_summary['invalid'],
            'failedScenarios': scenario_summary['failed'],
            'scenarios': scenarios,
        },
        "schemaVersion": 1,
        "suite": "runtime-acceptance-audit",
        "baseRuntimeGatesPass": not failures,
        "failureCount": sum(len(items) for items in failures.values()),
        "failures": failures,
        "gates": gates,
        "performance": {
            "gateCount": len(gates),
            "gatesWithRecordedDuration": sum(
                1
                for summary in gates.values()
                if isinstance(summary.get("elapsedSeconds"), (int, float))
            ),
            "recordedGateSeconds": round(
                sum(
                    summary["elapsedSeconds"]
                    for summary in gates.values()
                    if isinstance(summary.get("elapsedSeconds"), (int, float))
                ),
                3,
            ),
        },
        "binaryIdentityBySourceRevision": identities,
        "checkpointCoverage": {
            "scenarioCount": len(checkpoint_sources),
            "scenarios": [
                {
                    "scenario": scenario,
                    "uiSlots": checkpoint_sources[scenario],
                }
                for scenario in sorted(checkpoint_sources)
            ],
            "scope": "native save entry only; not a complete playthrough",
        },
        "campaign": {
            "stageMapResourceCount": len(stage_maps),
            "stageMapResources": stage_maps,
            "fullyVerifiedPlaythroughCount": sum(
                1
                for gate, summary in gates.items()
                if gate.startswith("playthrough-scenario-")
                and summary.get("pass") is True
            ),
            "completionClaim": all(
                gates.get(f"playthrough-scenario-{scenario}", {}).get("pass")
                is True
                for scenario in range(SCENARIO_COUNT)
            ),
            "remainingScope": "complete story, objectives, battle AI, rendering, audio and transitions for every stage",
        },
    }
    text = json.dumps(report, ensure_ascii=False, indent=2) + "\n"
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(text, encoding="utf-8")
    print(text, end="")
    return 0 if not failures else 1


if __name__ == "__main__":
    raise SystemExit(main())
