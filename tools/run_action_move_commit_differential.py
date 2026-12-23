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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_move_commit.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let neighborIndex = 0;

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

const pathOutput = Memory.alloc(0x40);
const neighborOutput = Memory.alloc(0x100);

const configurationCallback = new NativeCallback(unit => {
  event("configuration");
  return current.configuration & 0xff;
}, "uint", ["pointer"], "mscdecl");

const equalCallback = new NativeCallback((left, right) => {
  event("equal=" + left.readU8().toString() + "," +
        left.add(1).readU8().toString() + "," + right.readU8().toString() +
        "," + right.add(1).readU8().toString());
  return left.readU8() === right.readU8() &&
      left.add(1).readU8() === right.add(1).readU8() ? 1 : 0;
}, "uint", ["pointer", "pointer"], "mscdecl");

const pathCallback = new NativeCallback(
    (object, destination, start, budget, finalize) => {
  const route = current.route.length === 0 ? [0xff] : current.route;
  pathOutput.writeByteArray(route.concat(new Array(0x40 - route.length).fill(0xff)));
  event("path=" + destination.readU8().toString() + "," +
        destination.add(1).readU8().toString() + "," +
        start.readU8().toString() + "," + start.add(1).readU8().toString() +
        "," + byte(budget).toString() + "," + byte(finalize).toString());
  return pathOutput;
}, "pointer", ["pointer", "pointer", "pointer", "uint", "uint"], "mscdecl");

const maskCallback = new NativeCallback((object, mask) => {
  const value = u32(mask) & 0xff;
  event("mask=" + value.toString());
  return value === 0x80 ? current.routeMask : 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const panelCallback = new NativeCallback((object, mode, unit, selected) => {
  event("panel=" + byte(mode).toString() + "," + byte(unit).toString() +
        "," + byte(selected).toString());
}, "void", ["pointer", "uint", "uint", "uint"], "mscdecl");

const cameraCallback = new NativeCallback((object, x, y) => {
  event("camera=" + byte(x).toString() + "," + byte(y).toString());
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const beginCallback = new NativeCallback(() => {
  event("begin-move");
}, "void", [], "mscdecl");

const neighborCallback = new NativeCallback((coordinate, direction) => {
  event("neighbor=" + coordinate.readU8().toString() + "," +
        coordinate.add(1).readU8().toString() + "," +
        byte(direction).toString());
  const configured = current.neighbors;
  const index = neighborIndex++;
  if (index >= configured.length) {
    neighborOutput.writeByteArray([0xff, 0xff]);
  } else {
    neighborOutput.writeByteArray([configured[index][0], configured[index][1]]);
  }
  return neighborOutput;
}, "pointer", ["pointer", "uint"], "mscdecl");

const advanceCallback = new NativeCallback((object, direction) => {
  event("advance=" + byte(direction).toString());
}, "void", ["pointer", "uint"], "mscdecl");

const bitCallback = new NativeCallback((object, value) => {
  event("bit=" + byte(value).toString());
}, "void", ["pointer", "uint"], "mscdecl");

const refreshRecordCallback = new NativeCallback(() => {
  event("refresh-record");
}, "void", [], "mscdecl");

const refreshMapCallback = new NativeCallback(() => {
  event("refresh-map");
}, "void", [], "mscdecl");

keepAlive.push(configurationCallback, equalCallback, pathCallback,
    maskCallback, panelCallback, cameraCallback, beginCallback,
    neighborCallback, advanceCallback, bitCallback, refreshRecordCallback,
    refreshMapCallback);
Interceptor.replace(address(0x418c90),
    makeCdeclCallbackWrapper(configurationCallback, 1, 0));
Interceptor.replace(address(0x43b420),
    makeCdeclCallbackWrapper(equalCallback, 2, 0));
Interceptor.replace(address(0x437e2e),
    makeThiscallCallbackWrapper(pathCallback, 4, 4));
Interceptor.replace(address(0x425af0),
    makeThiscallCallbackWrapper(maskCallback, 1, 1));
Interceptor.replace(address(0x441488),
    makeThiscallCallbackWrapper(panelCallback, 3, 3));
Interceptor.replace(address(0x45503f),
    makeThiscallCallbackWrapper(cameraCallback, 2, 2));
Interceptor.replace(address(0x442ae4),
    makeThiscallCallbackWrapper(beginCallback, 0, 0));
Interceptor.replace(address(0x4359f5),
    makeCdeclCallbackWrapper(neighborCallback, 2, 0));
Interceptor.replace(address(0x44201b),
    makeThiscallCallbackWrapper(advanceCallback, 1, 1));
Interceptor.replace(address(0x442718),
    makeThiscallCallbackWrapper(bitCallback, 1, 1));
Interceptor.replace(address(0x442abb),
    makeThiscallCallbackWrapper(refreshRecordCallback, 0, 0));
Interceptor.replace(address(0x44a88a),
    makeThiscallCallbackWrapper(refreshMapCallback, 0, 0));

const callCommit = new NativeFunction(
    address(0x43a956), "void", ["pointer"], "thiscall");
keepAlive.push(callCommit);
Interceptor.flush();

const selected = moduleBase.add(0x4b2c20 - 0x400000);

function snapshot(vector) {
  current = vector;
  events = "";
  neighborIndex = 0;
  selected.writeByteArray([vector.selectedX, vector.selectedY]);
  const unit = Memory.alloc(0x50);
  unit.writeByteArray(new Array(0x50).fill(0xcc));
  unit.add(6).writeU8(1);
  unit.add(7).writeU8(1);
  try {
    callCommit(unit);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  event("coordinate=" + unit.add(6).readU8().toString() + "," +
        unit.add(7).readU8().toString());
  return "name=" + vector.name + " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
'''


def parse_byte_list(text):
  if text in ("", "-"):
    return []
  return [int(value, 16) for value in text.split(",")]


def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      coordinates = parse_byte_list(row["neighbors"])
      neighbors = [coordinates[index:index + 2]
                   for index in range(0, len(coordinates) - 1, 2)]
      rows.append({
          "name": row["name"],
          "configuration": int(row["configuration"], 16),
          "selectedX": int(row["selected_x"], 16),
          "selectedY": int(row["selected_y"], 16),
          "routeMask": int(row["route_mask"], 16),
          "route": parse_byte_list(row["route"]),
          "neighbors": neighbors,
      })
  if not rows:
    raise ValueError("action move commit vector file is empty")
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
      raise RuntimeError("action move commit worker produced no snapshot")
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
        "suite": "action-move-commit",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0043A956"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action move commit snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
