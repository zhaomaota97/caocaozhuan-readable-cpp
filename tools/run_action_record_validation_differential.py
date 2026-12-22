#!/usr/bin/env python3
"""Differentially verify native function 0x004684CC."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import threading

import frida


ROOT = Path(__file__).resolve().parents[1]
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_record_validation.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_record_validation_native.js"


def load_vectors(path: Path):
    result = []
    lines = path.read_text(encoding="utf-8").splitlines()
    if not lines:
        raise ValueError("action record validation vector file is empty")
    headers = lines[0].split("\t")
    for line in lines[1:]:
        if not line:
            continue
        values = line.split("\t")
        if len(values) != len(headers):
            raise ValueError(f"malformed vector row: {line!r}")
        row = dict(zip(headers, values))
        result.append({
            "name": row["name"],
            "action": int(row["action"], 16),
            "gate": int(row["gate"], 16),
            "measure": int(row["measure"], 16),
            "currentOld": int(row["current_old"], 16),
            "currentConfirm": int(row["current_confirm"], 16),
            "currentAfter": int(row["current_after"], 16),
            "band": int(row["band"], 16),
            "controllerField": int(row["controller_field"], 16),
            "lookup": int(row["lookup"], 16),
            "allocationCount": int(row["allocation_count"], 16),
            "itemCount": int(row["item_count"], 16),
            "selectedActions": [int(row["selected0"], 16),
                                int(row["selected1"], 16),
                                int(row["selected2"], 16)],
            "selectedCosts": [int(row["cost0"], 16),
                              int(row["cost1"], 16),
                              int(row["cost2"], 16)],
            "displayResult": int(row["display_result"], 16),
            "classIndex": int(row["class_index"], 16),
            "secondaryField": int(row["secondary_field"], 16),
            "fullSecondaryField": int(row["full_secondary_field"], 16),
        })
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
        if not finished.wait(30):
            raise RuntimeError("action record validation worker produced no snapshot")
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
                start = max(0, mismatch - 160)
                print(f"mismatch at row {index}, character {mismatch}")
                print("C++:    " + actual[start:mismatch + 320])
                print("native: " + expected[start:mismatch + 320])
                break
        if len(cxx_rows) != len(native_rows):
            print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
        return 1
    output_digest = hashlib.sha256(
        (chr(10).join(cxx_rows) + chr(10)).encode("utf-8")).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            "schemaVersion": 1,
            "suite": "action-record-validation",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x004684CC"],
        }, indent=2) + chr(10), encoding="utf-8")
    print(f"PASS: {len(vectors)} action record validation snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
