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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_paint_runtime.tsv"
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
function pointerLabel(pointer) {
  if (pointer.isNull()) return "<null>";
  const value = pointer.toUInt32() >>> 0;
  if (value === 0x492e08) return "<palette>";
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

const selectPalette = new NativeCallback((object, dc, foreground) => {
  trace += "palette=" + pointerLabel(object) + ":" + hex32(dc.toUInt32()) +
      ":" + hex32(foreground) + ";";
}, "void", ["pointer", "pointer", "int"], "mscdecl");

const getWindowLong = new NativeCallback((window, index) => {
  const handle = window.toUInt32() >>> 0;
  let style = 0;
  if (handle === (currentVector.window >>> 0)) style = currentVector.window_style;
  else if (handle === (currentVector.parent_window >>> 0))
    style = currentVector.parent_style;
  else if (handle === (currentVector.root_window >>> 0))
    style = currentVector.root_style;
  trace += "windowlong=" + hex32(handle) + ":" + hex32(index) + ":" +
      hex32(style) + ";";
  return style | 0;
}, "int", ["pointer", "int"], "stdcall");

const getParent = new NativeCallback(window => {
  const handle = window.toUInt32() >>> 0;
  let parent = 0;
  if (handle === (currentVector.window >>> 0)) parent = currentVector.parent_window;
  else if (handle === (currentVector.parent_window >>> 0))
    parent = currentVector.root_window;
  trace += "parent=" + hex32(handle) + ":" + hex32(parent) + ";";
  return ptr(parent >>> 0);
}, "pointer", ["pointer"], "stdcall");

const clientToScreen = new NativeCallback((window, point) => {
  const oldX = point.readS32();
  const oldY = point.add(4).readS32();
  point.writeS32(currentVector.screen_x | 0);
  point.add(4).writeS32(currentVector.screen_y | 0);
  trace += "clienttoscreen=" + hex32(window.toUInt32()) + ":" +
      hex32(oldX) + ":" + hex32(oldY) + ":" + hex32(point.readS32()) + ":" +
      hex32(point.add(4).readS32()) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const screenToClient = new NativeCallback((window, point) => {
  const oldX = point.readS32();
  const oldY = point.add(4).readS32();
  point.writeS32(currentVector.client_x | 0);
  point.add(4).writeS32(currentVector.client_y | 0);
  trace += "screentoclient=" + hex32(window.toUInt32()) + ":" +
      hex32(oldX) + ":" + hex32(oldY) + ":" + hex32(point.readS32()) + ":" +
      hex32(point.add(4).readS32()) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.client_rectangle[0] | 0);
  rectangle.add(4).writeS32(currentVector.client_rectangle[1] | 0);
  rectangle.add(8).writeS32(currentVector.client_rectangle[2] | 0);
  rectangle.add(12).writeS32(currentVector.client_rectangle[3] | 0);
  trace += "clientrect=" + hex32(window.toUInt32()) + ":" +
      rectangleText(rectangle) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const initializeResource = new NativeCallback((resource, width, height) => {
  trace += "init=" + pointerLabel(resource) + ":" + hex32(width) + ":" +
      hex32(height) + ";";
}, "void", ["pointer", "int", "int"], "mscdecl");

const registerExit = new NativeCallback(callback => {
  trace += "register=" + hex32(callback) + ":" +
      hex32(currentVector.registration_result) + ";";
  return currentVector.registration_result | 0;
}, "int", ["uint"], "mscdecl");

const drawTiled = new NativeCallback(
    (resource, dc, color, rectangle, point, mode) => {
      trace += "tile=" + pointerLabel(resource) + ":" + hex32(dc.toUInt32()) +
          ":" + hex32(color) + ":" + rectangleText(rectangle) + ":" +
          pointText(point) + ":" + hex32(mode) + ":" +
          hex32(currentVector.draw_result) + ";";
      return currentVector.draw_result >>> 0;
    }, "uint", ["pointer", "pointer", "uint", "pointer", "pointer", "int"],
    "mscdecl");

const getSystemColor = new NativeCallback(index => {
  trace += "sys=" + hex32(index) + ":" + hex32(currentVector.system_color) + ";";
  return currentVector.system_color >>> 0;
}, "uint", ["int"], "stdcall");

const createBrush = new NativeCallback(color => {
  trace += "brush=" + hex32(color) + ":" + hex32(currentVector.brush) + ";";
  return ptr(currentVector.brush >>> 0);
}, "pointer", ["uint"], "stdcall");

const fillRectangle = new NativeCallback((dc, rectangle, brush) => {
  trace += "fill=" + hex32(dc.toUInt32()) + ":" + rectangleText(rectangle) +
      ":" + pointerLabel(brush) + ":" + hex32(currentVector.fill_result) + ";";
  return currentVector.fill_result | 0;
}, "int", ["pointer", "pointer", "pointer"], "stdcall");

const deleteObject = new NativeCallback(object => {
  trace += "delete=" + pointerLabel(object) + ":" +
      hex32(currentVector.delete_result) + ";";
  return currentVector.delete_result | 0;
}, "int", ["pointer"], "stdcall");

const createRegion = new NativeCallback((left, top, right, bottom) => {
  trace += "region=" + hex32(left) + ":" + hex32(top) + ":" + hex32(right) +
      ":" + hex32(bottom) + ":" + hex32(currentVector.region) + ";";
  return ptr(currentVector.region >>> 0);
}, "pointer", ["int", "int", "int", "int"], "stdcall");

const selectClip = new NativeCallback((dc, region) => {
  trace += "clip=" + hex32(dc.toUInt32()) + ":" + pointerLabel(region) + ":" +
      hex32(currentVector.select_result) + ";";
  return currentVector.select_result | 0;
}, "int", ["pointer", "pointer"], "stdcall");

keepAlive.push(selectPalette, getWindowLong, getParent, clientToScreen,
               screenToClient, getClientRect, initializeResource, registerExit,
               drawTiled, getSystemColor, createBrush, fillRectangle,
               deleteObject, createRegion, selectClip);
replaceIat("GetWindowLongA", getWindowLong);
replaceIat("GetParent", getParent);
replaceIat("ClientToScreen", clientToScreen);
replaceIat("ScreenToClient", screenToClient);
replaceIat("GetClientRect", getClientRect);
replaceIat("GetSysColor", getSystemColor);
replaceIat("CreateSolidBrush", createBrush);
replaceIat("FillRect", fillRectangle);
replaceIat("DeleteObject", deleteObject);
replaceIat("CreateRectRgn", createRegion);
replaceIat("SelectClipRgn", selectClip);
Interceptor.replace(address(0x40b540), makeThiscallReplacement(selectPalette, 2));
Interceptor.replace(address(0x40ac82),
                    makeThiscallReplacement(initializeResource, 2));
Interceptor.replace(address(0x40ad27), makeThiscallReplacement(drawTiled, 5));
Interceptor.replace(address(0x481100), registerExit);

const drawBackground = new NativeFunction(
    address(0x4710c8), "uint",
    ["pointer", "pointer", "uint", "pointer", "int", "pointer"], "mscdecl");
const drawBorder = new NativeFunction(
    address(0x4712b1), "void",
    ["pointer", "pointer", "uint", "int", "pointer"], "mscdecl");
keepAlive.push(drawBackground, drawBorder);

function writeU8At(rva, value) {
  const target = address(rva);
  Memory.protect(target, 4, "rw-");
  target.writeU8(value & 0xff);
}

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  writeU8At(0x4b66a4, vector.initial_flags);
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
  let result = 0;
  if (vector.operation === 0x4710c8) {
    result = drawBackground(dc, window, vector.color >>> 0,
                            rectanglePointer, vector.mode | 0, pointPointer);
  } else if (vector.operation === 0x4712b1) {
    drawBorder(dc, window, vector.color >>> 0, vector.mode | 0, pointPointer);
  } else {
    throw new Error("unknown operation: " + vector.operation);
  }
  const flags = address(0x4b66a4).readU8();
  return "name=" + vector.case + " result=" + hex32(result) +
      " flags=" + flags.toString(16).padStart(2, "0") + " trace=" + trace;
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
    raise ValueError("window-paint vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "dc": number("dc", row),
      "window": number("window", row),
      "color": number("color", row),
      "rect_left": signed32(number("rect_left", row)),
      "rect_top": signed32(number("rect_top", row)),
      "rect_right": signed32(number("rect_right", row)),
      "rect_bottom": signed32(number("rect_bottom", row)),
      "rect_valid": number("rect_valid", row),
      "point_x": signed32(number("point_x", row)),
      "point_y": signed32(number("point_y", row)),
      "point_valid": number("point_valid", row),
      "mode": signed32(number("mode", row)),
      "system_color": number("system_color", row),
      "initial_flags": number("initial_flags", row),
      "window_style": number("window_style", row),
      "parent_window": number("parent_window", row),
      "parent_style": number("parent_style", row),
      "root_window": number("root_window", row),
      "root_style": number("root_style", row),
      "client_x": signed32(number("client_x", row)),
      "client_y": signed32(number("client_y", row)),
      "screen_x": signed32(number("screen_x", row)),
      "screen_y": signed32(number("screen_y", row)),
      "client_rectangle": [
          signed32(number("clientrect_left", row)),
          signed32(number("clientrect_top", row)),
          signed32(number("clientrect_right", row)),
          signed32(number("clientrect_bottom", row)),
      ],
      "draw_result": number("draw_result", row),
      "brush": number("brush", row),
      "fill_result": signed32(number("fill_result", row)),
      "delete_result": signed32(number("delete_result", row)),
      "registration_result": signed32(number("registration_result", row)),
      "region": number("region", row),
      "select_result": signed32(number("select_result", row)),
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
      "GetWindowLongA", "GetParent", "ClientToScreen", "ScreenToClient",
      "GetClientRect", "GetSysColor", "CreateSolidBrush", "FillRect",
      "DeleteObject", "CreateRectRgn", "SelectClipRgn")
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
        "suite": "window-paint-runtime",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004710C8", "0x004712B1"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-paint snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
