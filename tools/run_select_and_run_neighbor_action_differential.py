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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "select_and_run_neighbor_action.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r'''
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
function lowByte(value) { return (u32(value) & 0xff).toString(); }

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

muteNativeAudioImports();

const primaryBase = Memory.alloc(0x2000);
const primaryBuffer = primaryBase.add(0x12c0);
const offsetBuffer = Memory.alloc(0x700);
const targetUnit = Memory.alloc(0x30);

const sliceCallback = new NativeCallback((object, offset, first, count) => {
  return offset === 0 ? primaryBase : offsetBuffer;
}, "pointer", ["pointer", "uint", "int", "int"], "mscdecl");

const fillCallback = new NativeCallback((buffer, count, value) => {
  const label = buffer.equals(primaryBuffer) ? "primary" :
      (buffer.equals(offsetBuffer) ? "offset" : "unknown");
  event("fill:" + label + "=" + u32(count).toString() + "," +
        (u32(value) & 0xff).toString());
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const recordClassCallback = new NativeCallback(() => {
  event("record-class");
  return 0;
}, "uint", [], "mscdecl");

const variantCallback = new NativeCallback(() => {
  event("record-variant");
  return 3;
}, "uint", [], "mscdecl");

const expandCallback = new NativeCallback((object, coordinate, mode, flags, blocked) => {
  event("expand=" + lowByte(mode) + "," + lowByte(flags) + "," +
        lowByte(blocked));
  const candidate = current.expandCalls++ === 0
      ? current.firstCandidate : current.secondCandidate;
  current.candidate = candidate & 0xff;
  return candidate >>> 0;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");

const maskCallback = new NativeCallback((object, mask) => {
  const value = u32(mask);
  event("mask=" + value.toString());
  return (value === 0x80 ? current.mask80 : current.mask02) >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const stateCallback = new NativeCallback(() => {
  event("state");
  return current.state >>> 0;
}, "uint", [], "mscdecl");

const conditionIndexCallback = new NativeCallback((actionRecord, index) => {
  const expected = moduleBase.add(0x4a1b68 - 0x400000 +
      current.actionIndex * 0x48);
  if (actionRecord.equals(expected)) event("action-record=" +
      current.actionIndex.toString());
  event("condition-index=" + u32(index).toString());
  return current.conditionIndex >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const conditionValueCallback = new NativeCallback((actionRecord, index) => {
  event("condition-value=" + lowByte(index));
  return current.conditionResult >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const coordinateCallback = new NativeCallback(() => {
  event("coordinate=" + current.candidate.toString());
  return targetUnit;
}, "pointer", [], "mscdecl");

const selectCallback = new NativeCallback((unit, mode) => {
  event("select=" + lowByte(unit) + "," + lowByte(mode));
}, "void", ["uint", "uint"], "mscdecl");

const updatePanelCallback = new NativeCallback((object, mode, unit, selected) => {
  event("update-panel=" + lowByte(mode) + "," + lowByte(unit) + "," +
        lowByte(selected));
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const runPanelCallback = new NativeCallback((object, acting, target) => {
  event("run-panel=" + lowByte(acting) + "," + lowByte(target));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const field10Callback = new NativeCallback(record => {
  event("unit-record=" + current.candidate.toString());
  event("field-10");
  return current.targetField10 >>> 0;
}, "uint", ["pointer"], "mscdecl");

const markerCallback = new NativeCallback((record, marker) => {
  event("marker=" + u32(marker).toString());
  return current.markerResult >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const setBitsCallback = new NativeCallback((object, mask) => {
  event("set=" + u32(mask).toString());
}, "void", ["pointer", "uint"], "mscdecl");

const refreshMapCallback = new NativeCallback(() => {
  event("refresh-map");
}, "void", [], "mscdecl");

keepAlive.push(sliceCallback, fillCallback, recordClassCallback,
    variantCallback, expandCallback, maskCallback, stateCallback,
    conditionIndexCallback, conditionValueCallback, coordinateCallback,
    selectCallback, updatePanelCallback, runPanelCallback, field10Callback,
    markerCallback, setBitsCallback, refreshMapCallback);

Interceptor.replace(address(0x47fa40),
    makeThiscallCallbackWrapper(sliceCallback, 3, 3));
Interceptor.replace(address(0x47fd13),
    makeCdeclCallbackWrapper(fillCallback, 3, 0));
Interceptor.replace(address(0x41df70),
    makeThiscallCallbackWrapper(recordClassCallback, 0, 0));
Interceptor.replace(address(0x43f8be),
    makeThiscallCallbackWrapper(variantCallback, 0, 0));
Interceptor.replace(address(0x436586),
    makeThiscallCallbackWrapper(expandCallback, 4, 4));
Interceptor.replace(address(0x425af0),
    makeThiscallCallbackWrapper(maskCallback, 1, 1));
Interceptor.replace(address(0x425ad0),
    makeThiscallCallbackWrapper(stateCallback, 0, 0));
Interceptor.replace(address(0x4065f0),
    makeThiscallCallbackWrapper(conditionIndexCallback, 1, 1));
Interceptor.replace(address(0x407907),
    makeThiscallCallbackWrapper(conditionValueCallback, 1, 1));
Interceptor.replace(address(0x403360),
    makeThiscallCallbackWrapper(coordinateCallback, 0, 0));
Interceptor.replace(address(0x435829),
    makeCdeclCallbackWrapper(selectCallback, 2, 0));
Interceptor.replace(address(0x441488),
    makeThiscallCallbackWrapper(updatePanelCallback, 3, 3));
Interceptor.replace(address(0x4064f1),
    makeThiscallCallbackWrapper(runPanelCallback, 2, 2));
Interceptor.replace(address(0x472c90),
    makeThiscallCallbackWrapper(field10Callback, 0, 0));
Interceptor.replace(address(0x407a09),
    makeThiscallCallbackWrapper(markerCallback, 1, 1));
Interceptor.replace(address(0x442718),
    makeThiscallCallbackWrapper(setBitsCallback, 1, 1));
Interceptor.replace(address(0x453b13),
    makeThiscallCallbackWrapper(refreshMapCallback, 0, 0));

const callAction = new NativeFunction(
    address(0x43aafb), "void", ["pointer"], "thiscall");
keepAlive.push(callAction);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  current.expandCalls = 0;
  current.candidate = vector.firstCandidate & 0xff;
  const object = Memory.alloc(0x24);
  object.writeByteArray(new Array(0x24).fill(0xcc));
  object.add(0).writeU32(vector.actionIndex >>> 0);
  object.add(4).writeU8(vector.actingUnit & 0xff);
  try {
    callAction(object);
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
'''


def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["name"],
          "mask80": int(row["mask_80"], 16),
          "state": int(row["state"], 16),
          "firstCandidate": int(row["first_candidate"], 16),
          "secondCandidate": int(row["second_candidate"], 16),
          "conditionResult": int(row["condition_result"], 16),
          "mask02": int(row["mask_02"], 16),
          "targetField10": int(row["target_field_10"], 16),
          "markerResult": int(row["marker_result"], 16),
          "conditionIndex": int(row["condition_index"], 16),
          "actionIndex": int(row["action_index"], 16),
          "actingUnit": int(row["acting_unit"], 16),
      })
  if not rows:
    raise ValueError("neighbor action vector file is empty")
  return rows


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(rows, executable, working_directory):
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
      "__VECTORS__", json.dumps(rows, separators=(",", ":")))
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
      raise RuntimeError("neighbor action worker produced no snapshot")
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
    for index, (cxx, native) in enumerate(zip(cxx_rows, native_rows)):
      if cxx != native:
        print(f"mismatch at row {index}: C++={cxx!r} native={native!r}")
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
        "suite": "select-and-run-neighbor-action",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0043AAFB"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} neighbor action snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
