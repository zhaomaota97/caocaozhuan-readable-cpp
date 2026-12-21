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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_frame_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const cacheA = address(0x48bad8);
const cacheB = address(0x48badc);
const side = address(0x497a74);
const bufferA = address(0x4ad0a8);
const bufferB = address(0x4aab98);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function pointerLabel(value) {
  if (value.equals(current.bitmap)) return "user";
  if (value.equals(bufferA)) return "A";
  if (value.equals(bufferB)) return "B";
  return "other";
}
function event(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ":" + hex32(value);
  trace += ";";
}
function bitmapEvent(name, x, y, width, height, bitmap) {
  trace += name + ":" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
      ":" + hex32(height) + ":" + pointerLabel(bitmap) + ";";
}

const selectSurface = new NativeCallback(index => {
  event("select", [index]);
}, "void", ["int"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  bitmapEvent("draw", x, y, width, height, bitmap);
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const setSurfaceMode = new NativeCallback(mode => {
  event("mode", [mode]);
}, "void", ["uint"], "mscdecl");
const captureBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  bitmapEvent("capture", x, y, width, height, bitmap);
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const configurePrimary = new NativeCallback((state, color, tail) => {
  event("primary", [state, color, tail]);
}, "void", ["uint", "uint", "uint"], "mscdecl");
const decodeResource = new NativeCallback((index, destination) => {
  trace += "decode:" + hex32(index) + ":" +
      pointerLabel(destination) + ";";
}, "void", ["uint", "pointer"], "mscdecl");

keepAlive.push(selectSurface, drawBitmap, setSurfaceMode, captureBitmap,
               configurePrimary, decodeResource);
for (const [target, callback] of [
  [0x47cae3, selectSurface], [0x47e09b, drawBitmap],
  [0x47d1ca, setSurfaceMode], [0x47e251, captureBitmap],
  [0x47d1f1, configurePrimary], [0x41e6e2, decodeResource],
]) {
  Interceptor.replace(address(target), callback);
}

const drawFixed = new NativeFunction(
    address(0x41e8ba), "void", ["int", "int", "pointer"], "mscdecl");
const drawCached = new NativeFunction(
    address(0x41e8e1), "void", ["int", "int", "uint"], "mscdecl");
const captureModeSeven = new NativeFunction(
    address(0x41e61f), "void", ["int", "int", "uint", "int", "pointer"],
    "mscdecl");
const drawConfigured = new NativeFunction(
    address(0x41e64a), "void",
    ["int", "int", "uint", "int", "uint", "pointer"], "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  current.bitmap = Memory.alloc(16);
  cacheA.writeU32(vector.cache_a);
  cacheB.writeU32(vector.cache_b);
  side.writeU32(vector.state);
  if (vector.function === 0x41e8ba) {
    drawFixed(vector.x, vector.y, current.bitmap);
  } else if (vector.function === 0x41e8e1) {
    drawCached(vector.x, vector.y, vector.selector);
  } else if (vector.function === 0x41e61f) {
    captureModeSeven(vector.x, vector.y, vector.width, vector.height,
                     current.bitmap);
  } else if (vector.function === 0x41e64a) {
    drawConfigured(vector.x, vector.y, vector.width, vector.height,
                   vector.color, current.bitmap);
  }
  return "name=" + vector.name + " trace=" + trace + " state=" +
      hex32(cacheA.readU32()) + ":" + hex32(cacheB.readU32()) + ":" +
      hex32(side.readU32());
}

try {
  send({rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error), caseName: current && current.name,
        trace});
}
"""

HEX_FIELDS = (
    "function", "x", "y", "width", "height", "color", "selector",
    "cache_a", "cache_b", "state",
)
SIGNED_FIELDS = {"x", "y", "width", "height"}


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  vectors = []
  for row in rows:
    vector = {"name": row["case"]}
    for field in HEX_FIELDS:
      value = int(row[field], 16)
      if field in SIGNED_FIELDS and value & 0x80000000:
        value -= 1 << 32
      vector[field] = value
    vectors.append(vector)
  return vectors


def load_reference_digest():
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
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"] + " case=" +
                      payload.get("caseName", "") + " trace=" +
                      payload.get("trace", ""))
      else:
        payloads.append(payload)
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
    if not finished.wait(30):
      raise RuntimeError("startup-frame-render worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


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
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print("mismatch at vector " + str(index))
        print("C++:    " + expected)
        print("native: " + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "startup-frame-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [
          "0x0041E8BA", "0x0041E8E1", "0x0041E61F", "0x0041E64A"
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " startup-frame-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
