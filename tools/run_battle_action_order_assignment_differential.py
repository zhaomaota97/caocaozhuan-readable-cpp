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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "battle_action_order_assignment.tsv"
NATIVE_SOURCE = ROOT / "tools" / "battle_action_order_assignment_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_u32(text):
    return int(text, 16) if text not in ("", "-") else 0


def parse_set(text):
    return [parse_u32(value) for value in text.split(",")
            if value and value != "-"]


def parse_pairs(text):
    result = {}
    for entry in text.split(","):
        if not entry or entry == "-":
            continue
        index, value = entry.split(":")
        result[str(parse_u32(index))] = parse_u32(value)
    return result


def parse_coordinates(text):
    result = {}
    for entry in text.split(","):
        if not entry or entry == "-":
            continue
        index, x, y = entry.split(":")
        result[str(parse_u32(index))] = parse_u32(x) | (parse_u32(y) << 8)
    return result


def load_vectors(path):
    result = []
    with path.open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            result.append({
                "name": row["name"],
                "side": parse_u32(row["side"]),
                "configurations": parse_pairs(row["configurations"]),
                "initialOrders": parse_pairs(row["initial_orders"]),
                "coordinates": parse_coordinates(row["coordinates"]),
                "tileActions": parse_set(row["tile_actions"]),
                "affordable": parse_set(row["affordable"]),
                "actionRanges": parse_set(row["action_ranges"]),
                "actionClasses": parse_pairs(row["action_classes"]),
                "classified": parse_pairs(row["classified"]),
                "sourceClasses": parse_set(row["source_classes"]),
                "physicalClasses": parse_set(row["physical_classes"]),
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
    rows = []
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
        if "row" in payload:
            rows.append(payload["row"])
            if len(rows) == len(vectors):
                finished.set()
            return
        if "error" in payload:
            errors.append(payload["error"])
            finished.set()
        elif payload.get("done"):
            if len(rows) != len(vectors):
                errors.append(
                    f"native row count mismatch: {len(rows)} != {len(vectors)}")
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
            raise RuntimeError("battle-action-order worker produced no snapshot")
        if errors and len(rows) != len(vectors):
            raise RuntimeError(errors[0])
        return rows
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
                print("C++:    " + actual[start:mismatch + 400])
                print("native: " + expected[start:mismatch + 400])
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
            "suite": "battle-action-order-assignment",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0044DA7A"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} battle-action-order snapshots match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
