#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_region_helpers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00451DBD, 0x00451ECD, 0x00452744)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function checksum(bytes) {
  let result = 0x811c9dc5;
  for (let index = 0; index < bytes.length; index += 1) {
    result = Math.imul(result ^ bytes[index], 0x01000193);
  }
  return result >>> 0;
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
  keepAlive.push(stub);
  return stub;
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

const lookup = new NativeCallback((object, offset, first, count) => {
  current.trace += "lookup=" + hex32(offset) + ";";
  const buffer = Memory.alloc(0x10000);
  const bytes = new Uint8Array(0x10000);
  for (let index = 0; index < bytes.length; index += 1) {
    bytes[index] = (current.seed + u32(offset) * 3 + index * 0x11) & 0xff;
  }
  buffer.writeByteArray(bytes);
  current.buffers.push(buffer);
  return buffer;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const mode = new NativeCallback(() => current.mode & 0xff,
                                "uchar", ["pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap, state) => {
  current.trace += "bitmap=" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
      ":" + hex32(height) + ":" + hex32(state) + ":" + hex32(bitmap.readU32()) + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const configureSurface = new NativeCallback((state, color, tailColor) => {
  current.trace += "configure=" + hex32(state) + ":" + hex32(color) + ":" +
      hex32(tailColor) + ";";
}, "void", ["uint", "uint", "uint"], "mscdecl");
const markerBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  current.trace += "marker-bitmap=" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(width) + ":" + hex32(height) + ":" + hex32(bitmap.readU32()) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");

keepAlive.push(lookup, mode, drawBitmap, configureSurface, markerBitmap);
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x41c2d0),
                    makeThiscallCallbackWrapper(mode, 0));
Interceptor.replace(address(0x451913),
                    makeCdeclCallbackWrapper(drawBitmap, 6));
Interceptor.replace(address(0x47d1f1),
                    makeCdeclCallbackWrapper(configureSurface, 3));
Interceptor.replace(address(0x47e09b),
                    makeCdeclCallbackWrapper(markerBitmap, 5));

const drawMarker = new NativeFunction(
    address(0x451dbd), "void", ["pointer", "int", "int", "uchar"], "thiscall");
const selectCursor = new NativeFunction(
    address(0x451ecd), "uint", ["pointer", "uint", "uint"], "thiscall");
const drawOverlay = new NativeFunction(
    address(0x452744), "void", ["int", "int", "uchar"], "mscdecl");
keepAlive.push(drawMarker, selectCursor, drawOverlay);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {trace: "", buffers: []});
  const object = Memory.alloc(0x1b90);
  object.writeByteArray(new Uint8Array(0x1b90));
  object.add(0x126f).writeByteArray(new Uint8Array(0x900).fill(0xa5));
  object.add(0x54).writeU8(vector.selected_x & 0xff);
  object.add(0x55).writeU8(vector.selected_y & 0xff);
  object.add(0x61).writeU8(vector.mode & 0xff);
  object.add(0x6e).writeU8(vector.initial_marker & 0xff);
  let result = 0;
  if (vector.operation === "marker") {
    drawMarker(object, vector.x | 0, vector.y | 0, vector.marker & 0xff);
  } else if (vector.operation === "selection") {
    result = u32(selectCursor(object, vector.x >>> 0, vector.y >>> 0));
  } else {
    drawOverlay(vector.x | 0, vector.y | 0, vector.overlay & 0xff);
  }
  const pattern = new Uint8Array(object.add(0x126f).readByteArray(0x900));
  return "name=" + vector.name + " trace=" + current.trace +
      " marker=" + hex32(object.add(0x6e).readU8()) +
      " pattern=" + hex32(checksum(pattern)) + " result=" + hex32(result);
}

try {
  send({done: true, rows: vectors.map(vector => {
    try {
      return snapshot(vector);
    } catch (error) {
      return "name=" + vector.name + " error=" + String(error);
    }
  })});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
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
      value = {"name": row["case"], "operation": row["operation"]}
      for field in ("x", "y"):
        value[field] = int(row[field], 16)
      for field in ("initial_marker", "marker", "mode", "selected_x",
                    "selected_y", "overlay", "seed"):
        value[field] = int(row[field], 16)
      result.append(value)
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
      raise RuntimeError("map-region helper worker produced no snapshot")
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
      "suite": "map-region-helpers",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{address:08X}" for address in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " map-helper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
