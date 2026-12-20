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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_palette.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;
let holder = null;
let paletteBuffer = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}
function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0); else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}
function checksum(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index++)
    hash = Math.imul((hash ^ pointer.add(index).readU8()) >>> 0,
                     0x01000193) >>> 0;
  return hash;
}

const deletePalette = new NativeCallback(target => {
  trace += "delete=<holder>;";
  target.writeU32(0);
}, "void", ["pointer"], "mscdecl");

const swapHeapRetry = new NativeCallback(value => {
  trace += "swap=" + hex32(value) + ":" +
      hex32(currentVector.swap_previous) + ";";
  return currentVector.swap_previous >>> 0;
}, "uint", ["uint"], "mscdecl");

const allocate = new NativeCallback(size => {
  trace += "alloc=" + hex32(size) + ":" +
      hex32(currentVector.allocation_success) + ";";
  paletteBuffer = Memory.alloc(0x404);
  paletteBuffer.writeByteArray(new Array(0x404).fill(0));
  keepAlive.push(paletteBuffer);
  return currentVector.allocation_success ? paletteBuffer : ptr(0);
}, "pointer", ["uint"], "mscdecl");

const freeBlock = new NativeCallback(block => {
  trace += "free=" +
      (block.equals(paletteBuffer) ? "<buffer>" : hex32(block)) + ";";
}, "void", ["pointer"], "mscdecl");

const displayDepth = new NativeCallback(dc => {
  trace += "depth=" + hex32(dc.toUInt32()) + ":" +
      hex32(currentVector.depth) + ";";
  return currentVector.depth | 0;
}, "int", ["pointer"], "mscdecl");

const createPalette = new NativeCallback(logPalette => {
  trace += "create=" + hex32(checksum(logPalette, 0x404)) + ":" +
      hex32(currentVector.create_result) + ";";
  return ptr(currentVector.create_result >>> 0);
}, "pointer", ["pointer"], "stdcall");

const preparePalette = new NativeCallback(target => {
  trace += "prepare=<holder>:" + hex32(currentVector.ensure_result) + ";";
  target.writeU32(currentVector.ensure_result);
  return currentVector.ensure_result >>> 0;
}, "uint", ["pointer"], "mscdecl");

const selectPalette = new NativeCallback((dc, palette, foreground) => {
  trace += "select=" + hex32(dc.toUInt32()) + ":" +
      hex32(palette.toUInt32()) + ":" + hex32(foreground) + ":" +
      hex32(currentVector.select_result) + ";";
  return ptr(currentVector.select_result >>> 0);
}, "pointer", ["pointer", "pointer", "int"], "stdcall");

const realizePalette = new NativeCallback(dc => {
  trace += "realize=" + hex32(dc.toUInt32()) + ":" +
      hex32(currentVector.realize_result) + ";";
  return currentVector.realize_result >>> 0;
}, "uint", ["pointer"], "stdcall");

keepAlive.push(deletePalette, swapHeapRetry, allocate, freeBlock, displayDepth,
               createPalette, preparePalette, selectPalette, realizePalette);
Interceptor.replace(address(0x40b518), makeThiscallReplacement(deletePalette, 0));
Interceptor.replace(address(0x480ff0), swapHeapRetry);
Interceptor.replace(address(0x480fe0), allocate);
Interceptor.replace(address(0x481020), freeBlock);
Interceptor.replace(address(0x4096a0), displayDepth);
replaceIat("CreatePalette", createPalette);
replaceIat("SelectPalette", selectPalette);
replaceIat("RealizePalette", realizePalette);

const prepare = new NativeFunction(
    address(0x40b3ac), "uint", ["pointer"], "thiscall");
const select = new NativeFunction(
    address(0x40b540), "void", ["pointer", "pointer", "int"], "thiscall");
keepAlive.push(prepare, select);

function initializePalette() {
  const palette = address(0x497770);
  Memory.protect(palette, 0x300, "rw-");
  for (let index = 0; index < 0x100; index++) {
    for (let channel = 0; channel < 3; channel++)
      palette.add(index * 3 + channel).writeU8(
          (index + channel * 0x55) & 0xff);
  }
}

function runVector(vector) {
  currentVector = vector;
  trace = "";
  paletteBuffer = null;
  holder = Memory.alloc(4);
  holder.writeU32(vector.holder);
  keepAlive.push(holder);
  initializePalette();
  let result = 0;
  if (vector.operation === 0x40b3ac) {
    result = prepare(holder);
  } else if (vector.operation === 0x40b540) {
    select(holder, ptr(vector.dc >>> 0), vector.foreground | 0);
  } else {
    throw new Error("unknown palette operation: " + vector.operation);
  }
  return "name=" + vector.case + " result=" + hex32(result) + " holder=" +
      hex32(holder.readU32()) + " trace=" + trace;
}

const rowsByCase = {};
for (const vector of vectors) {
  if (vector.operation === 0x40b3ac) rowsByCase[vector.case] = runVector(vector);
}
Interceptor.replace(address(0x40b3ac),
                    makeThiscallReplacement(preparePalette, 0));
for (const vector of vectors) {
  if (vector.operation === 0x40b540) rowsByCase[vector.case] = runVector(vector);
}
send({done: true, rows: vectors.map(vector => rowsByCase[vector.case])});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def signed32(value):
  value &= 0xffffffff
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("palette vector file is empty")

  def number(name, row):
    return int(row[name], 16)

  return [{
      "case": row["case"],
      "operation": number("operation", row),
      "holder": number("holder", row),
      "dc": number("dc", row),
      "foreground": signed32(number("foreground", row)),
      "swap_previous": number("swap_previous", row),
      "allocation_success": number("allocation_success", row),
      "depth": signed32(number("depth", row)),
      "create_result": number("create_result", row),
      "ensure_result": number("ensure_result", row),
      "select_result": number("select_result", row),
      "realize_result": number("realize_result", row),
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

  import_names = ("CreatePalette", "SelectPalette", "RealizePalette")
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
      raise RuntimeError("palette worker produced no snapshot")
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
        "suite": "window-palette",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0040B3AC", "0x0040B540"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} palette snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
