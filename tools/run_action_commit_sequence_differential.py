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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_commit_sequence.tsv"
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

function unitIndex(pointer) {
  const value = pointer.toUInt32();
  if (value < 0x004b2c50 || value >= 0x004b2c50 + 0x73 * 0x24) return -1;
  const difference = value - 0x004b2c50;
  return difference % 0x24 === 0 ? difference / 0x24 : -1;
}

function matchedUnit(index) {
  return index === current.match0 || index === current.match1 ||
      index === current.match2 || index === current.match3;
}

function statusForUnit(index) {
  if (index === 0x72 || index % 3 === 0) return 0;
  if (index % 3 === 1) return 4;
  return 2;
}

function label(pointer) {
  if (current !== null) {
    if (pointer.equals(current.object)) return "object";
    if (pointer.equals(current.object.add(6))) return "coordinate";
  }
  const value = pointer.toUInt32();
  if (value === 0x004b4250) return "map";
  if (value === 0x004b69b0) return "sound";
  const index = unitIndex(pointer);
  if (index >= 0) return "unit:" + hex8(index);
  return hex32(value);
}

muteNativeAudioImports();

const field20Callback = new NativeCallback(object => {
  event("field20:" + label(object) + ":result=" + hex32(current.field20));
  return current.field20 >>> 0;
}, "uint", ["pointer"], "mscdecl");
const stateZeroCallback = new NativeCallback(object => {
  event("state-zero:" + label(object) + ":result=" + hex32(current.stateZero));
  return current.stateZero >>> 0;
}, "uint", ["pointer"], "mscdecl");
const restoreActionCallback = new NativeCallback(actionIndex => {
  event("restore-action:index=" + hex32(actionIndex));
}, "void", ["uint"], "mscdecl");
const actionIndexCallback = new NativeCallback(object => {
  event("action-index:" + label(object) + ":result=" +
        hex32(current.selector));
  return current.selector >>> 0;
}, "uint", ["pointer"], "mscdecl");
const configureCallback = new NativeCallback((object, x, y) => {
  event("configure:" + label(object) + ":x=" + hex8(x) + ":y=" + hex8(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const alignCallback = new NativeCallback((object, unit, selection) => {
  event("align:" + label(object) + ":unit=" + hex32(unit & 0xff) +
        ":selection=" + hex32(selection));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const soundCallback = new NativeCallback((object, sound, restart) => {
  event("sound:" + label(object) + ":sound=" + hex32(sound) +
        ":restart=" + hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const formCallback = new NativeCallback((object, mode) => {
  event("form:" + label(object) + ":mode=" + hex8(mode));
}, "void", ["pointer", "uint"], "mscdecl");
const refreshMapCallback = new NativeCallback(object => {
  event("refresh-map:" + label(object));
  return 0;
}, "uint", ["pointer"], "mscdecl");
const refreshActionMapCallback = new NativeCallback(object => {
  event("refresh-action-map:" + label(object));
  return 0;
}, "uint", ["pointer"], "mscdecl");
const actionClearCallback = new NativeCallback(actionIndex => {
  event("action-clear:index=" + hex32(actionIndex) + ":result=" +
        hex8(current.actionFlag));
  return current.actionFlag >>> 0;
}, "uint", ["uint"], "mscdecl");
const recordByte29Callback = new NativeCallback(object => {
  event("record-byte29:" + label(object) + ":result=" +
        hex8(current.recordByte29));
  return current.recordByte29 >>> 0;
}, "uint", ["pointer"], "mscdecl");
const saturatingCallback = new NativeCallback((first, second, limit) => {
  event("saturating:first=" + hex32(first & 0xff) + ":second=" +
        hex32(second & 0xff) + ":limit=" + hex32(limit & 0xff) +
        ":result=" + hex32(current.saturatingResult));
  return current.saturatingResult >>> 0;
}, "uint", ["uint", "uint", "uint"], "mscdecl");
const storeRecordByte29Callback = new NativeCallback((object, value) => {
  object.add(0x29).writeU8(value & 0xff);
  event("store-byte29:" + label(object) + ":value=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const storeRecordByte0cCallback = new NativeCallback((object, value) => {
  object.add(0x0c).writeU8(value & 0xff);
  event("store-byte0c:" + label(object) + ":value=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const initializeMapCallback = new NativeCallback(object => {
  event("initialize-map:" + label(object));
}, "void", ["pointer"], "mscdecl");
const toggleActionCallback = new NativeCallback(actionIndex => {
  event("toggle-action:index=" + hex32(actionIndex));
}, "void", ["uint"], "mscdecl");
const refreshActionImageCallback = new NativeCallback((object, value) => {
  event("refresh-action-image:" + label(object) + ":value=" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const unitClassCallback = new NativeCallback(object => {
  const index = unitIndex(object);
  const result = matchedUnit(index) ? current.selectedClass :
      (current.selectedClass ^ 0xff);
  event("unit-class:" + label(object) + ":result=" + hex8(result));
  return result;
}, "uint", ["pointer"], "mscdecl");
const unitStatusCallback = new NativeCallback(object => {
  const result = statusForUnit(unitIndex(object));
  event("unit-status:" + label(object) + ":result=" + hex8(result));
  return result;
}, "uint", ["pointer"], "mscdecl");
const storeUnitClassCallback = new NativeCallback((object, value) => {
  object.add(8).writeU8(value & 0xff);
  event("store-unit-class:" + label(object) + ":value=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const storeUnitStatusCallback = new NativeCallback((object, value) => {
  if ((value & 0xff) <= 7) object.add(0x0e).writeU8(value & 0xff);
  event("store-unit-status:" + label(object) + ":value=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(field20Callback, stateZeroCallback, restoreActionCallback,
               actionIndexCallback, configureCallback, alignCallback,
               soundCallback, formCallback, refreshMapCallback,
               refreshActionMapCallback, actionClearCallback,
               recordByte29Callback, saturatingCallback,
               storeRecordByte29Callback, storeRecordByte0cCallback,
               initializeMapCallback, toggleActionCallback,
               refreshActionImageCallback, unitClassCallback,
               unitStatusCallback, storeUnitClassCallback,
               storeUnitStatusCallback);

Interceptor.replace(address(0x472f30),
                    makeThiscallCallbackWrapper(field20Callback, 0, 0));
Interceptor.replace(address(0x43ff54),
                    makeThiscallCallbackWrapper(stateZeroCallback, 0, 0));
Interceptor.replace(address(0x44197b),
                    makeCdeclCallbackWrapper(restoreActionCallback, 1, 0));
Interceptor.replace(address(0x45f670),
                    makeThiscallCallbackWrapper(actionIndexCallback, 0, 0));
Interceptor.replace(address(0x45503f),
                    makeThiscallCallbackWrapper(configureCallback, 2, 2));
Interceptor.replace(address(0x454f10),
                    makeThiscallCallbackWrapper(alignCallback, 2, 2));
Interceptor.replace(address(0x47467a),
                    makeThiscallCallbackWrapper(soundCallback, 2, 2));
Interceptor.replace(address(0x4419b6),
                    makeThiscallCallbackWrapper(formCallback, 1, 1));
Interceptor.replace(address(0x442ae4),
                    makeThiscallCallbackWrapper(refreshMapCallback, 0, 0));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallCallbackWrapper(refreshActionMapCallback, 0, 0));
Interceptor.replace(address(0x41a190),
                    makeCdeclCallbackWrapper(actionClearCallback, 1, 0));
Interceptor.replace(address(0x4327c0),
                    makeThiscallCallbackWrapper(recordByte29Callback, 0, 0));
Interceptor.replace(address(0x47fab5),
                    makeCdeclCallbackWrapper(saturatingCallback, 3, 0));
Interceptor.replace(address(0x443100),
                    makeThiscallCallbackWrapper(storeRecordByte29Callback, 1, 1));
Interceptor.replace(address(0x443120),
                    makeThiscallCallbackWrapper(storeRecordByte0cCallback, 1, 1));
Interceptor.replace(address(0x44a88a),
                    makeThiscallCallbackWrapper(initializeMapCallback, 0, 0));
Interceptor.replace(address(0x479a01),
                    makeCdeclCallbackWrapper(toggleActionCallback, 1, 0));
Interceptor.replace(address(0x43fd34),
                    makeThiscallCallbackWrapper(refreshActionImageCallback, 1, 1));
Interceptor.replace(address(0x41c310),
                    makeThiscallCallbackWrapper(unitClassCallback, 0, 0));
Interceptor.replace(address(0x425ad0),
                    makeThiscallCallbackWrapper(unitStatusCallback, 0, 0));
Interceptor.replace(address(0x443140),
                    makeThiscallCallbackWrapper(storeUnitClassCallback, 1, 1));
Interceptor.replace(address(0x442669),
                    makeThiscallCallbackWrapper(storeUnitStatusCallback, 1, 1));

const callCommit = new NativeFunction(
    address(0x441744), "void", ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(callCommit);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(32);
  object.writeByteArray(new Array(32).fill(0xcc));
  object.writeU32(vector.actionIndex >>> 0);
  object.add(4).writeU8(vector.selectedClass & 0xff);
  object.add(6).writeU8(vector.coordinateX & 0xff);
  object.add(7).writeU8(vector.coordinateY & 0xff);
  object.add(0x0c).writeU8(vector.recordMode & 0xff);
  object.add(0x1e).writeU8(0xa5);
  current.object = object;
  try {
    callCommit(object, vector.first, vector.second);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + " events=" + events + "object=" +
      Array.from(new Uint8Array(object.readByteArray(32)),
                 byte => hex8(byte)).join("");
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  required = {
      "name", "record_mode", "first", "second", "action_index",
      "selected_class", "coordinate_x", "coordinate_y", "field_20",
      "state_zero", "selector", "action_flag", "record_byte_29",
      "saturating_result", "match_0", "match_1", "match_2", "match_3",
  }
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    reader = csv.DictReader(stream, delimiter="\t")
    if not required.issubset(reader.fieldnames or []):
      raise ValueError("action-commit vector file has missing columns")
    for row in reader:
      result.append({
          "name": row["name"],
          "recordMode": int(row["record_mode"], 16),
          "first": int(row["first"], 16),
          "second": int(row["second"], 16),
          "actionIndex": int(row["action_index"], 16),
          "selectedClass": int(row["selected_class"], 16),
          "coordinateX": int(row["coordinate_x"], 16),
          "coordinateY": int(row["coordinate_y"], 16),
          "field20": int(row["field_20"], 16),
          "stateZero": int(row["state_zero"], 16),
          "selector": int(row["selector"], 16),
          "actionFlag": int(row["action_flag"], 16),
          "recordByte29": int(row["record_byte_29"], 16),
          "saturatingResult": int(row["saturating_result"], 16),
          "match0": int(row["match_0"], 16),
          "match1": int(row["match_1"], 16),
          "match2": int(row["match_2"], 16),
          "match3": int(row["match_3"], 16),
      })
  if not result:
    raise ValueError("action-commit vector file is empty")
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
      raise RuntimeError("action-commit worker produced no snapshot")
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
        "suite": "action-commit-sequence",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00441744"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action-commit snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
