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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_world_transition.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0042A054

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const records = address(0x49cf68);
const sentinel = address(0x49efa8);
const container = Memory.alloc(0x1200);
let current = null;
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
function recordOffset(pointer) {
  return pointer.sub(records).toUInt32();
}
function fieldCallback(offset) {
  return new NativeCallback(record => {
    const value = record.add(offset).readU16();
    event("read:" + hex(recordOffset(record), 4) + ":" +
          hex(offset, 2) + ":" + hex(value, 4));
    return value;
  }, "uint16", ["pointer"], "mscdecl");
}

muteNativeAudioImports();

const readScene = new NativeCallback(object => {
  event("index:" + hex(current.sceneByte, 2));
  return current.sceneByte;
}, "uint8", ["pointer"], "mscdecl");
replaceThiscall(0x418e10, readScene, 0);

const containerExtent = new NativeCallback((object, offset, first, count) => {
  event("container:" + hex(object, 8) + ":" + hex(offset, 3) + ":" +
        hex(first, 2) + ":" + hex(count, 2));
  return container;
}, "pointer", ["pointer", "uint32", "uint32", "uint32"], "mscdecl");
replaceThiscall(0x47fa40, containerExtent, 3);

const recordAt = new NativeCallback(index => {
  event("record:" + hex(index, 4));
  return records.add(index * 0x40);
}, "pointer", ["uint16"], "mscdecl");
replaceCdecl(0x426aa8, recordAt, 1);

const unpack = new NativeCallback((destination, source) => {
  event("unpack:" + hex(source.sub(container).toUInt32(), 4) + ":" +
        hex(recordOffset(destination), 4));
  destination.writeByteArray(source.readByteArray(0x24));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
replaceThiscall(0x42a5c3, unpack, 1);

const readMarker = fieldCallback(0x28);
const readIdentifier = fieldCallback(0x3a);
const readZero = fieldCallback(0x00);
const read2c = fieldCallback(0x2c);
const read2e = fieldCallback(0x2e);
const read0e = fieldCallback(0x0e);
const read0c = fieldCallback(0x0c);
const read0a = fieldCallback(0x0a);
const read08 = fieldCallback(0x08);
const read06 = fieldCallback(0x06);
const read04 = fieldCallback(0x04);
replaceThiscall(0x418e50, readMarker, 0);
replaceThiscall(0x42ac90, readIdentifier, 0);
replaceThiscall(0x42a990, readZero, 0);
replaceThiscall(0x42aff0, read2c, 0);
replaceThiscall(0x42af70, read2e, 0);
replaceThiscall(0x42afd0, read0e, 0);
replaceThiscall(0x42ad10, read0c, 0);
replaceThiscall(0x42acf0, read0a, 0);
replaceThiscall(0x42adf0, read08, 0);
replaceThiscall(0x42add0, read06, 0);
replaceThiscall(0x42aa20, read04, 0);

const clearMarker = new NativeCallback(record => {
  event("clear:" + hex(recordOffset(record), 4) + ":28");
  record.add(0x28).writeU16(0);
}, "void", ["pointer"], "mscdecl");
replaceThiscall(0x42abf0, clearMarker, 0);

const highNibble = new NativeCallback(value => {
  const normalized = value & 0xffff;
  const result = normalized & 0xf000;
  event("nibble:" + hex(normalized, 4) + ":" + hex(result, 4));
  return result;
}, "uint32", ["uint32"], "mscdecl");
replaceCdecl(0x4268aa, highNibble, 1);

const create = new NativeCallback(
    (identifier, field04, field06, field08, field0a, field0c, field0e,
     field2e, field2c) => {
  event("create:" + hex(identifier, 4) + ":" + hex(field04, 4) + ":" +
        hex(field06, 4) + ":" + hex(field08, 4) + ":" +
        hex(field0a, 4) + ":" + hex(field0c, 4) + ":" +
        hex(field0e, 4) + ":" + hex(field2e, 4) + ":" +
        hex(field2c, 4));
  return (identifier + field04 * 3 + field06 * 5 + field08 * 7) & 0x7f;
}, "uint32",
  ["uint16", "uint16", "uint16", "uint16", "uint16", "uint16", "uint16",
   "uint16", "uint16"], "mscdecl");
replaceCdecl(0x428eb0, create, 9);

const switchMode = new NativeCallback(mode => {
  event("switch:" + hex(mode, 4));
}, "void", ["uint16"], "mscdecl");
replaceCdecl(0x42739b, switchMode, 1);

const renderStatus = new NativeCallback(() => event("render"), "void", [],
                                       "mscdecl");
replaceCdecl(0x4281b3, renderStatus, 0);
const restorePalette = new NativeCallback(() => event("palette"), "void", [],
                                          "mscdecl");
replaceCdecl(0x41e405, restorePalette, 0);

const renderAction = new NativeCallback(text => {
  event("action:" + (text.equals(address(0x4a1128)) ? "004a1128" : "bad"));
}, "void", ["pointer"], "mscdecl");
replaceCdecl(0x47650f, renderAction, 1);
const renderNotice = new NativeCallback(text => {
  event("notice:" + (text.equals(address(0x4b0758)) ? "004b0758" : "bad"));
}, "void", ["pointer"], "mscdecl");
replaceCdecl(0x476612, renderNotice, 1);

const titleAction = new NativeCallback((mode, argumentsPointer) => {
  const label = argumentsPointer.equals(address(0x4b0758)) ? "004b0758" : "bad";
  event("title:" + hex(mode, 2) + ":" + label);
  return 0x55;
}, "uint32", ["uint32", "pointer"], "mscdecl");
replaceCdecl(0x42f699, titleAction, 2);

const initializeWindows = new NativeCallback((object, wait) => {
  event("windows:" + hex(object, 8) + ":" + hex(wait, 8));
}, "void", ["pointer", "int32"], "mscdecl");
replaceThiscall(0x419d22, initializeWindows, 1);

const target = new NativeFunction(address(0x42a054), "void", [], "mscdecl");
keepAlive.push(target);
const rows = [];

for (const vector of vectors) {
  current = vector;
  trace = "";
  address(0x4aab94).writeU8(vector.mode);

  const containerSeed = new Uint8Array(0x1200);
  for (let index = 0; index < containerSeed.length; index++) {
    containerSeed[index] = vector.pattern === 5 ? 0
        : vector.pattern === 6 ? 0xff
        : (index * 29 + 7) & 0xff;
  }
  container.writeByteArray(containerSeed);

  for (let recordIndex = 0; recordIndex < 0x80; recordIndex++) {
    const record = records.add(recordIndex * 0x40);
    for (let offset = 0; offset < 0x40; offset++) {
      record.add(offset).writeU8(vector.pattern === 5 ? 0
          : vector.pattern === 6 ? 0xff
          : (recordIndex * 37 + offset * 11) & 0xff);
    }
    let marker = 0;
    let identifier = 0x0005 + recordIndex;
    if (vector.pattern === 1) {
      marker = 0x8001;
      identifier = 0x1000 | recordIndex;
    } else if (vector.pattern === 2 && (recordIndex & 1) === 0) {
      marker = 0x8001;
      identifier = 0x1000 | recordIndex;
    } else if (vector.pattern === 3 &&
               (recordIndex === 0 || recordIndex === 1 ||
                recordIndex === 127)) {
      marker = 0x8001;
      identifier = 0x1000 | recordIndex;
    } else if (vector.pattern === 4) {
      marker = 0x8001;
      identifier = recordIndex % 3 === 0 ? 0x1abc : 0x0abc;
    }
    record.add(0x28).writeU16(marker);
    record.add(0x3a).writeU16(identifier);
  }
  const sentinelSeed = new Uint8Array(0x40);
  for (let index = 0; index < sentinelSeed.length; index++) {
    sentinelSeed[index] = (index * 17 + 0x31) & 0xff;
  }
  sentinel.writeByteArray(sentinelSeed);
  const actionSeed = new Uint8Array(0x16);
  const noticeSeed = new Uint8Array(0x16);
  for (let index = 0; index < actionSeed.length; index++) {
    actionSeed[index] = (index * 3 + 0x41) & 0xff;
    noticeSeed[index] = (index * 5 + 0x51) & 0xff;
  }
  address(0x4a1128).writeByteArray(actionSeed);
  address(0x4b0758).writeByteArray(noticeSeed);

  target();
  rows.push("case=" + vector.name + " mode=" +
      hex(address(0x4aab94).readU8(), 2) + " sentinel=" +
      hex(checksum(sentinel, 0x40), 8) + " records=" +
      hex(checksum(records, 0x2000), 8) + " container=" +
      hex(checksum(container, 0x1200), 8) + " action=" +
      hex(checksum(address(0x4a1128), 0x16), 8) + " notice=" +
      hex(checksum(address(0x4b0758), 0x16), 8) + " trace=" + trace);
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
          "sceneByte": int(row["scene_byte"], 16),
          "pattern": int(row["pattern"], 16),
      })
  if not vectors:
    raise ValueError("status world transition vector file is empty")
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
      raise RuntimeError("status world transition worker produced no snapshot")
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
        print("C++:    " + actual[start:difference + 160])
        print("native: " + expected[start:difference + 160])
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "status-world-transition",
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
  print("PASS: " + str(len(vectors)) +
        " status world transition snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
