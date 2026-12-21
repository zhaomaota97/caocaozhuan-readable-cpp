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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_window_activation.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverObject = null;
let trackedObject = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function normalizedObject(value) {
  if (receiverObject !== null && u32(value) === u32(receiverObject))
    return current.receiver;
  if (trackedObject !== null && u32(value) === u32(trackedObject))
    return current.lookup_result;
  return u32(value);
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

const isEnabledCallback = new NativeCallback((window) => {
  event("is-enabled:window=" + hex32(window));
  return current.enabled | 0;
}, "int", ["pointer"], "stdcall");

const enableCallback = new NativeCallback((window, enable) => {
  event("enable-window:window=" + hex32(window) + ":enable=" + hex32(enable));
  return 1;
}, "int", ["pointer", "int"], "stdcall");

const attachCallback = new NativeCallback((object, window) => {
  event("attach-window:object=" + hex32(normalizedObject(object)) +
      ":window=" + hex32(window));
}, "void", ["pointer", "pointer"], "mscdecl");

const isWindowCallback = new NativeCallback((window) => {
  event("is-window:window=" + hex32(window));
  return current.is_window | 0;
}, "int", ["pointer"], "stdcall");

const lookupCallback = new NativeCallback((key) => {
  event("lookup:key=" + hex32(key));
  return current.lookup_result === 0 ? NULL : trackedObject;
}, "pointer", ["uint"], "mscdecl");

const noargsCallback = new NativeCallback((object) => {
  event("dispatch:object=" + hex32(normalizedObject(object)) +
      ":method=00000024");
  return current.virtual_return | 0;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(isEnabledCallback, enableCallback, attachCallback,
               isWindowCallback, lookupCallback, noargsCallback);
replaceIat("IsWindowEnabled", isEnabledCallback);
replaceIat("EnableWindow", enableCallback);
replaceIat("IsWindow", isWindowCallback);
Interceptor.replace(address(0x46280a), makeThiscallCallbackWrapper(attachCallback, 1));
Interceptor.replace(address(0x46d1d5), lookupCallback);
const noargsMethod = makeThiscallCallbackWrapper(noargsCallback, 0);

const callPrepare = new NativeFunction(
    address(0x46e70c), "void", ["pointer", "pointer"], "thiscall");
const callProbe = new NativeFunction(
    address(0x46e9f9), "uint", ["pointer"], "mscdecl");
keepAlive.push(callPrepare, callProbe);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  const tracked = Memory.alloc(0x40);
  tracked.writeByteArray(new Array(0x40).fill(0));
  const table = Memory.alloc(0x40);
  table.writeByteArray(new Array(0x40).fill(0));
  table.add(0x24).writePointer(noargsMethod);
  tracked.writePointer(table);
  receiverObject = object;
  trackedObject = tracked;
  keepAlive.push(object, tracked, table);

  let result = 0;
  switch (vector.operation) {
    case 0x0046e70c:
      callPrepare(object, ptr(vector.window));
      break;
    case 0x0046e9f9:
      result = callProbe(ptr(vector.window));
      break;
    default:
      throw new Error("unknown operation " + hex32(vector.operation));
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " field14=" + hex32(object.add(0x14).readU32()) + " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  result = []
  with path.open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["name"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "window": int(row["window"], 16),
          "enabled": int(row["enabled"], 16),
          "is_window": int(row["is_window"], 16),
          "lookup_result": int(row["lookup_result"], 16),
          "virtual_return": int(row["virtual_return"], 16),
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

  iat = {
      "IsWindowEnabled": find_import_iat(executable, "IsWindowEnabled"),
      "EnableWindow": find_import_iat(executable, "EnableWindow"),
      "IsWindow": find_import_iat(executable, "IsWindow"),
  }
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
      raise RuntimeError("dialog window activation worker produced no snapshot")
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
        "suite": "dialog-window-activation",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0046E70C", "0x0046E9F9"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} dialog window activation snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
