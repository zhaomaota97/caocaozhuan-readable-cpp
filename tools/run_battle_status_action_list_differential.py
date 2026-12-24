#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "battle_status_action_list.tsv"
NATIVE_SOURCE = ROOT / "tools" / "battle_status_action_list_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_u32(text):
  return int(text, 16) if text else 0


def parse_slots(text):
  if len(text) != 68:
    raise ValueError("slot mask must contain one hexadecimal digit per slot")
  return [int(value, 16) for value in text]


def load_vectors(path):
  with path.open(encoding="utf-8", newline="") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  vectors = []
  for row in rows:
    vectors.append({
        "name": row["name"],
        "statusMode": parse_u32(row["status_mode"]),
        "selectedClass": parse_u32(row["selected_class"]),
        "selectedActionIndex": parse_u32(row["selected_action_index"]),
        "validation": parse_u32(row["validation"]),
        "selectedPosition": [parse_u32(row["selected_x"]), parse_u32(row["selected_y"])],
        "directions": [
            [parse_u32(row[f"dir{direction}_x"]),
             parse_u32(row[f"dir{direction}_y"])]
            for direction in range(4)
        ],
        "occupants": [parse_u32(row[f"occupant{index}"]) for index in range(4)],
        "occupantClass": parse_u32(row["occupant_class"]),
        "occupantActionIndex": parse_u32(row["occupant_action_index"]),
        "occupantLimit": parse_u32(row["occupant_limit"]),
        "selectedLimit": parse_u32(row["selected_limit"]),
        "occupantSlots": parse_slots(row["occupant_slots"]),
        "selectedSlots": parse_slots(row["selected_slots"]),
        "unitFieldFirst": parse_u32(row["unit_field_first"]),
        "unitFieldSecond": parse_u32(row["unit_field_second"]),
        "scoreLimit": parse_u32(row["score_limit"]),
        "layoutLow": parse_u32(row["layout_low"]),
    })
  return vectors


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY[
      "IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, imports):
  finished = threading.Event()
  rows = []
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
    if payload.get("done"):
      rows.extend(payload.get("rows", []))
      if len(rows) != len(vectors):
        errors.append("native row count mismatch")
    else:
      errors.append(str(payload))
    finished.set()

  source = NATIVE_SOURCE.read_text(encoding="utf-8").replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
      "__IMPORTS__", json.dumps(imports, separators=(",", ":")))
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
      raise RuntimeError("battle-status action worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return rows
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
  parser.add_argument("--limit", type=int)
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  if args.limit is not None:
    if args.limit < 0:
      raise ValueError("--limit must not be negative")
    vectors = vectors[:args.limit]
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  imports = {
      name: find_import_iat(executable, name)
      for name in (
          "SendMessageA", "SetDlgItemTextA", "GetDlgItem", "GetWindowRect",
          "ScreenToClient", "SetWindowPos")
  }
  native_rows = run_native(vectors, executable, working_directory, imports)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()[:len(vectors)]
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        mismatch = next(
            (offset for offset, (left, right) in enumerate(
                zip(actual, expected)) if left != right),
            min(len(actual), len(expected)))
        start = max(0, mismatch - 220)
        print(f"mismatch at vector {index}, character {mismatch}")
        print("C++:    " + actual[start:mismatch + 700])
        print("native: " + expected[start:mismatch + 700])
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
        "suite": "battle-status-action-list",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00465A40"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} battle-status-action snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
