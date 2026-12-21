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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_display.tsv"
NATIVE_SOURCE = ROOT / "tools" / "dialog_display_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_hex(value):
    return int(value, 16)


def parse_bytes(value):
    return [int(value[index:index + 2], 16)
            for index in range(0, len(value), 2)]


def load_vectors(path):
    required = {
        "name", "function", "action_index", "flags", "global_mode", "width",
        "height", "camera_x", "camera_y", "viewport_x", "viewport_y",
        "unit_index", "unit_state", "coordinate", "status_class", "status_x",
        "status_y", "fixed_zero", "action_mode", "action_flags",
        "record_width", "lookup_null", "status_null", "special_prev_match",
        "record_prev_match", "initial_special_flip", "initial_record_flip",
        "text_hex", "consume_hex",
    }
    result = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if not required.issubset(reader.fieldnames or []):
            raise ValueError("dialog-display vector has missing columns")
        for row in reader:
            result.append({
                "name": row["name"],
                "function": row["function"],
                "actionIndex": parse_hex(row["action_index"]),
                "flags": parse_hex(row["flags"]),
                "globalMode": parse_hex(row["global_mode"]),
                "width": parse_hex(row["width"]),
                "height": parse_hex(row["height"]),
                "cameraX": parse_hex(row["camera_x"]),
                "cameraY": parse_hex(row["camera_y"]),
                "viewportX": parse_hex(row["viewport_x"]),
                "viewportY": parse_hex(row["viewport_y"]),
                "unitIndex": parse_hex(row["unit_index"]),
                "unitState": parse_hex(row["unit_state"]),
                "coordinate": parse_hex(row["coordinate"]),
                "statusClass": parse_hex(row["status_class"]),
                "statusX": parse_hex(row["status_x"]),
                "statusY": parse_hex(row["status_y"]),
                "fixedZero": parse_hex(row["fixed_zero"]),
                "actionMode": parse_hex(row["action_mode"]),
                "actionFlags": parse_hex(row["action_flags"]),
                "recordWidth": parse_hex(row["record_width"]),
                "lookupNull": parse_hex(row["lookup_null"]),
                "statusNull": parse_hex(row["status_null"]),
                "specialPrevMatch": parse_hex(row["special_prev_match"]),
                "recordPrevMatch": parse_hex(row["record_prev_match"]),
                "initialSpecialFlip": parse_hex(row["initial_special_flip"]),
                "initialRecordFlip": parse_hex(row["initial_record_flip"]),
                "text": parse_bytes(row["text_hex"]),
                "consume": parse_bytes(row["consume_hex"]),
            })
    if not result:
        raise ValueError("dialog-display vector file is empty")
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
        if not finished.wait(60):
            raise RuntimeError("dialog-display worker produced no snapshot")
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
                start = max(0, mismatch - 140)
                print(f"mismatch at row {index}, character {mismatch}")
                print("C++:    " + actual[start:mismatch + 280])
                print("native: " + expected[start:mismatch + 280])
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
            "suite": "dialog-display",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0042CB6D", "0x0042D5F1"],
        }, indent=2) + chr(10), encoding="utf-8")
    print(f"PASS: {len(vectors)} dialog-display snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
