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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "item_use_presentation.tsv"
NATIVE_SOURCE = ROOT / "tools" / "item_use_presentation_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
    rows = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter=chr(9)):
            rows.append({
                "name": row["name"],
                "item": int(row["item"], 16),
                "variant": int(row["variant"], 16),
                "config": int(row["config"], 16),
                "availability": int(row["availability"], 16),
                "classIndex": int(row["class_index"], 16),
                "mapWidth": int(row["map_width"], 16),
                "mapHeight": int(row["map_height"], 16),
                "condition": int(row["condition"], 16),
            })
    return rows


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, cwd, timeout):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get(
                "description", "native worker failed"))
            finished.set()
            return
        payload = message.get("payload", {})
        if payload.get("error"):
            errors.append(payload["error"])
            finished.set()
        elif payload.get("done"):
            payloads.append(payload)
            finished.set()

    source = NATIVE_SOURCE.read_text(encoding="utf-8").replace(
        "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio="pipe")
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on("message", on_message)
        script.load()
        if not finished.wait(timeout):
            raise TimeoutError("native item-use worker produced no snapshot")
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]["rows"], payloads[0]["events"]
    finally:
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass
        if session is not None:
            try:
                session.detach()
            except frida.InvalidOperationError:
                pass


def run_cxx(probe, vectors_path):
    process = subprocess.run(
        [str(probe), str(vectors_path)], text=True, capture_output=True,
        check=False)
    if process.returncode != 0:
        raise RuntimeError(process.stderr or process.stdout or "probe failed")
    events = process.stderr.splitlines()
    return process.stdout.splitlines(), events


def text_difference(native, cxx):
    limit = min(len(native), len(cxx))
    for index in range(limit):
        if native[index] != cxx[index]:
            start = max(0, index - 80)
            return ("character " + str(index) + "\nnative: " +
                    native[start:index + 180] + "\ncxx:    " +
                    cxx[start:index + 180])
    if len(native) != len(cxx):
        return "length differs: native=" + str(len(native)) + " cxx=" + str(len(cxx))
    return "no character difference"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe", type=Path, required=True)
    parser.add_argument("--working-directory", type=Path)
    parser.add_argument("--cxx-probe", type=Path, required=True)
    parser.add_argument("--vectors", type=Path, default=DEFAULT_VECTORS)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--timeout", type=int, default=30)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows, native_events = run_native(
        vectors, executable, cwd, args.timeout)
    cxx_rows, cxx_events = run_cxx(probe, vectors_path)
    if len(native_rows) != len(cxx_rows):
        raise RuntimeError("row count mismatch")
    for index, (native, cxx) in enumerate(zip(native_rows, cxx_rows)):
        if native != cxx:
            name = vectors[index]["name"]
            raise RuntimeError(
                "snapshot " + str(index + 1) + " differs\nnative: " + native +
                "\ncxx:    " + cxx + "\n" + name + " event difference: " +
                text_difference(native_events[index], cxx_events[index]))
        if native_events[index] != cxx_events[index]:
            raise RuntimeError(
                vectors[index]["name"] + " event difference: " +
                text_difference(native_events[index], cxx_events[index]))

    output_digest = hashlib.sha256(
        ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
    report = {
        "schemaVersion": 1,
        "suite": "item-use-presentation",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "vectorCount": len(vectors),
        "snapshots": [
            {"name": vector["name"], "row": row,
             "eventHash": hashlib.sha256(event.encode("utf-8")).hexdigest()}
            for vector, row, event in zip(vectors, cxx_rows, cxx_events)
        ],
        "outputSha256": output_digest,
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + "\n",
                               encoding="utf-8")
    print("PASS: item-use presentation native differential")
    print("snapshots: " + str(len(vectors)))
    print("output sha256: " + output_digest)


if __name__ == "__main__":
    raise SystemExit(main())
