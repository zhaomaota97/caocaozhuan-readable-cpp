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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_static_control.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function bytesHex(pointer, count) {
  if (pointer.isNull()) return "<null>";
  const bytes = new Uint8Array(pointer.readByteArray(count));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("");
}
function asciiBytes(text) { return Array.from(text, char => char.charCodeAt(0)); }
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

const getClassName = new NativeCallback((window, name, capacity) => {
  const encoded = asciiBytes(currentVector.class_name);
  const copied = Math.min(encoded.length, capacity);
  if (!name.isNull() && capacity > 0) {
    name.writeByteArray(encoded.slice(0, copied));
    if (copied < capacity) name.add(copied).writeU8(0);
  }
  events += "class:" + pointerHex(window) + ":" +
      bytesHex(name, copied) + ":" + hex32(capacity) + ";";
  return copied;
}, "int", ["pointer", "pointer", "int"], "stdcall");

const compareClassName = new NativeCallback((left, right) => {
  const leftText = left.readUtf8String();
  const rightText = right.readUtf8String();
  const result = leftText.toUpperCase() === rightText.toUpperCase() ? 0 : 1;
  events += "cmp:" + bytesHex(
      left, Array.from(leftText).length) + ":" +
      bytesHex(right, Array.from(rightText).length) + ":" +
      hex32(result) + ";";
  return result;
}, "int", ["pointer", "pointer"], "mscdecl");

const isWindowEnabled = new NativeCallback(window => {
  events += "enabled:" + pointerHex(window) + ":" +
      hex32(currentVector.enabled) + ";";
  return currentVector.enabled | 0;
}, "int", ["pointer"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  let result = 0;
  if (wparam.toUInt32() === 0) result = currentVector.send_zero >>> 0;
  else if (wparam.toUInt32() === 3) result = currentVector.send_three >>> 0;
  else if (wparam.toUInt32() === 1) result = currentVector.send_icon >>> 0;
  events += "send:" + pointerHex(window) + ":" + hex32(message) + ":" +
      hex32(wparam.toUInt32()) + ":" + hex32(result) + ";";
  return ptr(result);
}, "pointer", ["pointer", "uint", "pointer", "pointer"], "stdcall");

const drawBackground = new NativeCallback(
    (dc, window, color, rectangle, mode, point) => {
      events += "background:" + pointerHex(dc) + ":" + pointerHex(window) +
          ":" + hex32(color) + ":" + rectangleText(rectangle) + ":" +
          hex32(mode) + ":" + pointText(point) + ";";
      return currentVector.background_result >>> 0;
    }, "uint", ["pointer", "pointer", "uint", "pointer", "int", "pointer"],
    "mscdecl");

const drawButton = new NativeCallback(
    (dc, window, primary, secondary, mode, parameters, point) => {
      events += "button:" + pointerHex(dc) + ":" + pointerHex(window) + ":" +
          hex32(primary) + ":" + hex32(secondary) + ":" + hex32(mode) + ":" +
          pointText(parameters) + ":" + pointText(point) + ";";
    }, "void",
    ["pointer", "pointer", "uint", "uint", "int", "pointer", "pointer"],
    "mscdecl");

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

const getIconInfo = new NativeCallback((icon, information) => {
  if (!information.isNull()) {
    information.writeS32(1);
    information.add(4).writeU32(0);
    information.add(8).writeU32(0);
    information.add(12).writePointer(ptr(currentVector.mask_bitmap >>> 0));
    information.add(16).writePointer(ptr(currentVector.color_bitmap >>> 0));
  }
  events += "iconinfo:" + pointerHex(icon) + ":" +
      hex32(currentVector.mask_bitmap) + ":" +
      hex32(currentVector.color_bitmap) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const getObject = new NativeCallback((object, size, output) => {
  if (!output.isNull()) {
    output.writeS32(0);
    output.add(4).writeS32(currentVector.bitmap_width | 0);
    output.add(8).writeS32(currentVector.bitmap_height | 0);
    output.add(12).writeU16(0);
    output.add(14).writeU16(1);
    output.add(16).writeU16(32);
    output.add(20).writePointer(ptr(0));
  }
  events += "object:" + pointerHex(object) + ":" + hex32(size) + ":" +
      hex32(currentVector.bitmap_width) + ":" +
      hex32(currentVector.bitmap_height) + ";";
  return size;
}, "int", ["pointer", "int", "pointer"], "stdcall");

const deleteObject = new NativeCallback(object => {
  events += "delete:" + pointerHex(object) + ";";
  return 1;
}, "int", ["pointer"], "stdcall");

const drawState = new NativeCallback(
    (dc, brush, callback, data, dataParameter, x, y, width, height, flags) => {
      events += "drawstate:" + pointerHex(dc) + ":" + pointerHex(brush) + ":" +
          pointerHex(callback) + ":" + hex32(data.toUInt32()) + ":" +
          hex32(dataParameter.toUInt32()) + ":" + hex32(x) + ":" +
          hex32(y) + ":" + hex32(width) + ":" + hex32(height) + ":" +
          hex32(flags) + ";";
      return 1;
    }, "int",
    ["pointer", "pointer", "pointer", "pointer", "pointer", "int", "int",
     "int", "int", "uint"], "stdcall");

const drawIcon = new NativeCallback((dc, x, y, icon) => {
  events += "drawicon:" + pointerHex(dc) + ":" + hex32(x) + ":" +
      hex32(y) + ":" + pointerHex(icon) + ";";
  return 1;
}, "int", ["pointer", "int", "int", "pointer"], "stdcall");

const globalPredicate = new NativeCallback(state => {
  events += "global:" + pointerHex(state) + ":" +
      hex32(currentVector.global_predicate) + ";";
  return currentVector.global_predicate | 0;
}, "int", ["pointer"], "fastcall");

const getSystemColor = new NativeCallback(index => {
  events += "sys:" + hex32(index) + ":" + hex32(currentVector.system_color) +
      ";";
  return currentVector.system_color >>> 0;
}, "uint", ["int"], "stdcall");

const drawCaption = new NativeCallback(
    (dc, window, format, textColor, rectangle, parameters, shadow) => {
      events += "caption:" + pointerHex(dc) + ":" + pointerHex(window) + ":" +
          hex32(format) + ":" + hex32(textColor) + ":" +
          rectangleText(rectangle) + ":" + pointText(parameters) + ":" +
          hex32(shadow) + ";";
      return 1;
    }, "int",
    ["pointer", "pointer", "uint", "uint", "pointer", "pointer", "int"],
    "mscdecl");

const createRectangleRegion = new NativeCallback((left, top, right, bottom) => {
  const region = 0x01020304;
  events += "region:" + hex32(left) + ":" + hex32(top) + ":" +
      hex32(right) + ":" + hex32(bottom) + ":" + hex32(region) + ";";
  return ptr(region);
}, "pointer", ["int", "int", "int", "int"], "stdcall");

const selectClipRegion = new NativeCallback((dc, region) => {
  events += "clip:" + pointerHex(dc) + ":" + pointerHex(region) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

keepAlive.push(getWindowLong, getClassName, compareClassName, isWindowEnabled,
               sendMessage, drawBackground, drawButton, getClientRectangle,
               getIconInfo, getObject, deleteObject, drawState, drawIcon,
               globalPredicate, getSystemColor, drawCaption,
               createRectangleRegion, selectClipRegion);
const replacements = {
  "GetWindowLongA": getWindowLong,
  "GetClassNameA": getClassName,
  "IsWindowEnabled": isWindowEnabled,
  "SendMessageA": sendMessage,
  "GetClientRect": getClientRectangle,
  "GetIconInfo": getIconInfo,
  "GetObjectA": getObject,
  "DeleteObject": deleteObject,
  "DrawStateA": drawState,
  "DrawIcon": drawIcon,
  "GetSysColor": getSystemColor,
  "CreateRectRgn": createRectangleRegion,
  "SelectClipRgn": selectClipRegion,
};
for (const name of Object.keys(replacements)) replaceIat(name, replacements[name]);
Interceptor.replace(address(0x481750), compareClassName);
Interceptor.replace(address(0x4710c8), drawBackground);
Interceptor.replace(address(0x4714e4), drawCaption);
Interceptor.replace(address(0x4719b4), drawButton);
Interceptor.replace(address(0x40b0b8), globalPredicate);

const drawNative = new NativeFunction(
    address(0x4715ba), "void",
    ["pointer", "pointer", "uint", "uint", "int", "pointer"], "mscdecl");
keepAlive.push(drawNative);

const rows = vectors.map(vector => {
  currentVector = vector;
  events = "";
  const point = Memory.alloc(8);
  point.writeS32(vector.point_x | 0);
  point.add(4).writeS32(vector.point_y | 0);
  keepAlive.push(point);
  drawNative(ptr(vector.dc >>> 0), ptr(vector.window >>> 0),
             vector.primary_color >>> 0, vector.secondary_color >>> 0,
             vector.mode | 0, vector.point_valid ? point : ptr(0));
  return "name=" + vector.case + " events=" + events;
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
    raise ValueError("static-control vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "dc": number("dc", row),
      "window": number("window", row),
      "class_name": row["class_name"],
      "style": int(row["style"], 16),
      "enabled": int(row["enabled"], 16),
      "primary_color": number("primary_color", row),
      "secondary_color": number("secondary_color", row),
      "mode": int(row["mode"], 16),
      "point_x": int(row["point_x"], 16),
      "point_y": int(row["point_y"], 16),
      "point_valid": number("point_valid", row),
      "background_result": number("background_result", row),
      "send_zero": number("send_zero", row),
      "send_three": number("send_three", row),
      "send_icon": number("send_icon", row),
      "rect_left": int(row["rect_left"], 16),
      "rect_top": int(row["rect_top"], 16),
      "rect_right": int(row["rect_right"], 16),
      "rect_bottom": int(row["rect_bottom"], 16),
      "bitmap_width": int(row["bitmap_width"], 16),
      "bitmap_height": int(row["bitmap_height"], 16),
      "mask_bitmap": number("mask_bitmap", row),
      "color_bitmap": number("color_bitmap", row),
      "global_predicate": int(row["global_predicate"], 16),
      "system_color": number("system_color", row),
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
      "GetWindowLongA", "GetClassNameA", "IsWindowEnabled", "SendMessageA",
      "GetClientRect", "GetIconInfo", "GetObjectA", "DeleteObject",
      "DrawStateA", "DrawIcon", "GetSysColor", "CreateRectRgn",
      "SelectClipRgn")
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
      raise RuntimeError("static-control worker produced no snapshot")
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
        "suite": "window-static-control",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004715BA"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-static-control snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
