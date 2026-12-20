#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "micro_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x00425C48, 0x00417966, 0x00417980, 0x0045BCD0,
    0x004758B0, 0x0046A693, 0x004745FE, 0x00482CC5,
    0x0045BCEA, 0x0047443F,
)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let eventParts = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function push(text) { eventParts.push(text); }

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

const method25fe0 = new NativeCallback(object => {
  push("method=00425fe0:object=" + hex32(u32(object)) + ";");
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x425fe0), method25fe0);

const method40fe1f = new NativeCallback((object, first, second) => {
  push("method=0040fe1f:object=" + hex32(u32(object)) +
      ":first=" + hex32(u32(first)) + ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x40fe1f), method40fe1f);

const method40ff90 = new NativeCallback((object, first, second) => {
  push("method=0040ff90:object=" + hex32(u32(object)) +
      ":first=" + hex32(u32(first)) + ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x40ff90), method40ff90);

const method45badb = new NativeCallback((object, value) => {
  push("method=0045badb;value=" + hex32(u32(value)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x45badb), method45badb);

const endDialogEntry = new NativeCallback((window, result) => {
  push("end-dialog:window=" + hex32(u32(window)) +
      ":result=" + hex32(u32(result)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "stdcall");
Interceptor.replace(address(0x4862d4).readPointer(), endDialogEntry);

const registerCapture = Memory.alloc(20);
const registerCode = [
  0x8b, 0x44, 0x24, 0x04, 0xa3, 0, 0, 0, 0,
  0x8b, 0x44, 0x24, 0x08, 0xa3, 0, 0, 0, 0,
  0x8b, 0x44, 0x24, 0x0c, 0xa3, 0, 0, 0, 0,
  0x8b, 0x44, 0x24, 0x10, 0xa3, 0, 0, 0, 0,
  0xa1, 0, 0, 0, 0, 0xc2, 0x10, 0x00,
];
const registerReplacement = Memory.alloc(registerCode.length);
Memory.patchCode(registerReplacement, registerCode.length, code => {
  code.writeByteArray(registerCode);
});
registerReplacement.add(5).writePointer(registerCapture);
registerReplacement.add(14).writePointer(registerCapture.add(4));
registerReplacement.add(23).writePointer(registerCapture.add(8));
registerReplacement.add(32).writePointer(registerCapture.add(12));
registerReplacement.add(37).writePointer(registerCapture.add(16));
Memory.patchCode(address(0x46a6a7), 5, code => {
  code.writeByteArray([0xe8, 0, 0, 0, 0]);
  code.add(1).writeS32(
      registerReplacement.sub(address(0x46a6ac)).toInt32());
});
keepAlive.push(registerCapture, registerReplacement);

const method4745b1 = new NativeCallback((object, first, second) => {
  push("method=004745b1:object=" + hex32(u32(object)) +
      ":first=" + hex32(u32(first)) + ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x4745b1), method4745b1);

const unwind480f32 = new NativeCallback((first, second) => {
  push("unwind:first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["uint", "uint"], "mscdecl");
const unwindReplacement = makeCdeclReplacement(unwind480f32, 2);
Interceptor.replace(address(0x480f32), unwindReplacement);

const method45bab4 = new NativeCallback((object, value) => {
  push("method=0045bab4:object=" + hex32(u32(object)) +
      ":value=" + hex32(u32(value)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x45bab4), method45bab4);

const method744d4 = new NativeCallback(object => {
  push("method=004744d4;");
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4744d4), method744d4);

const terminateEntry = new NativeCallback(() => {
  push("terminate-cd-audio;");
  return current.calleeResult;
}, "uint", [], "stdcall");
Interceptor.replace(address(0x4863ec).readPointer(), terminateEntry);

keepAlive.push(method25fe0, method40fe1f, method40ff90, method45badb,
    endDialogEntry, method4745b1,
    unwind480f32, unwindReplacement, method45bab4, method744d4,
    terminateEntry);
Interceptor.flush();

const functions = {};
for (const operation of [
  0x425c48, 0x417966, 0x417980, 0x45bcd0, 0x4758b0,
  0x46a693, 0x4745fe, 0x482cc5, 0x45bcea, 0x47443f,
]) {
  if (operation === 0x46a693) {
    functions[operation] = new NativeFunction(
        address(operation), "uint", [], "mscdecl");
  } else if (operation === 0x4745fe) {
    functions[operation] = new NativeFunction(
        address(operation), "uint", ["pointer", "uint"], "thiscall");
  } else if (operation === 0x482cc5) {
    functions[operation] = new NativeFunction(
        address(operation), "uint", ["pointer"], "mscdecl");
  } else {
    functions[operation] = new NativeFunction(
        address(operation), "uint", ["pointer"], "thiscall");
  }
}
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  eventParts = [];
  let result = 0;
  let receiver = ptr(vector.receiver >>> 0);
  if (vector.operation === 0x45bcd0 || vector.operation === 0x4758b0) {
    receiver = Memory.alloc(8);
    receiver.writeU32(0);
    receiver.add(4).writeU32(vector.fieldValue >>> 0);
  }
  if (vector.operation === 0x482cc5) {
    receiver = Memory.alloc(0x20);
    receiver.add(0x18).writeU32(vector.argument0 >>> 0);
    receiver.add(0x1c).writeU32(vector.argument1 >>> 0);
  }

  if (vector.operation === 0x46a693) {
    registerCapture.add(16).writeU32(vector.calleeResult);
    result = functions[vector.operation]() >>> 0;
    push("register:object=" + hex32(registerCapture.readU32()) +
        ":size=" + hex32(registerCapture.add(4).readU32()) +
        ":flags=" + hex32(registerCapture.add(8).readU32()) +
        ":destructor=" + hex32(registerCapture.add(12).readU32()) + ";");
  } else if (vector.operation === 0x4745fe) {
    result = functions[vector.operation](
        receiver, vector.argument0 >>> 0) >>> 0;
  } else if (vector.operation === 0x482cc5) {
    result = functions[vector.operation](receiver) >>> 0;
  } else {
    result = functions[vector.operation](receiver) >>> 0;
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + eventParts.join("");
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
          "receiver": int(row["receiver"], 16),
          "argument0": int(row["argument0"], 16),
          "argument1": int(row["argument1"], 16),
          "calleeResult": int(row["callee_result"], 16),
          "fieldValue": int(row["field_value"], 16),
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
      raise RuntimeError("micro wrapper worker produced no snapshot")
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
      "suite": "micro-wrappers",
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
  print("PASS: " + str(len(vectors)) + " micro wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
