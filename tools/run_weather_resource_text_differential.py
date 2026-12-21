#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "weather_resource_text.tsv"
NATIVE_SOURCE = ROOT / "tools" / "weather_resource_text_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00449EF0,)


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise ValueError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
    vectors = []
    with Path(path).open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            vectors.append({
                "name": row["case"],
                "weather": int(row["weather"], 16),
                "closeResult": int(row["close_result"], 16),
                "destroyResult": int(row["destroy_result"], 16),
            })
    if not vectors:
        raise ValueError("differential vector file is empty")
    return vectors


def run_native(vectors, executable, working_directory):
    try:
        import frida
    except ImportError as error:
        raise RuntimeError("Frida is required for native differential tests") from error
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get("type") == "error":
            errors.append(message.get("stack") or
                          message.get("description", "native worker failed"))
            finished.set()
        elif message.get("type") == "send":
            payloads.append(message.get("payload", {}))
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
            raise RuntimeError("weather resource worker produced no snapshot")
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
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path)
    digest = sha256(executable)
    if digest != reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, working_directory)
    completed = subprocess.run(
        [str(probe), str(vectors_path)], check=True,
        capture_output=True, text=True, encoding="utf-8")
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
            if actual != expected:
                print(f"mismatch at row {index}: {vectors[index]['name']}")
                print("C++:    " + actual)
                print("native: " + expected)
                break
        if len(cxx_rows) != len(native_rows):
            print(f"row count mismatch: C++={len(cxx_rows)} "
                  f"native={len(native_rows)}")
        return 1

    output_digest = hashlib.sha256(
        ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
    report = {
        "schemaVersion": 1,
        "suite": "weather-resource-text",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + "\n",
                               encoding="utf-8")
    print(f"PASS: {len(vectors)} weather resource snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
