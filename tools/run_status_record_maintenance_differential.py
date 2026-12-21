#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_record_maintenance.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00429C95

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function digest(bytes) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; ++index) {
    hash = Math.imul(hash ^ bytes[index], 16777619) >>> 0;
  }
  return hash;
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function isActive(vector, index) {
  if (vector.activeMode === 1) return true;
  if (vector.activeMode === 2) return (index & 1) === 0;
  if (vector.activeMode === 3) return index === 0 || index === 0x7f;
  if (vector.activeMode === 4) {
    return (((index * 37 + vector.variant) & 3) >>> 0) === 0;
  }
  return false;
}
function stateFor(vector, index) {
  if (vector.stateMode === 1) return (index & 1) === 0 ? 2 : 3;
  if (vector.stateMode === 2) return 3;
  if (vector.stateMode === 3) {
    return (((index * 19 + vector.variant) & 1) >>> 0) === 0 ? 2 : 3;
  }
  return 2;
}
function finishes(vector, index) {
  if (vector.processMode === 1) return true;
  if (vector.processMode === 2) return (index & 1) !== 0;
  return false;
}
const maintain = new NativeFunction(
    address(0x429c95), "void", [], "mscdecl");
keepAlive.push(maintain);
const records = address(0x49cf68);
const rows = [];
for (const vector of vectors) {
  for (let recordIndex = 0; recordIndex < 0x80; ++recordIndex) {
    const record = records.add(recordIndex * 0x40);
    for (let offset = 0; offset < 0x40; ++offset) {
      record.add(offset).writeU8(
          (vector.variant + recordIndex * 17 + offset * 13) & 0xff);
    }
    const state = stateFor(vector, recordIndex);
    record.add(0x28).writeU16(isActive(vector, recordIndex) ? 0x8000 : 0);
    record.add(0x30).writeU16(state);
    if (state === 2) {
      if (finishes(vector, recordIndex)) {
        record.add(0x00).writeU16(0);
        record.add(0x02).writeU16(0);
        record.add(0x3c).writeU16(0xffff);
      } else {
        record.add(0x00).writeU16(5);
        record.add(0x02).writeU16(2);
        record.add(0x3c).writeU16(recordIndex);
      }
    }
  }
  address(0x498070).writeU32(vector.mask >>> 0);
  maintain();
  rows.push("name=" + vector.name +
      " records=" + hex32(digest(
          new Uint8Array(records.readByteArray(0x2000)))) +
      " mask=" + hex32(address(0x498070).readU32()));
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
        "variant": int(row["variant"], 16),
        "activeMode": int(row["active_mode"], 16),
        "stateMode": int(row["state_mode"], 16),
        "processMode": int(row["process_mode"], 16),
        "mask": int(row["mask"], 16),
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
      raise RuntimeError("status record maintenance worker produced no snapshot")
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
      "suite": "status-record-maintenance",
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
  print("PASS: " + str(len(vectors)) +
        " status record maintenance snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
