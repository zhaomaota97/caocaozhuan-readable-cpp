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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_action_panel_message.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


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
    raise ValueError("action-panel message vector file is empty")
  names = [
      "message", "window", "wparam", "lparam", "initial_dialog",
      "initial_control", "row_window", "row_code", "row_item", "row_action",
      "row_dc", "child", "control", "send_result", "paint_result",
  ]
  return [{"name": row["case"], **{
      name: int(row[name], 16) for name in names
  }} for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let objectBase = null;
let rowBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function label(pointer) {
  if (pointer.isNull()) return "0";
  if (pointer.equals(rowBase)) return "row";
  if (pointer.equals(objectBase)) return "object";
  if (pointer.equals(objectBase.add(0x40))) return "object+40";
  return hex32(pointer.toUInt32());
}
function event(value) { events += value; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const getDlgItem = new NativeCallback((dialog, identifier) => {
  event("g:" + hex32(dialog.toUInt32()) + ":" + hex32(identifier) + ":" +
        hex32(current.control) + "/");
  return ptr(current.control);
}, "pointer", ["pointer", "int"], "stdcall");

const sendMessage = new NativeCallback(
    (window, message, wparam, lparam) => {
      event("m:" + hex32(window.toUInt32()) + ":" + hex32(message) + ":" +
            hex32(wparam.toUInt32()) + ":" + hex32(lparam.toUInt32()) + ":" +
            hex32(current.send_result) + "/");
      return current.send_result | 0;
    }, "int", ["pointer", "uint", "pointer", "pointer"], "stdcall");

const setDialog = new NativeCallback((object, window) => {
  object.add(0x0c).writePointer(window);
}, "void", ["pointer", "pointer"], "thiscall");

const setControlField = new NativeCallback((object, window) => {
  object.add(0x10).writePointer(window);
}, "void", ["pointer", "pointer"], "thiscall");

const setControl = new NativeCallback((object, window) => {
  const prefix = object.equals(objectBase.add(0x40)) ? "s40:" : "s0:";
  event(prefix + hex32(window.toUInt32()) + "/");
}, "void", ["pointer", "pointer"], "thiscall");

const childAtOrigin = new NativeCallback(object => {
  event("h:" + hex32(object.add(0x10).readPointer().toUInt32()) + "/");
  const child = ptr(current.child);
  const control = ptr(current.control);
  if (!child.isNull() && !child.equals(control)) {
    event("s40:" + hex32(child.toUInt32()) + "/");
  }
}, "void", ["pointer"], "thiscall");

const installPalette = new NativeCallback((object, dc, flag) => {
  event("p:" + hex32(dc.toUInt32()) + "/");
}, "void", ["pointer", "pointer", "uint"], "thiscall");

const paintUnmatched = new NativeCallback((rectangle, mode, clip) => {
  event("u:" + label(rectangle) + ":" + hex32(mode) + ":" + label(clip) +
        ":" + hex32(current.paint_result) + "/");
  return current.paint_result >>> 0;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");

const formatSelection = new NativeCallback(object => {
  event("f:" + label(object) + "/");
}, "void", ["pointer"], "thiscall");

const activateWindow = new NativeCallback(window => {
  event("a:" + hex32(window.toUInt32()) + "/");
}, "void", ["pointer"], "mscdecl");

const refreshWindow = new NativeCallback(window => {
  event("r:" + hex32(window.toUInt32()) + "/");
}, "void", ["pointer"], "mscdecl");

const draw135 = new NativeCallback((dc, rectangle, mode, parameters, clip) => {
  event("d35:" + hex32(dc.toUInt32()) + ":" + label(rectangle) + ":" +
        hex32(mode) + ":" + label(parameters) + ":" + label(clip) + "/");
}, "void", ["pointer", "pointer", "uint", "pointer", "pointer"], "mscdecl");

const draw136 = new NativeCallback((dc, rectangle, mode, clip) => {
  event("d36:" + hex32(dc.toUInt32()) + ":" + label(rectangle) + ":" +
        hex32(mode) + ":" + label(clip) + "/");
}, "void", ["pointer", "pointer", "uint", "pointer"], "mscdecl");

const draw138 = new NativeCallback((dc, rectangle, mode, clip) => {
  event("d38:" + hex32(dc.toUInt32()) + ":" + label(rectangle) + ":" +
        hex32(mode) + ":" + label(clip) + "/");
}, "void", ["pointer", "pointer", "uint", "pointer"], "mscdecl");

function noargsVirtual(name) {
  return new NativeCallback(object => {
    event(name + ":" + label(object) + "/");
  }, "void", ["pointer"], "thiscall");
}

const virtual28 = noargsVirtual("v28");
const virtual40 = noargsVirtual("v40");
const virtual44 = noargsVirtual("v44");
const virtual2c = new NativeCallback((object, argument) => {
  event("v2c:" + label(object) + ":" + label(argument) + "/");
}, "void", ["pointer", "pointer"], "thiscall");
const virtual30 = new NativeCallback((object, argument) => {
  event("v30:" + label(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");
const virtual3c = new NativeCallback((object, argument) => {
  event("v3c:" + label(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");

keepAlive.push(
    getDlgItem, sendMessage, setDialog, setControlField, setControl,
    childAtOrigin,
    installPalette, paintUnmatched, formatSelection, activateWindow,
    refreshWindow, draw135, draw136, draw138, virtual28, virtual40, virtual44,
    virtual2c, virtual30, virtual3c);

function replace(addressValue, replacement) {
  Interceptor.replace(addressValue, replacement);
}

replace(address(0x00472880), setDialog);
replace(address(0x004728a0), setControlField);
replace(address(0x0046280a), setControl);
replace(address(0x00464a44), childAtOrigin);
replace(address(0x0040b540), installPalette);
replace(address(0x00471fde), paintUnmatched);
replace(address(0x004639d7), formatSelection);
replace(address(0x0047252b), activateWindow);
replace(address(0x0047257e), refreshWindow);
replace(address(0x00471981), draw135);
replace(address(0x0047128b), draw136);
replace(address(0x0047158b), draw138);
replaceIat("GetDlgItem", getDlgItem);
replaceIat("SendMessageA", sendMessage);

const dispatchMessage = new NativeFunction(
    address(0x00464a97), "uint",
    ["pointer", "pointer", "uint", "pointer", "pointer"], "thiscall");
keepAlive.push(dispatchMessage);

const rows = vectors.map(vector => {
  current = vector;
  events = "";
  const object = Memory.alloc(0x80);
  object.writeByteArray(new Array(0x80).fill(0));
  const row = Memory.alloc(0x40);
  row.writeByteArray(new Array(0x40).fill(0));
  objectBase = object;
  rowBase = row;
  object.add(0x0c).writeU32(vector.initial_dialog);
  object.add(0x10).writeU32(vector.initial_control);
  row.add(0x00).writeU32(vector.row_window);
  row.add(0x08).writeU32(vector.row_code);
  row.add(0x0c).writeU32(vector.row_item);
  row.add(0x10).writeU32(vector.row_action);
  row.add(0x14).writeU32(vector.row_window);
  row.add(0x18).writeU32(vector.row_dc);

  const vtable = Memory.alloc(0x48);
  vtable.writeByteArray(new Array(0x48).fill(0));
  vtable.add(0x28).writePointer(virtual28);
  vtable.add(0x2c).writePointer(virtual2c);
  vtable.add(0x30).writePointer(virtual30);
  vtable.add(0x3c).writePointer(virtual3c);
  vtable.add(0x40).writePointer(virtual40);
  vtable.add(0x44).writePointer(virtual44);
  object.writePointer(vtable);

  const lparam = vector.message === 0x110 ? ptr(vector.lparam) : row;
  const result = dispatchMessage(
      object, ptr(vector.window), vector.message, ptr(vector.wparam), lparam);
  return "name=" + vector.name + " ret=" + hex32(result) +
      " dialog=" + hex32(object.add(0x0c).readU32()) +
      " control=" + hex32(object.add(0x10).readU32()) +
      " events=" + events;
});

send({done: true, rows: rows});
"""


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  result_rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        result_rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  iat = {
      name: find_import_iat(executable, name)
      for name in ("GetDlgItem", "SendMessageA")
  }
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
      raise RuntimeError("action-panel worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return result_rows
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
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at vector " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "native-action-panel-message",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "totalVectorCount": len(vectors),
      "comparableVectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00464A97"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action-panel snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
