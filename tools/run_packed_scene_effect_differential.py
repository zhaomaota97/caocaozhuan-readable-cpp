#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "packed_scene_effect.tsv"
NATIVE_SOURCE = ROOT / "tools" / "packed_scene_effect_native.js"
REFERENCE = ROOT / "reference" / "manifests" / "reference-modules.json"


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
    with Path(path).open(newline="", encoding="utf-8") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    result = []
    for row in rows:
        result.append({
            "name": row["name"],
            "selectors": [int(row[key], 16) for key in
                          ("first", "second", "effect", "center")],
            "mapWidth": int(row["map_width"], 16),
            "mapHeight": int(row["map_height"], 16),
            "originLow": int(row["origin_low"], 16),
            "originHigh": int(row["origin_high"], 16),
            "appendResult": int(row["append_result"], 16),
            "expected": row["expected"],
        })
    return result


def reference_digest():
    data = json.loads(REFERENCE.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, working_directory):
    import frida

    done = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or message.get(
                "description", "native worker failed"))
            done.set()
        elif message.get("type") == "send":
            payload = message.get("payload", {})
            if "stage" in payload:
                print("native stage:", payload["stage"], flush=True)
            if "callback" in payload:
                print("native callback:", payload["callback"], flush=True)
            if "progress" in payload:
                print("native progress:", payload["progress"], flush=True)
            if "error" in payload:
                errors.append(payload["error"])
                done.set()
            elif payload.get("done"):
                payloads.append(payload)
                done.set()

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
        if not done.wait(60):
            raise TimeoutError("packed scene effect worker did not finish")
        if errors:
            raise RuntimeError(errors[0])
        if not payloads:
            raise RuntimeError("packed scene effect worker returned no rows")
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
    if len(vectors) != 16:
        raise ValueError("packed scene effect vector count is not sixteen")
    digest_value = digest(executable)
    if digest_value != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run([str(probe), str(vectors_path)], check=True,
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
        raise RuntimeError("native and C++ packed scene effect rows differ")

    for vector, row in zip(vectors, cxx_rows):
        if vector["expected"] == "PENDING":
            print("snapshot[" + vector["name"] + "]: " + row)
            continue
        expected = "name=" + vector["name"] + " " + vector["expected"]
        if row != expected:
            raise RuntimeError("vector expectation mismatch: " + vector["name"] +
                               "\nactual:   " + row + "\nexpected: " + expected)

    output_digest = hashlib.sha256(
        ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            "schemaVersion": 1,
            "suite": "packed-scene-effect",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest_value,
            "cxxProbeSha256": digest(probe),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0041405B"],
        }, indent=2) + "\n", encoding="utf-8")
    print("PASS: " + str(len(cxx_rows)) +
          " packed scene effect snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
