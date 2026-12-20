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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_paint_tiled.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function pointerLabel(pointer) {
  if (pointer.isNull()) return "<null>";
  const value = pointer.toUInt32() >>> 0;
  if (value === 0x4b6058) return "<background>";
  if (value === 0x4b6598) return "<border>";
  return hex32(value);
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
function writeU32At(rva, value) {
  const target = address(rva);
  Memory.protect(target, 4, "rw-");
  target.writeU32(value >>> 0);
}
function writeS32At(rva, value) {
  const target = address(rva);
  Memory.protect(target, 4, "rw-");
  target.writeS32(value | 0);
}

const prepare = new NativeCallback((resource, dc, color, mode) => {
  trace += "prepare=" + pointerLabel(resource) + ":" + hex32(dc.toUInt32()) +
      ":" + hex32(color) + ":" + hex32(mode) + ":" +
      hex32(currentVector.bitmap) + ":" +
      hex32(currentVector.tile_width) + ":" +
      hex32(currentVector.tile_height) + ":" +
      hex32(currentVector.cache_mode) + ":" +
      hex32(currentVector.palette_state) + ":" +
      hex32(currentVector.prepare_result) + ";";
  return currentVector.prepare_result | 0;
}, "int", ["pointer", "pointer", "uint", "int"], "mscdecl");

const createDc = new NativeCallback(dc => {
  trace += "createdc=" + hex32(dc.toUInt32()) + ":" +
      hex32(currentVector.create_dc_result) + ";";
  return ptr(currentVector.create_dc_result >>> 0);
}, "pointer", ["pointer"], "stdcall");

const selectObject = new NativeCallback((dc, object) => {
  trace += "select=" + hex32(dc.toUInt32()) + ":" +
      pointerLabel(object) + ":" + hex32(currentVector.select_result) + ";";
  return ptr(currentVector.select_result >>> 0);
}, "pointer", ["pointer", "pointer"], "stdcall");

const bitBlt = new NativeCallback(
    (destination, x, y, width, height, source, sourceX, sourceY, rop) => {
      trace += "bitblt=" + hex32(destination.toUInt32()) + ":" + hex32(x) +
          ":" + hex32(y) + ":" + hex32(width) + ":" + hex32(height) + ":" +
          hex32(source.toUInt32()) + ":" + hex32(sourceX) + ":" +
          hex32(sourceY) + ":" + hex32(rop) + ":" +
          hex32(currentVector.bitblt_result) + ";";
      return currentVector.bitblt_result | 0;
    }, "int",
    ["pointer", "int", "int", "int", "int", "pointer", "int", "int", "uint"],
    "stdcall");

keepAlive.push(prepare, createDc, selectObject, bitBlt);
replaceIat("CreateCompatibleDC", createDc);
replaceIat("SelectObject", selectObject);
replaceIat("BitBlt", bitBlt);
Interceptor.replace(address(0x40a83b), makeThiscallReplacement(prepare, 3));

const drawTiled = new NativeFunction(
    address(0x40ad27), "uint",
    ["pointer", "pointer", "uint", "pointer", "pointer", "int"], "thiscall");
keepAlive.push(drawTiled);

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  writeU32At(0x492e20, vector.selector_state);
  writeU32At(0x492e24, vector.existing_dc);
  writeU32At(vector.resource + 0x20, vector.bitmap);
  writeS32At(vector.resource + 0x24, vector.tile_width);
  writeS32At(vector.resource + 0x28, vector.tile_height);
  writeU32At(vector.resource + 0x2c, vector.cache_mode);
  writeU32At(vector.resource + 0x30, vector.palette_state);

  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.rect_left | 0);
  rectangle.add(4).writeS32(vector.rect_top | 0);
  rectangle.add(8).writeS32(vector.rect_right | 0);
  rectangle.add(12).writeS32(vector.rect_bottom | 0);
  const point = Memory.alloc(8);
  point.writeS32(vector.point_x | 0);
  point.add(4).writeS32(vector.point_y | 0);
  keepAlive.push(rectangle, point);

  const result = drawTiled(
      ptr(vector.resource >>> 0), ptr(vector.dc >>> 0), vector.color >>> 0,
      rectangle, vector.point_valid ? point : ptr(0), vector.mode | 0);
  return "name=" + vector.case + " result=" + hex32(result) +
      " selector=" + hex32(address(0x492e20).readU32()) +
      " dc=" + hex32(address(0x492e24).readU32()) + " trace=" + trace;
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
    raise ValueError("tiled-paint vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "resource": number("resource", row),
      "dc": number("dc", row),
      "color": number("color", row),
      "rect_left": signed32(number("rect_left", row)),
      "rect_top": signed32(number("rect_top", row)),
      "rect_right": signed32(number("rect_right", row)),
      "rect_bottom": signed32(number("rect_bottom", row)),
      "point_x": signed32(number("point_x", row)),
      "point_y": signed32(number("point_y", row)),
      "point_valid": number("point_valid", row),
      "mode": signed32(number("mode", row)),
      "selector_state": number("selector_state", row),
      "existing_dc": number("existing_dc", row),
      "bitmap": number("bitmap", row),
      "tile_width": signed32(number("tile_width", row)),
      "tile_height": signed32(number("tile_height", row)),
      "cache_mode": number("cache_mode", row),
      "palette_state": number("palette_state", row),
      "create_dc_result": number("create_dc_result", row),
      "prepare_result": signed32(number("prepare_result", row)),
      "select_result": number("select_result", row),
      "bitblt_result": signed32(number("bitblt_result", row)),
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

  import_names = ("CreateCompatibleDC", "SelectObject", "BitBlt")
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
      raise RuntimeError("tiled-paint worker produced no snapshot")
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
        "suite": "window-paint-tiled",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0040AD27"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} tiled-paint snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
