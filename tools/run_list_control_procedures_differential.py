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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "list_control_procedures.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let objectBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function pointer(value) { return ptr(value >>> 0); }
function event(text) { events += text + ";"; }

function normalizeObject(object) {
  const raw = u32(object);
  if (objectBase === null) return raw;
  const base = u32(objectBase);
  return raw >= base ? (u32(current.global) + (raw - base)) >>> 0 : raw;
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

function makeProgramCounterFormatInvoker(target) {
  const code = [
    0x55, 0x89, 0xe5,
    0xff, 0x75, 0x14,
    0xff, 0x75, 0x10,
    0xff, 0x75, 0x0c,
    0x8b, 0x4d, 0x08,
    0x8b, 0x45, 0x18,
    0xba, 0, 0, 0, 0,
    0xff, 0xd2, 0xc9, 0xc3,
  ];
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(19).writeU32(u32(target));
  keepAlive.push(stub);
  return new NativeFunction(
      stub, "uint", ["pointer", "pointer", "uint", "uint", "uint"],
      "mscdecl");
}

function makeQueryStub(state) {
  const stateAddress = u32(state);
  const code = [
    0xFF, 0x05,
    stateAddress & 0xff, (stateAddress >>> 8) & 0xff,
    (stateAddress >>> 16) & 0xff, (stateAddress >>> 24) & 0xff,
    0x89, 0x0D,
    (stateAddress + 4) & 0xff, (stateAddress + 4 >>> 8) & 0xff,
    (stateAddress + 4 >>> 16) & 0xff, (stateAddress + 4 >>> 24) & 0xff,
    0x8B, 0x44, 0x24, 0x04,
    0xA3,
    (stateAddress + 8) & 0xff, (stateAddress + 8 >>> 8) & 0xff,
    (stateAddress + 8 >>> 16) & 0xff, (stateAddress + 8 >>> 24) & 0xff,
    0x8B, 0x44, 0x24, 0x08,
    0xA3,
    (stateAddress + 12) & 0xff, (stateAddress + 12 >>> 8) & 0xff,
    (stateAddress + 12 >>> 16) & 0xff, (stateAddress + 12 >>> 24) & 0xff,
    0xA1,
    (stateAddress + 16) & 0xff, (stateAddress + 16 >>> 8) & 0xff,
    (stateAddress + 16 >>> 16) & 0xff, (stateAddress + 16 >>> 24) & 0xff,
    0xC2, 0x08, 0x00,
  ];
  const stub = Memory.alloc(Process.pageSize);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const tableByte = new NativeCallback((object, index) => {
  event("table-byte:object=" + hex32(u32(object)) +
        ":index=" + hex32(u32(index) & 0xff));
  return current.value0 >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
Interceptor.replace(
    address(0x443070), makeThiscallCallbackWrapper(tableByte, 1));

const tableValue = new NativeCallback((object, index) => {
  event("table-value:object=" + hex32(u32(object)) +
        ":index=" + hex32(u32(index) & 0xff));
  return current.value1 >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
Interceptor.replace(
    address(0x443090), makeThiscallCallbackWrapper(tableValue, 1));

const formatText = new NativeCallback((output, format, value) => {
  const formatAddress = u32(format);
  if (formatAddress === 0x0048e778) {
    event("format-number:output=" + hex32(u32(output)) +
          ":format=" + hex32(formatAddress) +
          ":value=" + hex32(u32(value)));
  } else {
    event("format-literal:output=" + hex32(u32(output)) +
          ":format=" + hex32(formatAddress));
  }
  return 0;
}, "int", ["pointer", "pointer", "uint"], "stdcall");
address(0x4862c0).writePointer(formatText);

function makeStoreCallback(functionName) {
  return new NativeCallback((object, stored) => {
    event("bind=" + functionName + ":object=" + hex32(u32(object)) +
          ":value=" + hex32(u32(stored)));
  }, "void", ["pointer", "uint"], "mscdecl");
}
const store45 = makeStoreCallback("45f650");
const store472 = makeStoreCallback("472a30");
Interceptor.replace(address(0x45f650), makeThiscallCallbackWrapper(store45, 1));
Interceptor.replace(address(0x472a30), makeThiscallCallbackWrapper(store472, 1));

function makeDispatchCallback(functionAddress) {
  return new NativeCallback((object, window, message, wparam, lparam) => {
    event("dispatch=" + hex32(functionAddress) +
          ":object=" + hex32(u32(object)) +
          ":window=" + hex32(u32(window)) +
          ":message=" + hex32(u32(message)) +
          ":wparam=" + hex32(u32(wparam)) +
          ":lparam=" + hex32(u32(lparam)));
    return current.result1 >>> 0;
  }, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
}
const dispatch46aa02 = makeDispatchCallback(0x0046aa02);
const dispatch46b7ce = makeDispatchCallback(0x0046b7ce);
const dispatch46c065 = makeDispatchCallback(0x0046c065);
const dispatch4680e7 = makeDispatchCallback(0x004680e7);
Interceptor.replace(
    address(0x46aa02), makeThiscallCallbackWrapper(dispatch46aa02, 4));
Interceptor.replace(
    address(0x46b7ce), makeThiscallCallbackWrapper(dispatch46b7ce, 4));
Interceptor.replace(
    address(0x46c065), makeThiscallCallbackWrapper(dispatch46c065, 4));
Interceptor.replace(
    address(0x4680e7), makeThiscallCallbackWrapper(dispatch4680e7, 4));

keepAlive.push(tableByte, tableValue, formatText, store45, store472,
    dispatch46aa02, dispatch46b7ce, dispatch46c065, dispatch4680e7);

const tableOperation = makeThiscallInvoker(
    address(0x46cc12), "uint", ["pointer", "uint", "uint"]);
const formatOperation = makeProgramCounterFormatInvoker(address(0x46cd90));
const windowOperations = new Map([
  [0x46ce1c, new NativeFunction(address(0x46ce1c), "uint",
      ["pointer", "uint", "uint", "uint"], "stdcall")],
  [0x46cea9, new NativeFunction(address(0x46cea9), "uint",
      ["pointer", "uint", "uint", "uint"], "stdcall")],
  [0x46cf36, new NativeFunction(address(0x46cf36), "uint",
      ["pointer", "uint", "uint", "uint"], "stdcall")],
  [0x46d00b, new NativeFunction(address(0x46d00b), "uint",
      ["pointer", "uint", "uint", "uint"], "stdcall")],
]);
keepAlive.push(tableOperation, formatOperation, ...windowOperations.values());
Interceptor.flush();

function receiverForAddress(raw) {
  if (raw === 0x4b68d8) return address(0x4b68d8).readPointer();
  if (raw === 0x4b68dc) return address(0x4b68dc).readPointer();
  if (raw === 0x4b68e0) return address(0x4b68e0).readPointer();
  if (raw === 0x4b68e4) return address(0x4b68e4).readPointer();
  return ptr(0);
}

function receiverAddress(operation) {
  if (operation === 0x46ce1c) return 0x4b68d8;
  if (operation === 0x46cea9) return 0x4b68dc;
  if (operation === 0x46cf36) return 0x4b68e0;
  if (operation === 0x46d00b) return 0x4b68e4;
  return 0;
}

function snapshot(vector) {
  current = vector;
  events = "";
  objectBase = null;
  address(0x4b68d8).writePointer(pointer(vector.global));
  address(0x4b68dc).writePointer(pointer(vector.global));
  address(0x4b68e0).writePointer(pointer(vector.global));
  address(0x4b68e4).writePointer(pointer(vector.global));

  const object = Memory.alloc(0x100);
  object.writeByteArray(new Array(0x100).fill(0));
  objectBase = object;
  const table = Memory.alloc(0x58);
  table.writeByteArray(new Array(0x58).fill(0));
  const queryState = Memory.alloc(32);
  queryState.writeByteArray(new Array(32).fill(0));
  queryState.add(16).writeS32(vector.result0 | 0);
  object.writePointer(table);
  table.add(0x54).writePointer(makeQueryStub(queryState));

  let result = 0;
  const operation = vector.operation >>> 0;
  try {
    if (operation === 0x46cc12) {
      result = tableOperation(
          ptr(0), vector.hwnd, vector.message) >>> 0;
    } else if (operation === 0x46cd90) {
      result = formatOperation(
          object, pointer(vector.hwnd), vector.message,
          vector.wparam, vector.value0) >>> 0;
      const rawObject = pointer(queryState.add(4).readU32());
      const normalized = normalizeObject(rawObject);
      const firstResidual =
          (normalized & 0xffffff00) |
          (queryState.add(8).readU32() & 0xff);
      events = "query:object=" +
          hex32(normalized) +
          ":first=" + hex32(firstResidual) +
          ":second=" + hex32(queryState.add(12).readU32()) + ";" + events;
    } else {
      result = windowOperations.get(operation)(
          pointer(vector.hwnd), vector.message, vector.wparam,
          vector.lparam) >>> 0;
    }
  } catch (error) {
    throw new Error("case=" + vector.name + " events=" + events +
        " error=" + String(error));
  }
  const receiverAddressValue = receiverAddress(operation);
  const finalGlobal = receiverAddressValue === 0 ? 0 :
      u32(receiverForAddress(receiverAddressValue));
  return "name=" + vector.name + " result=" + hex32(result) +
      " global=" + hex32(finalGlobal) + " events=" + events;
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
          "global": int(row["global"], 16),
          "hwnd": int(row["hwnd"], 16),
          "message": int(row["message"], 16),
          "wparam": int(row["wparam"], 16),
          "lparam": int(row["lparam"], 16),
          "value0": int(row["value0"], 16),
          "value1": int(row["value1"], 16),
          "result0": int(row["result0"], 16),
          "result1": int(row["result1"], 16),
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
      raise RuntimeError("list-control procedure worker produced no snapshot")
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
        "suite": "list-control-procedures",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": [
            "0x0046CC12", "0x0046CD90", "0x0046CE1C",
            "0x0046CEA9", "0x0046CF36", "0x0046D00B",
        ],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} list-control procedure snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
