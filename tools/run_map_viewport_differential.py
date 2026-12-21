#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_viewport.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0044A6DB, 0x004611FA)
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

const selectSurface = new NativeCallback(surface => {
  trace += "surface/" + hex32(surface) + "/";
}, "void", ["int"], "mscdecl");
const setMode = new NativeCallback(mode => {
  trace += "mode/" + hex32(mode) + "/";
}, "void", ["uint"], "mscdecl");
const isVisible = new NativeCallback(() => {
  trace += "visible/";
  return current.visible ? 1 : 0;
}, "int", ["pointer"], "stdcall");
const retainFrame = new NativeCallback(() => { trace += "frame+/"; },
                                       "void", [], "mscdecl");
const releaseFrame = new NativeCallback(() => { trace += "frame-/"; },
                                        "void", [], "mscdecl");
const configure = new NativeCallback((first, second, third) => {
  trace += "configure/" + hex32(first) + ":" + hex32(second) + ":" +
           hex32(third) + "/";
}, "void", ["uint", "uint", "uint"], "mscdecl");
const lookup = new NativeCallback((object, offset, second, count) => {
  trace += "lookup/" + hex32(offset) + ":" + hex32(second) + ":" +
           hex32(count) + "/";
  return ptr(current.container_base);
}, "pointer", ["pointer", "uint", "uint", "uint"], "thiscall");

function pixel(name, x, y, width, height, bitmap) {
  trace += name + "/" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
           ":" + hex32(height) + ":" + hex32(bitmap) + "/";
}
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  pixel("capture", x, y, width, height, bitmap);
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  pixel("bitmap", x, y, width, height, bitmap);
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const drawRectangle = new NativeCallback((left, top, right, bottom, mode) => {
  trace += "rectangle/" + hex32(left) + ":" + hex32(top) + ":" +
           hex32(right) + ":" + hex32(bottom) + ":" + hex32(mode) + "/";
}, "void", ["int", "int", "int", "int", "int"], "mscdecl");

const visibleSlot = moduleBase.add(visibleIat);
Memory.protect(visibleSlot, Process.pointerSize, "rw-");
visibleSlot.writePointer(isVisible);
for (const [rva, callback] of [
  [0x0047CAE3, selectSurface], [0x0047D1CA, setMode],
  [0x0041E5DB, retainFrame], [0x0041E5F6, releaseFrame],
  [0x0047D1F1, configure], [0x0047FA40, lookup],
  [0x0047E251, capture], [0x0047E09B, drawBitmap],
  [0x0047DBC3, drawRectangle]]) {
  keepAlive.push(Interceptor.replace(address(rva), callback));
}
keepAlive.push(selectSurface, setMode, isVisible, retainFrame, releaseFrame,
               configure, lookup, capture, drawBitmap, drawRectangle);

const refreshViewport = new NativeFunction(
    address(0x0044A6DB), "void", ["pointer"], "thiscall");
const drawBorder = new NativeFunction(
    address(0x004611FA), "void", ["int", "int", "int", "int", "int"],
    "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  address(0x004B4250).writeByteArray(new Uint8Array(0x54));
  setWord(0x004B4254, vector.camera_origin_x);
  setWord(0x004B4258, vector.camera_origin_y);
  setWord(0x004B4264, vector.camera_extent_x);
  setWord(0x004B4268, vector.camera_extent_y);
  const state = Memory.alloc(0x520);
  state.writeByteArray(new Uint8Array(0x520));
  state.add(0x508).writeU8(2);
  state.add(0x509).writeU8(3);
  state.add(0x50C).writeU32(vector.existing_left >>> 0);
  state.add(0x510).writeU32(vector.existing_top >>> 0);
  state.add(0x514).writeU32(vector.existing_right >>> 0);
  state.add(0x518).writeU32(vector.existing_bottom >>> 0);
  state.add(0x51C).writeU32(vector.saved_flag >>> 0);
  if (vector.kind === "viewport") {
    refreshViewport(state);
  } else {
    drawBorder(vector.left, vector.top, vector.right, vector.bottom,
               vector.restore);
  }
  return "name=" + vector.name + " trace=" + trace + " fields=" +
         hex32(state.add(0x508).readU8()) + ":" +
         hex32(state.add(0x509).readU8()) + ":" +
         hex32(state.add(0x50C).readU32()) + ":" +
         hex32(state.add(0x510).readU32()) + ":" +
         hex32(state.add(0x514).readU32()) + ":" +
         hex32(state.add(0x518).readU32()) + ":" +
         hex32(state.add(0x51C).readU32());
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
          "kind": row["kind"],
          "saved_flag": int(row["saved_flag"], 16),
          "existing_left": int(row["existing_left"], 16),
          "existing_top": int(row["existing_top"], 16),
          "existing_right": int(row["existing_right"], 16),
          "existing_bottom": int(row["existing_bottom"], 16),
          "camera_origin_x": int(row["camera_origin_x"], 16),
          "camera_origin_y": int(row["camera_origin_y"], 16),
          "camera_extent_x": int(row["camera_extent_x"], 16),
          "camera_extent_y": int(row["camera_extent_y"], 16),
          "left": int(row["left"], 16),
          "top": int(row["top"], 16),
          "right": int(row["right"], 16),
          "bottom": int(row["bottom"], 16),
          "restore": int(row["restore"], 16),
          "visible": int(row["visible"], 16),
          "container_base": int(row["container_base"], 16),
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
      raise RuntimeError("map-viewport worker produced no snapshot")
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
      "suite": "map-viewport",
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
  print("PASS: " + str(len(vectors)) + " map-viewport snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
