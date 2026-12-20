#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_paint_tile_resource.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;
let resource = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function pointerLabel(pointer) {
  if (pointer.isNull()) return "<null>";
  const value = pointer.toUInt32() >>> 0;
  if (value === 0x4b6058) return "<background>";
  if (value === 0x4b6598) return "<border>";
  if (resource !== null && value === (resource.toUInt32() >>> 0))
    return "<resource>";
  return hex32(value);
}
function resourceOffsetText(pointer) {
  if (pointer.isNull()) return "<null>";
  const value = pointer.toUInt32() >>> 0;
  const base = resource.toUInt32() >>> 0;
  if (value >= base && value < base + 0x540) return "<resource+" +
      hex32(value - base) + ">";
  return pointerLabel(pointer);
}
function rectangleText(pointer) {
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readU32()))
      .join(":");
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}
function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}
function writeU32At(target, value) {
  Memory.protect(target, 4, "rw-");
  target.writeU32(value >>> 0);
}
function writeS32At(target, value) {
  Memory.protect(target, 4, "rw-");
  target.writeS32(value | 0);
}

const triplets = new NativeCallback(object => {
  trace += "triplets=" + pointerLabel(object) + ":" +
      hex32(currentVector.triplets_result) + ";";
  return currentVector.triplets_result | 0;
}, "int", ["pointer"], "mscdecl");

const lookup = new NativeCallback((object, offset, first, count) => {
  trace += "lookup=<table>:" + hex32(offset) + ":" + hex32(first) + ":" +
      hex32(count) + ":" + hex32(currentVector.lookup_result) + ";";
  return currentVector.lookup_result >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const initialize = new NativeCallback((surface, source, width, height) => {
  trace += "init=" + pointerLabel(surface) + ":" + hex32(source) + ":" +
      hex32(width) + ":" + hex32(height) + ":" +
      hex32(currentVector.initialize_result) + ";";
  return currentVector.initialize_result | 0;
}, "int", ["pointer", "pointer", "uint", "uint"], "mscdecl");

const shade = new NativeCallback((surface, color, mode) => {
  trace += "shade=" + pointerLabel(surface) + ":" + hex32(color) + ":" +
      hex32(mode) + ":" + hex32(currentVector.shade_result) + ";";
  return currentVector.shade_result | 0;
}, "int", ["pointer", "uint", "int"], "mscdecl");

const destroy = new NativeCallback(surface => {
  trace += "destroy=" + pointerLabel(surface) + ";";
}, "void", ["pointer"], "mscdecl");

const readPalette = new NativeCallback((first, count, output) => {
  trace += "palette=" + hex32(first) + ":" + hex32(count) + ":" +
      resourceOffsetText(output) + ":" + hex32(currentVector.palette_fill) +
      ";";
  if (count > 0) output.writeByteArray(
      new Array((count * 3) >>> 0).fill(currentVector.palette_fill & 0xff));
}, "void", ["int", "int", "pointer"], "mscdecl");

const createBitmap = new NativeCallback((dc, width, height) => {
  trace += "bitmap=" + hex32(dc.toUInt32()) + ":" + hex32(width) + ":" +
      hex32(height) + ":" + hex32(currentVector.create_bitmap_result) + ";";
  return ptr(currentVector.create_bitmap_result >>> 0);
}, "pointer", ["pointer", "int", "int"], "stdcall");

const selectObject = new NativeCallback((dc, object) => {
  trace += "select=" + hex32(dc.toUInt32()) + ":" + pointerLabel(object) +
      ":" + hex32(currentVector.select_result) + ";";
  return ptr(currentVector.select_result >>> 0);
}, "pointer", ["pointer", "pointer"], "stdcall");

const createBrush = new NativeCallback(color => {
  trace += "brush=" + hex32(color) + ":" +
      hex32(currentVector.brush_result) + ";";
  return ptr(currentVector.brush_result >>> 0);
}, "pointer", ["uint"], "stdcall");

const fillRect = new NativeCallback((dc, rectangle, brush) => {
  trace += "fill=" + hex32(dc.toUInt32()) + ":" + rectangleText(rectangle) +
      ":" + pointerLabel(brush) + ":" + hex32(currentVector.fill_result) + ";";
  return currentVector.fill_result | 0;
}, "int", ["pointer", "pointer", "pointer"], "stdcall");

const render = new NativeCallback((surface, dc, x, y, mask, flags) => {
  trace += "render=" + pointerLabel(surface) + ":" + hex32(dc.toUInt32()) +
      ":" + hex32(x) + ":" + hex32(y) + ":" + hex32(mask) + ":" +
      hex32(flags) + ":" + hex32(currentVector.render_result) + ";";
  return currentVector.render_result | 0;
}, "int", ["pointer", "pointer", "int", "int", "uint", "uint"], "mscdecl");

const deleteObject = new NativeCallback(object => {
  trace += "delete=" + pointerLabel(object) + ":" +
      hex32(currentVector.delete_result) + ";";
  return currentVector.delete_result | 0;
}, "int", ["pointer"], "stdcall");

keepAlive.push(triplets, lookup, initialize, shade, destroy, readPalette,
               createBitmap, selectObject, createBrush, fillRect, render,
               deleteObject);
Interceptor.replace(address(0x40a79d), makeThiscallReplacement(triplets, 0));
Interceptor.replace(address(0x47fa40), makeThiscallReplacement(lookup, 3));
Interceptor.replace(address(0x40979d), makeThiscallReplacement(initialize, 3));
Interceptor.replace(address(0x40aa39), makeThiscallReplacement(shade, 2));
Interceptor.replace(address(0x409caa), makeThiscallReplacement(destroy, 0));
Interceptor.replace(address(0x47e9f1), readPalette);
Interceptor.replace(address(0x40a1c2), makeThiscallReplacement(render, 5));
replaceIat("CreateCompatibleBitmap", createBitmap);
replaceIat("SelectObject", selectObject);
replaceIat("CreateSolidBrush", createBrush);
replaceIat("FillRect", fillRect);
replaceIat("DeleteObject", deleteObject);

const prepare = new NativeFunction(
    address(0x40a83b), "int", ["pointer", "pointer", "uint", "int"],
    "thiscall");
keepAlive.push(prepare);

function descriptorSum() {
  let total = 0;
  for (let index = 0; index < 0x48 * 3; index++)
    total = (total + resource.add(0x34 + index).readU8()) >>> 0;
  return total;
}

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  resource = ptr(vector.resource >>> 0);
  Memory.protect(resource, 0x540, "rw-");
  resource.writeByteArray(new Array(0x540).fill(0));
  writeU32At(resource.add(0x20), vector.bitmap);
  writeU32At(resource.add(0x1c), vector.stored_color);
  writeU32At(resource.add(0x2c), vector.stored_mode);
  writeU32At(resource.add(0x30), vector.stored_selector);
  writeS32At(resource.add(0x24), vector.width);
  writeS32At(resource.add(0x28), vector.height);
  for (let index = 0; index < 0x48 * 3; index++)
    resource.add(0x34 + index).writeU8(vector.descriptor_seed & 0xff);
  writeU32At(address(0x492e20), vector.selector_state);
  writeU32At(address(0x492e24), vector.compatible_dc);

  const result = prepare(resource, ptr(vector.dc >>> 0), vector.color >>> 0,
                         vector.mode | 0);
  return "name=" + vector.case + " result=" + hex32(result) + " bitmap=" +
      hex32(resource.add(0x20).readU32()) + " color=" +
      hex32(resource.add(0x1c).readU32()) + " mode=" +
      hex32(resource.add(0x2c).readU32()) + " selector=" +
      hex32(resource.add(0x30).readU32()) + " descriptors=" +
      hex32(descriptorSum()) + " dc=" +
      hex32(address(0x492e24).readU32()) + " trace=" + trace;
});

send({done: true, rows: rows});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def signed32(value):
  value &= 0xffffffff
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("tile-resource vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "resource": number("resource", row),
      "dc": number("dc", row),
      "color": number("color", row),
      "mode": signed32(number("mode", row)),
      "bitmap": number("bitmap", row),
      "stored_color": number("stored_color", row),
      "stored_mode": number("stored_mode", row),
      "stored_selector": number("stored_selector", row),
      "descriptor_seed": number("descriptor_seed", row),
      "width": signed32(number("width", row)),
      "height": signed32(number("height", row)),
      "triplets_result": signed32(number("triplets_result", row)),
      "selector_state": number("selector_state", row),
      "compatible_dc": number("compatible_dc", row),
      "lookup_result": number("lookup_result", row),
      "initialize_result": signed32(number("initialize_result", row)),
      "shade_result": signed32(number("shade_result", row)),
      "palette_fill": number("palette_fill", row),
      "create_bitmap_result": number("create_bitmap_result", row),
      "select_result": number("select_result", row),
      "brush_result": number("brush_result", row),
      "fill_result": signed32(number("fill_result", row)),
      "render_result": signed32(number("render_result", row)),
      "delete_result": signed32(number("delete_result", row)),
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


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
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
        payloads.append(payload)
        finished.set()

  import_names = (
      "CreateCompatibleBitmap", "SelectObject", "CreateSolidBrush",
      "FillRect", "DeleteObject")
  iat = {name: find_import_iat(executable, name) for name in import_names}
  source = (FRIDA_SOURCE
            .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
            .replace("__IAT__", json.dumps(iat, separators=(",", ":"))))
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
      raise RuntimeError("tile-resource worker produced no snapshot")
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
  parser.add_argument("--case")
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  if args.case:
    vectors = [vector for vector in vectors if vector["case"] == args.case]
    if not vectors:
      raise ValueError("differential case was not found: " + args.case)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(args.vectors.resolve())]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f"mismatch at row {index}: C++={expected!r} native={actual!r}")
        break
    if len(cxx_rows) != len(native_rows):
      print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "window-paint-tile-resource",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0040A83B"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} tile-resource snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
