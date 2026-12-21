#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_region_center.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0045A0CE

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let trace = "";
let current = null;

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }

const setOrigin = new NativeCallback((camera, x, y) => {
  trace += "origin=" + hex32(x) + ":" + hex32(y) + ";";
}, "void", ["pointer", "uint", "uint"], "thiscall");
const readCameraX = new NativeCallback((camera) => {
  trace += "read-x;";
  return current.camera_x >>> 0;
}, "uint", ["pointer"], "thiscall");
const readCameraY = new NativeCallback((camera) => {
  trace += "read-y;";
  return current.camera_y >>> 0;
}, "uint", ["pointer"], "thiscall");
const initializeCheckerboard = new NativeCallback((camera, value) => {
  trace += "checkerboard=" + hex32(value) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const renderRegion = new NativeCallback((camera, x, y, width, height) => {
  trace += "region=" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(width) + ":" + hex32(height) + ";";
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "thiscall");
const setDeadline = new NativeCallback((object, amount) => {
  trace += "deadline=" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const wait = new NativeCallback(() => { trace += "wait;"; },
                                "void", [], "mscdecl");
const clearCheckerboard = new NativeCallback((camera) => {
  trace += "clear;";
}, "void", ["pointer"], "thiscall");

keepAlive.push(
    setOrigin, readCameraX, readCameraY, initializeCheckerboard,
    renderRegion, setDeadline, wait, clearCheckerboard);
keepAlive.push(Interceptor.replace(address(0x0045503F), setOrigin));
keepAlive.push(Interceptor.replace(address(0x00451A93), readCameraX));
keepAlive.push(Interceptor.replace(address(0x00451AA4), readCameraY));
keepAlive.push(Interceptor.replace(address(0x00451C2A), initializeCheckerboard));
keepAlive.push(Interceptor.replace(address(0x0045218F), renderRegion));
keepAlive.push(Interceptor.replace(address(0x00403340), setDeadline));
keepAlive.push(Interceptor.replace(address(0x0042C4E0), wait));
keepAlive.push(Interceptor.replace(address(0x00451CD8), clearCheckerboard));

const center = new NativeFunction(address(0x0045A0CE), "void", ["uint"],
                                  "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  const state = address(0x004B3D08);
  state.add(0x08).writeU32(vector.flag >>> 0);
  state.add(0x0C).writeU8(vector.x1);
  state.add(0x0D).writeU8(vector.y1);
  state.add(0x0E).writeU8(vector.x2);
  state.add(0x0F).writeU8(vector.y2);
  address(0x004B422C).writeU8(vector.map_width);
  address(0x004B422D).writeU8(vector.map_height);
  center(vector.force >>> 0);
  return "name=" + vector.name + " trace=" + trace + " fields=" +
      hex32(state.add(0x08).readU32()) + ":" +
      hex32(state.add(0x0C).readU8()) + ":" +
      hex32(state.add(0x0D).readU8()) + ":" +
      hex32(state.add(0x0E).readU8()) + ":" +
      hex32(state.add(0x0F).readU8());
}

send({rows: vectors.map(snapshot), done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise ValueError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      value = lambda name: int(row[name], 16)
      result.append({
          "name": row["case"],
          "flag": value("flag"),
          "force": value("force"),
          "x1": value("x1"),
          "y1": value("y1"),
          "x2": value("x2"),
          "y2": value("y2"),
          "map_width": value("map_width"),
          "map_height": value("map_height"),
          "camera_x": value("camera_x"),
          "camera_y": value("camera_y"),
      })
  if not result:
    raise ValueError("differential vector file is empty")
  return result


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
      raise RuntimeError("map-region-center worker produced no snapshot")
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
        print("mismatch at row " + str(index) + ": " + vectors[index]["name"])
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
      "suite": "map-region-center",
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
  print("PASS: " + str(len(vectors)) + " map-region-center snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
