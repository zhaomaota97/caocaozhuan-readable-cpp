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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "state_stream_persistence.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function bytesHex(bytes) {
  return Array.from(new Uint8Array(bytes),
                    value => value.toString(16).padStart(2, "0")).join("");
}
function fillArray(size, callback) {
  const result = [];
  for (let index = 0; index < size; index += 1) result.push(callback(index));
  return result;
}

function makeThiscallCallbackWrapper(
    callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount !== 0) code.push(0xc2, stackArgumentCount * 4, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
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

muteNativeAudioImports();

const cursorCallback = new NativeCallback(cursor => {
  current.events += "update=" + hex32(cursor) + ";";
}, "void", ["int"], "mscdecl");

const lookupCallback = new NativeCallback(
    (container, offset, first, count) => {
      const containerAddress = u32(container);
      if (containerAddress === u32(address(0x4af490)))
        return current.stream.add(offset);
      if (containerAddress === u32(address(0x4aeb38)))
        return current.map.add(offset);
      return ptr(0);
    }, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const readCallback = new NativeCallback((file, offset, buffer, bytes) => {
  current.events += "read=" + hex32(offset) + ":" + hex32(bytes) + ";";
  buffer.writeByteArray(current.input.readByteArray(bytes));
  return bytes;
}, "uint", ["pointer", "uint", "pointer", "uint"], "mscdecl");

const writeCallback = new NativeCallback((file, offset, buffer, bytes) => {
  current.events += "write=" + hex32(offset) + ":" + hex32(bytes) + ";";
  return bytes;
}, "uint", ["pointer", "uint", "pointer", "uint"], "mscdecl");

keepAlive.push(cursorCallback, lookupCallback, readCallback, writeCallback);
Interceptor.replace(address(0x42b81b),
                    makeCdeclCallbackWrapper(cursorCallback, 1));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookupCallback, 3));
Interceptor.replace(address(0x419184),
                    makeThiscallCallbackWrapper(readCallback, 3));
Interceptor.replace(address(0x41929a),
                    makeThiscallCallbackWrapper(writeCallback, 3));

const callWrite = new NativeFunction(
    address(0x44f5be), "void", ["pointer", "pointer"], "thiscall");
const callRead = new NativeFunction(
    address(0x44f6e6), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(callWrite, callRead);
Interceptor.flush();

const titleTarget = address(0x496ca0);
Memory.protect(titleTarget, 16, "rw-");
titleTarget.writeUtf8String("hero");
const recordByteTarget = address(0x4a1b94);
Memory.protect(recordByteTarget, 1, "rw-");
const classRecordTarget = address(0x4b2c50);
Memory.protect(classRecordTarget, 0x73 * 0x24, "rw-");

function seedRecords(fill) {
  classRecordTarget.writeByteArray(
      fillArray(0x73 * 0x24, index => (fill + index * 9) & 0xff));
}

function snapshot(vector) {
  const fill = vector.fill & 0xff;
  current = {
    stream: Memory.alloc(0x5000),
    map: Memory.alloc(0x19000),
    input: Memory.alloc(0x5000),
    events: "",
  };
  recordByteTarget.writeU8(vector.record & 0xff);

  let result = "name=" + vector.name + " ";
  const object = Memory.alloc(0x520);
  object.writeByteArray(
      fillArray(0x520, index => (fill + index * 3) & 0xff));
  seedRecords(fill);
  current.stream.writeByteArray(new Array(0x5000).fill(0xcc));
  current.map.writeByteArray(new Array(0x19000).fill(0xcc));
  callWrite(object, ptr(0));
  result += "save:" + current.events + "stream=" +
      bytesHex(current.stream.readByteArray(0x1703)) + ";map=" +
      bytesHex(current.map.add(0xc80).readByteArray(0x640)) + ";";

  const loadObject = Memory.alloc(0x520);
  loadObject.writeByteArray(
      fillArray(0x520, index => (fill + index * 3) & 0xff));
  seedRecords(fill);
  current.input.writeByteArray(
      fillArray(0x5000, index => (fill + index * 7) & 0xff));
  current.stream.writeByteArray(current.input.readByteArray(0x5000));
  current.map.writeByteArray(new Array(0x19000).fill(0xdd));
  current.events = "";
  callRead(loadObject, ptr(0));
  result += "load:" + current.events + "object=" +
      bytesHex(loadObject.readByteArray(0x520)) + ";classes=" +
      bytesHex(classRecordTarget.readByteArray(0x73 * 0x24)) + ";stream=" +
      bytesHex(current.stream.readByteArray(0x1703)) + ";map=" +
      bytesHex(current.map.add(0xc80).readByteArray(0x640)) + ";";
  return result;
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
          "fill": int(row["fill"], 16),
          "record": int(row["record"], 16),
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
      raise RuntimeError("state stream worker produced no snapshot")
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
        mismatch = next((position for position, pair in enumerate(zip(
            expected, actual)) if pair[0] != pair[1]), min(len(expected),
                                                            len(actual)))
        print(f"mismatch at row {index}, character {mismatch}:")
        print(f"C++={expected[max(0, mismatch - 80):mismatch + 160]!r}")
        print(f"native={actual[max(0, mismatch - 80):mismatch + 160]!r}")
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
        "suite": "state-stream-persistence",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0044F6E6", "0x0044F5BE"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} state stream snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
