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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_battle_layout.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0042739B

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const records = address(0x49cf68);
const table = address(0x49cef8);
let current = null;
let createCalls = 0;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (typeof value === "number" ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(width, "0");
}
function event(text) {
  if (trace.length !== 0) trace += "/";
  trace += text;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}
function replaceCdecl(rva, callback, argumentCount) {
  Interceptor.replace(address(rva),
                      makeCdeclCallbackWrapper(callback, argumentCount));
}
function replaceThiscall(rva, callback, argumentCount) {
  Interceptor.replace(address(rva),
                      makeThiscallCallbackWrapper(callback, argumentCount));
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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}
function checksum(pointer, size) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < size; index++) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash;
}
function pointerLabel(pointer) {
  if (!pointer.isNull() && pointer.compare(table) >= 0 &&
      pointer.compare(table.add(0x70)) < 0) {
    return "t" + hex(pointer.sub(table).toUInt32(), 2);
  }
  if (!pointer.isNull() && pointer.compare(records) >= 0 &&
      pointer.compare(records.add(0x2040)) < 0) {
    return "r" + hex(pointer.sub(records).toUInt32(), 4);
  }
  return "x" + hex(pointer, 8);
}
function tileValue(column, row, layer) {
  const codes = [0xf100, 0xf200, 0xf300, 0xf400, 0xf500, 0xf600,
                 0xf700, 0xf800, 0xf900, 0xf000, 0xfa00];
  switch (current.tilePattern) {
    case 0: return 0xf100;
    case 1: return 0xf900;
    case 2: return codes[(column * 3 + row * 5 + layer * 7) % codes.length];
    case 3: return 0xf100 + ((column + row * 2 + layer * 3) & 7) * 0x100;
    case 4: return 0xf000 + ((column + row * 2 + layer * 3) & 1) * 0xa00;
    case 5: return 0xf3ff;
    default: return 0xffff;
  }
}

muteNativeAudioImports();

const fillBytes = new NativeCallback((output, count, value) => {
  event("fill:" + pointerLabel(output) + ":" + hex(count, 4) + ":" +
        hex(value, 2));
  output.writeByteArray(new Uint8Array(count).fill(value));
}, "void", ["pointer", "uint32", "uint8"], "mscdecl");
replaceCdecl(0x426a3c, fillBytes, 3);

const readMapWord = new NativeCallback(offset => {
  let value;
  if (offset === 6) value = current.levels;
  else if (offset === 4) value = current.rows;
  else if (offset === 2) value = current.columns;
  else value = (offset * 17 + 3) & 0xffff;
  event("mapword:" + hex(offset, 2) + ":" + hex(value, 4));
  return value;
}, "uint16", ["uint32"], "mscdecl");
replaceCdecl(0x426bb6, readMapWord, 1);

const mapTileValue = new NativeCallback((column, row, layer) => {
  const value = tileValue(column, row, layer);
  event("tile:" + hex(column, 2) + ":" + hex(row, 2) + ":" +
        hex(layer, 2) + ":" + hex(value, 4));
  return value;
}, "uint16", ["uint16", "uint16", "uint16"], "mscdecl");
replaceCdecl(0x4270d3, mapTileValue, 3);

const createRecord = new NativeCallback((identifier, type) => {
  const call = createCalls++;
  let record = records.add((call % 0x80) * 0x40);
  if (current.createPattern === 1 || (current.createPattern === 2 && call === 1)) {
    record = records.add(0x80 * 0x40);
  }
  event("create:" + hex(identifier, 4) + ":" + hex(type, 2) + ":" +
        pointerLabel(record));
  return record;
}, "pointer", ["uint16", "uint16"], "mscdecl");
replaceCdecl(0x426db2, createRecord, 2);

const recordAt = new NativeCallback(index => {
  const record = records.add(index * 0x40);
  event("record:" + hex(index, 2) + ":" + pointerLabel(record));
  return record;
}, "pointer", ["uint16"], "mscdecl");
replaceCdecl(0x426aa8, recordAt, 1);

const initializeRecord = new NativeCallback(
    (identifier, column, row, layer, field0a, field0c, field0e,
     field2e, templateIndex, record) => {
  event("init:" + hex(identifier, 4) + ":" + hex(column, 2) + ":" +
        hex(row, 2) + ":" + hex(layer, 2) + ":" + hex(field0a, 2) +
        ":" + hex(field0c, 2) + ":" + hex(field0e, 2) + ":" +
        hex(field2e, 2) + ":" + hex(templateIndex, 2) + ":" +
        pointerLabel(record));
  return 0x77;
}, "uint32",
  ["uint16", "uint16", "uint16", "uint16", "uint16", "uint16", "uint16",
   "uint16", "uint16", "pointer"], "mscdecl");
replaceCdecl(0x428c1e, initializeRecord, 10);

const transformCoordinates = new NativeCallback((first, second, argument) => {
  const originalFirst = first.readU16();
  const originalSecond = second.readU16();
  first.writeU16((originalFirst * 3 + originalSecond + argument) & 0xffff);
  second.writeU16((originalFirst + originalSecond * 2 - argument) & 0xffff);
  event("transform:" + hex(originalFirst, 4) + ":" +
        hex(originalSecond, 4) + ":" + hex(argument, 2) + ":" +
        hex(first.readU16(), 4) + ":" + hex(second.readU16(), 4));
}, "void", ["pointer", "pointer", "uint16"], "mscdecl");
replaceCdecl(0x4272c5, transformCoordinates, 3);

const setWordBits = new NativeCallback((object, value, mask) => {
  const original = object.readU16();
  object.writeU16((original & ~mask) | (value & mask));
  event("bits:" + pointerLabel(object) + ":" + hex(value, 4) + ":" +
        hex(mask, 4));
}, "void", ["pointer", "uint32", "uint32"], "mscdecl");
replaceThiscall(0x42a9b0, setWordBits, 2);

function makeStoreCallback(rva, name, offset) {
  const callback = new NativeCallback((object, value) => {
    const normalized = value & 0xffff;
    object.add(offset).writeU16(normalized);
    event(name + ":" + pointerLabel(object) + ":" + hex(normalized, 4));
  }, "void", ["pointer", "uint32"], "mscdecl");
  keepAlive.push(callback);
  replaceThiscall(rva, callback, 1);
}
makeStoreCallback(0x42ac50, "2ac50", 0x02);
makeStoreCallback(0x42ad90, "2ad90", 0x04);
makeStoreCallback(0x42adb0, "2adb0", 0x06);
makeStoreCallback(0x42aa40, "2aa40", 0x08);
makeStoreCallback(0x42acd0, "2acd0", 0x0a);
makeStoreCallback(0x42aa60, "2aa60", 0x0c);

const readWord = new NativeCallback(object => {
  const value = object.readU16();
  event("read:" + pointerLabel(object) + ":" + hex(value, 4));
  return value;
}, "uint16", ["pointer"], "mscdecl");
replaceThiscall(0x42a990, readWord, 0);

const target = new NativeFunction(address(0x42739b), "void", ["uint16"],
                                  "mscdecl");
keepAlive.push(target);
const rows = [];

for (const vector of vectors) {
  current = vector;
  createCalls = 0;
  trace = "";
  const recordSeed = new Uint8Array(0x2040);
  for (let index = 0; index < recordSeed.length; index++) {
    recordSeed[index] = (index * 13 + 9) & 0xff;
  }
  records.writeByteArray(recordSeed);
  const tableSeed = new Uint8Array(0x70);
  for (let index = 0; index < tableSeed.length; index++) {
    tableSeed[index] = (index * 17 + 5) & 0xff;
  }
  table.writeByteArray(tableSeed);
  target(vector.mode);
  rows.push("case=" + vector.name + " table=" +
      hex(checksum(table, 0x70), 8) + " records=" +
      hex(checksum(records, 0x2040), 8) + " trace=" + trace);
}

send({rows: rows});
'''


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise ValueError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter=chr(9)):
      vectors.append({
          "name": row["case"],
          "mode": int(row["mode"], 16),
          "levels": int(row["levels"], 16),
          "rows": int(row["rows"], 16),
          "columns": int(row["columns"], 16),
          "tilePattern": int(row["tile_pattern"], 16),
          "createPattern": int(row["create_pattern"], 16),
      })
  if not vectors:
    raise ValueError("status battle layout vector file is empty")
  return vectors


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
      else:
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
    if not finished.wait(45):
      raise RuntimeError("status battle layout worker produced no snapshot")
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
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at vector " + str(index))
        difference = next(
            (offset for offset, (left, right) in enumerate(zip(actual, expected))
             if left != right), min(len(actual), len(expected)))
        start = max(0, difference - 80)
        print("length: C++=" + str(len(actual)) +
              " native=" + str(len(expected)))
        print("offset: " + str(difference))
        print("C++:    " + actual[start:difference + 320])
        print("native: " + expected[start:difference + 320])
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "status-battle-layout",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " status battle layout snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
