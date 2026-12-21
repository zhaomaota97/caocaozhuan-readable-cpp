#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_pair_direction.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00429AF7

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex4(value) {
  return (value & 0xffff).toString(16).padStart(4, "0");
}
let trace = "";
const readState = new NativeCallback(object => {
  const value = object.add(0x2e).readU16();
  trace = "state=" + hex4(value);
  return value;
}, "uint16", ["pointer"], "thiscall");
const classify = new NativeCallback((firstX, firstY, secondX, secondY) => {
  trace = "classify=" + hex4(firstX) + ":" + hex4(firstY) +
      ":" + hex4(secondX) + ":" + hex4(secondY);
  return 0x1234;
}, "uint16", ["uint", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(readState, classify);
Interceptor.replace(address(0x42af70), readState);
Interceptor.replace(address(0x42855f), classify);
const classifyPair = new NativeFunction(
    address(0x429af7), "void", ["pointer", "pointer"], "mscdecl");
keepAlive.push(classifyPair);
const rows = [];
for (const vector of vectors) {
  trace = "";
  const first = Memory.alloc(0x40);
  const second = Memory.alloc(0x40);
  first.writeByteArray(new Uint8Array(0x40));
  second.writeByteArray(new Uint8Array(0x40));
  first.add(0x04).writeU16(vector.firstX);
  first.add(0x06).writeU16(vector.firstY);
  first.add(0x2e).writeU16(vector.firstState);
  second.add(0x04).writeU16(vector.secondX);
  second.add(0x06).writeU16(vector.secondY);
  second.add(0x2e).writeU16(vector.secondState);
  classifyPair(first, second);
  rows.push("name=" + vector.name + " " + trace);
}
send({rows: rows});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  return next(module["sha256"] for module in data["modules"]
              if module["file"] == "Ekd5.exe")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    return [{
        "name": row["name"],
        "firstX": int(row["x1"], 16),
        "firstY": int(row["y1"], 16),
        "firstState": int(row["state1"], 16),
        "secondX": int(row["x2"], 16),
        "secondY": int(row["y2"], 16),
        "secondState": int(row["state2"], 16),
    } for row in csv.DictReader(stream, delimiter="\t")]


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError("Frida is required for native differential tests") from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
    elif message.get("type") == "send":
      payloads.append(message.get("payload", {}))
    finished.set()

  source = FRIDA_SOURCE.replace(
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
    if not finished.wait(45):
      raise RuntimeError("status pair direction worker produced no snapshot")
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
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "status-pair-direction",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " status pair direction snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
