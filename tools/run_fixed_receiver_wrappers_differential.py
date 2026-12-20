#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "fixed_receiver_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x004109BF, 0x004109E0,
    0x00449A9F, 0x00449C9F,
    0x0045E66A, 0x0045E68B,
    0x00474380, 0x004743BF,
    0x00479155, 0x0042B7B7,
    0x0042B5CD, 0x0042B57D, 0x0042B540, 0x0042B5F0,
    0x0042B7C6,
)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function appendMethod(method, object) {
  events += "method=" + method + ":object=" + hex32(u32(object)) + ";";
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const fixedTargets = [
  [0x418a30, "00418a30"],
  [0x418a10, "00418a10"],
  [0x44f8a0, "0044f8a0"],
  [0x44a2fc, "0044a2fc"],
  [0x45f6b0, "0045f6b0"],
  [0x45f720, "0045f720"],
  [0x4743ce, "004743ce"],
  [0x47463f, "0047463f"],
  [0x40e1f0, "0040e1f0"],
];
const fixedCallbacks = fixedTargets.map(([target, method]) => {
  const callback = new NativeCallback((object, unused) => {
    appendMethod(method, object);
    return current.calleeResult;
  }, "uint", ["pointer", "pointer"], "fastcall");
  Interceptor.replace(address(target), callback);
  keepAlive.push(callback);
  return callback;
});

const valueEntry = new NativeCallback(value => {
  events += "call=0042b5f0:argument=" + hex32(u32(value)) + ";";
  return current.calleeResult;
}, "uint", ["pointer"], "mscdecl");
const valueReplacement = makeCdeclReplacement(valueEntry, 1);
Interceptor.replace(address(0x42b5f0), valueReplacement);
keepAlive.push(valueEntry, valueReplacement);

const releaseEntry = new NativeCallback((object, unused) => {
  appendMethod("0047f9b6", object);
  return current.calleeResult;
}, "uint", ["pointer", "pointer"], "fastcall");
Interceptor.replace(address(0x47f9b6), releaseEntry);

const messageEntry = new NativeCallback((format, value) => {
  events += "call=00474bd7:format=" + hex32(u32(format)) +
      ":argument=" + hex32(u32(value)) + ";";
  return current.calleeResult;
}, "uint", ["pointer", "pointer"], "mscdecl");
const messageReplacement = makeCdeclReplacement(messageEntry, 2);
Interceptor.replace(address(0x474bd7), messageReplacement);

const finishEntry = new NativeCallback(() => {
  events += "call=0041e68f;";
  return current.calleeResult;
}, "uint", [], "mscdecl");
const finishReplacement = makeCdeclReplacement(finishEntry, 0);
Interceptor.replace(address(0x41e68f), finishReplacement);

const releaseSurfacesEntry = new NativeCallback(() => {
  events += "call=0047d107;";
  return current.calleeResult;
}, "uint", [], "mscdecl");
const releaseSurfacesReplacement = makeCdeclReplacement(releaseSurfacesEntry, 0);
Interceptor.replace(address(0x47d107), releaseSurfacesReplacement);

const finalizeEntry = new NativeCallback((object, unused, first, second) => {
  events += "method=00480538:object=" + hex32(u32(object)) +
      ":first=" + hex32(u32(first)) + ":second=" + hex32(u32(second)) + ";";
  return current.calleeResult;
}, "uint", ["pointer", "pointer", "pointer", "pointer"], "fastcall");
Interceptor.replace(address(0x480538), finalizeEntry);

const exitEntry = new NativeCallback(value => {
  events += "call=0047f304:argument=" + hex32(u32(value)) + ";";
  return current.calleeResult;
}, "uint", ["pointer"], "mscdecl");
const exitReplacement = makeCdeclReplacement(exitEntry, 1);
Interceptor.replace(address(0x47f304), exitReplacement);

function appendMethodValue(method, object, value) {
  events += "method=" + method + ":object=" + hex32(u32(object)) +
      ":value=" + hex32(u32(value)) + ";";
}

const shutdownMethodValueCallbacks = [
  [0x475e67, "00475e67"],
  [0x476176, "00476176"],
].map(([target, method]) => {
  const callback = new NativeCallback((object, unused, value) => {
    appendMethodValue(method, object, value);
    return current.calleeResult;
  }, "uint", ["pointer", "pointer", "pointer"], "fastcall");
  Interceptor.replace(address(target), callback);
  return callback;
});

const shutdownMethodCallbacks = [
  [0x41a0c0, "0041a0c0"],
  [0x419fe2, "00419fe2"],
  [0x474619, "00474619"],
  [0x47443f, "0047443f"],
  [0x474652, "00474652"],
].map(([target, method]) => {
  const callback = new NativeCallback((object, unused) => {
    appendMethod(method, object);
    return current.calleeResult;
  }, "uint", ["pointer", "pointer"], "fastcall");
  Interceptor.replace(address(target), callback);
  return callback;
});

function makeNamedNoArgReplacement(event, result) {
  const callback = new NativeCallback(() => {
    events += event;
    return result ? current.calleeResult : 0;
  }, "uint", [], "mscdecl");
  const replacement = makeCdeclReplacement(callback, 0);
  keepAlive.push(callback, replacement);
  return replacement;
}

const shutdownNoArgReplacements = [
  [0x476870, "call=00476870;", false],
  [0x476882, "call=00476882;", false],
  [0x42c600, "call=0042c600;", false],
  [0x41e5c2, "call=0041e5c2;", false],
  [0x40b922, "call=0040b922;", true],
  [0x4764b8, "call=004764b8;", false],
  [0x47b4f7, "call=0047b4f7;", false],
  [0x4607ff, "call=004607ff;", false],
  [0x42b6b2, "call=0042b6b2;", false],
].map(([target, event, result]) => {
  const replacement = makeNamedNoArgReplacement(event, result);
  Interceptor.replace(address(target), replacement);
  return replacement;
});

function makeNamedValueReplacement(event, result) {
  const callback = new NativeCallback(value => {
    events += event + hex32(u32(value)) + ";";
    return result ? current.calleeResult : 0;
  }, "uint", ["pointer"], "mscdecl");
  const replacement = makeCdeclReplacement(callback, 1);
  keepAlive.push(callback, replacement);
  return replacement;
}

const updateMenuReplacement = makeNamedValueReplacement(
    "call=004759bc:argument=", false);
Interceptor.replace(address(0x4759bc), updateMenuReplacement);
const closeVideoReplacement = makeNamedValueReplacement(
    "call=0041f80d:window=", false);
Interceptor.replace(address(0x41f80d), closeVideoReplacement);
const exitGameReplacement = makeNamedValueReplacement(
    "call=00481630:argument=", true);
Interceptor.replace(address(0x481630), exitGameReplacement);
const initializeSceneEntry = new NativeCallback(value => {
  events += "call=00431290:argument=" + hex32(u32(value) & 0xff) + ";";
  return current.calleeResult;
}, "uint", ["pointer"], "mscdecl");
const initializeSceneReplacement = makeCdeclReplacement(
    initializeSceneEntry, 1);
Interceptor.replace(address(0x431290), initializeSceneReplacement);

const configureMciEntry = new NativeCallback(
    (first, second, third, fourth, fifth) => {
      events += "call=0041f862:first=" + hex32(u32(first)) +
          ":second=" + hex32(u32(second)) +
          ":third=" + hex32(u32(third)) +
          ":fourth=" + hex32(u32(fourth)) +
          ":fifth=" + hex32(u32(fifth)) + ";";
      return current.calleeResult;
    }, "uint",
    ["pointer", "pointer", "pointer", "pointer", "pointer"], "mscdecl");
const configureMciReplacement = makeCdeclReplacement(configureMciEntry, 5);
Interceptor.replace(address(0x41f862), configureMciReplacement);

const killTimerEntry = new NativeCallback((window, timerId) => {
  events += "call=kill-timer:window=" + hex32(u32(window)) +
      ":id=" + hex32(u32(timerId)) + ";";
  return current.calleeResult;
}, "int", ["pointer", "pointer"], "stdcall");
const destroyWindowEntry = new NativeCallback(window => {
  events += "call=destroy-window:window=" + hex32(u32(window)) + ";";
  return current.calleeResult;
}, "int", ["pointer"], "stdcall");
Memory.protect(address(0x486250), 4, "rw-");
address(0x486250).writePointer(killTimerEntry);
Memory.protect(address(0x486254), 4, "rw-");
address(0x486254).writePointer(destroyWindowEntry);

const functions = {};
for (const operation of [
  0x4109bf, 0x4109e0, 0x449a9f, 0x449c9f, 0x45e66a,
  0x45e68b, 0x474380, 0x4743bf, 0x479155, 0x42b7b7,
  0x42b5cd, 0x42b57d,
]) {
  functions[operation] = new NativeFunction(
      address(operation), "uint", [], "mscdecl");
}
functions[0x42b540] = new NativeFunction(
    address(0x42b540), "uint", ["uint"], "mscdecl");
functions[0x42b7c6] = new NativeFunction(
    address(0x42b7c6), "uint", ["uint"], "mscdecl");
keepAlive.push(...Object.values(functions), ...fixedCallbacks, releaseEntry,
              messageEntry, messageReplacement, finishEntry, finishReplacement,
              releaseSurfacesEntry, releaseSurfacesReplacement, finalizeEntry,
              exitEntry, exitReplacement, shutdownMethodValueCallbacks,
              shutdownMethodCallbacks, shutdownNoArgReplacements,
              updateMenuReplacement, closeVideoReplacement, exitGameReplacement,
              initializeSceneEntry, initializeSceneReplacement,
              configureMciEntry,
              configureMciReplacement, killTimerEntry, destroyWindowEntry);

let restoredRuntimeShutdown = false;
address(0x4b6a68).writeU32(0x60000000);
const directRuntimeArgument = Memory.alloc(4);
const directRuntimeStub = Memory.alloc(32);
const directRuntimeCode = [
  0xff, 0x35, 0, 0, 0, 0,
  0xe8, 0, 0, 0, 0,
  0x83, 0xc4, 0x04,
  0xc3,
];
Memory.patchCode(directRuntimeStub, directRuntimeCode.length,
                 cursor => cursor.writeByteArray(directRuntimeCode));
directRuntimeStub.add(2).writePointer(directRuntimeArgument);
directRuntimeStub.add(7).writeS32(
    address(0x42b5f0).sub(directRuntimeStub.add(11)).toInt32());
const callRuntimeShutdown = new NativeFunction(
    directRuntimeStub, "uint", [], "mscdecl");
keepAlive.push(directRuntimeArgument, directRuntimeStub, callRuntimeShutdown);

function snapshot(vector) {
  current = vector;
  events = "";
  if (vector.operation === 0x42b5f0 && !restoredRuntimeShutdown) {
    Interceptor.revert(address(0x42b5f0));
    restoredRuntimeShutdown = true;
  }
  if (vector.operation === 0x42b5f0)
    directRuntimeArgument.writeU32(vector.calleeResult);
  const result = (vector.operation === 0x42b540 ||
                  vector.operation === 0x42b7c6 ||
                  vector.operation === 0x42b5f0
      ? (vector.operation === 0x42b5f0
          ? callRuntimeShutdown()
          : functions[vector.operation](vector.calleeResult))
      : functions[vector.operation]()) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

send({rows: vectors.map(snapshot), done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise ValueError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "calleeResult": int(row["callee_result"], 16),
      })
  return vectors


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError("Frida is required for native differential tests") from error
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
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("fixed receiver worker produced no snapshot")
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
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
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
      "suite": "fixed-receiver-wrappers",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " fixed receiver wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
