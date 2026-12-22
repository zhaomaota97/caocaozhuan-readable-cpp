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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_action_refresh.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const unitBase = 0x004b2c50;
const selectedIndices = [0, 1, 2, 0x72, 0x73];
let current = null;
let currentActionIndex = 0;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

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

function unitIndex(pointer) {
  const value = pointer.toUInt32();
  if (value < unitBase || value >= unitBase + 0x74 * 0x24) return -1;
  const difference = value - unitBase;
  return difference % 0x24 === 0 ? difference / 0x24 : -1;
}

function unitLabel(pointer) {
  const index = unitIndex(pointer);
  return index >= 0 ? "unit:" + hex8(index) : hex32(pointer.toUInt32());
}

function receiverLabel(pointer) {
  const value = pointer.toUInt32();
  if (value === 0x004b4250) return "map-region";
  if (value === 0x004b3d08) return "map-render";
  return hex32(value);
}

const modeCallback = new NativeCallback(object => {
  const raw = object.toUInt32();
  if (raw < unitBase || raw >= unitBase + 0x74 * 0x24) {
    throw new Error("mode callback received invalid unit " + hex32(raw));
  }
  const result = object.add(0x0c).readU8();
  event("mode:" + unitLabel(object) + ":result=" + hex8(result));
  return result;
}, "uint", ["pointer"], "mscdecl");

const clearActionCallback = new NativeCallback((object, mask) => {
  const value = u32(mask);
  object.add(0x0d).writeU8(object.add(0x0d).readU8() & (~value & 0xff));
  event("clear-action:" + unitLabel(object) + ":mask=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");

const clearStatusCallback = new NativeCallback((object, mask) => {
  const value = u32(mask);
  object.add(0x1e).writeU8(object.add(0x1e).readU8() & (~value & 0xff));
  event("clear-status:" + unitLabel(object) + ":mask=" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");

const actionIndexCallback = new NativeCallback(object => {
  currentActionIndex = object.readU32();
  event("action-index:" + unitLabel(object) + ":result=" +
        hex32(currentActionIndex));
  return currentActionIndex;
}, "uint", ["pointer"], "mscdecl");

const actionScoreCallback = new NativeCallback(_record => {
  const unit = (currentActionIndex - 0x20) >>> 0;
  const result = (0x100 + unit * 3) >>> 0;
  event("action-score:unit=" + hex8(unit) + ":result=" + hex32(result));
  return result;
}, "uint", ["pointer"], "mscdecl");

const applyCapCallback = new NativeCallback((object, limit) => {
  const value = u32(limit);
  object.add(0x10).writeU32(value);
  event("apply-cap:" + unitLabel(object) + ":limit=" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const refreshMapCallback = new NativeCallback(object => {
  event("refresh-map-region:" + receiverLabel(object));
}, "void", ["pointer"], "mscdecl");

const rebuildMapCallback = new NativeCallback(object => {
  event("rebuild-map-render:" + receiverLabel(object));
}, "void", ["pointer"], "mscdecl");

Interceptor.replace(address(0x418c90),
                    makeThiscallCallbackWrapper(modeCallback, 0, 0));
Interceptor.replace(address(0x406690),
                    makeThiscallCallbackWrapper(clearActionCallback, 1, 1));
Interceptor.replace(address(0x418da0),
                    makeThiscallCallbackWrapper(clearStatusCallback, 1, 1));
Interceptor.replace(address(0x45f670),
                    makeThiscallCallbackWrapper(actionIndexCallback, 0, 0));
Interceptor.replace(address(0x40721b),
                    makeThiscallCallbackWrapper(actionScoreCallback, 0, 0));
Interceptor.replace(address(0x43f6cd),
                    makeThiscallCallbackWrapper(applyCapCallback, 1, 1));
Interceptor.replace(address(0x453b13),
                    makeThiscallCallbackWrapper(refreshMapCallback, 0, 0));
Interceptor.replace(address(0x44a88a),
                    makeThiscallCallbackWrapper(rebuildMapCallback, 0, 0));

const refreshUnits = new NativeFunction(
    address(0x41626a), "uint", [], "stdcall");
keepAlive.push(refreshUnits);
Interceptor.flush();

function seedUnits(vector) {
  for (let index = 0; index <= 0x73; index += 1) {
    const unit = address(unitBase).add(index * 0x24);
    Memory.protect(unit, 0x24, "rw-");
    unit.writeByteArray(new Array(0x24).fill(0xcc));
    unit.add(0x0c).writeU8(0);
    unit.add(0x0d).writeU8(0xf6);
    unit.add(0x10).writeU32(0xcccccccc);
    unit.add(0x1e).writeU8(0xff);
    unit.writeU32((0x20 + index) >>> 0);
  }
  const modes = [vector.mode0, vector.mode1, vector.mode2,
                 vector.mode72, vector.mode73];
  for (let position = 0; position < selectedIndices.length; position += 1)
    address(unitBase).add(selectedIndices[position] * 0x24)
        .add(0x0c).writeU8(modes[position] & 0xff);
}

function snapshot(vector) {
  current = vector;
  currentActionIndex = 0;
  events = "";
  seedUnits(vector);
  let result;
  try {
    result = refreshUnits();
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  let records = "";
  for (const index of selectedIndices) {
    const unit = address(unitBase).add(index * 0x24);
    records += hex8(index) + ":" + hex8(unit.add(0x0d).readU8()) + ":" +
        hex8(unit.add(0x1e).readU8()) + ":" +
        hex32(unit.add(0x10).readU32()) + ";";
  }
  return "name=" + vector.name + " events=" + events + "return=" +
      hex32(result) + " records=" + records;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  required = {"name", "mode_0", "mode_1", "mode_2", "mode_72", "mode_73"}
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    reader = csv.DictReader(stream, delimiter="\t")
    if not required.issubset(reader.fieldnames or []):
      raise ValueError("unit-action-refresh vector file has missing columns")
    for row in reader:
      result.append({
          "name": row["name"],
          "mode0": int(row["mode_0"], 16),
          "mode1": int(row["mode_1"], 16),
          "mode2": int(row["mode_2"], 16),
          "mode72": int(row["mode_72"], 16),
          "mode73": int(row["mode_73"], 16),
      })
  if not result:
    raise ValueError("unit-action-refresh vector file is empty")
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
      raise RuntimeError("unit-action-refresh worker produced no snapshot")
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
        "suite": "unit-action-refresh",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0041626A"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} unit-action-refresh snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
