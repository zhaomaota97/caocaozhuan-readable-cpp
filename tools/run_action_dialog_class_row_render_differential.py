#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dialog_class_row_render.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_dialog_class_row_render_native.js"
REFERENCE = ROOT / "reference" / "manifests" / "reference-modules.json"


def signed(text):
  value = int(text, 16)
  return value - (1 << 32) if value >= (1 << 31) else value


def load_vectors(path):
  rows = []
  with Path(path).open(encoding="utf-8") as stream:
    next(stream)
    for line in stream:
      fields = line.split()
      if len(fields) < 26:
        raise ValueError("bad action-dialog class-row vector: " + line)
      rows.append({
          "name": fields[0],
          "columns": int(fields[1], 16),
          "action_index": int(fields[2], 16),
          "identity": int(fields[3], 16),
          "window": int(fields[4], 16),
          "device_context": int(fields[5], 16),
          "width_base": signed(fields[6]),
          "width_step": signed(fields[7]),
          "style_base": int(fields[8], 16),
          "style_step": int(fields[9], 16),
          "left": signed(fields[10]),
          "top": signed(fields[11]),
          "right": signed(fields[12]),
          "bottom": signed(fields[13]),
          "column_color": int(fields[14], 16),
          "dpi": signed(fields[15]),
          "font_scale": signed(fields[16]),
          "marker_bits": int(fields[17], 16),
          "image_list": int(fields[18], 16),
          "marker_image_list": int(fields[19], 16),
          "marker_index_base": int(fields[20], 16),
          "selection_base": int(fields[21], 16),
          "font_handle": int(fields[22], 16),
          "old_font": int(fields[23], 16),
          "set_color_return": int(fields[24], 16),
          "expected": " ".join(fields[25:]),
      })
  if not rows:
    raise ValueError("action-dialog class-row vectors are empty")
  return rows


def reference_digest():
  data = json.loads(REFERENCE.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  wanted = imported_name.encode("ascii")
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == wanted:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, imports):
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
    elif payload.get("done"):
      payloads.append(payload)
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
      raise TimeoutError("action-dialog class-row worker did not finish")
    if errors:
      raise RuntimeError(errors[0])
    if not payloads:
      raise RuntimeError("action-dialog class-row worker returned no rows")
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
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")
  names = ("SendMessageA", "ImageList_Draw", "SetTextColor", "GetDeviceCaps",
           "MulDiv", "CreateFontA", "SelectObject", "DeleteObject",
           "wsprintfA")
  imports = {name: find_import_iat(executable, name) for name in names}
  native_rows = run_native(vectors, executable, working_directory, imports)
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
        print("C++ full:    " + actual)
        print("native full: " + expected)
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
        "suite": "action-dialog-class-row-render",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "snapshotCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0046C7A0"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action-dialog class-row snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
