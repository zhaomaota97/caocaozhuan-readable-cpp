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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dialog_class_list.tsv"
NATIVE_SOURCE = ROOT / "tools" / "action_dialog_class_list_native.js"
REFERENCE = ROOT / "reference" / "manifests" / "reference-modules.json"


def load_vectors(path):
  rows = []
  with Path(path).open(encoding="utf-8") as stream:
    next(stream)
    for line in stream:
      fields = line.split()
      if len(fields) < 11:
        raise ValueError("bad action-dialog class-list vector: " + line)
      rows.append({
      "name": fields[0],
      "existing_image_list": int(fields[1], 16),
      "users": int(fields[2], 16),
      "created_image_list": int(fields[3], 16),
      "module": int(fields[4], 16),
      "window": int(fields[5], 16),
      "width_base": int(fields[6], 16) - (1 << 32)
          if int(fields[6], 16) >= (1 << 31) else int(fields[6], 16),
      "width_step": int(fields[7], 16) - (1 << 32)
          if int(fields[7], 16) >= (1 << 31) else int(fields[7], 16),
      "notify_base": int(fields[8], 16),
      "notify_step": int(fields[9], 16),
      "expected": " ".join(fields[10:]),
      })
  if not rows:
    raise ValueError("action-dialog class-list vectors are empty")
  return rows


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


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


def run_native(vectors, executable, working_directory, iat):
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
          "__IAT__", json.dumps(iat, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(60):
      raise TimeoutError("action-dialog class-list worker did not finish")
    if errors:
      raise RuntimeError(errors[0])
    if not payloads:
      raise RuntimeError("action-dialog class-list worker returned no rows")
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
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")
  names = ("SendMessageA", "ImageList_Create", "LoadLibraryA",
           "ImageList_Add", "FreeLibrary")
  iat = {name: find_import_iat(executable, name) for name in names}
  native_rows = run_native(vectors, executable, working_directory, iat)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else "<missing>"
      expected = native_rows[index] if index < len(native_rows) else "<missing>"
      if actual != expected:
        print(f"mismatch at row {index}: {vectors[index]['name']}")
        print("C++:    " + actual)
        print("native: " + expected)
        break
    return 1
  for vector, row in zip(vectors, cxx_rows):
    expected = "name=" + vector["name"] + " " + vector["expected"]
    if row != expected:
      print(f"vector expectation mismatch: {vector['name']}")
      print("actual:   " + row)
      print("expected: " + expected)
      return 1
  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-dialog-class-list",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "snapshotCount": len(cxx_rows),
      "outputSha256": output_digest,
      "functions": ["0x0046C53B"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print(f"PASS: {len(cxx_rows)} action-dialog class-list snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
