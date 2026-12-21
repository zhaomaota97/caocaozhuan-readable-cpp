#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_region_configure.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00453C17

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const buffers = [Memory.alloc(1), Memory.alloc(1), Memory.alloc(1)];
let lookupIndex = 0;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
}
function bufferName(pointer) {
  for (let index = 0; index < buffers.length; index++) {
    if (u32(pointer) === u32(buffers[index])) return "b" + index;
  }
  return "external";
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  code.push(0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

const retain = new NativeCallback(() => {
  events += "retain/";
}, "void", [], "mscdecl");
const release = new NativeCallback(() => {
  events += "release/";
}, "void", [], "mscdecl");
const configure = new NativeCallback((state, color, tail) => {
  events += "configure=" + hex(state, 8) + ":" + hex(color, 8) + ":" +
      hex(tail, 8) + "/";
}, "void", ["uint", "uint", "uint"], "mscdecl");
const lookup = new NativeCallback((object, offset, first, count) => {
  const result = buffers[lookupIndex++];
  events += "lookup=" + hex(object, 8) + ":" + hex(offset, 8) + ":" +
      hex(first, 8) + ":" + hex(count, 8) + ":b" + (lookupIndex - 1) + "/";
  return result;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  events += "capture=" + hex(x, 8) + ":" + hex(y, 8) + ":" +
      hex(width, 8) + ":" + hex(height, 8) + ":" + bufferName(bitmap) + "/";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const tint = new NativeCallback((pixels, width, height, shade) => {
  events += "tint=" + hex(width, 8) + ":" + hex(height, 8) + ":" +
      hex(shade, 8) + ":" + bufferName(pixels) + "/";
}, "void", ["pointer", "int", "int", "uchar"], "mscdecl");
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  events += "draw=" + hex(x, 8) + ":" + hex(y, 8) + ":" +
      hex(width, 8) + ":" + hex(height, 8) + ":" + bufferName(bitmap) + "/";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const line = new NativeCallback((x1, y1, x2, y2, pattern) => {
  events += "line=" + hex(x1, 8) + ":" + hex(y1, 8) + ":" +
      hex(x2, 8) + ":" + hex(y2, 8) + ":" + hex(pattern, 8) + "/";
}, "void", ["int", "int", "int", "int", "uint"], "mscdecl");

keepAlive.push(retain, release, configure, lookup, capture, tint, draw, line);
Interceptor.replace(address(0x0041E5DB),
                    makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x0041E5F6),
                    makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x0047D1F1),
                    makeCdeclCallbackWrapper(configure, 3));
Interceptor.replace(address(0x0047FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x0047E251),
                    makeCdeclCallbackWrapper(capture, 5));
Interceptor.replace(address(0x00430480),
                    makeCdeclCallbackWrapper(tint, 4));
Interceptor.replace(address(0x0047E09B),
                    makeCdeclCallbackWrapper(draw, 5));
Interceptor.replace(address(0x0047D4BE),
                    makeCdeclCallbackWrapper(line, 5));

const target = new NativeFunction(
    address(0x00453C17), "void",
    ["pointer", "uint", "uint", "uint", "uint"], "thiscall");
keepAlive.push(target);

const rows = [];
for (const vector of vectors) {
  const camera = Memory.alloc(0x50);
  camera.writeByteArray(new Uint8Array(0x50));
  camera.add(0x3c).writeU32(vector.camera_x >>> 0);
  camera.add(0x40).writeU32(vector.camera_y >>> 0);
  lookupIndex = 0;
  events = "";
  target(camera, vector.x >>> 0, vector.y >>> 0,
         vector.width >>> 0, vector.height >>> 0);
  let fields = "fields=";
  for (let offset = 0x44; offset <= 0x47; offset++) {
    fields += camera.add(offset).readU8().toString(16).padStart(2, "0");
  }
  rows.push("name=" + vector.name + " events=" + events + fields + "/");
}
send({rows: rows, done: true});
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
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "camera_x": int(row["camera_x"], 16),
          "camera_y": int(row["camera_y"], 16),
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
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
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
    if not finished.wait(60):
      raise RuntimeError("map-region-configure worker produced no snapshot")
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
      "suite": "map-region-configure",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorFileSha256": sha256(vectors_path),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " map-region-configure snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
