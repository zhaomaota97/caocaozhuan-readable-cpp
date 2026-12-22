#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_unit_image_effect.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_unit_image_effect_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
  keys = {
      "name", "effect", "unit_image", "item_image", "action_class",
      "appended_unit", "coordinate_a", "coordinate_b", "origin_a",
      "origin_b", "relative_a", "relative_b", "action_icon",
  }
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    reader = csv.DictReader(stream, delimiter="\t")
    if not keys.issubset(reader.fieldnames or []):
      raise ValueError("action-unit image vector file has missing columns")
    for row in reader:
      origin_a = int(row["origin_a"], 16)
      origin_b = int(row["origin_b"], 16)
      result.append({
          "name": row["name"],
          "effect": int(row["effect"], 16),
          "unitImage": int(row["unit_image"], 16),
          "itemImage": int(row["item_image"], 16),
          "actionClass": int(row["action_class"], 16),
          "appendedUnit": int(row["appended_unit"], 16),
          "coordinateA": int(row["coordinate_a"], 16),
          "coordinateB": int(row["coordinate_b"], 16),
          "originALow": origin_a & 0xffffffff,
          "originAHigh": origin_a >> 32,
          "originBLow": origin_b & 0xffffffff,
          "originBHigh": origin_b >> 32,
          "relativeA": int(row["relative_a"], 16),
          "relativeB": int(row["relative_b"], 16),
          "actionIcon": int(row["action_icon"], 16),
      })
  if not result:
    raise ValueError("action-unit image vector file is empty")
  return result


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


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
      errors.append(message.get("stack") or message.get(
          "description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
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
      raise RuntimeError("action-unit image worker produced no snapshot")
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
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else "<missing>"
      expected = native_rows[index] if index < len(native_rows) else "<missing>"
      if actual != expected:
        mismatch = next((offset for offset, (left, right) in
                         enumerate(zip(actual, expected)) if left != right),
                        min(len(actual), len(expected)))
        start = max(0, mismatch - 120)
        print(f"mismatch at row {index}, character {mismatch}: {vectors[index]['name']}")
        print("C++:    " + actual[start:mismatch + 260])
        print("native: " + expected[start:mismatch + 260])
        break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-unit-image-effect",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0041C762"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print(f"PASS: {len(vectors)} action-unit image snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
