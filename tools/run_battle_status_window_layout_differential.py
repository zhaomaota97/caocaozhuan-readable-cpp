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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "battle_status_window_layout.tsv"
NATIVE_SOURCE = ROOT / "tools" / "battle_status_window_layout_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_u32(text):
  return int(text, 16) if text else 0


def signed_text(text):
  value = parse_u32(text)
  return value - 0x100000000 if value & 0x80000000 else value


def rectangle(row, prefix):
  return {
      "left": signed_text(row[f"{prefix}_left"]),
      "top": signed_text(row[f"{prefix}_top"]),
      "right": signed_text(row[f"{prefix}_right"]),
      "bottom": signed_text(row[f"{prefix}_bottom"]),
  }


def load_vectors(path):
  with path.open(encoding="utf-8", newline="") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{
      "name": row["name"],
      "unitX": parse_u32(row["unit_x"]),
      "unitY": parse_u32(row["unit_y"]),
      "count": signed_text(row["count"]),
      "itemResult": signed_text(row["item_result"]),
      "itemRectangle": rectangle(row, "item"),
      "clientRectangle": rectangle(row, "client"),
      "mainRectangle": rectangle(row, "main"),
      "childRectangle": rectangle(row, "child"),
      "listRectangle": rectangle(row, "list"),
      "screenClientDx": signed_text(row["screen_dx"]),
      "screenClientDy": signed_text(row["screen_dy"]),
      "windowClientDx": signed_text(row["window_dx"]),
      "windowClientDy": signed_text(row["window_dy"]),
      "parent": parse_u32(row["parent"]),
      "mapOriginX": parse_u32(row["map_origin_x"]),
      "mapGridX": parse_u32(row["map_grid_x"]),
      "mapOriginY": parse_u32(row["map_origin_y"]),
      "mapGridY": parse_u32(row["map_grid_y"]),
      "screenWidth": parse_u32(row["screen_width"]),
      "screenHeight": parse_u32(row["screen_height"]),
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
      raise RuntimeError("battle-status layout worker produced no snapshot")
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
      for name in (
          "SendMessageA", "ShowScrollBar", "GetClientRect", "GetWindowRect",
          "SetWindowPos", "GetDlgItem", "ScreenToClient", "ClientToScreen",
          "GetParent")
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
        print("C++:    " + actual[start:mismatch + 500])
        print("native: " + expected[start:mismatch + 500])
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
        "suite": "battle-status-window-layout",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00465FF9"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} battle-status-window snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
