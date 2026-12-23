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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_range_propagation.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_range_propagation_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_hex(value):
  return int(value, 16)


def parse_bytes(value):
  return [int(value[index:index + 2], 16)
          for index in range(0, len(value), 2)]


def parse_actions(value):
  if value == "-":
    return []
  return [int(item, 16) for item in value.split(",")]


def load_vectors(path):
  result = []
  with path.open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["case"],
          "width": parse_hex(row["width"]),
          "height": parse_hex(row["height"]),
          "startX": parse_hex(row["start_x"]),
          "startY": parse_hex(row["start_y"]),
          "budget": parse_hex(row["budget"]),
          "flags": parse_hex(row["flags"]),
          "referenceX": parse_hex(row["ref_x"]),
          "referenceY": parse_hex(row["ref_y"]),
          "adjacencyMode": parse_hex(row["adjacency"]),
          "selfGroup": parse_hex(row["self_group"]),
          "canLeaveZone": parse_hex(row["can_leave"]),
          "occupants": parse_bytes(row["occupants"]),
          "tileCodes": parse_bytes(row["tile_codes"]),
          "costs": parse_bytes(row["costs"]),
          "adjacent": parse_bytes(row["adjacent"]),
          "groups": parse_bytes(row["groups"]),
          "classes": parse_bytes(row["classes"]),
          "enabledActions": parse_actions(row["enabled"]),
          "stateAvailable": parse_hex(row["state_available"]),
          "recordLimit": parse_hex(row["record_limit"]),
          "movementLimit": parse_hex(row["movement_limit"]),
          "initialStatus": 0,
      })
  if not result:
    raise ValueError("action range propagation vector file is empty")
  return result


def reference_digest():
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
      raise RuntimeError("action range propagation worker produced no snapshot")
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
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        print("mismatch at row " + str(index))
        print("C++:    " + cxx_rows[index][:1000])
        print("native: " + native_rows[index][:1000])
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-range-propagation",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
      "vectorCount": len(vectors),
      "snapshotCount": len(cxx_rows),
      "outputSha256": output_digest,
      "functions": ["0x00438308"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
  print("PASS: " + str(len(cxx_rows)) +
        " action range propagation snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
