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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_dialog_content.tsv"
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
function textHex(pointer) {
  if (pointer.isNull()) return "<null>";
  let result = "";
  for (let index = 0; index < 0x100; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, "0");
  }
  return result;
}
function writeText(pointer, encoded) {
  const bytes = [];
  for (let index = 0; index < encoded.length; index += 2) {
    bytes.push(parseInt(encoded.slice(index, index + 2), 16));
  }
  bytes.push(0);
  pointer.writeByteArray(bytes);
}
function textStorage(encoded) {
  const bytes = [];
  for (let index = 0; index < encoded.length; index += 2) {
    bytes.push(parseInt(encoded.slice(index, index + 2), 16));
  }
  bytes.push(0);
  const storage = Memory.alloc(bytes.length);
  storage.writeByteArray(bytes);
  return storage;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const getSystemColor = new NativeCallback(index => {
  const result = index === 8 ? currentVector.system_color
                             : currentVector.alternate_system_color;
  trace += "sys=" + hex32(index) + ":" + hex32(result) + ";";
  return result >>> 0;
}, "uint", ["int"], "stdcall");
const createBrush = new NativeCallback(color => {
  trace += "brush=" + hex32(color) + ";";
  return ptr(currentVector.brush >>> 0);
}, "pointer", ["uint"], "stdcall");
const fillRectangle = new NativeCallback((dc, rectangle, brush) => {
  trace += "fill=" + hex32(dc.toUInt32()) + ":" +
      rectangleText(rectangle) + ":" + hex32(brush.toUInt32()) + ";";
  return currentVector.fill_result | 0;
}, "int", ["pointer", "pointer", "pointer"], "stdcall");
const deleteObject = new NativeCallback(object => {
  trace += "delete=" + hex32(object.toUInt32()) + ";";
  return currentVector.delete_result | 0;
}, "int", ["pointer"], "stdcall");
const getTextExtent = new NativeCallback((dc, text, length, size) => {
  size.writeS32(currentVector.extent_width | 0);
  size.add(4).writeS32(currentVector.extent_height | 0);
  trace += "extent=" + hex32(dc.toUInt32()) + ":" + length + ":" +
      textHex(text) + ":" + hex32(currentVector.extent_width) + ":" +
      hex32(currentVector.extent_height) + ";";
  return 1;
}, "int", ["pointer", "pointer", "int", "pointer"], "stdcall");
const windowEnabled = new NativeCallback(() => {
  trace += "enabled=" + hex32(currentVector.image_enabled) + ";";
  return currentVector.image_enabled | 0;
}, "int", ["pointer"], "stdcall");
const isWindow = new NativeCallback(window => {
  const value = window.toUInt32() >>> 0;
  let valid = 0;
  if (value === (currentVector.child0 >>> 0)) valid = currentVector.window_valid0;
  if (value === (currentVector.child1 >>> 0)) valid = currentVector.window_valid1;
  trace += "iswindow=" + hex32(value) + ":" + hex32(valid) + ";";
  return valid | 0;
}, "int", ["pointer"], "stdcall");
const setWindowPosition = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
      trace += "setpos=" + hex32(window.toUInt32()) + ":" +
          hex32(insertAfter.toUInt32()) + ":" + hex32(x) + ":" + hex32(y) +
          ":" + hex32(width) + ":" + hex32(height) + ":" + hex32(flags) + ";";
      return 1;
    }, "int",
    ["pointer", "pointer", "int", "int", "int", "int", "uint"], "stdcall");
const dialogBaseUnits = new NativeCallback(() => {
  trace += "base=" + hex32(currentVector.base_units) + ";";
  return currentVector.base_units >>> 0;
}, "uint", [], "stdcall");
keepAlive.push(getSystemColor, createBrush, fillRectangle, deleteObject,
               getTextExtent, windowEnabled, isWindow, setWindowPosition,
               dialogBaseUnits);

replaceIat("GetSysColor", getSystemColor);
replaceIat("CreateSolidBrush", createBrush);
replaceIat("FillRect", fillRectangle);
replaceIat("DeleteObject", deleteObject);
replaceIat("GetTextExtentPoint32A", getTextExtent);
replaceIat("IsWindowEnabled", windowEnabled);
replaceIat("IsWindow", isWindow);
replaceIat("SetWindowPos", setWindowPosition);
replaceIat("GetDialogBaseUnits", dialogBaseUnits);

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  const handle = hex32(window.toUInt32());
  trace += "send=" + handle + ":" + hex32(message) + ":" + hex32(wparam) + ";";
  if (message === 0x1305) {
    const state = ptr(lparam);
    const text = state.add(12).readPointer();
    writeText(text, currentVector.text_hex);
    state.add(20).writeU32(currentVector.image_index >>> 0);
    trace += "text=" + hex32(state.readU32()) + ":" +
        hex32(state.add(16).readU32()) + ":" + textHex(text) + ":" +
        hex32(currentVector.image_index) + ";";
  } else if (message === 0x130a) {
    [currentVector.spacing0, currentVector.spacing1,
     currentVector.spacing2, currentVector.spacing3].forEach((value, index) => {
      ptr(lparam).add(index * 4).writeS32(value | 0);
    });
    trace += "spacing=" + hex32(currentVector.spacing0) + ":" +
        hex32(currentVector.spacing1) + ":" +
        hex32(currentVector.spacing2) + ":" +
        hex32(currentVector.spacing3) + ":;";
  } else if (message === 0x1302) {
    trace += "imagelist=" + hex32(currentVector.image_list) + ";";
    return currentVector.image_list >>> 0;
  } else if (message === 0x132b) {
    trace += "flags=" + hex32(lparam) + ";";
  } else if (message === 0x1303) {
    trace += "global=" + hex32(wparam) + ":" + hex32(lparam) + ";";
  } else if (message === 0x1307) {
    const state = ptr(lparam);
    const text = state.add(12).readPointer();
    trace += "column=" + hex32(wparam) + ":" + hex32(state.readU32()) + ":" +
        textHex(text) + ":" + hex32(state.add(20).readU32()) + ";";
  } else if (message === 0x1328) {
    trace += "layout=" + rectangleText(ptr(lparam)) + ";";
  }
  return message === 0x1305 ? (currentVector.text_result | 0) : 1;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");
replaceIat("SendMessageA", sendMessage);
keepAlive.push(sendMessage);

const drawBackground = new NativeCallback((dc, window, color, rectangle, mode,
                                           point) => {
  trace += "background=" + hex32(dc.toUInt32()) + ":" +
      hex32(window.toUInt32()) + ":" + hex32(color) + ":" +
      rectangleText(rectangle) + ":" + hex32(mode) + ":" +
      (point.isNull() ? "<null>" : hex32(point.readS32()) + ":" +
          hex32(point.add(4).readS32())) + ";";
  return currentVector.background_result >>> 0;
}, "uint", ["pointer", "pointer", "uint", "pointer", "int", "pointer"],
   "mscdecl");
const drawText = new NativeCallback((dc, text, count, format, color, rectangle,
                                    parameters, highlight) => {
  trace += "textdraw=" + hex32(dc.toUInt32()) + ":" + textHex(text) + ":" +
      hex32(count) + ":" + hex32(format) + ":" + hex32(color) + ":" +
      rectangleText(rectangle) + ":" + (parameters.isNull() ? "0" : "1") +
      ":" + hex32(highlight) + ";";
  return 1;
}, "int",
   ["pointer", "pointer", "int", "uint", "uint", "pointer", "pointer", "int"],
   "mscdecl");
const drawImage = new NativeCallback((dc, holder, rectangle, enabled, flags) => {
  trace += "image=" + hex32(dc.toUInt32()) + ":" +
      hex32(holder.readU32()) + ":" + hex32(holder.add(4).readU32()) + ":" +
      rectangleText(rectangle) + ":" + hex32(enabled) + ":" + hex32(flags) + ";";
}, "void", ["pointer", "pointer", "pointer", "int", "uint"], "mscdecl");
keepAlive.push(drawBackground, drawText, drawImage);
Interceptor.replace(address(0x4710c8), drawBackground);
Interceptor.replace(address(0x471411), drawText);
Interceptor.replace(address(0x472403), drawImage);

Interceptor.attach(address(0x480b30), {
  onEnter(args) {
    trace += "memset=" + hex32(args[1].toUInt32()) + ":" +
        hex32(args[2].toUInt32()) + ";";
  }
});
Interceptor.attach(address(0x40b0b8), {
  onEnter() { trace += "predicate=" + (currentVector.predicate ? "1" : "0") + ";"; }
});
Interceptor.attach(address(0x45f670), {
  onEnter() { trace += "readglobal=" + hex32(currentVector.global_text) + ";"; }
});

const clientRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.layout_left | 0);
  rectangle.add(4).writeS32(currentVector.layout_top | 0);
  rectangle.add(8).writeS32(currentVector.layout_right | 0);
  rectangle.add(12).writeS32(currentVector.layout_bottom | 0);
  trace += "client=" + hex32(window.toUInt32()) + ":" +
      rectangleText(rectangle) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "mscdecl");
Interceptor.replace(address(0x461b6a), clientRectangle);
keepAlive.push(clientRectangle);

const drawListItem = new NativeFunction(
    address(0x472000), "uint", ["pointer", "uint", "int", "pointer"],
    "mscdecl");
const drawListItemDefault = new NativeFunction(
    address(0x471fde), "void", ["pointer", "int", "pointer"], "mscdecl");
const layoutColumns = new NativeFunction(
    address(0x472281), "void", ["pointer", "pointer", "pointer"], "mscdecl");
keepAlive.push(drawListItem, drawListItemDefault, layoutColumns);

function writeU32At(rva, value) {
  const target = address(rva);
  Memory.protect(target, 4, "rw-");
  target.writeU32(value >>> 0);
}

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  writeU32At(0x492e20, vector.predicate ? 1 : 0);
  writeU32At(0x492e1c, vector.global_text);
  const object = Memory.alloc(0x40);
  for (let index = 0; index < 0x40; index += 1) object.add(index).writeU8(0xa5);
  object.writeU32(vector.object_type >>> 0);
  object.add(8).writeU32(0x12345678);
  object.add(0x14).writeU32(vector.window_handle >>> 0);
  object.add(0x18).writeU32(vector.dc >>> 0);
  [vector.rect_left, vector.rect_top, vector.rect_right,
   vector.rect_bottom].forEach((value, index) => {
    object.add(0x1c + index * 4).writeS32(value | 0);
  });
  let result = 0;
  if (vector.operation === 0x472000) {
    const point = Memory.alloc(8);
    keepAlive.push(point);
    point.writeS32(vector.point_x | 0);
    point.add(4).writeS32(vector.point_y | 0);
    result = drawListItem(object, vector.color >>> 0, vector.mode | 0, point);
  } else if (vector.operation === 0x471fde) {
    const point = Memory.alloc(8);
    keepAlive.push(point);
    point.writeS32(vector.point_x | 0);
    point.add(4).writeS32(vector.point_y | 0);
    drawListItemDefault(object, vector.mode | 0, point);
  } else if (vector.operation === 0x472281) {
    const texts = Memory.alloc(8);
    const children = Memory.alloc(8);
    const text0 = textStorage(vector.text0_hex);
    const text1 = textStorage(vector.text1_hex);
    keepAlive.push(texts, children, text0, text1);
    texts.writePointer(text0);
    texts.add(4).writePointer(text1);
    children.writePointer(ptr(vector.child0 >>> 0));
    children.add(4).writePointer(ptr(vector.child1 >>> 0));
    layoutColumns(ptr(vector.control_handle >>> 0), texts, children);
  } else {
    throw new Error("unknown operation: " + vector.operation);
  }
  return "name=" + vector.case + " result=" + hex32(result) +
      " trace=" + trace;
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
    raise ValueError("window-dialog vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "object_type": number("object_type", row),
      "window_handle": number("window_handle", row),
      "control_handle": number("control_handle", row),
      "dc": number("dc", row),
      "rect_left": number("rect_left", row),
      "rect_top": number("rect_top", row),
      "rect_right": number("rect_right", row),
      "rect_bottom": number("rect_bottom", row),
      "color": number("color", row),
      "mode": number("mode", row),
      "point_x": number("point_x", row),
      "point_y": number("point_y", row),
      "system_color": number("system_color", row),
      "alternate_system_color": number("alternate_system_color", row),
      "background_result": number("background_result", row),
      "brush": number("brush", row),
      "fill_result": number("fill_result", row),
      "delete_result": number("delete_result", row),
      "text_result": number("text_result", row),
      "text_hex": row["text_hex"],
      "extent_width": number("extent_width", row),
      "extent_height": number("extent_height", row),
      "spacing0": number("spacing0", row),
      "spacing1": number("spacing1", row),
      "spacing2": number("spacing2", row),
      "spacing3": number("spacing3", row),
      "image_list": number("image_list", row),
      "image_index": number("image_index", row),
      "image_enabled": number("image_enabled", row),
      "predicate": number("predicate", row),
      "global_text": number("global_text", row),
      "layout_left": number("layout_left", row),
      "layout_top": number("layout_top", row),
      "layout_right": number("layout_right", row),
      "layout_bottom": number("layout_bottom", row),
      "base_units": number("base_units", row),
      "child0": number("child0", row),
      "child1": number("child1", row),
      "window_valid0": number("window_valid0", row),
      "window_valid1": number("window_valid1", row),
      "text0_hex": row["text0_hex"],
      "text1_hex": row["text1_hex"],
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

  import_names = ("GetSysColor", "CreateSolidBrush", "FillRect", "DeleteObject",
                  "GetTextExtentPoint32A", "IsWindowEnabled", "IsWindow",
                  "SetWindowPos", "GetDialogBaseUnits", "SendMessageA")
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
      raise RuntimeError("window-dialog worker produced no snapshot")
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
        "suite": "window-dialog-content",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00471FDE", "0x00472000", "0x00472281"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-dialog snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
