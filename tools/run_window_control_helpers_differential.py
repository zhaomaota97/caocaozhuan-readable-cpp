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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_control_helpers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let objectBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function event(text) { events += text + "/"; }

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("m" + hex8(window.toUInt32()) + ":" + hex8(message) + ":" +
        hex8(wparam >>> 0) + ":" + hex8((lparam | 0) >>> 0));
  return current.message_result;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");
const destroyObject = new NativeCallback(object => {
  event("d" + hex8(object.sub(objectBase).toUInt32()));
}, "void", ["pointer"], "mscdecl");
const endDialog = new NativeCallback((window, result) => {
  event("e" + hex8(window.toUInt32()) + ":" + hex8((result | 0) >>> 0));
  return 1;
}, "int", ["pointer", "int"], "stdcall");
keepAlive.push(sendMessage, destroyObject, endDialog);
replaceIat("SendMessageA", sendMessage);
replaceIat("EndDialog", endDialog);
Interceptor.replace(address(0x475830),
                    makeThiscallCallbackWrapper(destroyObject, 0));

const callQuery = new NativeFunction(address(0x41B8AF), "int", ["pointer"],
                                     "mscdecl");
const callSession = new NativeFunction(address(0x41B8CF), "void",
                                       ["pointer", "int"], "mscdecl");
const callDestroy = new NativeFunction(address(0x41C290), "void", ["pointer"],
                                       "thiscall");
const callNotify1004 = new NativeFunction(address(0x41C3C0), "int",
                                          ["pointer"], "thiscall");
const callNotify101D = new NativeFunction(address(0x41C430), "void",
                                          ["pointer", "uint"], "thiscall");
const callEndDialog = new NativeFunction(address(0x41C4B0), "void", ["pointer"],
                                         "thiscall");
keepAlive.push(callQuery, callSession, callDestroy, callNotify1004,
               callNotify101D, callEndDialog);

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  objectBase = object;
  object.add(0x04).writeU32(vector.window04 >>> 0);
  object.add(0x10).writeU32(vector.window10 >>> 0);
  let result = 0;
  switch (vector.address) {
    case 0x0041B8AF:
      result = callQuery(ptr(vector.window10)) & 0xFF;
      break;
    case 0x0041B8CF:
      callSession(ptr(vector.window10), vector.argument0 | 0);
      break;
    case 0x0041C290:
      callDestroy(object);
      break;
    case 0x0041C3C0:
      result = callNotify1004(object);
      break;
    case 0x0041C430:
      callNotify101D(object, vector.argument0 >>> 0);
      break;
    case 0x0041C4B0:
      callEndDialog(object);
      break;
    default:
      throw new Error("unknown helper address");
  }
  return "name=" + vector.case + " result=" + hex8(result) +
      " events=" + events;
}

send({done: true, rows: vectors.map(snapshot)});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  vectors = []
  for row in rows:
    vectors.append({
        "case": row["case"],
        "address": int(row["address"], 16),
        "argument0": int(row["argument0"], 16),
        "message_result": int(row["message_result"], 16),
        "window04": int(row["window04"], 16),
        "window10": int(row["window10"], 16),
    })
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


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

  iat = {name: find_import_iat(executable, name)
         for name in ("SendMessageA", "EndDialog")}
  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
          "__IAT__", json.dumps(iat, separators=(",", ":")))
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
      raise RuntimeError("window-control worker produced no snapshot")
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
      "suite": "window-control-helpers",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "totalVectorCount": len(vectors),
      "comparableVectorCount": len(vectors),
      "expectedNativeFaults": [],
      "outputSha256": output_digest,
      "functions": [
          "0x0041B8AF", "0x0041B8CF", "0x0041C290",
          "0x0041C3C0", "0x0041C430", "0x0041C4B0"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " window-control snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
