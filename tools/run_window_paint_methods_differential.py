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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_paint_methods.tsv"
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
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function pointText(pointer) {
  return hex32(pointer.readS32()) + ":" + hex32(pointer.add(4).readS32());
}
function rectangleText(pointer) {
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(":");
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const clientToScreen = new NativeCallback((window, point) => {
  const before = pointText(point);
  point.writeS32((point.readS32() + currentVector.client_add_x) | 0);
  point.add(4).writeS32(
      (point.add(4).readS32() + currentVector.client_add_y) | 0);
  trace += "client_to_screen=" + pointerHex(window) + ":" + before + ":" +
      pointText(point) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const screenToClient = new NativeCallback((window, point) => {
  const before = pointText(point);
  point.writeS32((point.readS32() + currentVector.parent_add_x) | 0);
  point.add(4).writeS32(
      (point.add(4).readS32() + currentVector.parent_add_y) | 0);
  trace += "screen_to_client=" + pointerHex(window) + ":" + before + ":" +
      pointText(point) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const drawBorder = new NativeCallback((dc, window, mode, rectangle) => {
  trace += "border:" + pointerHex(dc) + ":" + pointerHex(window) + ":" +
      hex32(mode) + ":" + rectangleText(rectangle) + ";";
}, "void", ["pointer", "pointer", "int", "pointer"], "mscdecl");

const drawStyledBorder = new NativeCallback((dc, window, mode, point) => {
  trace += "styled:" + pointerHex(dc) + ":" + pointerHex(window) + ":" +
      hex32(mode) + ":" + pointText(point) + ";";
}, "void", ["pointer", "pointer", "int", "pointer"], "mscdecl");

keepAlive.push(clientToScreen, screenToClient, drawBorder, drawStyledBorder);
replaceIat("ClientToScreen", clientToScreen);
replaceIat("ScreenToClient", screenToClient);
Interceptor.replace(address(0x47128b), drawBorder);
Interceptor.replace(address(0x47158b), drawStyledBorder);

const drawReceiverNative = new NativeFunction(
    address(0x4705d4), "void",
    ["pointer", "pointer", "pointer", "pointer"], "fastcall");
const drawParentNative = new NativeFunction(
    address(0x4705fa), "void",
    ["pointer", "pointer", "pointer", "pointer"], "fastcall");
keepAlive.push(drawReceiverNative, drawParentNative);

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = "";
  const receiver = Memory.alloc(0x80);
  receiver.add(4).writeU32(vector.parent >>> 0);
  if (vector.operation === 0x4705d4) {
    receiver.add(0x18).writeS32(vector.rect_left | 0);
    receiver.add(0x1c).writeS32(vector.rect_top | 0);
    receiver.add(0x20).writeS32(vector.rect_right | 0);
    receiver.add(0x24).writeS32(vector.rect_bottom | 0);
  } else {
    receiver.add(0x18).writeS32(vector.offset_x | 0);
    receiver.add(0x1c).writeS32(vector.offset_y | 0);
  }
  keepAlive.push(receiver);
  const dc = ptr(vector.dc >>> 0);
  const window = ptr(vector.window >>> 0);
  if (vector.operation === 0x4705d4) {
    drawReceiverNative(receiver, ptr(0), dc, window);
  } else if (vector.operation === 0x4705fa) {
    drawParentNative(receiver, ptr(0), dc, window);
  } else {
    throw new Error("unknown paint-method operation: " + vector.operation);
  }
  return "name=" + vector.case + " trace=" + trace;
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
    raise ValueError("paint-method vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "dc": number("dc", row),
      "window": number("window", row),
      "parent": number("parent", row),
      "offset_x": int(row["offset_x"], 16),
      "offset_y": int(row["offset_y"], 16),
      "rect_left": int(row["rect_left"], 16),
      "rect_top": int(row["rect_top"], 16),
      "rect_right": int(row["rect_right"], 16),
      "rect_bottom": int(row["rect_bottom"], 16),
      "client_add_x": int(row["client_add_x"], 16),
      "client_add_y": int(row["client_add_y"], 16),
      "parent_add_x": int(row["parent_add_x"], 16),
      "parent_add_y": int(row["parent_add_y"], 16),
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

  import_names = ("ClientToScreen", "ScreenToClient")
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
      raise RuntimeError("paint-method worker produced no snapshot")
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
        "suite": "window-paint-methods",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004705D4", "0x004705FA"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-paint-method snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
