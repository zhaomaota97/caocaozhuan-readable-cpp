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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_modal_layout.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const kWindow = 0x10001000;
const kBody = 0x10002000;
const kChildren = [0x10003000, 0x10004000, 0x10005000];
const kParent = 0x10006000;
const kDeviceContext = 0x20000001;
const kFont = 0x20000002;
const kPreviousFont = 0x20000003;
let current = null;
let receiverObject = null;
let textObject = null;
let captionObject = null;
let events = "";
let extentIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function hexBytes(pointer, count) {
  if (pointer.isNull() || count === 0) return "";
  const bytes = new Uint8Array(pointer.readByteArray(count));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0")).join("");
}
function hexCString(pointer) {
  if (pointer.isNull()) return "null";
  let count = 0;
  while (pointer.add(count).readU8() !== 0) count += 1;
  return hexBytes(pointer, count);
}
function hexToBytes(text) {
  const bytes = [];
  for (let index = 0; index < text.length; index += 2)
    bytes.push(parseInt(text.slice(index, index + 2), 16));
  return bytes;
}
function allocateCString(text) {
  const bytes = hexToBytes(text || "00");
  if (bytes.length === 0 || bytes[bytes.length - 1] !== 0) bytes.push(0);
  const result = Memory.alloc(bytes.length);
  result.writeByteArray(bytes);
  return result;
}
function childIndex(handle) { return kChildren.indexOf(u32(handle)); }
function rectangleFor(handle) {
  handle = u32(handle);
  if (handle === kWindow) {
    return {left: current.window_left, top: current.window_top,
            right: current.window_right, bottom: current.window_bottom};
  }
  if (handle === kBody) {
    return {left: current.body_left, top: current.body_top,
            right: current.body_right, bottom: current.body_bottom};
  }
  const index = childIndex(handle);
  if (index >= 0) {
    const left = current["button_left_" + index];
    const width = current["button_width_" + index];
    return {left, top: current.button_top, right: (left + width) >>> 0,
            bottom: (current.button_top + current.button_height) >>> 0};
  }
  return {left: 0, top: 0, right: 0, bottom: 0};
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(() => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const getDc = new NativeCallback(window => {
  event("dc:" + hex32(window) + ":" + hex32(kDeviceContext));
  return ptr(kDeviceContext);
}, "pointer", ["pointer"], "stdcall");
const getDeviceCaps = new NativeCallback((dc, index) => {
  event("caps:" + hex32(dc) + ":" + hex32(index) + ":" + hex32(current.device_caps));
  return current.device_caps | 0;
}, "int", ["pointer", "int"], "stdcall");
const mulDiv = new NativeCallback((number, numerator, denominator) => {
  event("mul:" + hex32(number) + ":" + hex32(numerator) + ":" +
        hex32(denominator) + ":" + hex32(current.font_height));
  return current.font_height | 0;
}, "int", ["int", "int", "int"], "stdcall");
const createFont = new NativeCallback(
    (height, width, escapement, orientation, weight, italic, underline,
     strikeOut, charset, outputPrecision, clipPrecision, quality,
     pitchAndFamily, faceName) => {
  event("font:" + hex32(height) + ":" + hexCString(faceName));
  return ptr(kFont);
}, "pointer",
   ["int", "int", "int", "int", "int", "uint", "uint", "uint", "uint",
    "uint", "uint", "uint", "uint", "pointer"], "stdcall");
const selectObject = new NativeCallback((dc, object) => {
  event("select:" + hex32(dc) + ":" + hex32(object) + ":" + hex32(kPreviousFont));
  return ptr(kPreviousFont);
}, "pointer", ["pointer", "pointer"], "stdcall");
const getTextExtent = new NativeCallback((dc, text, count, size) => {
  const index = extentIndex++;
  const cx = current["measure_width_" + index] | 0;
  const cy = current["measure_height_" + index] | 0;
  size.writeS32(cx);
  size.add(4).writeS32(cy);
  event("extent:" + hex32(index) + ":" + hex32(dc) + ":" +
        hexBytes(text, count >>> 0) + ":" + hex32(count) + ":" + hex32(cx) +
        ":" + hex32(cy));
  return 1;
}, "int", ["pointer", "pointer", "int", "pointer"], "stdcall");
const deleteObject = new NativeCallback(object => {
  event("delete:" + hex32(object));
  return 1;
}, "int", ["pointer"], "stdcall");
const releaseDc = new NativeCallback((window, dc) => {
  event("release:" + hex32(window) + ":" + hex32(dc));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const getDlgItem = new NativeCallback((window, identifier) => {
  const result = identifier === 0x534 ? kBody : 0;
  event("control:" + hex32(window) + ":" + hex32(identifier) + ":" + hex32(result));
  return ptr(result);
}, "pointer", ["pointer", "int"], "stdcall");
const getWindowRectangle = new NativeCallback((window, rectangle) => {
  const result = rectangleFor(window);
  rectangle.writeS32(result.left);
  rectangle.add(4).writeS32(result.top);
  rectangle.add(8).writeS32(result.right);
  rectangle.add(12).writeS32(result.bottom);
  event("wrect:" + hex32(window) + ":" + hex32(result.left) + ":" +
        hex32(result.top) + ":" + hex32(result.right) + ":" +
        hex32(result.bottom));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const screenToClient = new NativeCallback((window, point) => {
  const inputX = point.readS32();
  const inputY = point.add(4).readS32();
  const x = (inputX - current.screen_x) | 0;
  const y = (inputY - current.screen_y) | 0;
  point.writeS32(x);
  point.add(4).writeS32(y);
  event("s2c:" + hex32(window) + ":" + hex32(inputX) + ":" + hex32(inputY) +
        ":" + hex32(x) + ":" + hex32(y));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const setWindowPosition = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  event("pos:" + hex32(window) + ":" + hex32(insertAfter) + ":" + hex32(x) +
        ":" + hex32(y) + ":" + hex32(width) + ":" + hex32(height) + ":" +
        hex32(flags));
  return 1;
}, "int", ["pointer", "pointer", "int", "int", "int", "int", "uint"], "stdcall");
const getWindowLong = new NativeCallback((window, index) => {
  let result = 0;
  if (u32(window) === kBody) result = current.body_style;
  else {
    const child = childIndex(window);
    if (child >= 0 && ((current.child_style_mask >> child) & 1) !== 0) result = 1;
  }
  event("getstyle:" + hex32(window) + ":" + hex32(index) + ":" + hex32(result));
  return result | 0;
}, "int", ["pointer", "int"], "stdcall");
const setWindowLong = new NativeCallback((window, index, value) => {
  event("setstyle:" + hex32(window) + ":" + hex32(index) + ":" + hex32(value));
  return 0;
}, "int", ["pointer", "int", "int"], "stdcall");
const setWindowText = new NativeCallback((window, text) => {
  event("text:" + hex32(window) + ":" + hexCString(text));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const getClientRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(0);
  rectangle.add(4).writeS32(0);
  rectangle.add(8).writeS32(current.client_width);
  rectangle.add(12).writeS32(current.client_height);
  event("client:" + hex32(window) + ":00000000:00000000:" +
        hex32(current.client_width) + ":" + hex32(current.client_height));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const getWindow = new NativeCallback((window, command) => {
  const handle = u32(window);
  let result = 0;
  if (command === 2) {
    if (handle === kBody && current.child_count !== 0) result = kChildren[0];
  } else if (command === 3) {
    const index = childIndex(handle);
    if (index >= 0 && index + 1 < current.child_count) result = kChildren[index + 1];
  }
  event("getwin:" + hex32(handle) + ":" + hex32(command) + ":" + hex32(result));
  return ptr(result);
}, "pointer", ["pointer", "uint"], "stdcall");
const getClassName = new NativeCallback((window, className, capacity) => {
  const child = childIndex(window);
  const button = child >= 0 && ((current.class_mask >> child) & 1) !== 0;
  const source = button ? "BUTTON" : "STATIC";
  const count = Math.min(source.length, capacity - 1);
  className.writeUtf8String(source.slice(0, count) + "\0");
  event("class:" + hex32(window) + ":" + hexBytes(className, count));
  return count;
}, "int", ["pointer", "pointer", "int"], "stdcall");
const setFocus = new NativeCallback(window => {
  event("focus:" + hex32(window));
  return ptr(0);
}, "pointer", ["pointer"], "stdcall");
const getParent = new NativeCallback(window => {
  event("parent:" + hex32(window) + ":" + hex32(kParent));
  return ptr(kParent);
}, "pointer", ["pointer"], "stdcall");
const centerWindow = new NativeCallback((window, anchor) => {
  event("center:" + hex32(window) + ":" + hex32(anchor));
}, "void", ["pointer", "pointer"], "mscdecl");

replaceIat("GetDC", getDc);
replaceIat("GetDeviceCaps", getDeviceCaps);
replaceIat("MulDiv", mulDiv);
replaceIat("CreateFontA", createFont);
replaceIat("SelectObject", selectObject);
replaceIat("GetTextExtentPoint32A", getTextExtent);
replaceIat("DeleteObject", deleteObject);
replaceIat("ReleaseDC", releaseDc);
replaceIat("GetDlgItem", getDlgItem);
replaceIat("GetWindowRect", getWindowRectangle);
replaceIat("ScreenToClient", screenToClient);
replaceIat("SetWindowPos", setWindowPosition);
replaceIat("GetWindowLongA", getWindowLong);
replaceIat("SetWindowLongA", setWindowLong);
replaceIat("SetWindowTextA", setWindowText);
replaceIat("GetClientRect", getClientRectangle);
replaceIat("GetWindow", getWindow);
replaceIat("GetClassNameA", getClassName);
replaceIat("SetFocus", setFocus);
replaceIat("GetParent", getParent);
Interceptor.replace(address(0x004623a6), centerWindow);

const layout = new NativeFunction(
    address(0x0046f335), "void", ["pointer"], "thiscall");

try {
  const snapshots = [];
  for (const vector of vectors) {
    current = vector;
    events = "";
    extentIndex = 0;
    receiverObject = Memory.alloc(0x20);
    receiverObject.writeByteArray(new Array(0x20).fill(0));
    textObject = allocateCString(vector.text_hex);
    captionObject = vector.caption_hex === "none"
        ? ptr(0) : allocateCString(vector.caption_hex);
    receiverObject.add(0x04).writePointer(ptr(kWindow));
    receiverObject.add(0x0c).writeU32(vector.style);
    receiverObject.add(0x10).writePointer(textObject);
    receiverObject.add(0x14).writePointer(captionObject);
    layout(receiverObject);
    snapshots.push("name=" + vector.name + " events=" + events);
  }
  send({done: true, rows: snapshots});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("modal-layout vector file is empty")
  result = []
  for row in rows:
    vector = {"name": row["name"], "text_hex": row["text_hex"],
              "caption_hex": row["caption_hex"]}
    for key, value in row.items():
      if key not in ("name", "text_hex", "caption_hex"):
        vector[key] = int(value, 16)
    result.append(vector)
  return result


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, iat):
  finished = threading.Event()
  rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", ""))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  source = (FRIDA_SOURCE
            .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
            .replace("__IAT__", json.dumps(iat, separators=(",", ":"))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(45):
      raise RuntimeError("modal-layout worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return rows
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
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  names = ("GetDC", "GetDeviceCaps", "MulDiv", "CreateFontA", "SelectObject",
           "GetTextExtentPoint32A", "DeleteObject", "ReleaseDC", "GetDlgItem",
           "GetWindowRect", "ScreenToClient", "SetWindowPos", "GetWindowLongA",
           "SetWindowLongA", "SetWindowTextA", "GetClientRect", "GetWindow",
           "GetClassNameA", "SetFocus", "GetParent")
  iat = {name: find_import_iat(executable, name) for name in names}
  native_rows = run_native(vectors, executable, working_directory, iat)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "rich-edit-modal-layout",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0046F335"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " modal-layout snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
