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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_logo_page.tsv"
NATIVE_SOURCE = ROOT / "tools" / "startup_logo_page_native.js"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def parse_bytes(value):
  return list(bytes.fromhex(value)) if value else []


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    return [{
        "name": row["case"],
        "page": int(row["page"], 16),
        "order": int(row["order"], 16),
        "clear": int(row["clear"], 16),
        "width": int(row["width"], 16),
        "titleLength": int(row["title_length"], 16),
        "rank": int(row["rank"], 16),
        "rate": int(row["rate"], 16),
        "level": int(row["level"], 16),
        "classIndex": int(row["class"], 16),
        "title": parse_bytes(row["title"]),
        "className": parse_bytes(row["class_name"]),
    } for row in csv.DictReader(stream, delimiter="\t")]


def reference_digest():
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
      raise RuntimeError("startup logo page worker produced no snapshot")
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
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for vector, cxx, native in zip(vectors, cxx_rows, native_rows):
      if cxx == native:
        continue
      print("FAIL:", vector["name"])
      cxx_trace = cxx.find(" trace=")
      native_trace = native.find(" trace=")
      cxx_body = cxx[cxx_trace + 7:] if cxx_trace >= 0 else cxx
      native_body = native[native_trace + 7:] if native_trace >= 0 else native
      common = 0
      while (common < len(cxx_body) and common < len(native_body) and
             cxx_body[common] == native_body[common]):
        common += 1
      cxx_tokens = cxx_body.split(";")
      native_tokens = native_body.split(";")
      token = 0
      while (token < len(cxx_tokens) and token < len(native_tokens) and
             cxx_tokens[token] == native_tokens[token]):
        token += 1
      print("first difference at character", common, "token", token)
      print("cxx:   ", cxx_tokens[max(0, token - 3):token + 8])
      print("native:", native_tokens[max(0, token - 3):token + 8])
      break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: cxx=%d native=%d" %
            (len(cxx_rows), len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "startup-logo-page",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "snapshotCount": len(cxx_rows),
        "outputSha256": output_digest,
        "functions": ["0x00431E13"],
    }, indent=2) + "\n", encoding="utf-8")
  print("PASS: %d startup-logo-page snapshots match" % len(cxx_rows))
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
