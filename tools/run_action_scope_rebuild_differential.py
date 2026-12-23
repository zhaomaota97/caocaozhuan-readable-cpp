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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_scope_rebuild.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let clearIndex = 0;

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

function makeThiscallEdxCallbackWrapper(callback) {
  const code = [0x55, 0x89, 0xe5, 0x52, 0x51,
                0xb8, 0, 0, 0, 0, 0xff, 0xd0,
                0x83, 0xc4, 0x08, 0xc9, 0xc3];
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(6).writePointer(callback);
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

const tableBuffer = Memory.alloc(0x2000);
const tableOne = tableBuffer.add(0x640);

const variantCallback = new NativeCallback((object, marker) => {
  event("variant=" + u32(marker).toString());
  return current.variant & 0xff;
}, "uint", ["pointer", "uint"], "mscdecl");

const clearCallback = new NativeCallback((buffer, count, value) => {
  const table = buffer.equals(tableBuffer) ? 0 :
      (buffer.equals(tableOne) ? 1 : clearIndex);
  clearIndex += 1;
  current.tablePointers[table] = buffer;
  event("clear=" + table.toString() + "," + u32(count).toString() +
        "," + byte(value).toString());
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const tableCallback = new NativeCallback((object, offset, index, size) =>
    tableBuffer, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const expandCallback = new NativeCallback(
    (object, coordinate, variantValue, flags, blocked) => {
  const recordBase = moduleBase.add(0x4b2c50 - 0x400000);
  const index = object.sub(recordBase).toInt32() / 0x24;
  event("expand=" + index.toString() + "," +
        coordinate.readU8().toString() + "," +
        coordinate.add(1).readU8().toString() + "," +
        byte(variantValue).toString() + "," + byte(flags).toString() + "," +
        byte(blocked).toString());
  return 0xff;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");

const affordableCallback = new NativeCallback(() => current.affordable & 0xff,
    "uint", [], "mscdecl");

const tileCallback = new NativeCallback(coordinate => {
  const x = coordinate.readU8();
  const y = coordinate.add(1).readU8();
  return (x === 1 && y === 0) || (x === 2 && y === 1) ? 1 : 0;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(variantCallback, clearCallback, tableCallback,
    expandCallback, affordableCallback, tileCallback);
Interceptor.replace(address(0x43f8be),
    makeThiscallEdxCallbackWrapper(variantCallback));
Interceptor.replace(address(0x47fd13),
    makeCdeclCallbackWrapper(clearCallback, 3, 0));
Interceptor.replace(address(0x47fa40),
    makeThiscallCallbackWrapper(tableCallback, 3, 3));
Interceptor.replace(address(0x436586),
    makeThiscallCallbackWrapper(expandCallback, 4, 4));
Interceptor.replace(address(0x43a1f4),
    makeThiscallCallbackWrapper(affordableCallback, 0, 0));
Interceptor.replace(address(0x4351c0),
    makeCdeclCallbackWrapper(tileCallback, 1, 0));

const rebuildBytes = [
  0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08, 0x8b, 0x55, 0x0c,
  0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0xc9, 0xc3,
];
const rebuildStub = Memory.alloc(32);
Memory.patchCode(rebuildStub, rebuildBytes.length,
    cursor => cursor.writeByteArray(rebuildBytes));
rebuildStub.add(10).writePointer(address(0x43a28a));
keepAlive.push(rebuildStub);
Interceptor.flush();

const mapWidth = moduleBase.add(0x4b422c - 0x400000);
const mapHeight = moduleBase.add(0x4b422d - 0x400000);
const recordBase = moduleBase.add(0x4b2c50 - 0x400000);
const stateBase = moduleBase.add(0x4b2c20 - 0x400000);

function relevantTable(count) {
  const values = [];
  for (let index = 0; index < count; index += 1) {
    const value = tableOne.add(index).readU8();
    if (value !== 0) values.push(index.toString() + ":" + value.toString());
  }
  return values.join(",");
}

function snapshot(vector) {
  current = vector;
  current.tablePointers = [];
  clearIndex = 0;
  events = "";
  mapWidth.writeU8(vector.width);
  mapHeight.writeU8(vector.height);
  recordBase.writeByteArray(new Array(0x73 * 0x24).fill(0));
  const opposite = recordBase.add(5 * 0x24);
  opposite.add(4).writeU8(0x80);
  opposite.add(6).writeU8(1);
  opposite.add(7).writeU8(2);
  opposite.add(0x0c).writeU8(2);
  const wrongConfiguration = recordBase.add(6 * 0x24);
  wrongConfiguration.add(4).writeU8(0x90);
  wrongConfiguration.add(0x0c).writeU8(1);
  const sameGroup = recordBase.add(7 * 0x24);
  sameGroup.add(4).writeU8(vector.unitGroupByte);
  sameGroup.add(0x0c).writeU8(2);
  stateBase.writeByteArray(new Array(0x30).fill(0));
  stateBase.add(0).writeU8(0x44);
  stateBase.add(1).writeU8(0x55);
  stateBase.add(4).writeU8(0x80);
  stateBase.add(8).writeU8(0x22);
  stateBase.add(0x24).writeU8(0x33);
  stateBase.add(0x2c).writeU8(0x44);
  tableBuffer.writeByteArray(new Array(0x2000).fill(0));
  const unit = Memory.alloc(0x50);
  unit.writeByteArray(new Array(0x50).fill(0xcc));
  unit.add(4).writeU8(vector.unitGroupByte);
  unit.add(0x0e).writeU8(vector.status);
  try {
    callRebuildWithMarker(unit, vector.marker);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  event("selected=" + stateBase.add(0).readU8().toString() + "," +
        stateBase.add(1).readU8().toString());
  event("scope=" + stateBase.add(4).readU8().toString());
  event("matched=" + stateBase.add(8).readU8().toString());
  event("chosen=" + stateBase.add(0x24).readU8().toString());
  event("score=" + stateBase.add(0x2c).readU8().toString());
  event("table=" + relevantTable(vector.width * vector.height));
  return "name=" + vector.name + " events=" + events;
}

const callRebuildWithMarker = new NativeFunction(
    rebuildStub, "void", ["pointer", "uint"], "mscdecl");
keepAlive.push(callRebuildWithMarker);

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
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "unitGroupByte": int(row["unit_group_byte"], 16),
          "status": int(row["status"], 16),
          "affordable": int(row["affordable"], 16),
          "variant": int(row["variant"], 16),
          "marker": int(row["marker"], 16),
      })
  if not rows:
    raise ValueError("action scope rebuild vector file is empty")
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
      raise RuntimeError("action scope rebuild worker produced no snapshot")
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
        "suite": "action-scope-rebuild",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0043A28A"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action scope rebuild snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
