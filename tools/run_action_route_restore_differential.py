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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_route_restore.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let resultIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function byte(value) { return u32(value) & 0xff; }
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

muteNativeAudioImports();

const pathOutput = Memory.alloc(2);
pathOutput.writeByteArray([0, 0]);

const rangeCallback = new NativeCallback(
    (object, start, budget, flags, refX, refY, adjacency) => {
  const configured = current.results;
  const result = resultIndex < configured.length ? configured[resultIndex] : 0xff;
  resultIndex += 1;
  event("range=" + u32(budget).toString() + "," + u32(flags).toString() +
        "," + byte(refX).toString() + "," + byte(refY).toString() + "," +
        adjacency.toString() + "," + result.toString());
  if (resultIndex === 2 && result !== 0xff)
    event("unit-record=" + result.toString());
  return result;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint", "uint", "int"],
   "mscdecl");

const pathCallback = new NativeCallback(
    (object, destination, start, budget, finalize) => {
  event("path=" + destination.readU8().toString() + "," +
        destination.add(1).readU8().toString() + "," +
        start.readU8().toString() + "," + start.add(1).readU8().toString() +
        "," + byte(budget).toString() + "," + byte(finalize).toString());
  return pathOutput;
}, "pointer", ["pointer", "pointer", "pointer", "uint", "uint"], "mscdecl");

keepAlive.push(rangeCallback, pathCallback);
Interceptor.replace(address(0x438308),
    makeThiscallCallbackWrapper(rangeCallback, 6, 6));
Interceptor.replace(address(0x437e2e),
    makeThiscallCallbackWrapper(pathCallback, 4, 4));

const callRestoreRoute = new NativeFunction(
    address(0x43a7c9), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(callRestoreRoute);
Interceptor.flush();

const activity = moduleBase.add(0x4b2c1c - 0x400000);
const selected = moduleBase.add(0x4b2c20 - 0x400000);
const unitRecords = moduleBase.add(0x4b2c50 - 0x400000);

function writeRecord(index, x, y) {
  unitRecords.add(index * 0x24 + 6).writeU8(x);
  unitRecords.add(index * 0x24 + 7).writeU8(y);
}

function snapshot(vector) {
  current = vector;
  resultIndex = 0;
  activity.writeU8(0);
  selected.writeByteArray([0xff, 0xff]);
  writeRecord(5, vector.targetFiveX, vector.targetFiveY);
  writeRecord(9, vector.targetNineX, vector.targetNineY);
  const unit = Memory.alloc(0x50);
  unit.writeByteArray(new Array(0x50).fill(0xcc));
  unit.add(6).writeU8(2);
  unit.add(7).writeU8(3);
  events = "";
  try {
    callRestoreRoute(unit, vector.budget);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  event("selected=" + selected.readU8().toString() + "," +
        selected.add(1).readU8().toString());
  event("activity=" + activity.readU8().toString());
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
          "budget": int(row["budget"], 16),
          "results": [int(value, 16) for value in row["results"].split(",")],
          "targetFiveX": int(row["target_five_x"], 16),
          "targetFiveY": int(row["target_five_y"], 16),
          "targetNineX": int(row["target_nine_x"], 16),
          "targetNineY": int(row["target_nine_y"], 16),
      })
  if not rows:
    raise ValueError("route restore vector file is empty")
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
    if not finished.wait(30):
      raise RuntimeError("route restore worker produced no snapshot")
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
        "suite": "action-route-restore",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0043A7C9"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} route restore snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
