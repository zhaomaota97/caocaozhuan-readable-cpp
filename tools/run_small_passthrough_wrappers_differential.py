#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "small_passthrough_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x0041590D, 0x00476870, 0x00476882, 0x00481630,
    0x00481650, 0x0040DF90, 0x00418A10, 0x00472660,
    0x00472680, 0x004743CE, 0x00474619,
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
function appendMethod(method, object) {
  eventParts.push("method=" + method + ":object=" + hex32(u32(object)) + ";");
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

const noArgEntry = new NativeCallback(() => {
  eventParts.push("call=00033359;");
  return current.calleeResult;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x433359), noArgEntry);
keepAlive.push(noArgEntry);

const pointer7650f = new NativeCallback(argument => {
  eventParts.push("call=0007650f:argument=" + hex32(u32(argument)) + ";");
  return current.calleeResult;
}, "uint", ["pointer"], "mscdecl");
const pointer7650fReplacement = makeCdeclReplacement(pointer7650f, 1);
Interceptor.replace(address(0x47650f), pointer7650fReplacement);
keepAlive.push(pointer7650f, pointer7650fReplacement);

const pointer76612 = new NativeCallback(argument => {
  eventParts.push("call=00076612:argument=" + hex32(u32(argument)) + ";");
  return current.calleeResult;
}, "uint", ["pointer"], "mscdecl");
const pointer76612Replacement = makeCdeclReplacement(pointer76612, 1);
Interceptor.replace(address(0x476612), pointer76612Replacement);
keepAlive.push(pointer76612, pointer76612Replacement);

const exit81670 = new NativeCallback((code, second, third) => {
  eventParts.push("call=00081670:code=" + hex32(u32(code)) +
      ":second=" + hex32(u32(second)) + ":third=" + hex32(u32(third)) + ";");
  return current.calleeResult;
}, "uint", ["uint", "uint", "uint"], "mscdecl");
const exit81670Replacement = makeCdeclReplacement(exit81670, 3);
Interceptor.replace(address(0x481670), exit81670Replacement);
keepAlive.push(exit81670, exit81670Replacement);

const methodTargets = [
  [0x40e460, "0000e460"],
  [0x418b40, "00018b40"],
  [0x475790, "00075790"],
  [0x4726a0, "000726a0"],
  [0x47443f, "0007443f"],
  [0x4744d4, "000744d4"],
];
for (const [target, method] of methodTargets) {
  const callback = new NativeCallback(object => {
    appendMethod(method, object);
    return current.calleeResult;
  }, "uint", ["pointer"], "thiscall");
  Interceptor.replace(address(target), callback);
  keepAlive.push(callback);
}

Interceptor.flush();

const noArgFunctions = new Set([0x41590d, 0x476870, 0x476882]);
const exitFunctions = new Set([0x481630, 0x481650]);
const methodFunctions = new Set([
  0x40df90, 0x418a10, 0x472660, 0x472680, 0x4743ce, 0x474619,
]);
const functions = {};
for (const operation of [
  0x41590d, 0x476870, 0x476882, 0x481630, 0x481650,
  0x40df90, 0x418a10, 0x472660, 0x472680, 0x4743ce, 0x474619,
]) {
  let types = [];
  let convention = "mscdecl";
  if (exitFunctions.has(operation)) types = ["uint"];
  if (methodFunctions.has(operation)) {
    types = ["pointer"];
    convention = "thiscall";
  }
  functions[operation] = new NativeFunction(
      address(operation), "uint", types, convention);
}
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  eventParts = [];
  let result = 0;
  const argument = vector.receiverOrArgument >>> 0;
  if (noArgFunctions.has(vector.operation)) {
    result = functions[vector.operation]() >>> 0;
  } else if (exitFunctions.has(vector.operation)) {
    result = functions[vector.operation](argument) >>> 0;
  } else {
    result = functions[vector.operation](ptr(argument)) >>> 0;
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
          "receiverOrArgument": int(row["receiver_or_argument"], 16),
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
      raise RuntimeError("small passthrough worker produced no snapshot")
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
      "suite": "small-passthrough-wrappers",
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
        " small passthrough wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
