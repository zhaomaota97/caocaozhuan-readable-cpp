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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_panel_secondary.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_panel_secondary_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
    result = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            result.append({
                "name": row["name"],
                "mode": int(row["mode"], 16),
                "special": int(row["special"], 16),
                "selectors": [int(row["selector0"], 16),
                              int(row["selector1"], 16),
                              int(row["selector2"], 16)],
                "attacks": [int(row["attack0"], 16),
                            int(row["attack1"], 16)],
                "movements": [int(row["move0"], 16),
                              int(row["move1"], 16)],
                "scores": [int(row["score0"], 16),
                           int(row["score1"], 16)],
                "attack_value": int(row["attack_value"], 16),
                "movement_value": int(row["move_value"], 16),
                "state": int(row["state"], 16),
                "marker_mask": int(row["marker_mask"], 16),
                "random": int(row["random"], 16),
                "byte5": int(row["byte5"], 16),
                "class_id": int(row["class"], 16),
                "binding": int(row["binding"], 16),
            })
    if not result:
        raise ValueError("action panel secondary vector file is empty")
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
            raise RuntimeError(
                "action panel secondary worker produced no snapshot")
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
            print(f"row count mismatch: C++={len(cxx_rows)} "
                  f"native={len(native_rows)}")
        return 1
    output_digest = hashlib.sha256(
        (chr(10).join(cxx_rows) + chr(10)).encode("utf-8")).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            "schemaVersion": 1,
            "suite": "action-panel-secondary",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x00405889"],
        }, indent=2) + chr(10), encoding="utf-8")
    print(f"PASS: {len(vectors)} action panel secondary snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
