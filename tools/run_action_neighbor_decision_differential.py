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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_neighbor_decision.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let currentObject = null;
let stateCalls = 0;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function relativeHigh(value) {
  return (u32(value) & 0xffffff00) === (u32(currentObject) & 0xffffff00)
      ? 1 : 0;
}
function bytesHex(bytes) {
  return Array.from(new Uint8Array(bytes),
                    value => value.toString(16).padStart(2, "0")).join("");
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

const occupancyCallback = new NativeCallback((packedUnit, packedTarget) => {
  const value = current.occupancyResult;
  event("occupancy:first_low=" + hex32(packedUnit & 0xff) +
      ":first_high=" + hex32(relativeHigh(packedUnit)) +
      ":target_low=" + hex32(packedTarget & 0xff) +
      ":target_high=" + hex32(relativeHigh(packedTarget)) +
      ":result=" + hex32(value));
  return value;
}, "uint", ["uint", "uint"], "mscdecl");

const compareCallback = new NativeCallback((left, right) => {
  const value = current.compareResult;
  event("compare:left=" + hex32(left.readU8()) + "/" +
      hex32(left.add(1).readU8()) + ":right=" + hex32(right.readU8()) + "/" +
      hex32(right.add(1).readU8()) + ":result=" + hex32(value));
  return value;
}, "uint", ["pointer", "pointer"], "mscdecl");

const stateCallback = new NativeCallback(object => {
  const call = stateCalls++;
  const value = call === 0 ? current.firstState : current.secondState;
  event("state:call=" + hex32(call) + ":value=" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const copyCallback = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event("copy:destination=" + hex32(destination.readU8()) + "/" +
      hex32(destination.add(1).readU8()) + ":source=" +
      hex32(source.readU8()) + "/" + hex32(source.add(1).readU8()));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const setStateCallback = new NativeCallback((object, state) => {
  if (state < 8) object.add(0x0e).writeU8(state);
  event("set-state:value=" + hex32(state));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(occupancyCallback, compareCallback, stateCallback,
               copyCallback, setStateCallback);
Interceptor.replace(address(0x4402fc),
                    makeCdeclCallbackWrapper(occupancyCallback, 2, 0));
Interceptor.replace(address(0x43b420),
                    makeCdeclCallbackWrapper(compareCallback, 2, 0));
Interceptor.replace(address(0x425ad0),
                    makeThiscallCallbackWrapper(stateCallback, 0, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallCallbackWrapper(copyCallback, 1, 1));
Interceptor.replace(address(0x442669),
                    makeThiscallCallbackWrapper(setStateCallback, 1, 1));

const callNeighborDecision = new NativeFunction(
    address(0x440252), "uint", ["pointer"], "thiscall");
keepAlive.push(callNeighborDecision);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  stateCalls = 0;
  events = "";
  const bytes = [];
  for (let index = 0; index < 0x14; index += 1)
    bytes.push((0x40 + index) & 0xff);
  bytes[4] = vector.unitIndex & 0xff;
  bytes[6] = vector.positionX & 0xff;
  bytes[7] = vector.positionY & 0xff;
  bytes[8] = vector.target & 0xff;
  bytes[9] = vector.alternateX & 0xff;
  bytes[10] = vector.alternateY & 0xff;
  bytes[0x0e] = vector.firstState & 0xff;
  currentObject = Memory.alloc(0x14);
  currentObject.writeByteArray(bytes);

  const result = callNeighborDecision(currentObject);
  const after = bytesHex(currentObject.readByteArray(0x14));
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events + "after=" + after;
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
          "unitIndex": int(row["unit_index"], 16),
          "target": int(row["target"], 16),
          "positionX": int(row["position_x"], 16),
          "positionY": int(row["position_y"], 16),
          "alternateX": int(row["alternate_x"], 16),
          "alternateY": int(row["alternate_y"], 16),
          "firstState": int(row["first_state"], 16),
          "secondState": int(row["second_state"], 16),
          "occupancyResult": int(row["occupancy_result"], 16),
          "compareResult": int(row["compare_result"], 16),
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
      raise RuntimeError("neighbor decision worker produced no snapshot")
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
        "suite": "action-neighbor-decision",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00440252"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} neighbor decision snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
