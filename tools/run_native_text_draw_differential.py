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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_text_draw.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";
let currentColor = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }

function hexBytes(pointer) {
  let result = "";
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) return result;
    result += value.toString(16).padStart(2, "0");
  }
}

function textStorage(textHex) {
  const bytes = [];
  for (let index = 0; index < textHex.length; index += 2) {
    bytes.push(parseInt(textHex.slice(index, index + 2), 16));
  }
  bytes.push(0);
  const storage = Memory.alloc(bytes.length);
  storage.writeByteArray(bytes);
  return storage;
}

const setBkModeReplacement = new NativeCallback((dc, mode) => {
  events += "bk:" + hex32(dc.toUInt32()) + ":" + hex32(mode) + "/";
  return 2;
}, "int", ["pointer", "int"], "stdcall");

const getTextColorReplacement = new NativeCallback(dc => {
  events += "gc:" + hex32(dc.toUInt32()) + "/";
  return currentColor >>> 0;
}, "uint", ["pointer"], "stdcall");

const setTextColorReplacement = new NativeCallback((dc, color) => {
  events += "sc:" + hex32(dc.toUInt32()) + ":" + hex32(color) + "/";
  return 0;
}, "uint", ["pointer", "uint"], "stdcall");

const drawTextExReplacement = new NativeCallback(
    (dc, text, count, rectangle, flags, parameters) => {
      events += "draw:" + hex32(dc.toUInt32()) + ":" + hexBytes(text) + ":" +
          hex32(count) + ":" +
          [0, 4, 8, 12].map(offset =>
              hex32(rectangle.add(offset).readS32())).join(":") + ":" +
          hex32(flags) + ":" + (parameters.isNull() ? "0" : "1") + "/";
      return 1;
    }, "int",
    ["pointer", "pointer", "int", "pointer", "uint", "pointer"], "stdcall");

keepAlive.push(setBkModeReplacement, getTextColorReplacement,
               setTextColorReplacement, drawTextExReplacement);

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

replaceIat("SetBkMode", setBkModeReplacement);
replaceIat("GetTextColor", getTextColorReplacement);
replaceIat("SetTextColor", setTextColorReplacement);
replaceIat("DrawTextExA", drawTextExReplacement);

const drawText = new NativeFunction(
    address(0x0047130C), "void",
    ["pointer", "pointer", "int", "pointer", "uint", "uint", "uint",
     "pointer"], "mscdecl");
keepAlive.push(drawText);

const rows = vectors.map(vector => {
  events = "";
  currentColor = vector.currentColor;
  const text = textStorage(vector.textHex);
  const rectangle = Memory.alloc(16);
  rectangle.writeS32(vector.left);
  rectangle.add(4).writeS32(vector.top);
  rectangle.add(8).writeS32(vector.right);
  rectangle.add(12).writeS32(vector.bottom);
  const parameters = vector.hasParameters ? Memory.alloc(0x20) : ptr(0);
  drawText(ptr(0x12345678), text, vector.count | 0, rectangle,
           vector.flags >>> 0, vector.textColor >>> 0,
           vector.shadowColor >>> 0, parameters);
  const finalRectangle = [0, 4, 8, 12].map(offset =>
      hex32(rectangle.add(offset).readS32())).join(":");
  return "name=" + vector.name + " events=" + events +
      " rect=" + finalRectangle;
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
    raise ValueError("text-draw vector file is empty")
  return [{
      "name": row["case"],
      "textHex": row["text_hex"],
      "count": int(row["count"], 16),
      "left": int(row["left"], 16),
      "top": int(row["top"], 16),
      "right": int(row["right"], 16),
      "bottom": int(row["bottom"], 16),
      "flags": int(row["flags"], 16),
      "textColor": int(row["text_color"], 16),
      "shadowColor": int(row["shadow_color"], 16),
      "currentColor": int(row["current_color"], 16),
      "hasParameters": int(row["params_nonnull"], 16) != 0,
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          "IMAGE_DIRECTORY_ENTRY_IMPORT"]])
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

  import_names = ("SetBkMode", "GetTextColor", "SetTextColor", "DrawTextExA")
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
      raise RuntimeError("text-draw worker produced no snapshot")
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
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "native-text-draw",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "totalVectorCount": len(vectors),
      "comparableVectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0047130C"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " text-draw snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
