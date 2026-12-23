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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_detail_dialog_population.tsv"
NATIVE_SOURCE = ROOT / "tools" / "unit_detail_dialog_population_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x40C843


def load_vectors(path):
  fields = {
      "nested_band": "nested_band",
      "class_index": "class_index",
      "cost_byte": "cost_byte",
      "measured_cost": "measured_cost",
      "availability": "availability",
      "level": "level",
      "unit_index": "unit_index",
      "quantity": "quantity",
      "skill_pattern": "skill_pattern",
  }
  with path.open(newline="", encoding="utf-8") as stream:
    rows = []
    for row in csv.DictReader(stream, delimiter="\t"):
      vector = {"name": row["name"]}
      for key, column in fields.items():
        vector[key] = int(row[column], 16)
      rows.append(vector)
    return rows


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def find_import_iat(executable, import_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == import_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(f"{import_name} import is absent")


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
        payloads.append(payload)
        finished.set()

  source = NATIVE_SOURCE.read_text(encoding="utf-8")
  source = source.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  for placeholder, import_name in {
      "__SET_TEXT_IAT__": "SetDlgItemTextA",
      "__GET_ITEM_IAT__": "GetDlgItem",
      "__SHOW_WINDOW_IAT__": "ShowWindow",
      "__SET_INT_IAT__": "SetDlgItemInt",
      "__ENABLE_WINDOW_IAT__": "EnableWindow",
  }.items():
    source = source.replace(
        placeholder, hex(find_import_iat(executable, import_name)))

  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(90):
      raise RuntimeError("unit detail population worker produced no snapshot")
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


def run_cxx(probe, vectors_path):
  process = subprocess.run(
      [str(probe), str(vectors_path)], check=False, text=True,
      stdout=subprocess.PIPE, stderr=subprocess.PIPE)
  if process.returncode != 0:
    raise RuntimeError(process.stderr or process.stdout or "C++ probe failed")
  return process.stdout.splitlines()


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
  if hashlib.sha256(executable.read_bytes()).hexdigest() != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f"row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}")
  for vector, native, cxx in zip(vectors, native_rows, cxx_rows):
    if native != cxx:
      raise RuntimeError(
          f"snapshot {vector['name']} differs\nnative: {native}\ncxx:    {cxx}")

  output_digest = hashlib.sha256(
      ("\n".join(native_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "unit-detail-dialog-population",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": hashlib.sha256(executable.read_bytes()).hexdigest(),
      "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  rendered = json.dumps(report, indent=2) + "\n"
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(rendered, encoding="utf-8", newline="\n")
  print(f"PASS: {len(vectors)} unit-detail population snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
