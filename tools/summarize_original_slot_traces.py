#!/usr/bin/env python3
"""Summarize original load traces into a stable save-slot to sequence map."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
from pathlib import Path
from typing import Any


SLOT_TRACE = re.compile(r"slot-map-(?P<slot>\d+)\.jsonl\Z")


def digest(path: Path) -> str:
    result = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(chunk)
    return result.hexdigest()


def evidence_events(path: Path) -> list[dict[str, Any]]:
    events: list[dict[str, Any]] = []
    with path.open("r", encoding="utf-8-sig") as stream:
        for line_number, line in enumerate(stream, 1):
            if not line.strip():
                continue
            try:
                event = json.loads(line)
            except json.JSONDecodeError as error:
                raise ValueError(f"{path}:{line_number}: {error}") from error
            if isinstance(event, dict):
                events.append(event)
    return events


def confirmation_text(events: list[dict[str, Any]]) -> str | None:
    for event in events:
        message = event.get("message", {})
        if (
            message.get("type") != "automation"
            or message.get("action") != "confirmation"
        ):
            continue
        result = message.get("result", {})
        for child in result.get("children", []):
            if child.get("id") == 1332 and isinstance(child.get("text"), str):
                return child["text"]
    return None


def sequence_transition(
    events: list[dict[str, Any]],
) -> tuple[dict[str, Any] | None, dict[str, Any] | None]:
    load_leave = None
    refresh_leave = None
    for event in events:
        message = event.get("message", {})
        if message.get("type") != "send":
            continue
        payload = message.get("payload", {})
        if payload.get("type") == "sequence-load-leave":
            load_leave = payload
        elif payload.get("type") == "sequence-refresh-leave":
            refresh_leave = payload
    return load_leave, refresh_leave


def summarize(path: Path, slot: int) -> dict[str, Any]:
    events = evidence_events(path)
    load_leave, refresh_leave = sequence_transition(events)
    final_event = refresh_leave or load_leave
    if final_event is None:
        raise ValueError(f"{path}: no sequence load/refresh leave event")
    state = final_event.get("state", {})
    engine_bytes = state.get("engineBytes")
    if (
        not isinstance(engine_bytes, list)
        or len(engine_bytes) <= 7
        or not isinstance(engine_bytes[7], int)
    ):
        raise ValueError(f"{path}: engine byte 7 is absent")

    selector = engine_bytes[7]
    chapter = selector // 20
    local = (selector % 20) // 2
    sequence_index = chapter * 10 + local
    sequence_prefix = "S" if selector & 1 else "R"
    return {
        "uiSlot": slot,
        "traceFile": path.name,
        "traceSha256": digest(path),
        "confirmationText": confirmation_text(events),
        "engineByte7": selector,
        "sequenceIndex": sequence_index,
        "sequenceName": f"{sequence_prefix}_{sequence_index:02d}.EEX",
        "loadResult": load_leave.get("result") if load_leave else None,
        "refreshResult": refresh_leave.get("result") if refresh_leave else None,
        "pending": state.get("pending"),
    }


def build_summary(directory: Path) -> dict[str, Any]:
    slots = []
    for path in sorted(directory.iterdir()):
        match = SLOT_TRACE.fullmatch(path.name)
        if match and path.is_file():
            slots.append(summarize(path, int(match.group("slot"))))
    slots.sort(key=lambda row: row["uiSlot"])
    if not slots:
        raise ValueError(f"no slot-map-N.jsonl traces in {directory}")
    return {
        "schemaVersion": 1,
        "suite": "original-save-slot-sequence-map",
        "slots": slots,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--trace-directory", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    summary = build_summary(args.trace_directory.resolve())
    text = json.dumps(summary, ensure_ascii=False, indent=2) + "\n"
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(text, encoding="utf-8")
    print(text, end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
