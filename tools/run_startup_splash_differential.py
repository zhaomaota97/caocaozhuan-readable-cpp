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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_splash.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function event(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ":" + hex32(value);
  trace += ";";
}
function textLabel(value) {
  if (value.equals(current.textPtr)) return "user";
  if (value.equals(address(0x48b204))) return "image0";
  if (value.equals(address(0x48b20c))) return "image1";
  if (value.equals(address(0x48b214))) return "image2";
  if (value.equals(address(0x48b21c))) return "image3";
  if (value.equals(address(0x48b224))) return "image4";
  return "unknown";
}

const configureSurface = new NativeCallback((state, color, tail) => {
  event("configure", [state, color, tail]);
}, "void", ["uint", "uint", "uint"], "mscdecl");

const drawText = new NativeCallback(
    (rectangle, halfWidth, width, text, firstFlag, secondFlag, length) => {
      trace += "offset-draw:" + hex32(rectangle.readS32()) + ":" +
          hex32(rectangle.add(4).readS32()) + ":" +
          hex32(rectangle.add(8).readS32()) + ":" +
          hex32(rectangle.add(12).readS32()) + ":" +
          hex32(halfWidth) + ":" + hex32(width) + ":" +
          textLabel(text) + ":" + hex32(firstFlag) + ":" +
          hex32(secondFlag) + ":" + hex32(length) + ";";
    }, "void", ["pointer", "int", "int", "pointer", "uint", "uint", "uint"],
    "mscdecl");

const surfaceField = new NativeCallback(() => {
  const value = current.field_value >>> 0;
  event("field", [value]);
  return value;
}, "uint", ["pointer", "pointer"], "fastcall");

const compactText = new NativeCallback(() => {
  event("compact-text");
}, "void", [], "mscdecl");
const compactNotice = new NativeCallback(() => {
  event("compact-notice");
}, "void", [], "mscdecl");

const setState = new NativeCallback((receiver, unused, value) => {
  event("state", [value]);
}, "void", ["pointer", "pointer", "uint"], "fastcall");
const setShadow = new NativeCallback((receiver, unused, value) => {
  event("shadow", [value]);
}, "void", ["pointer", "pointer", "uint"], "fastcall");
const setTail = new NativeCallback((receiver, unused, value) => {
  event("tail", [value]);
}, "void", ["pointer", "pointer", "uint"], "fastcall");
const setColor = new NativeCallback((receiver, unused, value) => {
  event("color", [value]);
}, "void", ["pointer", "pointer", "uint"], "fastcall");

const clientRect = new NativeCallback((_window, rectangle) => {
  rectangle.writeS32(current.rect_left);
  rectangle.add(4).writeS32(current.rect_top);
  rectangle.add(8).writeS32(current.rect_right);
  rectangle.add(12).writeS32(current.rect_bottom);
  event("client-rect");
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const refreshRectangle = new NativeCallback(() => {
  event("refresh");
}, "void", [], "mscdecl");

const renderOffset = new NativeCallback(
    (left, top, right, bottom, width, offset, surfaceMode, text, textFlag) => {
      trace += "render:" + hex32(left) + ":" + hex32(top) + ":" +
          hex32(right) + ":" + hex32(bottom) + ":" + hex32(width) + ":" +
          hex32(offset) + ":" + hex32(surfaceMode) + ":" +
          textLabel(text) + ":" + hex32(textFlag) + ";";
    }, "void",
    ["int", "int", "int", "int", "int", "uint", "uint", "pointer", "uint"],
    "mscdecl");

const restorePalette = new NativeCallback(() => {
  event("restore");
}, "void", [], "mscdecl");
const setDeadline = new NativeCallback((receiver, unused, amount) => {
  event("deadline", [amount]);
}, "void", ["pointer", "pointer", "uint"], "fastcall");
const delay = new NativeCallback(iterations => {
  event("delay", [iterations]);
}, "void", ["uint"], "mscdecl");
const fadePalette = new NativeCallback(() => {
  event("fade");
}, "void", [], "mscdecl");

keepAlive.push(configureSurface, drawText, surfaceField, compactText,
               compactNotice, setState, setShadow, setTail, setColor,
               clientRect, refreshRectangle, renderOffset, restorePalette,
               setDeadline, delay, fadePalette);

for (const [target, callback] of [
  [0x47d239, configureSurface], [0x41e9b4, drawText],
  [0x40be40, surfaceField], [0x476870, compactText],
  [0x476882, compactNotice], [0x40ed36, setState],
  [0x40ed0a, setShadow], [0x40ecbc, setTail],
  [0x40ec84, setColor], [0x47d340, refreshRectangle],
  [0x41e405, restorePalette],
  [0x403340, setDeadline], [0x42c646, delay],
  [0x41e5c2, fadePalette],
]) {
  Interceptor.replace(address(target), callback);
}
Interceptor.replace(
    Process.getModuleByName("user32.dll").getExportByName("GetClientRect"),
    clientRect);

const offsetText = new NativeFunction(
    address(0x41ecf8), "void",
    ["int", "int", "int", "int", "int", "uint", "uint", "pointer", "uint"],
    "mscdecl");
const startupSplash = new NativeFunction(
    address(0x40b940), "void", ["uint", "pointer"], "mscdecl");
let renderOffsetReplaced = false;

function snapshot(vector) {
  current = vector;
  trace = "";
  const text = Memory.allocUtf8String("T");
  current.textPtr = text;
  if (vector.function === 0x41ecf8) {
    if (renderOffsetReplaced) {
      Interceptor.revert(address(0x41ecf8));
      renderOffsetReplaced = false;
    }
    offsetText(vector.left, vector.top, vector.right, vector.bottom,
               vector.width, vector.offset, vector.surface_mode, text,
               vector.text_flag);
  } else if (vector.function === 0x40b940) {
    if (!renderOffsetReplaced) {
      Interceptor.replace(address(0x41ecf8), renderOffset);
      renderOffsetReplaced = true;
    }
    startupSplash(vector.selector, text);
  }
  return "name=" + vector.name + " trace=" + trace;
}

try {
  const rows = vectors.map(snapshot);
  send({rows});
} catch (error) {
  send({error: error.stack || String(error), caseName: current && current.name,
        trace});
}
"""

HEX_FIELDS = (
    "function", "left", "top", "right", "bottom", "width", "offset",
    "surface_mode", "text_flag", "selector", "field_value", "rect_left",
    "rect_top", "rect_right", "rect_bottom",
)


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
      if field in ("left", "top", "right", "bottom", "width",
                   "rect_left", "rect_top", "rect_right", "rect_bottom"):
        vector[field] = value - (1 << 32) if value & 0x80000000 else value
      else:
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
      raise RuntimeError("startup-splash worker produced no snapshot")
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
      "suite": "startup-splash",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0041ECF8", "0x0040B940"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " startup-splash snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
