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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_adjacent_unit_effect.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_adjacent_unit_effect_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_byte_array(text):
    return [int(text[index:index + 2], 16)
            for index in range(0, len(text), 2)]


def parse_word_array(text):
    return [int(text[index:index + 4], 16)
            for index in range(0, len(text), 4)]


def load_vectors(path):
    required = {
        "name", "source_x", "source_y", "source_group", "origin",
        "relative", "action_icon", "unit_class", "neighbors", "occupants",
        "classes", "groups", "configs",
    }
    result = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if not required.issubset(reader.fieldnames or []):
            raise ValueError("adjacent-unit vector file has missing columns")
        for row in reader:
            result.append({
                "name": row["name"],
                "sourceX": int(row["source_x"], 16),
                "sourceY": int(row["source_y"], 16),
                "sourceGroup": int(row["source_group"], 16),
                "origin": "0x" + row["origin"],
                "relative": int(row["relative"], 16),
                "actionIcon": int(row["action_icon"], 16),
                "unitClass": int(row["unit_class"], 16),
                "neighbors": parse_word_array(row["neighbors"]),
                "occupants": parse_byte_array(row["occupants"]),
                "classes": parse_byte_array(row["classes"]),
                "groups": parse_byte_array(row["groups"]),
                "configurations": parse_byte_array(row["configs"]),
            })
    if not result:
        raise ValueError("adjacent-unit vector file is empty")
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
            raise RuntimeError("adjacent-unit worker produced no snapshot")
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
            "suite": "action-adjacent-unit-effect",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0043D108"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} adjacent-unit snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
