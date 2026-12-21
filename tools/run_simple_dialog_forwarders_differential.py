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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "simple_dialog_forwarders.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiverObject = null;
let bytesObject = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function normalizedReceiver(value) {
  return receiverObject !== null && u32(value) === u32(receiverObject)
      ? current.receiver : u32(value);
}
function normalizedDispatchFirst(value) {
  const packed = u32(value);
  const expected = bytesObject === null ? 0 :
      ((u32(bytesObject) & 0xffffff00) | (current.byte0 & 0xff));
  return packed === expected ? current.byte0 : packed;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const resetCallback = new NativeCallback((object, first, second, third) => {
  event("reset:object=" + hex32(normalizedReceiver(object)) +
      ":first=" + hex32(first) + ":second=" + hex32(second) +
      ":third=" + hex32(third));
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const updateCallback = new NativeCallback((object, value) => {
  event("update:object=" + hex32(normalizedReceiver(object)) +
      ":value=" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const dispatchCallback = new NativeCallback(
    (object, first, second, third, fourth) => {
      event("dispatch:object=" + hex32(normalizedReceiver(object)) +
          ":first=" + hex32(normalizedDispatchFirst(first)) +
          ":second=" + hex32(second) +
          ":third=" + hex32(third) + ":fourth=" + hex32(fourth));
    }, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const windowPairCallback = new NativeCallback((object, window, values) => {
  event("window-pair:object=" + hex32(normalizedReceiver(object)) +
      ":window=" + hex32(window) + ":first=" + hex32(values.readU32()) +
      ":second=" + hex32(values.add(4).readU32()));
}, "void", ["pointer", "uint", "pointer"], "mscdecl");

const endDialogCallback = new NativeCallback((window, result) => {
  event("end-dialog:window=" + hex32(window) +
      ":result=" + hex32(result | 0));
  return 1;
}, "int", ["pointer", "int"], "stdcall");

keepAlive.push(resetCallback, updateCallback, dispatchCallback,
               windowPairCallback, endDialogCallback);
Interceptor.replace(address(0x4404bd),
                    makeThiscallCallbackWrapper(resetCallback, 3));
Interceptor.replace(address(0x45ba9e),
                    makeThiscallCallbackWrapper(updateCallback, 1));
Interceptor.replace(address(0x442b03),
                    makeThiscallCallbackWrapper(dispatchCallback, 4));
Interceptor.replace(address(0x426241),
                    makeThiscallCallbackWrapper(windowPairCallback, 2));
replaceIat("EndDialog", endDialogCallback);

const callReset = new NativeFunction(
    address(0x44049e), "void", ["pointer"], "thiscall");
const callClose = new NativeFunction(
    address(0x45bab4), "void", ["pointer", "uint"], "thiscall");
const callDispatch = new NativeFunction(
    address(0x4350c0), "void",
    ["pointer", "pointer", "int", "int"], "thiscall");
const callWindowPair = new NativeFunction(
    address(0x425be0), "void", ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(callReset, callClose, callDispatch, callWindowPair);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  object.writeU32(vector.window);
  receiverObject = object;
  const bytes = Memory.alloc(2);
  bytes.writeU8(vector.byte0 & 0xff);
  bytes.add(1).writeU8(vector.byte1 & 0xff);
  bytesObject = bytes;
  address(0x4b6a68).writePointer(ptr(vector.global_window));

  switch (vector.operation) {
    case 0x44049e:
      callReset(object);
      break;
    case 0x45bab4:
      callClose(object, vector.argument0);
      break;
    case 0x4350c0:
      callDispatch(object, bytes, vector.argument0 | 0,
                   vector.argument1 | 0);
      break;
    case 0x425be0:
      callWindowPair(object, vector.argument0, vector.argument1);
      break;
    default:
      throw new Error("unknown operation " + hex32(vector.operation));
  }
  bytesObject = null;
  return "name=" + vector.name + " result=00000000 events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["name"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "window": int(row["window"], 16),
          "byte0": int(row["byte0"], 16),
          "byte1": int(row["byte1"], 16),
          "argument0": int(row["argument0"], 16),
          "argument1": int(row["argument1"], 16),
          "global_window": int(row["global_window"], 16),
      })
  if not result:
    raise ValueError("differential vector file is empty")
  return result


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
      errors.append(message.get("stack") or message.get(
          "description", "native worker failed"))
      finished.set()
      return
    if message.get("type") != "send":
      return
    payload = message.get("payload", {})
    if "error" in payload:
      errors.append(payload["error"])
      finished.set()
    elif payload.get("done"):
      payloads.append(payload)
      finished.set()

  iat = {"EndDialog": find_import_iat(executable, "EndDialog")}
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
    device.resume(pid)
    if not finished.wait(30):
      raise RuntimeError("simple dialog forwarder worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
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
  cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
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
        "suite": "simple-dialog-forwarders",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0044049E", "0x0045BAB4", "0x004350C0",
                      "0x00425BE0"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} simple dialog forwarder snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
