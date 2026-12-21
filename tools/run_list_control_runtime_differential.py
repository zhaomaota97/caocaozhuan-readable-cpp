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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "list_control_runtime.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let eventParts = [];
let objectBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function pointer(value) { return ptr(value >>> 0); }

function normalizeObject(object) {
  const raw = u32(object);
  if (objectBase === null) return raw;
  const base = u32(objectBase);
  return raw >= base ? (u32(current.receiver) + (raw - base)) >>> 0 : raw;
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

function makeThiscallReplacement(callback, stackArgumentCount) {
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

function makeThiscallInvoker(target, returnType, argumentTypes) {
  const stackArgumentCount = argumentTypes.length - 1;
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 12 + index * 4);
  const targetOffset = code.length + 1;
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(targetOffset).writeU32(u32(target));
  keepAlive.push(stub);
  return new NativeFunction(stub, returnType, argumentTypes, "mscdecl");
}

muteNativeAudioImports();

const originalShowWindow = new NativeFunction(
    address(0x4862e0).readPointer(), "int", ["pointer", "int"], "stdcall");
const originalSetParent = new NativeFunction(
    address(0x48637c).readPointer(), "pointer",
    ["pointer", "pointer"], "stdcall");
const originalGetParent = new NativeFunction(
    address(0x48639c).readPointer(), "pointer", ["pointer"], "stdcall");
const originalSetActiveWindow = new NativeFunction(
    address(0x4862cc).readPointer(), "pointer", ["pointer"], "stdcall");
const originalDestroyWindow = new NativeFunction(
    address(0x486254).readPointer(), "int", ["pointer"], "stdcall");
const originalDestroyImageList = new NativeFunction(
    address(0x486008).readPointer(), "int", ["pointer"], "stdcall");
keepAlive.push(originalShowWindow, originalSetParent, originalGetParent,
    originalSetActiveWindow, originalDestroyWindow, originalDestroyImageList);

const showWindow = new NativeCallback((window, command) => {
  if (current === null) return originalShowWindow(window, command);
  eventParts.push("show-window:window=" + hex32(u32(window)) +
      ":command=" + hex32(u32(command)) + ";");
  return 1;
}, "int", ["pointer", "int"], "stdcall");
address(0x4862e0).writePointer(showWindow);

const setParent = new NativeCallback((window, parent) => {
  if (current === null) return originalSetParent(window, parent);
  eventParts.push("set-parent:window=" + hex32(u32(window)) +
      ":parent=" + hex32(u32(parent)) + ";");
  return ptr(0);
}, "pointer", ["pointer", "pointer"], "stdcall");
address(0x48637c).writePointer(setParent);

const getParent = new NativeCallback(window => {
  if (current === null) return originalGetParent(window);
  eventParts.push("get-parent:window=" + hex32(u32(window)) + ";");
  return pointer(current.argument1);
}, "pointer", ["pointer"], "stdcall");
address(0x48639c).writePointer(getParent);

const setActiveWindow = new NativeCallback(window => {
  if (current === null) return originalSetActiveWindow(window);
  eventParts.push("set-active-window:window=" + hex32(u32(window)) + ";");
  return ptr(0);
}, "pointer", ["pointer"], "stdcall");
address(0x4862cc).writePointer(setActiveWindow);

const destroyWindow = new NativeCallback(window => {
  if (current === null) return originalDestroyWindow(window);
  eventParts.push("destroy-window:window=" + hex32(u32(window)) + ";");
  return 1;
}, "int", ["pointer"], "stdcall");
address(0x486254).writePointer(destroyWindow);

const destroyImageList = new NativeCallback(imageList => {
  if (current === null) return originalDestroyImageList(imageList);
  eventParts.push("destroy-image-list:image-list=" + hex32(u32(imageList)) + ";");
  return 1;
}, "int", ["pointer"], "stdcall");
address(0x486008).writePointer(destroyImageList);

const drawState = new NativeCallback((object, dc, window) => {
  eventParts.push("draw=0040e340:object=" + hex32(normalizeObject(object)) +
      ":dc=" + hex32(u32(dc)) + ":window=" + hex32(u32(window)) + ";");
  return current.calleeResult >>> 0;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");
Interceptor.replace(
    address(0x40e340), makeThiscallReplacement(drawState, 2));

const paintItem = new NativeCallback((object, dc, window) => {
  eventParts.push("paint=004663f9:object=" + hex32(normalizeObject(object)) +
      ":dc=" + hex32(u32(dc)) + ":window=" + hex32(u32(window)) + ";");
  return current.calleeResult >>> 0;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");
Interceptor.replace(
    address(0x4663f9), makeThiscallReplacement(paintItem, 2));

const indexedByte = new NativeCallback((object, index) => {
  eventParts.push("table:object=" + hex32(u32(object)) +
      ":index=" + hex32(u32(index)) + ";");
  return current.calleeResult & 0xff;
}, "uint", ["pointer", "uint"], "mscdecl");
Interceptor.replace(
    address(0x443070), makeThiscallReplacement(indexedByte, 1));

const lookupValue = new NativeCallback((head, key, output) => {
  eventParts.push("lookup:object=" + hex32(u32(head)) +
      ":key=" + hex32(u32(key)) + ";");
  const found = current.argument1 !== 0;
  if (found) output.writeU32(current.calleeResult >>> 0);
  return found ? 1 : 0;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");
Interceptor.replace(
    address(0x462650), makeThiscallReplacement(lookupValue, 2));

const destroyChain = new NativeCallback(object => {
  eventParts.push("destroy-chain:object=" +
      hex32(normalizeObject(object)) + ";");
}, "void", ["pointer"], "mscdecl");
Interceptor.replace(
    address(0x46e9db), makeThiscallReplacement(destroyChain, 0));

const resetActionPanel = new NativeCallback(object => {
  eventParts.push("reset-action-panel:object=" +
      hex32(normalizeObject(object)) + ";");
}, "void", ["pointer"], "mscdecl");
Interceptor.replace(
    address(0x464fef), makeThiscallReplacement(resetActionPanel, 0));

keepAlive.push(showWindow, setParent, getParent, setActiveWindow,
    destroyWindow, destroyImageList, drawState, paintItem, indexedByte,
    lookupValue, destroyChain, resetActionPanel);

const operations = new Map();
operations.set(0x46eacc, makeThiscallInvoker(
    address(0x46eacc), "uint", ["pointer", "pointer", "pointer"]));
operations.set(0x46cd5e, makeThiscallInvoker(
    address(0x46cd5e), "uint", ["pointer", "uint", "uint"]));
operations.set(0x46d1d5, new NativeFunction(address(0x46d1d5), "uint",
    ["uint"], "mscdecl"));
operations.set(0x46d96f, makeThiscallInvoker(
    address(0x46d96f), "void", ["pointer"]));
operations.set(0x46d3f9, makeThiscallInvoker(
    address(0x46d3f9), "void", ["pointer"]));
operations.set(0x46cbc9, makeThiscallInvoker(
    address(0x46cbc9), "void", ["pointer"]));
keepAlive.push(...operations.values());
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  eventParts = [];
  objectBase = null;
  address(0x4b601c).writePointer(pointer(vector.memoryValue));
  address(0x4b6a68).writePointer(pointer(vector.argument2));
  address(0x4b68e8).writePointer(pointer(vector.memoryValue));
  address(0x4b68d0).writePointer(pointer(vector.memoryValue));
  address(0x4b68d4).writeS32(vector.argument0 | 0);

  const object = Memory.alloc(0x80);
  object.writeByteArray(new Array(0x80).fill(vector.memoryValue & 0xff));
  objectBase = object;
  let result = 0;
  let extra = "";
  const operation = vector.operation >>> 0;
  try {
    if (operation === 0x46eacc) {
      result = operations.get(operation)(
          object, pointer(vector.argument0), pointer(vector.argument1)) >>> 0;
    } else if (operation === 0x46cd5e) {
      result = operations.get(operation)(ptr(0), vector.argument0,
          vector.argument1) >>> 0;
    } else if (operation === 0x46d1d5) {
      result = operations.get(operation)(vector.argument0) >>> 0;
    } else if (operation === 0x46d96f) {
      operations.get(operation)(object);
    } else if (operation === 0x46d3f9) {
      object.add(4).writeU32(vector.argument0);
      object.add(0x28).writeU32(vector.memoryValue);
      operations.get(operation)(object);
      extra = " field28=" + hex32(object.add(0x28).readU32());
    } else if (operation === 0x46cbc9) {
      operations.get(operation)(object);
      extra = " count=" + hex32(address(0x4b68d4).readS32() >>> 0);
    }
  } catch (error) {
    throw new Error("case=" + vector.name + " events=" + eventParts.join("") +
        " error=" + String(error));
  }
  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + eventParts.join("");
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  rows = []
  with path.open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "argument0": int(row["argument0"], 16),
          "argument1": int(row["argument1"], 16),
          "argument2": int(row["argument2"], 16),
          "calleeResult": int(row["callee_result"], 16),
          "memoryValue": int(row["memory_value"], 16),
      })
  if not rows:
    raise ValueError("differential vector file is empty")
  return rows


def load_reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, cwd):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("description", "native worker failed"))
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

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(30):
      raise RuntimeError("list-control worker produced no snapshot")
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
        "suite": "list-control-runtime",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": [
            "0x0046CBC9", "0x0046CD5E", "0x0046D1D5",
            "0x0046D3F9", "0x0046D96F", "0x0046EACC",
        ],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} list-control snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
