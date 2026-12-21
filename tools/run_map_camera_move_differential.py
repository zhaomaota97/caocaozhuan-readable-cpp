#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_camera_move.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00454B7E,)
IS_WINDOW_VISIBLE_IAT = 0x000862C8

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const visibleIat = __VISIBLE_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function setWord(rva, value) { address(rva).writeU32(value >>> 0); }
function readWord(rva) { return address(rva).readU32() >>> 0; }

const isVisible = new NativeCallback(window => {
  trace += "visible/";
  return current.visible ? 1 : 0;
}, "int", ["pointer"], "stdcall");
const refreshRegion = new NativeCallback((object, unused) => {
  trace += "region/";
}, "void", ["pointer", "pointer"], "thiscall");
const refreshViewport = new NativeCallback((object, unused) => {
  trace += "viewport/";
}, "void", ["pointer", "pointer"], "thiscall");
const retainFrame = new NativeCallback(() => { trace += "frame+/"; },
                                       "void", [], "mscdecl");
const releaseFrame = new NativeCallback(() => { trace += "frame-/"; },
                                        "void", [], "mscdecl");
const visibleSlot = moduleBase.add(visibleIat);
Memory.protect(visibleSlot, Process.pointerSize, "rw-");
visibleSlot.writePointer(isVisible);
const regionHook = Interceptor.replace(address(0x00453B13), refreshRegion);
const viewportHook = Interceptor.replace(address(0x0044A6DB), refreshViewport);
const retainHook = Interceptor.replace(address(0x0041E5DB), retainFrame);
const releaseHook = Interceptor.replace(address(0x0041E5F6), releaseFrame);
keepAlive.push(isVisible, refreshRegion, refreshViewport, retainFrame,
               releaseFrame, regionHook, viewportHook, retainHook, releaseHook);

const moveCamera = new NativeFunction(
    address(0x00454B7E), "void", ["pointer", "int", "int", "uint"], "thiscall");

function snapshot(vector) {
  current = vector;
  trace = "";
  const object = Memory.alloc(0x54);
  object.writeByteArray(new Uint8Array(0x54));
  object.add(0x04).writeU32(vector.object_x >>> 0);
  object.add(0x08).writeU32(vector.object_y >>> 0);
  object.add(0x14).writeU32(vector.origin_x >>> 0);
  object.add(0x18).writeU32(vector.origin_y >>> 0);
  setWord(0x004B422C, vector.map_width | (vector.map_height << 8));
  setWord(0x004B5FD8, 0x004B5FD8);
  moveCamera(object, vector.x, vector.y, vector.mode);
  return "name=" + vector.name + " trace=" + trace + " fields=" +
         hex32(object.add(0x04).readU32()) + ":" +
         hex32(object.add(0x08).readU32());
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
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "object_x": int(row["object_x"], 16),
          "object_y": int(row["object_y"], 16),
          "origin_x": int(row["origin_x"], 16),
          "origin_y": int(row["origin_y"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "mode": int(row["mode"], 16),
          "map_width": int(row["map_width"], 16),
          "map_height": int(row["map_height"], 16),
          "visible": int(row["visible"], 16),
      })
  if not vectors:
    raise ValueError("differential vector file is empty")
  return vectors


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
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
          "__VISIBLE_IAT__", hex(IS_WINDOW_VISIBLE_IAT))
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
      raise RuntimeError("map-camera move worker produced no snapshot")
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
      "suite": "map-camera-move",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " map-camera move snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
