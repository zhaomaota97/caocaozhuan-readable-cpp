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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_control_text.tsv"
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
function bytesHex(pointer, count) {
  if (pointer.isNull()) return "<null>";
  const bytes = new Uint8Array(pointer.readByteArray(count));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("");
}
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

const getDeviceCaps = new NativeCallback((dc, index) => {
  events += "caps:" + hex32(dc.toUInt32()) + ":" + hex32(index) + ":" +
      hex32(currentVector.dpi) + ";";
  return currentVector.dpi | 0;
}, "int", ["pointer", "int"], "stdcall");

const mulDiv = new NativeCallback((number, numerator, denominator) => {
  const result = Math.trunc((number * numerator) / denominator);
  events += "mul:" + hex32(number) + ":" + hex32(numerator) + ":" +
      hex32(denominator) + ":" + hex32(result) + ";";
  return result | 0;
}, "int", ["int", "int", "int"], "stdcall");

const createFont = new NativeCallback(
    (height, width, escapement, orientation, weight, italic, underline,
     strikeOut, characterSet, outputPrecision, clipPrecision, quality,
     pitchAndFamily, faceName) => {
      events += "font:" + hex32(height) + ":" + hex32(width) + ":" +
          hex32(escapement) + ":" + hex32(orientation) + ":" + hex32(weight) +
          ":" + hex32(italic) + ":" + hex32(underline) + ":" +
          hex32(strikeOut) + ":" + hex32(characterSet) + ":" +
          hex32(outputPrecision) + ":" + hex32(clipPrecision) + ":" +
          hex32(quality) + ":" + hex32(pitchAndFamily) + ":" +
          bytesHex(faceName, 4) + ";";
      return ptr(currentVector.font >>> 0);
    }, "pointer",
    ["int", "int", "int", "int", "int", "uint", "uint", "uint", "uint",
     "uint", "uint", "uint", "uint", "pointer"], "stdcall");

const selectObject = new NativeCallback((dc, object) => {
  events += "select:" + hex32(dc.toUInt32()) + ":" + hex32(object.toUInt32()) +
      ":" + hex32(currentVector.previous_font) + ";";
  return ptr(currentVector.previous_font >>> 0);
}, "pointer", ["pointer", "pointer"], "stdcall");

const getSystemColor = new NativeCallback(index => {
  events += "sys:" + hex32(index) + ":" + hex32(currentVector.system_color) +
      ";";
  return currentVector.system_color >>> 0;
}, "uint", ["int"], "stdcall");

const drawNativeText = new NativeCallback(
    (dc, text, count, rectangle, format, textColor, shadowColor,
     parameters) => {
      events += "text:" + hex32(dc.toUInt32()) + ":" +
          bytesHex(text, count) + ":" + hex32(count) + ":" + hex32(format) +
          ":" + hex32(textColor) + ":" + hex32(shadowColor) + ":" +
          rectangleText(rectangle) + ":" + pointText(parameters) + ";";
    }, "void",
    ["pointer", "pointer", "int", "pointer", "uint", "uint", "uint",
     "pointer"], "mscdecl");

const getTextExtent = new NativeCallback((dc, text, count, size) => {
  if (!size.isNull()) {
    size.writeS32(currentVector.extent_width | 0);
    size.add(4).writeS32(currentVector.extent_height | 0);
  }
  events += "extent:" + hex32(dc.toUInt32()) + ":" + bytesHex(text, count) +
      ":" + hex32(count) + ":" + hex32(currentVector.extent_width) + ":" +
      hex32(currentVector.extent_height) + ";";
  return 1;
}, "int", ["pointer", "pointer", "int", "pointer"], "stdcall");

const deleteObject = new NativeCallback(object => {
  events += "delete:" + hex32(object.toUInt32()) + ";";
  return 1;
}, "int", ["pointer"], "stdcall");

const getClientRectangle = new NativeCallback((window, rectangle) => {
  if (!rectangle.isNull()) {
    rectangle.writeS32(currentVector.rect_left | 0);
    rectangle.add(4).writeS32(currentVector.rect_top | 0);
    rectangle.add(8).writeS32(currentVector.rect_right | 0);
    rectangle.add(12).writeS32(currentVector.rect_bottom | 0);
  }
  events += "client:" + hex32(window.toUInt32()) + ":" +
      rectangleText(rectangle) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const getWindowText = new NativeCallback((window, text, capacity) => {
  const encoded = currentVector.text_bytes;
  const copied = Math.min(encoded.length, capacity > 0 ? capacity - 1 : 0);
  if (!text.isNull() && capacity > 0) {
    text.writeByteArray(Array.from(encoded.slice(0, copied)));
    text.add(copied).writeU8(0);
  }
  events += "caption:" + hex32(window.toUInt32()) + ":" +
      bytesHex(text, copied) + ":" + hex32(capacity) + ":" +
      hex32(currentVector.caption_result) + ";";
  return currentVector.caption_result | 0;
}, "int", ["pointer", "pointer", "int"], "stdcall");

const isWindowEnabled = new NativeCallback(window => {
  events += "enabled:" + hex32(window.toUInt32()) + ":" +
      hex32(currentVector.enabled) + ";";
  return currentVector.enabled | 0;
}, "int", ["pointer"], "stdcall");

keepAlive.push(getDeviceCaps, mulDiv, createFont, selectObject, getSystemColor,
               drawNativeText, getTextExtent, deleteObject, getClientRectangle,
               getWindowText, isWindowEnabled);
for (const name of ["GetDeviceCaps", "MulDiv", "CreateFontA", "SelectObject",
                    "GetSysColor", "GetTextExtentPoint32A", "DeleteObject",
                    "GetClientRect", "GetWindowTextA", "IsWindowEnabled"]) {
  replaceIat(name, {
    "GetDeviceCaps": getDeviceCaps,
    "MulDiv": mulDiv,
    "CreateFontA": createFont,
    "SelectObject": selectObject,
    "GetSysColor": getSystemColor,
    "GetTextExtentPoint32A": getTextExtent,
    "DeleteObject": deleteObject,
    "GetClientRect": getClientRectangle,
    "GetWindowTextA": getWindowText,
    "IsWindowEnabled": isWindowEnabled,
  }[name]);
}
Interceptor.replace(address(0x47130c), drawNativeText);

const draw471411Native = new NativeFunction(
    address(0x471411), "int",
    ["pointer", "pointer", "int", "uint", "uint", "pointer", "pointer", "int"],
    "mscdecl");
const draw4714e4Native = new NativeFunction(
    address(0x4714e4), "int",
    ["pointer", "pointer", "uint", "uint", "pointer", "pointer", "int"],
    "mscdecl");
keepAlive.push(draw471411Native, draw4714e4Native);

const rows = vectors.map(vector => {
  currentVector = vector;
  events = "";
  const text = Memory.allocUtf8String(vector.text);
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.rect_left | 0);
  rectangle.add(4).writeS32(vector.rect_top | 0);
  rectangle.add(8).writeS32(vector.rect_right | 0);
  rectangle.add(12).writeS32(vector.rect_bottom | 0);
  const parameters = Memory.alloc(8);
  parameters.writeS32(vector.params_x | 0);
  parameters.add(4).writeS32(vector.params_y | 0);
  keepAlive.push(text, rectangle, parameters);
  const dc = ptr(vector.dc >>> 0);
  const window = ptr(vector.window >>> 0);
  const rectanglePointer = vector.rect_valid ? rectangle : ptr(0);
  const parametersPointer = vector.params_valid ? parameters : ptr(0);
  let result = 0;
  if (vector.operation === 0x471411) {
    result = draw471411Native(
        dc, text, vector.text_count | 0, vector.format >>> 0,
        vector.text_color >>> 0, rectanglePointer, parametersPointer,
        vector.shadow | 0);
  } else if (vector.operation === 0x4714e4) {
    result = draw4714e4Native(dc, window, vector.format >>> 0,
                              vector.text_color >>> 0, rectanglePointer,
                              parametersPointer, vector.shadow | 0);
  } else {
    throw new Error("unknown control-text operation: " + vector.operation);
  }
  return "name=" + vector.case + " ret=" + hex32(result) + " events=" + events;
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
    raise ValueError("control-text vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "dc": number("dc", row),
      "window": number("window", row),
      "text": row["text"],
      "text_bytes": list(row["text"].encode("latin-1")),
      "text_count": int(row["text_count"], 16),
      "format": number("format", row),
      "text_color": number("text_color", row),
      "rect_left": int(row["rect_left"], 16),
      "rect_top": int(row["rect_top"], 16),
      "rect_right": int(row["rect_right"], 16),
      "rect_bottom": int(row["rect_bottom"], 16),
      "rect_valid": number("rect_valid", row),
      "params_x": int(row["params_x"], 16),
      "params_y": int(row["params_y"], 16),
      "params_valid": number("params_valid", row),
      "shadow": int(row["shadow"], 16),
      "system_color": number("system_color", row),
      "enabled": int(row["enabled"], 16),
      "dpi": int(row["dpi"], 16),
      "font": number("font_handle", row),
      "previous_font": number("previous_font", row),
      "extent_width": int(row["extent_width"], 16),
      "extent_height": int(row["extent_height"], 16),
      "caption_result": int(row["caption_result"], 16),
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
      "GetDeviceCaps", "MulDiv", "CreateFontA", "SelectObject",
      "GetSysColor", "GetTextExtentPoint32A", "DeleteObject",
      "GetClientRect", "GetWindowTextA", "IsWindowEnabled")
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
      raise RuntimeError("control-text worker produced no snapshot")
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
        "suite": "window-control-text",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00471411", "0x004714E4"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-control-text snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
