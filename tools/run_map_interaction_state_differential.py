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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_interaction_state.tsv"
FRIDA_SOURCE = ROOT / "tools" / "map_interaction_state_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["case"],
          "client": [int(row[key], 16) for key in (
              "client_left", "client_top", "client_right", "client_bottom")],
          "object": [int(row[key], 16) for key in (
              "mobile_left", "mobile_top", "width", "height",
              "origin_x", "origin_y")],
          "mouseX": int(row["mouse_x"], 16),
          "mouseY": int(row["mouse_y"], 16),
          "mapWidth": int(row["map_width"], 16),
          "mapHeight": int(row["map_height"], 16),
          "hitTest": int(row["hit"], 16),
          "active": int(row["active"], 16),
          "interaction": int(row["interaction"], 16),
      })
  if not result:
    raise ValueError("differential vector file is empty")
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
    if "progress" in payload:
      print("native progress:", payload["progress"], flush=True)
    elif "error" in payload:
      errors.append(payload["error"])
      finished.set()
    elif payload.get("done"):
      payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.read_text(encoding="utf-8").replace(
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
      raise RuntimeError("map interaction worker produced no snapshots")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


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
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f"mismatch at row {index}: C++={expected!r} native={actual!r}")
        break
    if len(cxx_rows) != len(native_rows):
      print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "map-interaction-state",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00454709"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} map interaction state snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
