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
DEFAULT_VECTORS = (
    ROOT / "tests" / "vectors" /
    "initialize_same_side_action_candidates.tsv")
NATIVE_SOURCE = (
    ROOT / "tools" / "initialize_same_side_action_candidates_native.js")
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_hex(text):
  return int(text, 16) if text and text != "-" else 0


def load_vectors(path):
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      records = [{"configurationClass": 0, "side": 0} for _ in range(0x73)]
      if row["records"] != "-":
        for entry in row["records"].split(","):
          index, configuration_class, side = entry.split(":")
          records[int(index, 16)] = {
              "configurationClass": int(configuration_class, 16),
              "side": int(side, 16),
          }
      vectors.append({
          "name": row["case"],
          "action": parse_hex(row["action"]),
          "source": parse_hex(row["source"]),
          "selected": parse_hex(row["selected"]),
          "availability": parse_hex(row["availability"]),
          "referenceSide": parse_hex(row["reference_side"]),
          "storedEffect": parse_hex(row["stored_effect"]),
          "storedCondition": parse_hex(row["stored_condition"]),
          "records": records,
          "values": [parse_hex(row[f"value{index}"]) for index in range(5)],
          "probabilities": [
              parse_hex(row[f"probability{index}"]) for index in range(5)],
          "fields": [parse_hex(row[f"field{index}"]) for index in range(5)],
          "effects": [parse_hex(row[f"effect{index}"]) for index in range(10)],
          "conditions": [
              parse_hex(row[f"condition{index}"]) for index in range(10)],
          "weights": [parse_hex(row[f"weight{index}"]) for index in range(5)],
      })
  if not vectors:
    raise ValueError("same-side candidate vector file is empty")
  return vectors


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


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
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
      return
    if message.get("type") != "send":
      return
    payload = message.get("payload", {})
    if "error" in payload:
      errors.append(str(payload["error"]))
    else:
      payloads.append(payload)
    finished.set()

  source = NATIVE_SOURCE.read_text(encoding="utf-8").replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(60):
      raise RuntimeError("same-side candidate worker produced no snapshot")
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
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        print("mismatch at row " + str(index))
        print("C++:    " + cxx_rows[index])
        print("native: " + native_rows[index])
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "initialize-same-side-action-candidates",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00424513"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " same-side action candidate snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
