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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_target_availability.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiverObject = null;
let mapByte = null;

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

function makeCdeclCallbackWrapper(
    callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
mapByte = Memory.alloc(1);

const mapCallback = new NativeCallback((object, offset, first, count) => {
  mapByte.writeU8(current.mapCode & 0xff);
  event("map:object=" + hex32(object) + ":offset=" + hex32(offset) +
      ":first=" + hex32(first) + ":count=" + hex32(count));
  return mapByte;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const classCallback = new NativeCallback(record => {
  const value = current.classValue;
  event("class:record=" + hex32(record) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const actionCallback = new NativeCallback(coordinates => {
  const value = current.actionCode;
  event("action:coordinates=" + hex32(coordinates.readU8()) + "/" +
      hex32(coordinates.add(1).readU8()) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const costCallback = new NativeCallback((object, action) => {
  const value = current.costValue;
  event("cost:object=" + hex32(normalizedReceiver(object)) +
      ":action=" + hex32(action) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

keepAlive.push(mapCallback, classCallback, actionCallback, costCallback);
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(mapCallback, 3, 3));
Interceptor.replace(address(0x418c90),
                    makeThiscallCallbackWrapper(classCallback, 0, 0));
Interceptor.replace(address(0x435991),
                    makeCdeclCallbackWrapper(actionCallback, 1, 0));
Interceptor.replace(address(0x43f7cf),
                    makeThiscallCallbackWrapper(costCallback, 1, 1));

const callTargetAvailability = new NativeFunction(
    address(0x4401a8), "uint", ["pointer", "pointer"], "thiscall");
keepAlive.push(callTargetAvailability);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  receiverObject = object;
  const coordinates = Memory.alloc(2);
  coordinates.writeU8(vector.x & 0xff);
  coordinates.add(1).writeU8(vector.y & 0xff);
  address(0x4b422c).writeU8(vector.width & 0xff);

  const result = callTargetAvailability(object, coordinates);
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
          "receiver": int(row["receiver"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "mapCode": int(row["map_code"], 16),
          "classValue": int(row["class_value"], 16),
          "actionCode": int(row["action_code"], 16),
          "costValue": int(row["cost_value"], 16),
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
      raise RuntimeError("action target worker produced no snapshot")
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
        "suite": "action-target-availability",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004401A8"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action target availability snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
