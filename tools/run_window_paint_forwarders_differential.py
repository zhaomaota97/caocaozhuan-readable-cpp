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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_paint_forwarders.tsv"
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
function rectangleText(pointer) {
  if (pointer.isNull()) return "<null>";
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(":");
}
function pointText(pointer) {
  if (pointer.isNull()) return "<null>";
  return hex32(pointer.readS32()) + ":" + hex32(pointer.add(4).readS32());
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const getSystemColor = new NativeCallback(index => {
  const value = index === 8 ? currentVector.secondary_system_color
                            : currentVector.system_color;
  trace += "sys=" + hex32(index) + ":" + hex32(value) + ";";
  return value >>> 0;
}, "uint", ["int"], "stdcall");

const drawBackground = new NativeCallback(
    (dc, window, color, rectangle, mode, point) => {
      trace += "background=" + hex32(dc.toUInt32()) + ":" +
          hex32(window.toUInt32()) + ":" + hex32(color) + ":" +
          rectangleText(rectangle) + ":" + hex32(mode) + ":" +
          pointText(point) + ";";
      return 0;
    }, "uint", ["pointer", "pointer", "uint", "pointer", "int", "pointer"],
    "mscdecl");

const drawBorder = new NativeCallback(
    (dc, window, color, mode, rectangle) => {
      trace += "border=" + hex32(dc.toUInt32()) + ":" +
          hex32(window.toUInt32()) + ":" + hex32(color) + ":" +
          hex32(mode) + ":" + rectangleText(rectangle) + ";";
    }, "void", ["pointer", "pointer", "uint", "int", "pointer"], "mscdecl");

const drawStyledBorder = new NativeCallback(
    (dc, window, primaryColor, secondaryColor, mode, rectangle) => {
      trace += "styled=" + hex32(dc.toUInt32()) + ":" +
          hex32(window.toUInt32()) + ":" + hex32(primaryColor) + ":" +
          hex32(secondaryColor) + ":" + hex32(mode) + ":" +
          rectangleText(rectangle) + ";";
    }, "void",
    ["pointer", "pointer", "uint", "uint", "int", "pointer"], "mscdecl");

const drawOwnerDrawBorder = new NativeCallback(
    (dc, window, primaryColor, secondaryColor, mode, parameters, rectangle) => {
      trace += "owner=" + hex32(dc.toUInt32()) + ":" +
          hex32(window.toUInt32()) + ":" + hex32(primaryColor) + ":" +
          hex32(secondaryColor) + ":" + hex32(mode) + ":" +
          pointText(parameters) + ":" + rectangleText(rectangle) + ";";
    }, "void",
    ["pointer", "pointer", "uint", "uint", "int", "pointer", "pointer"],
    "mscdecl");

keepAlive.push(getSystemColor, drawBackground, drawBorder, drawStyledBorder,
               drawOwnerDrawBorder);
replaceIat("GetSysColor", getSystemColor);
Interceptor.replace(address(0x4710c8), drawBackground);
Interceptor.replace(address(0x4712b1), drawBorder);
Interceptor.replace(address(0x4715ba), drawStyledBorder);
Interceptor.replace(address(0x4719b4), drawOwnerDrawBorder);

const drawDefaultBackground = new NativeFunction(
    address(0x47109e), "void",
    ["pointer", "pointer", "pointer", "int", "pointer"], "mscdecl");
const drawDefaultBorder = new NativeFunction(
    address(0x47128b), "void",
    ["pointer", "pointer", "int", "pointer"], "mscdecl");
const drawStyledDefaultBorder = new NativeFunction(
    address(0x47158b), "void",
    ["pointer", "pointer", "int", "pointer"], "mscdecl");
const drawOwnerDrawDefaultBorder = new NativeFunction(
    address(0x471981), "void",
    ["pointer", "pointer", "int", "pointer", "pointer"], "mscdecl");
keepAlive.push(drawDefaultBackground, drawDefaultBorder,
               drawStyledDefaultBorder, drawOwnerDrawDefaultBorder);

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.rect_left | 0);
  rectangle.add(4).writeS32(vector.rect_top | 0);
  rectangle.add(8).writeS32(vector.rect_right | 0);
  rectangle.add(12).writeS32(vector.rect_bottom | 0);
  const point = Memory.alloc(8);
  point.writeS32(vector.point_x | 0);
  point.add(4).writeS32(vector.point_y | 0);
  keepAlive.push(rectangle, point);
  const dc = ptr(vector.dc >>> 0);
  const window = ptr(vector.window >>> 0);
  const rectanglePointer = vector.rect_valid ? rectangle : ptr(0);
  const pointPointer = vector.point_valid ? point : ptr(0);
  if (vector.operation === 0x47109e) {
    drawDefaultBackground(dc, window, rectanglePointer, vector.mode | 0,
                          pointPointer);
  } else if (vector.operation === 0x47128b) {
    drawDefaultBorder(dc, window, vector.mode | 0, rectanglePointer);
  } else if (vector.operation === 0x47158b) {
    drawStyledDefaultBorder(dc, window, vector.mode | 0, rectanglePointer);
  } else if (vector.operation === 0x471981) {
    drawOwnerDrawDefaultBorder(dc, window, vector.mode | 0, pointPointer,
                               rectanglePointer);
  } else {
    throw new Error("unknown operation: " + vector.operation);
  }
  return "name=" + vector.case + " result=00000000 trace=" + trace;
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


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("window-paint vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "dc": number("dc", row),
      "window": number("window", row),
      "rect_left": int(row["rect_left"], 16),
      "rect_top": int(row["rect_top"], 16),
      "rect_right": int(row["rect_right"], 16),
      "rect_bottom": int(row["rect_bottom"], 16),
      "rect_valid": number("rect_valid", row),
      "point_x": number("point_x", row),
      "point_y": number("point_y", row),
      "point_valid": number("point_valid", row),
      "mode": int(row["mode"], 16),
      "color": number("color", row),
      "system_color": number("system_color", row),
      "secondary_system_color": number("secondary_system_color", row),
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

  iat = {"GetSysColor": find_import_iat(executable, "GetSysColor")}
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
      raise RuntimeError("window-paint worker produced no snapshot")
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
        "suite": "window-paint-forwarders",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0047109E", "0x0047128B", "0x0047158B",
                      "0x00471981"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-paint snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
