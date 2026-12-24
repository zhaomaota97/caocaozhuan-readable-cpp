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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_record_comparison.tsv"
NATIVE_SOURCE = ROOT / "tools" / "unit_record_comparison_native.js"
REFERENCE = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
    with Path(path).open(newline="", encoding="utf-8") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    vectors = []
    for row in rows:
        def unit(prefix):
            return {
                "unitClass": int(row[f"{prefix}_class"]),
                "byteTwo": int(row[f"{prefix}_byte2"]),
                "byteThree": int(row[f"{prefix}_byte3"]),
                "dwordFour": int(row[f"{prefix}_dword4"], 16),
                "dwordEight": int(row[f"{prefix}_dword8"], 16),
            }
        vectors.append({
            "name": row["name"],
            "mode": int(row["mode"], 0),
            "first": unit("first"),
            "second": unit("second"),
        })
    return vectors


def reference_digest():
    data = json.loads(REFERENCE.read_text(encoding="utf-8"))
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
        device.resume(pid)
        if not finished.wait(60):
            raise TimeoutError("unit-record comparison worker did not finish")
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError("unit-record comparison worker returned no rows")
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
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    if not vectors:
        raise ValueError("unit-record comparison vector file is empty")
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
        capture_output=True, text=True, encoding="utf-8")
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual == expected:
                continue
            print("FAIL:", vectors[index]["name"])
            print("C++:   ", actual)
            print("native:", expected)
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
            "suite": "unit-record-comparison",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "snapshotCount": len(cxx_rows),
            "outputSha256": output_digest,
            "functions": ["0x004671A5"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(cxx_rows)} unit-record comparisons match")
    print(f"output sha256: {output_digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
