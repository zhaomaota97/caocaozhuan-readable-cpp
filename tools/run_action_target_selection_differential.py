#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_target_selection.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_target_selection_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_pairs(text):
    return [[int(token[:2], 16), int(token[2:4], 16)]
            for token in text.split(",") if token]


def parse_table(text):
    result = []
    for token in text.split(";"):
        if not token:
            continue
        coordinates, value = token.split("=", 1)
        result.append([int(coordinates[:2], 16),
                       int(coordinates[2:4], 16), int(value, 16)])
    return result


def parse_bytes(text):
    return [int(text[index:index + 2], 16)
            for index in range(0, len(text), 2)]


def load_vectors(path):
    required = {
        "name", "variant", "adjusted", "global", "selected", "targets",
        "cells", "occupants", "path", "source_class", "source_flags",
        "source_status", "source_mask_1e", "source_x", "source_y",
    }
    result = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if not required.issubset(reader.fieldnames or []):
            raise ValueError("action-target vector file has missing columns")
        for row in reader:
            result.append({
                "name": row["name"],
                "variant": int(row["variant"], 16),
                "adjusted": int(row["adjusted"], 16),
                "global": int(row["global"], 16),
                "selected": parse_pairs(row["selected"]),
                "targets": parse_table(row["targets"]),
                "cells": parse_table(row["cells"]),
                "occupants": parse_table(row["occupants"]),
                "path": parse_bytes(row["path"]),
                "sourceClass": int(row["source_class"], 16),
                "sourceFlags": int(row["source_flags"], 16),
                "sourceStatus": int(row["source_status"], 16),
                "sourceMask1e": int(row["source_mask_1e"], 16),
                "sourceX": int(row["source_x"], 16),
                "sourceY": int(row["source_y"], 16),
            })
    if not result:
        raise ValueError("action-target vector file is empty")
    return result


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, working_directory):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get(
                "description", "native worker failed"))
            finished.set()
            return
        if message.get("type") != "send":
            return
        payload = message.get("payload", {})
        if "progress" in payload:
            print(f"native: {payload['progress']}", flush=True)
            return
        if "trace" in payload:
            print(f"trace: {payload['trace']}", flush=True)
            return
        if "error" in payload:
            errors.append(payload["error"])
            finished.set()
        elif payload.get("done"):
            payloads.append(payload)
            finished.set()

    source = NATIVE_SOURCE.read_text(encoding="utf-8").replace(
        "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio="pipe")
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(60):
            raise RuntimeError("action-target worker produced no snapshot")
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]["rows"]
    finally:
        if session is not None:
            session.detach()
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe", type=Path, required=True)
    parser.add_argument("--working-directory", type=Path)
    parser.add_argument("--cxx-probe", type=Path, required=True)
    parser.add_argument("--vectors", type=Path, default=DEFAULT_VECTORS)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
        capture_output=True, text=True, encoding="utf-8")
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                mismatch = next(
                    (offset for offset, (left, right) in
                     enumerate(zip(actual, expected)) if left != right),
                    min(len(actual), len(expected)))
                start = max(0, mismatch - 120)
                print(f"mismatch at row {index}, character {mismatch}")
                print("C++:    " + actual[start:mismatch + 260])
                print("native: " + expected[start:mismatch + 260])
                break
        if len(cxx_rows) != len(native_rows):
            print(f"row count mismatch: C++={len(cxx_rows)} "
                  f"native={len(native_rows)}")
        return 1

    output_digest = hashlib.sha256(
        ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            "schemaVersion": 1,
            "suite": "action-target-selection",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0043D538"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} action-target snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
