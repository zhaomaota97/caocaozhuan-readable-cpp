#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_sprite_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0043E572, 0x0045137C, 0x0043EB1F)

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
function checksumPointer(pointer, bytes) {
  return checksum(new Uint8Array(pointer.readByteArray(bytes)));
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
function makeFastcallCallbackWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0x52, 0x51,
                0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
                0x83, 0xC4, 8, 0xC9, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(6).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const blockMask = new NativeCallback((object, mask) => {
  current.trace += "mask=" + hex32(mask) + ";";
  const byte = current.record_0d;
  return (byte & u32(mask)) === u32(mask) ? 1 : 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const predicate = new NativeCallback(() => {
  current.trace += "predicate;";
  return u32(current.predicate);
}, "uint", ["pointer", "pointer"], "mscdecl");
const unitClass = new NativeCallback((index) => {
  current.trace += "class=" + hex32(index) + ";";
  return u32(current.unit_class);
}, "uint", ["uint"], "mscdecl");
const mode = new NativeCallback(() => current.mode & 0xff,
                                "uchar", [], "mscdecl");
const recordMask = new NativeCallback((object, mask) =>
  current.record_1e & u32(mask), "uint", ["pointer", "uint"], "mscdecl");
const lookup = new NativeCallback((object, offset, first, count) => {
  const buffer = Memory.alloc(0x10000);
  const bytes = new Uint8Array(0x10000);
  for (let index = 0; index < bytes.length; index += 1) {
    bytes[index] = (current.seed + u32(offset) * 3 + index * 0x11) & 0xff;
  }
  buffer.writeByteArray(bytes);
  current.buffers.push(buffer);
  current.trace += "lookup=" + hex32(offset) + ":" +
      hex32(checksum(bytes.subarray(0, 0x20))) + ";";
  return buffer;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const recordCoordinates = new NativeCallback(() =>
  current.record.add(6), "pointer", ["pointer"], "mscdecl");
const actionCode = new NativeCallback(() => {
  current.trace += "action;";
  return current.action & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const classByte = new NativeCallback(() => {
  current.trace += "class-byte;";
  return current.record_0f & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const copy = new NativeCallback((source, destination, bytes) => {
  const data = new Uint8Array(source.readByteArray(u32(bytes)));
  destination.writeByteArray(data);
  current.trace += "copy=" + hex32(bytes) + ":" + hex32(checksum(data)) + ";";
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const maskedCopy = new NativeCallback((destination, source, width, rows,
                                       replacement) => {
  const bytes = u32(width) * u32(rows);
  const input = new Uint8Array(source.readByteArray(bytes));
  const output = new Uint8Array(bytes);
  for (let index = 0; index < bytes; index += 1) {
    output[index] = (input[index] + u32(replacement) + index) & 0xff;
  }
  destination.writeByteArray(output);
  current.trace += "masked=" + hex32(width) + ":" + hex32(rows) + ":" +
      hex32(replacement) + ":" +
      hex32(checksum(output.subarray(0, Math.min(bytes, 0x20)))) + ";";
}, "void", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
const reverseRows = new NativeCallback((width, rows, source, destination) => {
  const rowBytes = width & 0xffff;
  const rowCount = rows | 0;
  const input = new Uint8Array(source.readByteArray(rowBytes * rowCount));
  const output = new Uint8Array(rowBytes * rowCount);
  for (let row = 0; row < rowCount; row += 1) {
    const sourceOffset = row * rowBytes;
    const targetOffset = (rowCount - 1 - row) * rowBytes;
    output.set(input.subarray(sourceOffset, sourceOffset + rowBytes),
               targetOffset);
  }
  destination.writeByteArray(output);
  current.trace += "reverse=" + hex32(width) + ":" + hex32(rows) + ":" +
      hex32(checksum(output)) + ";";
}, "void", ["uint", "int", "pointer", "pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap, state) => {
  const bytes = Math.min(u32(width) * u32(height), 0x900);
  current.trace += "bitmap=" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(width) + ":" + hex32(height) + ":" + hex32(state) + ":" +
      hex32(checksumPointer(bitmap, bytes)) + ";";
}, "void", ["pointer", "pointer", "uint", "int", "pointer", "uint"],
   "mscdecl");
const recordField = new NativeCallback(() => {
  current.trace += "field;";
  return u32(current.field_10);
}, "uint", ["pointer"], "mscdecl");
const tint = new NativeCallback((pixels, width, height, shade) => {
  const bytes = u32(width) * u32(height);
  const data = new Uint8Array(pixels.readByteArray(bytes));
  current.trace += "tint=" + hex32(width) + ":" + hex32(height) + ":" +
      hex32(shade) + ":" + hex32(checksum(data)) + ";";
  for (let index = 0; index < bytes; index += 1) {
    data[index] = (data[index] + u32(shade) + index) & 0xff;
  }
  pixels.writeByteArray(data);
}, "void", ["pointer", "int", "int", "uchar"], "mscdecl");
const adjust = new NativeCallback((pixels, width, height, blue, green, red) => {
  const bytes = u32(width) * u32(height);
  const data = new Uint8Array(pixels.readByteArray(bytes));
  current.trace += "adjust=" + hex32(width) + ":" + hex32(height) + ":" +
      hex32(blue) + ":" + hex32(green) + ":" + hex32(red) + ":" +
      hex32(checksum(data)) + ";";
  for (let index = 0; index < bytes; index += 1) {
    data[index] = (data[index] + u32(blue) + u32(green) + u32(red) + index) &
        0xff;
  }
  pixels.writeByteArray(data);
}, "void", ["pointer", "int", "int", "uchar", "uchar", "uchar"], "mscdecl");
const unitRecord = new NativeCallback(() => current.record,
                                      "pointer", ["uint"], "mscdecl");

keepAlive.push(blockMask, predicate, unitClass, mode, recordMask, lookup,
               recordCoordinates, actionCode, classByte, copy, maskedCopy,
               reverseRows, drawBitmap, recordField, tint, adjust, unitRecord);
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(blockMask, 1));
Interceptor.replace(address(0x44015a),
                    makeFastcallCallbackWrapper(predicate));
Interceptor.replace(address(0x43e515), unitClass);
Interceptor.replace(address(0x41c2d0), mode);
Interceptor.replace(address(0x4066e0),
                    makeThiscallCallbackWrapper(recordMask, 1));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x403360),
                    makeThiscallCallbackWrapper(recordCoordinates, 0));
Interceptor.replace(address(0x435991),
                    makeThiscallCallbackWrapper(actionCode, 1));
Interceptor.replace(address(0x43e320),
                    makeThiscallCallbackWrapper(classByte, 0));
Interceptor.replace(address(0x47fcfd), makeCdeclCallbackWrapper(copy, 3));
Interceptor.replace(address(0x430a07),
                    makeCdeclCallbackWrapper(maskedCopy, 5));
Interceptor.replace(address(0x41ee53),
                    makeCdeclCallbackWrapper(reverseRows, 4));
Interceptor.replace(address(0x451913),
                    makeCdeclCallbackWrapper(drawBitmap, 6));
Interceptor.replace(address(0x472c90),
                    makeThiscallCallbackWrapper(recordField, 0));
Interceptor.replace(address(0x430480), makeCdeclCallbackWrapper(tint, 4));
Interceptor.replace(address(0x43053e), makeCdeclCallbackWrapper(adjust, 6));
Interceptor.replace(address(0x4b2c50), unitRecord);

const selectSprite = new NativeFunction(
    address(0x43e572), "pointer", ["int"], "mscdecl");
const renderImage = new NativeFunction(
    address(0x45137c), "void",
    ["pointer", "pointer", "uint", "uint", "uint", "pointer"], "mscdecl");
const drawUnit = new NativeFunction(
    address(0x43eb1f), "void", ["pointer", "pointer", "int"], "mscdecl");
keepAlive.push(selectSprite, renderImage, drawUnit);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {trace: "", buffers: []});
  current.record = Memory.alloc(0x24);
  current.record.writeByteArray(new Uint8Array(0x24));
  current.record.add(0x0d).writeU8(vector.record_0d);
  current.record.add(0x1e).writeU8(vector.record_1e);
  current.record.add(0x0f).writeU8(vector.record_0f);
  current.record.add(0x10).writeU8(vector.field_10 & 0xff);
  current.record.add(0x06).writeU8(0x12);
  current.record.add(0x07).writeU8(0x34);
  const globalRecord = address(0x4b2c50).add(vector.unit_index * 0x24);
  globalRecord.writeByteArray(current.record.readByteArray(0x24));
  const pixels = Memory.alloc(Math.max(vector.width * vector.height, 0x1000));
  const pixelBytes = new Uint8Array(pixels.readByteArray(
      Math.max(vector.width * vector.height, 0x1000)));
  for (let index = 0; index < pixelBytes.length; index += 1) {
    pixelBytes[index] = (vector.seed + index * 0x1d) & 0xff;
  }
  pixels.writeByteArray(pixelBytes);
  let result = 0;
  try {
    if (vector.operation === "select") {
      const pointer = selectSprite(vector.unit_index);
      result = checksumPointer(pointer, 0x20);
    } else if (vector.operation === "render") {
      renderImage(ptr(vector.x), ptr(vector.y), vector.width, vector.height,
                  vector.unit_index, pixels);
    } else if (vector.operation === "draw") {
      drawUnit(ptr(vector.x), ptr(vector.y), vector.unit_index);
    } else {
      throw new Error("unknown unit sprite operation");
    }
    return "name=" + vector.name + " trace=" + current.trace +
        " result=" + hex32(result);
  } catch (error) {
    throw new Error(vector.name + ": " + String(error && error.stack || error));
  }
}

try {
  send({rows: vectors.map(snapshot), done: true});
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
      result.append({
          "name": row["case"],
          "operation": row["operation"],
          "unit_index": int(row["unit_index"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "mode": int(row["mode"], 16),
          "record_0d": int(row["record_0d"], 16),
          "record_1e": int(row["record_1e"], 16),
          "record_0f": int(row["record_0f"], 16),
          "field_10": int(row["field_10"], 16),
          "action": int(row["action"], 16),
          "unit_class": int(row["unit_class"], 16),
          "predicate": int(row["predicate"], 16),
          "seed": int(row["seed"], 16),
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
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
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
    if not finished.wait(60):
      raise RuntimeError("unit-sprite worker produced no snapshot")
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
      "suite": "unit-sprite-render",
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
  print("PASS: " + str(len(vectors)) + " unit-sprite snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
