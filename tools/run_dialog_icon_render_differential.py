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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_icon_render.tsv"
NATIVE_SOURCE = ROOT / "tools" / "dialog_icon_render_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
    result = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            def u32(key):
                return int(row[key], 16)

            result.append({
                "name": row["case"],
                "function": row["function"],
                "receiver_y": u32("receiver_y"),
                "bitmap_x": u32("bitmap_x"),
                "unit": u32("unit"),
                "side": u32("side"),
                "action": u32("action"),
                "direction": u32("direction"),
                "action_class": u32("action_class"),
            })
    if not result:
        raise ValueError("dialog-icon vector file is empty")
    return result


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native_batch(vectors, executable, working_directory):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or
                          message.get("description", "native worker failed"))
        elif message.get("type") == "send":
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
        if not finished.wait(30):
            raise RuntimeError("dialog-icon worker produced no snapshot")
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError("dialog-icon worker returned no rows")
        return payloads[0]["rows"]
    finally:
        if session is not None:
            session.detach()
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass


def run_native(vectors, executable, working_directory):
    rows = []
    for vector in vectors:
        try:
            rows.extend(run_native_batch([vector], executable,
                                         working_directory))
        except Exception as error:
            raise RuntimeError(f"{vector['name']}: {error}") from error
    return rows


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
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, working_directory)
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
            "suite": "dialog-icon-render",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x00443CE6", "0x00443D8D", "0x00444243",
                          "0x00448524", "0x00444CCF", "0x00444BBF",
                          "0x00444DAD", "0x00444939", "0x00444A7C",
                          "0x00443DFF", "0x00443F51", "0x004440F1",
                          "0x004442EA", "0x00444496", "0x004446D1",
                          "0x00444EEA", "0x00445943"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} dialog-icon snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
