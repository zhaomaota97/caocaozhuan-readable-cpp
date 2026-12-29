#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

from native_snapshot_cache import (
    load_native_snapshot,
    native_snapshot_key,
    snapshot_path,
    store_native_snapshot,
)

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "session_lifecycle_cleanup.tsv"
NATIVE_SOURCE = ROOT / "tools" / "session_lifecycle_cleanup_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
FIELDS = (
    "saved_mode", "state_seed", "state_byte", "initialized_state_byte",
    "state_second", "state_third", "dismissed_initial", "drain_pattern",
    "status_word", "viewport_initial", "fixed_window", "final_state_byte",
)
FUNCTIONS = ["0x0044F053"]


DEFAULT_NATIVE_CACHE = ROOT / 'build-win32' / '.native-differential-cache'


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{"case": row["case"], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def find_import_iat(executable, import_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == import_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(import_name + " import is absent")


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
  source = source.replace(
      "__SHOW_WINDOW_IAT__", hex(find_import_iat(executable, "ShowWindow")))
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
      raise RuntimeError("session lifecycle worker produced no snapshot")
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
  parser.add_argument('--native-cache-dir', type=Path,
                      default=DEFAULT_NATIVE_CACHE)
  parser.add_argument('--no-native-cache', action='store_true')
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if hashlib.sha256(executable.read_bytes()).hexdigest() != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  native_cache_key = native_snapshot_key(
      executable_digest=digest, working_directory=working_directory,
      vectors=vectors, input_paths=[
          Path(__file__), NATIVE_SOURCE, REFERENCE_MODULES,
      ])
  native_cache_path = snapshot_path(
      args.native_cache_dir, 'session-lifecycle-cleanup',
      native_cache_key)
  native_rows = None
  if not args.no_native_cache:
    native_rows = load_native_snapshot(
        native_cache_path, native_cache_key)
  native_cache_hit = native_rows is not None
  if native_rows is None:
    native_rows = run_native(vectors, executable, working_directory)
    if not args.no_native_cache:
      store_native_snapshot(
          native_cache_path, native_cache_key, digest, native_rows)
  cxx_rows = run_cxx(probe, vectors_path)
  if len(native_rows) != len(cxx_rows):
    raise RuntimeError(
        f"row count mismatch: native={len(native_rows)} cxx={len(cxx_rows)}")
  for vector, native, cxx in zip(vectors, native_rows, cxx_rows):
    if native != cxx:
      raise RuntimeError(
          f"snapshot mismatch for {vector['case']}:\nC++={cxx}\nnative={native}")

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "session-lifecycle-cleanup",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": hashlib.sha256(executable.read_bytes()).hexdigest(),
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": FUNCTIONS,
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} session-lifecycle-cleanup snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
