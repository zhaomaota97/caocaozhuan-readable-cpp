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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_button_paint.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;
let events = "";
let regionCounter = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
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

const getWindowLong = new NativeCallback((window, index) => {
  events += "getlong:" + pointerHex(window) + ":" + hex32(index) + ":" +
      hex32(currentVector.style) + ";";
  return currentVector.style | 0;
}, "int", ["pointer", "int"], "stdcall");

const getClientRectangle = new NativeCallback((window, rectangle) => {
  if (!rectangle.isNull()) {
    rectangle.writeS32(currentVector.rect_left | 0);
    rectangle.add(4).writeS32(currentVector.rect_top | 0);
    rectangle.add(8).writeS32(currentVector.rect_right | 0);
    rectangle.add(12).writeS32(currentVector.rect_bottom | 0);
  }
  events += "client:" + pointerHex(window) + ":" +
      rectangleText(rectangle) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  events += "state:" + pointerHex(window) + ":" + hex32(message) + ":" +
      hex32(currentVector.button_state) + ";";
  return ptr(currentVector.button_state >>> 0);
}, "pointer", ["pointer", "uint", "pointer", "pointer"], "stdcall");

const drawBackground = new NativeCallback(
    (dc, window, color, rectangle, mode, point) => {
      events += "background:" + pointerHex(dc) + ":" + pointerHex(window) +
          ":" + hex32(color) + ":" + rectangleText(rectangle) + ":" +
          hex32(mode) + ":" + pointText(point) + ";";
      return currentVector.background_result >>> 0;
    }, "uint", ["pointer", "pointer", "uint", "pointer", "int", "pointer"],
    "mscdecl");

const createSolidBrush = new NativeCallback(color => {
  const brush = 0x00abcdef;
  events += "brush:" + hex32(color) + ":" + hex32(brush) + ";";
  return ptr(brush);
}, "pointer", ["uint"], "stdcall");

const fillRectangle = new NativeCallback((dc, rectangle, brush) => {
  events += "fill:" + pointerHex(dc) + ":" + rectangleText(rectangle) + ":" +
      pointerHex(brush) + ";";
  return 1;
}, "int", ["pointer", "pointer", "pointer"], "stdcall");

const deleteObject = new NativeCallback(object => {
  events += "delete:" + pointerHex(object) + ";";
  return 1;
}, "int", ["pointer"], "stdcall");

const isWindowEnabled = new NativeCallback(window => {
  events += "enabled:" + pointerHex(window) + ":" +
      hex32(currentVector.enabled) + ";";
  return currentVector.enabled | 0;
}, "int", ["pointer"], "stdcall");

const drawImage = new NativeCallback(
    (dc, holder, rectangle, enabled, flags) => {
      events += "image:" + pointerHex(dc) + ":" + pointerHex(holder) + ":" +
          rectangleText(rectangle) + ":" + hex32(enabled) + ":" +
          hex32(flags) + ";";
    }, "void",
    ["pointer", "pointer", "pointer", "int", "uint"], "mscdecl");

const globalPredicate = new NativeCallback(state => {
  events += "global:" + pointerHex(state) + ":" +
      hex32(currentVector.global_predicate) + ";";
  return currentVector.global_predicate | 0;
}, "int", ["pointer"], "fastcall");

const drawCaption = new NativeCallback(
    (dc, window, format, textColor, rectangle, parameters, shadow) => {
      events += "caption:" + pointerHex(dc) + ":" + pointerHex(window) + ":" +
          hex32(format) + ":" + hex32(textColor) + ":" +
          rectangleText(rectangle) + ":" + pointText(parameters) + ":" +
          hex32(shadow) + ";";
      return currentVector.caption_width | 0;
    }, "int",
    ["pointer", "pointer", "uint", "uint", "pointer", "pointer", "int"],
    "mscdecl");

const createRectangleRegion = new NativeCallback(rectangle => {
  ++regionCounter;
  const region = (0x01010000 + regionCounter) >>> 0;
  events += "region:" + rectangleText(rectangle) + ":" + hex32(region) + ";";
  return ptr(region);
}, "pointer", ["pointer"], "stdcall");

const selectClipRegion = new NativeCallback((dc, region) => {
  events += "clip:" + pointerHex(dc) + ":" + pointerHex(region) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const excludeClipRectangle = new NativeCallback((dc, left, top, right, bottom) => {
  events += "exclude:" + pointerHex(dc) + ":" + hex32(left) + ":" +
      hex32(top) + ":" + hex32(right) + ":" + hex32(bottom) + ";";
  return 1;
}, "int", ["pointer", "int", "int", "int", "int"], "stdcall");

const getDeviceCaps = new NativeCallback((dc, index) => {
  events += "caps:" + pointerHex(dc) + ":" + hex32(index) + ":" +
      hex32(currentVector.dpi) + ";";
  return currentVector.dpi | 0;
}, "int", ["pointer", "int"], "stdcall");

const mulDiv = new NativeCallback((number, numerator, denominator) => {
  const result = Math.trunc((number * numerator) / denominator);
  events += "mul:" + hex32(number) + ":" + hex32(numerator) + ":" +
      hex32(denominator) + ":" + hex32(result) + ";";
  return result | 0;
}, "int", ["int", "int", "int"], "stdcall");

const getBaseUnits = new NativeCallback(() => {
  events += "base:" + hex32(currentVector.base_units) + ";";
  return currentVector.base_units >>> 0;
}, "uint", [], "stdcall");

const playActivationSound = new NativeCallback((state, unused, sound) => {
  events += "sound:004b69b0;";
}, "void", ["pointer", "pointer", "int"], "fastcall");

keepAlive.push(getWindowLong, getClientRectangle, sendMessage, drawBackground,
               createSolidBrush, fillRectangle, deleteObject, isWindowEnabled,
               drawImage, globalPredicate, drawCaption, createRectangleRegion,
               selectClipRegion, excludeClipRectangle, getDeviceCaps, mulDiv,
               getBaseUnits, playActivationSound);
const replacements = {
  "GetWindowLongA": getWindowLong,
  "GetClientRect": getClientRectangle,
  "SendMessageA": sendMessage,
  "CreateSolidBrush": createSolidBrush,
  "FillRect": fillRectangle,
  "DeleteObject": deleteObject,
  "IsWindowEnabled": isWindowEnabled,
  "CreateRectRgnIndirect": createRectangleRegion,
  "SelectClipRgn": selectClipRegion,
  "ExcludeClipRect": excludeClipRectangle,
  "GetDeviceCaps": getDeviceCaps,
  "MulDiv": mulDiv,
  "GetDialogBaseUnits": getBaseUnits,
};
for (const name of Object.keys(replacements)) replaceIat(name, replacements[name]);
Interceptor.replace(address(0x4710c8), drawBackground);
Interceptor.replace(address(0x472403), drawImage);
Interceptor.replace(address(0x40b0b8), globalPredicate);
Interceptor.replace(address(0x4714e4), drawCaption);
Interceptor.replace(address(0x4746ad), playActivationSound);

const drawNative = new NativeFunction(
    address(0x4719b4), "void",
    ["pointer", "pointer", "uint", "uint", "int", "pointer", "pointer"],
    "mscdecl");
keepAlive.push(drawNative);
const focusAddress = moduleBase.add(0xb68f8);

const rows = vectors.map(vector => {
  currentVector = vector;
  events = "";
  regionCounter = 0;
  focusAddress.writePointer(ptr(vector.focus_window >>> 0));
  const point = Memory.alloc(8);
  point.writeS32(vector.point_x | 0);
  point.add(4).writeS32(vector.point_y | 0);
  keepAlive.push(point);
  drawNative(ptr(vector.dc >>> 0), ptr(vector.window >>> 0),
             vector.primary_color >>> 0, vector.secondary_color >>> 0,
             vector.mode | 0,
             vector.image_holder_valid ? ptr(vector.image_holder >>> 0) : ptr(0),
             vector.point_valid ? point : ptr(0));
  const focus = focusAddress.readPointer().toUInt32();
  return "name=" + vector.case + " focus=" + hex32(focus) +
      " events=" + events;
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
    raise ValueError("button-paint vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "dc": number("dc", row),
      "window": number("window", row),
      "style": int(row["style"], 16),
      "button_state": number("button_state", row),
      "rect_left": int(row["rect_left"], 16),
      "rect_top": int(row["rect_top"], 16),
      "rect_right": int(row["rect_right"], 16),
      "rect_bottom": int(row["rect_bottom"], 16),
      "primary_color": number("primary_color", row),
      "secondary_color": number("secondary_color", row),
      "mode": int(row["mode"], 16),
      "point_x": int(row["point_x"], 16),
      "point_y": int(row["point_y"], 16),
      "point_valid": number("point_valid", row),
      "focus_window": number("focus_window", row),
      "background_result": number("background_result", row),
      "image_holder_valid": number("image_holder_valid", row),
      "image_holder": number("image_holder", row),
      "enabled": int(row["enabled"], 16),
      "global_predicate": int(row["global_predicate"], 16),
      "dpi": int(row["dpi"], 16),
      "base_units": number("base_units", row),
      "caption_width": int(row["caption_width"], 16),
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
      "GetWindowLongA", "GetClientRect", "SendMessageA", "CreateSolidBrush",
      "FillRect", "DeleteObject", "IsWindowEnabled", "CreateRectRgnIndirect",
      "SelectClipRgn", "ExcludeClipRect", "GetDeviceCaps", "MulDiv",
      "GetDialogBaseUnits")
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
      raise RuntimeError("button-paint worker produced no snapshot")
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
        "suite": "window-button-paint",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004719B4"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-button-paint snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
