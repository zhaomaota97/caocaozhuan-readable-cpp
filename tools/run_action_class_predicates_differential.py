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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_class_predicates.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiverObject = null;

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

function makeThiscallCallbackWrapper(
    callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const classCallback = new NativeCallback(object => {
  const value = current.classValue;
  event("class:object=" + hex32(normalizedReceiver(object)) +
      ":value=" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const scoreCallback = new NativeCallback(record => {
  const value = current.scoreValue;
  event("score:record=" + hex32(record) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const maskCallback = new NativeCallback((object, mask) => {
  const value = current.maskValue;
  event("mask:object=" + hex32(normalizedReceiver(object)) +
      ":mask=" + hex32(mask) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

keepAlive.push(classCallback, scoreCallback, maskCallback);
Interceptor.replace(address(0x43b470),
                    makeThiscallCallbackWrapper(classCallback, 0, 0));
Interceptor.replace(address(0x40721b),
                    makeThiscallCallbackWrapper(scoreCallback, 0, 0));
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(maskCallback, 1, 1));

const callClassTwoOrFour = new NativeFunction(
    address(0x4400a2), "uint", ["pointer"], "thiscall");
const callClassPhysicalSet = new NativeFunction(
    address(0x43ff6e), "uint", ["pointer"], "thiscall");
const callClassDefaultSet = new NativeFunction(
    address(0x4400e1), "uint", ["pointer"], "thiscall");
const callFieldFifths = new NativeFunction(
    address(0x44015a), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(callClassTwoOrFour, callClassPhysicalSet,
               callClassDefaultSet, callFieldFifths);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  object.writeU32(vector.actionIndex);
  object.add(0x10).writeU32(vector.field10);
  receiverObject = object;

  let result = 0;
  switch (vector.operation) {
    case 0x4400a2:
      result = callClassTwoOrFour(object);
      break;
    case 0x43ff6e:
      result = callClassPhysicalSet(object);
      break;
    case 0x4400e1:
      result = callClassDefaultSet(object);
      break;
    case 0x44015a:
      result = callFieldFifths(object, vector.argument0);
      break;
    default:
      throw new Error("unknown operation " + hex32(vector.operation));
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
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
          "receiver": 0,
          "actionIndex": int(row["action_index"], 16),
          "argument0": int(row["argument0"], 16),
          "classValue": int(row["class_value"], 16),
          "scoreValue": int(row["score_value"], 16),
          "maskValue": int(row["mask_value"], 16),
          "field10": int(row["field10"], 16),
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
    device.resume(pid)
    if not finished.wait(30):
      raise RuntimeError("action class predicate worker produced no snapshot")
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
        "suite": "action-class-predicates",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0043FF6E", "0x004400A2", "0x004400E1",
                      "0x0044015A"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action class predicate snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
