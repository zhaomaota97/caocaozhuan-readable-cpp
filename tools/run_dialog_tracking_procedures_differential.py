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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_tracking_procedures.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let allocationObject = null;
let receiverObject = null;
let holderObject = null;
let nativeMessageArguments = {message: 0, wparam: 0, lparam: 0};
let snapshotStage = "start";

Process.setExceptionHandler(exception => {
  const context = exception.context;
  send({stage: "native-exception:eip=" + hex32(context.pc) +
      ":esp=" + hex32(context.sp) + ":" + exception.description});
  return false;
});

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function pointer(value) { return ptr(value >>> 0); }
function event(text) { events += text + ";"; }

function normalizePointer(value, base, desired) {
  if (base !== null && u32(value) === u32(base)) return u32(desired);
  return u32(value);
}

function normalizeObject(value) {
  return normalizePointer(value, receiverObject, current.receiver);
}

function normalizeHolder(value) {
  return normalizePointer(value, holderObject, current.lparam);
}

function normalizeArgument(value) {
  return holderObject !== null && u32(value) === u32(holderObject)
      ? u32(current.lparam) : u32(value);
}

function normalizeTracker(value) {
  return allocationObject !== null && u32(value) === u32(allocationObject)
      ? u32(current.allocation) : u32(value);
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

muteNativeAudioImports();
send({stage: "audio-muted"});

const allocate = new NativeCallback(size => {
  event("allocate:size=" + hex32(size));
  return allocationObject === null ? ptr(0) : allocationObject;
}, "pointer", ["uint"], "mscdecl");
Interceptor.replace(address(0x480fe0), allocate);
send({stage: "allocator"});

const initializeCallback = new NativeCallback(object => {
  event("initialize:allocation=" + hex32(normalizeTracker(object)));
  return object;
}, "pointer", ["pointer"], "mscdecl");
Interceptor.replace(
    address(0x40b8c0), makeThiscallCallbackWrapper(initializeCallback, 0));
send({stage: "initializer"});

const registerCallback = new NativeCallback((map, window, holder) => {
  event("register:map=" + hex32(normalizeTracker(map)) +
        ":window=" + hex32(window) + ":holder=" + hex32(normalizeHolder(holder)));
  return 1;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");
Interceptor.replace(
    address(0x46254d), makeThiscallCallbackWrapper(registerCallback, 2));
send({stage: "register"});

const lookupCallback = new NativeCallback((map, key, output) => {
  event("lookup:map=" + hex32(normalizeTracker(map)) +
        ":window=" + hex32(key) + ":result=" + hex32(current.lookup_result));
  if (current.lookup_result === 0) return 0;
  output.writePointer(receiverObject);
  send({stage: "lookup-debug:" + current.name + ":output=" +
      hex32(output) + ":receiver=" + hex32(receiverObject) +
      ":vtable=" + hex32(receiverObject.readPointer())});
  return 1;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");
Interceptor.replace(
    address(0x462650), makeThiscallCallbackWrapper(lookupCallback, 2));
send({stage: "lookup"});

const reparentCallback = new NativeCallback(parent => {
  event("reparent:parent=" + hex32(parent));
}, "void", ["pointer"], "mscdecl");
Interceptor.replace(address(0x47252b), reparentCallback);
send({stage: "reparent"});

const repaintCallback = new NativeCallback((window, wparam) => {
  event("repaint:window=" + hex32(window) + ":wparam=" + hex32(wparam));
}, "void", ["pointer", "uint"], "mscdecl");
Interceptor.replace(address(0x47257e), repaintCallback);
send({stage: "repaint"});

const boldCallback = new NativeCallback((object, command) => {
  event("char-bold:object=" + hex32(object) + ":command=" + hex32(command));
}, "void", ["pointer", "uint"], "mscdecl");
Interceptor.replace(
    address(0x4746ad), makeThiscallCallbackWrapper(boldCallback, 1));
send({stage: "bold"});

const vtableRecords = {};

function appendAbsolute(code, raw) {
  raw = u32(raw);
  code.push(raw & 0xff, (raw >>> 8) & 0xff,
      (raw >>> 16) & 0xff, (raw >>> 24) & 0xff);
}

function allocateRecord() {
  const record = Memory.alloc(0x20);
  record.writeByteArray(new Array(0x20).fill(0));
  keepAlive.push(record);
  return record;
}

function makeNoArgsStub(offset) {
  const record = allocateRecord();
  vtableRecords[offset] = record;
  const code = [0xb8];
  appendAbsolute(code, record);
  code.push(0xc7, 0x00, 1, 0, 0, 0, 0x89, 0x48, 0x04);
  code.push(0xb8, 1, 0, 0, 0, 0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

function makeTwoArgsStub(offset) {
  const record = allocateRecord();
  vtableRecords[offset] = record;
  const code = [0xb8];
  appendAbsolute(code, record);
  code.push(0xc7, 0x00, 1, 0, 0, 0, 0x89, 0x48, 0x04);
  code.push(0x8b, 0x54, 0x24, 0x04, 0x89, 0x50, 0x08);
  code.push(0x8b, 0x54, 0x24, 0x08, 0x89, 0x50, 0x0c);
  code.push(0xb8, 1, 0, 0, 0, 0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

const threeArgsRecord = allocateRecord();
const threeArgsReturnBox = Memory.alloc(4);
threeArgsReturnBox.writeU32(0);
const threeArgsStub = (() => {
  const code = [0xb8];
  appendAbsolute(code, threeArgsRecord);
  code.push(0xc7, 0x00, 1, 0, 0, 0, 0x89, 0x48, 0x04);
  code.push(0x8b, 0x54, 0x24, 0x04, 0x89, 0x50, 0x08);
  code.push(0x8b, 0x54, 0x24, 0x08, 0x89, 0x50, 0x0c);
  code.push(0x8b, 0x54, 0x24, 0x0c, 0x89, 0x50, 0x10);
  code.push(0x8b, 0x15);
  appendAbsolute(code, threeArgsReturnBox);
  code.push(0x89, 0xd0, 0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
})();

const tableSlots = {
  0x00: threeArgsStub,
  0x08: makeNoArgsStub(0x08),
  0x0c: makeNoArgsStub(0x0c),
  0x10: makeNoArgsStub(0x10),
  0x14: makeNoArgsStub(0x14),
  0x18: makeTwoArgsStub(0x18),
  0x1c: makeTwoArgsStub(0x1c),
  0x20: makeTwoArgsStub(0x20),
};

const dialogWindow = new NativeFunction(
    address(0x46d0f8), "uint",
    ["pointer", "uint", "uint", "pointer"], "stdcall");
const dialogMessage = makeThiscallInvoker(
    address(0x46d22e), "uint", ["pointer", "uint", "uint", "uint"]);
Interceptor.attach(address(0x46d22e), {
  onEnter() {
    const stack = this.context.esp;
    nativeMessageArguments = {
      message: stack.add(4).readU32(),
      wparam: stack.add(8).readU32(),
      lparam: stack.add(12).readU32(),
    };
  }
});
keepAlive.push(allocate, initializeCallback, registerCallback, lookupCallback,
    reparentCallback, repaintCallback, boldCallback, dialogWindow, dialogMessage);
Interceptor.flush();
send({stage: "ready"});
threeArgsReturnBox.writeU32(0x12345678);
const smokeObject = Memory.alloc(4);
const smokeThreeArgs = new NativeFunction(
    threeArgsStub, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
send({stage: "smoke:" + hex32(smokeThreeArgs(
    smokeObject, 0x200, 0x11111111, 0x22222222))});
keepAlive.push(smokeThreeArgs);
const smokeCallback = new NativeCallback(
    (object, message, wparam, lparam) => 0x87654321,
    "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
const smokeCallbackFunction = new NativeFunction(
    smokeCallback, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
send({stage: "smoke-callback:" + hex32(smokeCallbackFunction(
    smokeObject, 0x200, 0x33333333, 0x44444444))});
keepAlive.push(smokeCallback, smokeCallbackFunction);
send({stage: "snapshot-map"});

function makeObjectAndTable() {
  const object = Memory.alloc(0x40);
  keepAlive.push(object);
  object.writeByteArray(new Array(0x40).fill(0));
  const table = Memory.alloc(0x28);
  keepAlive.push(table);
  table.writeByteArray(new Array(0x28).fill(0));
  for (const [offset, stub] of Object.entries(tableSlots))
    table.add(Number(offset)).writePointer(stub);
  object.writePointer(table);
  object.add(4).writeU32(current.window);
  object.add(8).writeU32(current.receiver_plus8);
  send({stage: "table:" + current.name + ":000=" +
      hex32(table.add(0).readPointer()) + ":014=" +
      hex32(table.add(0x14).readPointer())});
  const firstStub = table.add(0).readPointer();
  send({stage: "stubcode:" + current.name + ":" +
      Array.from(new Uint8Array(firstStub.readByteArray(64))).map(
          value => value.toString(16).padStart(2, "0")).join("")});
  receiverObject = object;
  return object;
}

function appendNoArgsRecord(offset) {
  const record = vtableRecords[offset];
  if (record === undefined || record.readU32() === 0) return;
  event("vtable-noargs:object=" +
      hex32(normalizeObject(pointer(record.add(4).readU32()))) +
      ":offset=" + hex32(offset));
}

function appendTwoArgsRecord(offset) {
  const record = vtableRecords[offset];
  if (record === undefined || record.readU32() === 0) return;
  event("vtable-two:object=" +
      hex32(normalizeObject(pointer(record.add(4).readU32()))) +
      ":offset=" + hex32(offset) +
      ":first=" + hex32(nativeMessageArguments.wparam) +
      ":second=" + hex32(normalizeArgument(
          pointer(nativeMessageArguments.lparam))));
}

function appendThreeArgsRecord() {
  if (threeArgsRecord.readU32() === 0) return;
  event("vtable-three:object=" +
      hex32(normalizeObject(pointer(threeArgsRecord.add(4).readU32()))) +
      ":message=" + hex32(nativeMessageArguments.message) +
      ":wparam=" + hex32(nativeMessageArguments.wparam) +
      ":lparam=" + hex32(normalizeArgument(
          pointer(nativeMessageArguments.lparam))));
}

function appendVtableEvents(vector) {
  const message = vector.message;
  if (message <= 0x110) {
    if (message === 0x110) {
      appendNoArgsRecord(0x08);
      appendNoArgsRecord(0x0c);
    } else if (message === 2) {
      appendNoArgsRecord(0x14);
    } else {
      appendThreeArgsRecord();
    }
    return;
  }
  if (message <= 0x135) {
    if (message === 0x135) {
      appendTwoArgsRecord(0x20);
    } else if (message === 0x111) {
      if ((vector.wparam & 0xffff) === 2) {
        appendNoArgsRecord(0x10);
      } else {
        appendThreeArgsRecord();
      }
    } else {
      appendThreeArgsRecord();
    }
    return;
  }
  if (message <= 0x30f) {
    if (message === 0x136) appendTwoArgsRecord(0x18);
    else if (message === 0x138) appendTwoArgsRecord(0x1c);
    else appendThreeArgsRecord();
    return;
  }
  if (message !== 0x311) appendThreeArgsRecord();
}

function snapshot(vector) {
  current = vector;
  events = "";
  snapshotStage = "reset";
  send({stage: "case-reset:" + vector.name});
  allocationObject = null;
  receiverObject = null;
  holderObject = Memory.alloc(0x20);
  holderObject.writeByteArray(new Array(0x20).fill(0));
  threeArgsRecord.writeU32(0);
  for (const record of Object.values(vtableRecords)) record.writeU32(0);
  snapshotStage = "tracker";
  send({stage: "case-tracker:" + vector.name});
  address(0x4b68e8).writePointer(pointer(vector.tracker));
  snapshotStage = "object";
  send({stage: "case-object:" + vector.name});
  const object = makeObjectAndTable();
  threeArgsReturnBox.writeU32(vector.vtable_result);

  let result = 0;
  try {
    snapshotStage = "operation";
    send({stage: "case-operation:" + vector.name});
    if (vector.operation === 0x46d0f8) {
      if (vector.tracker === 0 && vector.allocation !== 0) {
        allocationObject = Memory.alloc(4);
        allocationObject.writeU32(0);
      }
      result = dialogWindow(
          pointer(vector.window), vector.message, vector.wparam,
          holderObject) >>> 0;
    } else if (vector.operation === 0x46d22e) {
      result = dialogMessage(
          object, vector.message, vector.wparam, vector.lparam) >>> 0;
    }
    send({stage: "case-returned:" + vector.name});
    appendVtableEvents(vector);
  } catch (error) {
    throw new Error("case=" + vector.name + " events=" + events +
        " error=" + String(error));
  }

  snapshotStage = "result";
  const finalTracker = normalizeTracker(address(0x4b68e8).readPointer());
  const holder = holderObject.add(4).readU32();
  return "name=" + vector.name + " result=" + hex32(result) +
      " tracker=" + hex32(finalTracker) + " holder=" + hex32(holder) +
      " events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: "stage=" + snapshotStage + " " +
      String(error && error.stack || error)});
}
"""


def load_vectors(path):
  rows = []
  with path.open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["name"],
          "operation": int(row["operation"], 16),
          "tracker": int(row["tracker"], 16),
          "window": int(row["window"], 16),
          "message": int(row["message"], 16),
          "wparam": int(row["wparam"], 16),
          "lparam": int(row["lparam"], 16),
          "allocation": int(row["allocation"], 16),
          "lookup_result": int(row["lookup_result"], 16),
          "receiver": int(row["receiver"], 16),
          "receiver_plus8": int(row["receiver_plus8"], 16),
          "vtable_result": int(row["vtable_result"], 16),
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
  stage = ["start"]

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(stage[0] + ": " +
                    message.get("description", "native worker failed"))
      finished.set()
      return
    if message.get("type") != "send":
      return
    payload = message.get("payload", {})
    if "stage" in payload:
      stage[0] = payload["stage"]
      print("stage:", payload["stage"])
      return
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
      raise RuntimeError("dialog tracking procedure worker produced no snapshot")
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
        "suite": "dialog-tracking-procedures",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0046D0F8", "0x0046D22E"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} dialog tracking procedure snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
