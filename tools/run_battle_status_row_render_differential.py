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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "battle_status_row_render.tsv"
NATIVE_SOURCE = ROOT / "tools" / "battle_status_row_render_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_u32(text):
  return int(text, 16) if text and text != "-" else 0


def signed_text(text):
  value = parse_u32(text)
  return value - 0x100000000 if value & 0x80000000 else value


def parse_pairs(text):
  result = {}
  for entry in text.split(","):
    if not entry or entry == "-":
      continue
    key, value = entry.split(":")
    result[str(parse_u32(key))] = parse_u32(value)
  return result


def load_vectors(path):
  with path.open(encoding="utf-8", newline="") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{
      "name": row["name"],
      "rowCount": parse_u32(row["row_count"]),
      "recordIndex": parse_u32(row["record_index"]),
      "actionIndex": signed_text(row["action_index"]),
      "left": signed_text(row["left"]),
      "top": signed_text(row["top"]),
      "right": signed_text(row["right"]),
      "bottom": signed_text(row["bottom"]),
      "kinds": parse_pairs(row["kinds"]),
      "styles": parse_pairs(row["styles"]),
      "widths": parse_pairs(row["widths"]),
      "status": parse_u32(row["status"]),
      "icon": parse_u32(row["icon"]),
      "classIndex": parse_u32(row["class_index"]),
      "virtual54": parse_u32(row["virtual54"]),
      "virtual20": parse_u32(row["virtual20"]),
      "nullImageList": parse_u32(row["null_image_list"]) != 0,
  } for row in rows]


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
      raise RuntimeError("battle-status worker produced no snapshot")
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
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  imports = {
      name: find_import_iat(executable, name)
      for name in ("SendMessageA", "SetTextColor", "ImageList_Draw")
  }
  native_rows = run_native(
      vectors, executable, working_directory, imports)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        mismatch = next(
            (offset for offset, (left, right) in enumerate(
                zip(actual, expected)) if left != right),
            min(len(actual), len(expected)))
        start = max(0, mismatch - 180)
        print(f"mismatch at vector {index}, character {mismatch}")
        print("C++:    " + actual[start:mismatch + 420])
        print("native: " + expected[start:mismatch + 420])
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
        "suite": "battle-status-row-render",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004655E5"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} battle-status-row snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
