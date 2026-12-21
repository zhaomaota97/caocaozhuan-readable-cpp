#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_occupancy.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x004295A6

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex4(value) {
  return (value & 0xffff).toString(16).padStart(4, "0");
}
let probeMode = 0;
let trace = "";
const probe = new NativeCallback((x, y, layer, width, height, layers) => {
  trace = "probe=" + hex4(x) + ":" + hex4(y) + ":" + hex4(layer) +
      ":" + hex4(width) + ":" + hex4(height) + ":" + hex4(layers);
  if (probeMode === 1) return 1;
  if (probeMode === 2 && (x & 0xffff) === 0x15 && (y & 0xffff) === 0x16 &&
      (layer & 0xffff) === 0 && (width & 0xffff) === 4 &&
      (height & 0xffff) === 5 && (layers & 0xffff) === 1) {
    return 0;
  }
  return probeMode === 2 ? 0xffff : 0;
}, "uint16", ["uint", "uint", "uint", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(probe);
Interceptor.replace(address(0x4271c7), probe);
const check = new NativeFunction(
    address(0x4295a6), "uint", ["uint", "uint", "uint", "uint", "uint"],
    "mscdecl");
keepAlive.push(check);
const records = address(0x49cf68);
function isActive(vector, index) {
  if (vector.activeMode === 1) return true;
  if (vector.activeMode === 2) return index === 0;
  return false;
}
function position(vector, index) {
  if (vector.positionMode === 0) return [20, 20];
  if (index !== 0) return [50, 50];
  let x = vector.positionMode === 3 ? 7 : 20;
  if (vector.positionMode === 4) x = 91;
  return [x, 20];
}
const rows = [];
for (const vector of vectors) {
  probeMode = vector.probeMode;
  trace = "";
  for (let index = 0; index < 0x80; ++index) {
    const record = records.add(index * 0x40);
    record.add(0x28).writeU16(isActive(vector, index) ? 0x8000 : 0);
    const coordinates = position(vector, index);
    record.add(0x04).writeU16(coordinates[0]);
    record.add(0x06).writeU16(coordinates[1]);
  }
  address(0x49cee4).writeU16(vector.selected);
  address(0x498078).writeU16(vector.cursor);
  const result = check(vector.x, vector.y, vector.width,
                       vector.height, vector.check) & 0xffff;
  rows.push("name=" + vector.name + " result=" + hex4(result) +
      " " + trace);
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
        "x": int(row["x"], 16),
        "y": int(row["y"], 16),
        "width": int(row["width"], 16),
        "height": int(row["height"], 16),
        "check": int(row["check"], 0),
        "probeMode": int(row["probe_mode"], 0),
        "activeMode": int(row["active_mode"], 0),
        "positionMode": int(row["position_mode"], 0),
        "selected": int(row["selected"], 16),
        "cursor": int(row["cursor"], 16),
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
      raise RuntimeError("status occupancy worker produced no snapshot")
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
      "suite": "status-occupancy",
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
  print("PASS: " + str(len(vectors)) + " status occupancy snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
