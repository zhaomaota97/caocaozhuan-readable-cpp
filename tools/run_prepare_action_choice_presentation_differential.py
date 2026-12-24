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
DEFAULT_VECTORS = (ROOT / "tests" / "vectors" /
                   "prepare_action_choice_presentation.tsv")
NATIVE_SOURCE = (ROOT / "tools" /
                 "prepare_action_choice_presentation_native.js")
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_hex(text):
  return int(text, 16) if text and text != "-" else 0


def load_vectors(path):
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      low = parse_hex(row["tile_origin_low"])
      high = parse_hex(row["tile_origin_high"])
      vectors.append({
          "name": row["case"],
          "action_class": parse_hex(row["action_class"]),
          "source": parse_hex(row["source"]),
          "restore_source_byte": parse_hex(row["restore_source_byte"]),
          "slots": [parse_hex(row["slot0"]), parse_hex(row["slot1"]),
                    parse_hex(row["slot2"])],
          "selectors": [parse_hex(row["selector0"]),
                        parse_hex(row["selector1"]),
                        parse_hex(row["selector2"])],
          "attacks": [parse_hex(row["attack0"]), parse_hex(row["attack1"]),
                      parse_hex(row["attack2"])],
          "heights": [parse_hex(row["height0"]), parse_hex(row["height1"]),
                      parse_hex(row["height2"])],
          "scores": [parse_hex(row["score0"]), parse_hex(row["score1"]),
                     parse_hex(row["score2"])],
          "scene_frame": parse_hex(row["scene_frame"]),
          "metrics": [parse_hex(row[f"metric{index}"]) for index in range(6)],
          "movements": [parse_hex(row[f"movement{index}"]) for index in range(3)],
          "classes": [parse_hex(row[f"class{index}"]) for index in range(3)],
          "marker": parse_hex(row["marker"]),
          "byte_5_zero": parse_hex(row["byte5_zero"]),
          "binding": parse_hex(row["binding"]),
          "image_visible": parse_hex(row["image_visible"]),
          "coordinate": parse_hex(row["coordinate"]),
          "tile_hex": f"{high:08x}{low:08x}",
          "relative": parse_hex(row["relative"]),
      })
  if not vectors:
    raise ValueError("prepare action choice vector file is empty")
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
      raise RuntimeError("prepare action choice worker produced no snapshot")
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
      "suite": "prepare-action-choice-presentation",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x004224A8"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " action choice presentation snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
