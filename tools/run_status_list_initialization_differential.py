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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_list_initialization.tsv"
DEFAULT_SOURCE = ROOT / "tools" / "status_list_initialization_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_signed_hex(text):
    value = int(text, 16)
    return value - 0x100000000 if value & 0x80000000 else value


def parse_list(text):
    return [int(value, 16) for value in text.split(",")]


def load_vectors(path):
    with Path(path).open(newline="", encoding="utf-8") as stream:
        rows = []
        for row in csv.DictReader(stream, delimiter="\t"):
            rows.append({
                "name": row["case"],
                "left": parse_signed_hex(row["left"]),
                "right": parse_signed_hex(row["right"]),
                "numberWidth": parse_signed_hex(row["number_width"]),
                "levelWidth": parse_signed_hex(row["level_width"]),
                "modes": [int(value, 16) for value in row["row_modes"]],
                "types": [int(value, 16) for value in row["row_types"]],
                "indexes": parse_list(row["row_indexes"]),
                "rounds": parse_list(row["row_rounds"]),
            })
    if not rows:
        raise ValueError("status-list vector file is empty")
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(source, vectors, executable, working_directory):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or
                          message.get("description", "native worker failed"))
            finished.set()
        elif message.get("type") == "send":
            payload = message.get("payload", {})
            if "error" in payload:
                errors.append(payload["error"])
            elif payload.get("done"):
                payloads.append(payload)
            finished.set()

    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio="pipe")
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source.replace(
            "__VECTORS__", json.dumps(vectors, separators=(",", ":"))))
        script.on("message", on_message)
        script.load()
        if not finished.wait(30):
            raise RuntimeError("status-list worker timeout")
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError("status-list worker returned no rows")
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
    parser.add_argument("--source", type=Path, default=DEFAULT_SOURCE)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(
        args.source.resolve().read_text(encoding="utf-8"), vectors,
        executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True, capture_output=True,
        text=True, encoding="utf-8")
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f"mismatch at vector {index}")
                print("C++:    " + actual)
                print("native: " + expected)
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
            "suite": "status-list-initialization",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": sha256(probe),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0041A518"],
        }, indent=2) + "\n", encoding="utf-8")
    print("PASS: " + str(len(vectors)) +
          " status-list initialization snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
