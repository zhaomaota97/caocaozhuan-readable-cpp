#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_text_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const screenDc = ptr(0x11111111);
const compatibleDc = ptr(0x22222222);
const font = ptr(0x33333333);
const oldFont = ptr(0x44444444);
const dib = ptr(0x55555555);
const faceName = address(0x48b6cc);
const allocationFormat = address(0x486ef0);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function hexBytes(buffer, count) {
  const bytes = new Uint8Array(buffer.readByteArray(count));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("").toUpperCase();
}
function pointerLabel(value) {
  if (value.equals(current.textPtr)) return "user";
  if (value.equals(current.info)) return "info";
  if (value.equals(current.bits)) return "bits";
  if (value.equals(screenDc)) return "screen-dc";
  if (value.equals(compatibleDc)) return "compatible-dc";
  if (value.equals(font)) return "font";
  if (value.equals(oldFont)) return "old-font";
  if (value.equals(dib)) return "dib";
  if (value.equals(faceName)) return "gb2312";
  if (value.equals(allocationFormat)) return "allocation-format";
  if (value.isNull()) return "null";
  return "other";
}
function event(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ":" + hex32(value);
  trace += ";";
}
function pointerEvent(name, value) {
  trace += name + ":" + pointerLabel(value) + ";";
}

const stringLength = new NativeCallback(text => {
  const result = current.text_length >>> 0;
  trace += "string-length;:" + pointerLabel(text) + ":" +
      hex32(result) + ";";
  return result;
}, "uint", ["pointer"], "mscdecl");
const getDc = new NativeCallback(() => {
  event("get-dc");
  return screenDc;
}, "pointer", ["pointer"], "stdcall");
const createCompatibleDc = new NativeCallback(dc => {
  pointerEvent("create-compatible-dc", dc);
  return compatibleDc;
}, "pointer", ["pointer"], "stdcall");
const createFont = new NativeCallback(
    (height, width, escapement, orientation, weight, italic, underline,
     strikeOut, characterSet, outputPrecision, clipPrecision, quality,
     pitchAndFamily, face) => {
      event("create-font", [height, width, escapement, orientation, weight,
                            italic, underline, strikeOut, characterSet,
                            outputPrecision, clipPrecision, quality,
                            pitchAndFamily]);
      trace = trace.slice(0, -1) + ":" + pointerLabel(face) + ";";
      return font;
    }, "pointer",
    ["int", "int", "int", "int", "int", "uint", "uint", "uint", "uint",
     "uint", "uint", "uint", "uint", "pointer"], "stdcall");
const selectObject = new NativeCallback((dc, object) => {
  trace += "select:" + pointerLabel(dc) + ":" + pointerLabel(object) + ";";
  return oldFont;
}, "pointer", ["pointer", "pointer"], "stdcall");
const getTextExtent = new NativeCallback((dc, text, count, size) => {
  trace += "extent:" + pointerLabel(dc) + ":" + pointerLabel(text) + ":" +
      hex32(count) + ";";
  size.writeS32(current.size_width);
  size.add(4).writeS32(current.size_height);
  return 1;
}, "int", ["pointer", "pointer", "int", "pointer"], "stdcall");
const swapHeapRetry = new NativeCallback(value => {
  const result = current.heap_retry >>> 0;
  trace += "heap-swap:" + hex32(value) + ":" + hex32(result) + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const allocate = new NativeCallback(size => {
  trace += "allocate:" + hex32(size) + ":";
  if (current.allocate_ok === 0) {
    trace += "null;";
    return ptr(0);
  }
  trace += "info;";
  return current.info;
}, "pointer", ["uint"], "mscdecl");
const freeBlock = new NativeCallback(block => {
  trace += "free:" + pointerLabel(block) + ":" +
      hexBytes(current.info, 0x30) + ";";
}, "void", ["pointer"], "mscdecl");
const createDib = new NativeCallback((dc, bitmapInfo, usage, bitsOut, section,
                                      offset) => {
  trace += "create-dib:" + pointerLabel(dc) + ":" +
      hexBytes(bitmapInfo, 0x30) + ":" + hex32(usage) + ":" +
      hex32(section) + ":" + hex32(offset) + ":";
  if (current.dib_ok === 0) {
    trace += "null;";
    return ptr(0);
  }
  trace += "dib;";
  bitsOut.writePointer(current.bits);
  return dib;
}, "pointer", ["pointer", "pointer", "uint", "pointer", "pointer", "uint"],
   "stdcall");
const setBkColor = new NativeCallback((dc, color) => {
  trace += "set-bk:" + pointerLabel(dc) + ":" + hex32(color) + ";";
  return 1;
}, "uint", ["pointer", "uint"], "stdcall");
const setTextColor = new NativeCallback((dc, color) => {
  trace += "set-text:" + pointerLabel(dc) + ":" + hex32(color) + ";";
  return 0;
}, "uint", ["pointer", "uint"], "stdcall");
const textOut = new NativeCallback((dc, x, y, text, count) => {
  trace += "text-out:" + pointerLabel(dc) + ":" + hex32(x) + ":" +
      hex32(y) + ":" + pointerLabel(text) + ":" + hex32(count) + ";";
  return 1;
}, "int", ["pointer", "int", "int", "pointer", "int"], "stdcall");
const reverseRows = new NativeCallback((bytes, width, rows) => {
  trace += "reverse:" + pointerLabel(bytes) + ":" + hex32(width) + ":" +
      hex32(rows) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const drawMasked = new NativeCallback((x, y, width, height, bitmap) => {
  const count = ((width >>> 0) / 8) * (height >>> 0);
  const bytes = new Uint8Array(bitmap.readByteArray(count));
  let sum = 0;
  for (const value of bytes) sum = (sum + value) >>> 0;
  trace += "masked:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
      ":" + hex32(height) + ":" + pointerLabel(bitmap) + ":" +
      hex32(sum) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const deleteObject = new NativeCallback(object => {
  pointerEvent("delete-object", object);
  return 1;
}, "int", ["pointer"], "stdcall");
const deleteDc = new NativeCallback(dc => {
  pointerEvent("delete-dc", dc);
  return 1;
}, "int", ["pointer"], "stdcall");
const releaseDc = new NativeCallback((window, dc) => {
  pointerEvent("release-dc", dc);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const allocationError = new NativeCallback(format => {
  pointerEvent("allocation-error", format);
}, "void", ["pointer"], "mscdecl");

keepAlive.push(stringLength, getDc, createCompatibleDc, createFont,
               selectObject, getTextExtent, swapHeapRetry, allocate, freeBlock,
               createDib, setBkColor, setTextColor, textOut, reverseRows,
               drawMasked, deleteObject, deleteDc, releaseDc,
               allocationError);
for (const [target, callback] of [
  [0x4813c0, stringLength], [0x480ff0, swapHeapRetry],
  [0x480fe0, allocate], [0x481020, freeBlock], [0x41ed5c, reverseRows],
  [0x47e382, drawMasked], [0x474bd7, allocationError],
]) {
  Interceptor.replace(address(target), callback);
}
for (const [moduleName, name, callback] of [
  ["user32.dll", "GetDC", getDc], ["user32.dll", "ReleaseDC", releaseDc],
  ["gdi32.dll", "CreateCompatibleDC", createCompatibleDc],
  ["gdi32.dll", "CreateFontA", createFont],
  ["gdi32.dll", "SelectObject", selectObject],
  ["gdi32.dll", "GetTextExtentPoint32A", getTextExtent],
  ["gdi32.dll", "CreateDIBSection", createDib],
  ["gdi32.dll", "SetBkColor", setBkColor],
  ["gdi32.dll", "SetTextColor", setTextColor],
  ["gdi32.dll", "TextOutA", textOut],
  ["gdi32.dll", "DeleteObject", deleteObject],
  ["gdi32.dll", "DeleteDC", deleteDc],
]) {
  Interceptor.replace(
      Process.getModuleByName(moduleName).getExportByName(name), callback);
}

const renderText = new NativeFunction(
    address(0x41e9b4), "void",
    ["pointer", "int", "int", "pointer", "uint", "uint", "uint"], "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  current.textPtr = Memory.allocUtf8String("T");
  current.info = Memory.alloc(0x30);
  current.info.writeByteArray(new Uint8Array(0x30).fill(0x5a));
  current.bits = Memory.alloc(0x400);
  current.bits.writeByteArray(new Uint8Array(0x400).fill(0xa5));
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.rect_left);
  rectangle.add(4).writeS32(vector.rect_top);
  rectangle.add(8).writeS32(vector.rect_right);
  rectangle.add(12).writeS32(vector.rect_bottom);
  renderText(rectangle, vector.half_width, vector.height, current.textPtr,
             vector.center_horizontal, vector.top_left, vector.length);
  return "name=" + vector.name + " trace=" + trace;
}

try {
  send({rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error), caseName: current && current.name,
        trace});
}
"""

HEX_FIELDS = (
    "rect_left", "rect_top", "rect_right", "rect_bottom", "half_width",
    "height", "center_horizontal", "top_left", "length", "text_length",
    "size_width", "size_height", "allocate_ok", "dib_ok", "heap_retry",
)
SIGNED_FIELDS = {
    "rect_left", "rect_top", "rect_right", "rect_bottom", "half_width",
    "height", "size_width", "size_height",
}


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  vectors = []
  for row in rows:
    vector = {"name": row["case"]}
    for field in HEX_FIELDS:
      value = int(row[field], 16)
      if field in SIGNED_FIELDS and value & 0x80000000:
        value -= 1 << 32
      vector[field] = value
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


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
        errors.append(payload["error"] + " case=" +
                      payload.get("caseName", "") + " trace=" +
                      payload.get("trace", ""))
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
    if not finished.wait(30):
      raise RuntimeError("startup-text-render worker produced no snapshot")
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
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print("mismatch at vector " + str(index))
        print("C++:    " + expected)
        print("native: " + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "startup-text-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0041E9B4"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " startup-text-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
