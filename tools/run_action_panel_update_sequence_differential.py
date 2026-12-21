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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_panel_update_sequence.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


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
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex16(value) { return (u32(value) & 0xffff).toString(16).padStart(4, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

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
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, "rw-");
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount,
                                  cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function label(pointer) {
  if (current !== null) {
    if (pointer.equals(current.object)) return "object";
    if (pointer.equals(current.object.add(4))) return "object+4";
    if (pointer.equals(current.object.add(6))) return "coordinate";
  }
  const value = pointer.toUInt32();
  if (value === 0x004b4250) return "map";
  if (value === 0x004b3d08) return "record";
  if (current !== null && value === current.unit) return "unit";
  if (current !== null && value === current.item) return "item";
  return hex32(value);
}

muteNativeAudioImports();

const configureCallback = new NativeCallback((object, x, y) => {
  event("configure:" + label(object) + ":x=" + hex8(x) + ":y=" + hex8(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const cursorCallback = new NativeCallback((object, coordinate) => {
  event("cursor:" + label(object) + ":" + label(coordinate) + "=" +
        hex8(coordinate.readU8()) + hex8(coordinate.add(1).readU8()));
}, "void", ["pointer", "pointer"], "mscdecl");

const maskCallback = new NativeCallback((object, mask) => {
  event("mask:" + label(object) + ":mask=" + hex32(mask) +
        ":result=" + hex32(current.maskResult));
  return current.maskResult >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const resetCallback = new NativeCallback(object => {
  event("reset:" + label(object));
}, "void", ["pointer"], "mscdecl");

const storeCallback = new NativeCallback((object, value) => {
  event("store:" + label(object) + ":value=" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const variantCallback = new NativeCallback(object => {
  const call = current.variantCalls++;
  event("variant:" + label(object) + ":call=" + call.toString() +
        ":result=" + hex8(current.variantResult));
  return current.variantResult >>> 0;
}, "uint", ["pointer"], "mscdecl");

const displayCallback = new NativeCallback((object, coordinate, value,
                                            selection) => {
  event("display:" + label(object) + ":coordinate=" + hex16(coordinate) +
        ":value=" + hex8(value) + ":selection=" + hex32(selection));
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const refreshStateCallback = new NativeCallback(object => {
  event("refresh-state:" + label(object));
}, "void", ["pointer"], "mscdecl");

const alignCallback = new NativeCallback((object, unit, selection) => {
  event("align:" + label(object) + ":unit=" + hex32(unit & 0xff) +
        ":selection=" + hex32(selection));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const selectCallback = new NativeCallback((object, unit) => {
  event("select:" + label(object) + ":unit=" + hex8(unit));
}, "void", ["pointer", "uint"], "mscdecl");

const renderCallback = new NativeCallback((object, mode, unit, selected) => {
  event("render:" + label(object) + ":mode=" + hex8(mode) +
        ":unit=" + hex8(unit) + ":selected=" + hex8(selected));
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const incrementCallback = new NativeCallback(object => {
  event("increment:" + label(object));
}, "void", ["pointer"], "mscdecl");

const refreshRegionCallback = new NativeCallback(object => {
  event("refresh-region:" + label(object));
}, "void", ["pointer"], "mscdecl");

const cursorCodeCallback = new NativeCallback(() => {
  event("cursor-code:result=" + hex32(current.cursorResult));
  return current.cursorResult >>> 0;
}, "uint", [], "mscdecl");

const delayCallback = new NativeCallback(iterations => {
  event("delay:iterations=" + hex32(iterations));
}, "void", ["int"], "mscdecl");

const closeCallback = new NativeCallback(object => {
  event("close:" + label(object));
}, "void", ["pointer"], "mscdecl");

const itemCallback = new NativeCallback(object => {
  const call = current.itemCalls++;
  event("item:" + label(object) + ":call=" + call.toString() +
        ":result=" + hex8(current.itemResult));
  return current.itemResult >>> 0;
}, "uint", ["pointer"], "mscdecl");

const selectedModeCallback = new NativeCallback(selected => {
  const byte = selected & 0xff;
  const mode = byte >= 0x27 && byte <= 0x39 ? 3 : 2;
  event("selected-mode:selected=" + hex8(byte) + ":result=" + hex8(mode));
  return mode;
}, "uint", ["uint"], "mscdecl");

keepAlive.push(configureCallback, cursorCallback, maskCallback, resetCallback,
               storeCallback, variantCallback, displayCallback,
               refreshStateCallback, alignCallback, selectCallback,
               renderCallback, incrementCallback, refreshRegionCallback,
               cursorCodeCallback, delayCallback, closeCallback,
               itemCallback, selectedModeCallback);

Interceptor.replace(address(0x45503f),
                    makeThiscallCallbackWrapper(configureCallback, 2, 2));
Interceptor.replace(address(0x4544d3),
                    makeThiscallCallbackWrapper(cursorCallback, 1, 1));
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(maskCallback, 1, 1));
Interceptor.replace(address(0x44049e),
                    makeThiscallCallbackWrapper(resetCallback, 0, 0));
Interceptor.replace(address(0x4350f0),
                    makeThiscallCallbackWrapper(storeCallback, 1, 1));
Interceptor.replace(address(0x43f8be),
                    makeThiscallCallbackWrapper(variantCallback, 0, 0));
Interceptor.replace(address(0x4539dc),
                    makeThiscallCallbackWrapper(displayCallback, 3, 3));
Interceptor.replace(address(0x453e32),
                    makeThiscallCallbackWrapper(refreshStateCallback, 0, 0));
Interceptor.replace(address(0x454f10),
                    makeThiscallCallbackWrapper(alignCallback, 2, 2));
Interceptor.replace(address(0x453a40),
                    makeThiscallCallbackWrapper(selectCallback, 1, 1));
Interceptor.replace(address(0x4404bd),
                    makeThiscallCallbackWrapper(renderCallback, 3, 3));
Interceptor.replace(address(0x406730),
                    makeThiscallCallbackWrapper(incrementCallback, 0, 0));
Interceptor.replace(address(0x453b13),
                    makeThiscallCallbackWrapper(refreshRegionCallback, 0, 0));
Interceptor.replace(address(0x42c56b),
                    makeCdeclCallbackWrapper(cursorCodeCallback, 0, 0));
Interceptor.replace(address(0x42c646),
                    makeCdeclCallbackWrapper(delayCallback, 1, 0));
Interceptor.replace(address(0x45461c),
                    makeThiscallCallbackWrapper(closeCallback, 0, 0));
Interceptor.replace(address(0x418c90),
                    makeThiscallCallbackWrapper(itemCallback, 0, 0));
Interceptor.replace(address(0x44171e),
                    makeCdeclCallbackWrapper(selectedModeCallback, 1, 0));

const callUpdate = new NativeFunction(
    address(0x441488), "void",
    ["pointer", "uint", "uint", "uint"], "thiscall");
keepAlive.push(callUpdate);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  current.variantCalls = 0;
  current.itemCalls = 0;
  current.unit = 0x004b2c50 + vector.unitIndex * 0x24;
  current.item = 0x004af4c0 + vector.selectedIndex * 0x46;
  const object = Memory.alloc(16);
  object.writeByteArray(new Array(16).fill(0xcc));
  object.add(4).writeU8((0x40 + vector.unitIndex) & 0xff);
  object.add(6).writeU8(vector.coordinateX & 0xff);
  object.add(7).writeU8(vector.coordinateY & 0xff);
  current.object = object;
  try {
    callUpdate(object, vector.mode, vector.unitIndex, vector.selectedIndex);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + " events=" + events;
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
          "mode": int(row["mode"], 16),
          "unitIndex": int(row["unit_index"], 16),
          "selectedIndex": int(row["selected_index"], 16),
          "coordinateX": int(row["coordinate_x"], 16),
          "coordinateY": int(row["coordinate_y"], 16),
          "maskResult": int(row["mask_result"], 16),
          "variantResult": int(row["variant_result"], 16),
          "itemResult": int(row["item_result"], 16),
          "cursorResult": int(row["cursor_result"], 16),
      })
  if not result:
    raise ValueError("action-panel update vector file is empty")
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
      raise RuntimeError("action-panel update worker produced no snapshot")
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
        "suite": "action-panel-update-sequence",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00441488"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action-panel update snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
