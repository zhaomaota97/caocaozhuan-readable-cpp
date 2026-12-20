#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "scene_group_record_addition.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00401C88, 0x00401E3C)
BUFFER_SIZE = 0xFE0

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const bufferSize = __BUFFER_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hex2(value) {
  return (value & 0xff).toString(16).padStart(2, "0");
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

let current = {};
let trace = "";
let originIndex = 0;
const coordinateStorage = Memory.alloc(2);

const recordOffset = new NativeCallback(record => {
  const recordRva = address(0x4b2c50).toUInt32();
  const delta = (record.toUInt32() - recordRva) >>> 0;
  const id = Math.trunc(delta / 0x24) & 0xff;
  const coordinates = (0x1200 + originIndex) & 0xffff;
  coordinateStorage.writeU16(coordinates);
  trace += "record:id=" + hex2(id) + ";offset;";
  return coordinateStorage;
}, "pointer", ["pointer"], "thiscall");

const tileOrigin = new NativeCallback(coordinates => {
  const index = current.origins.length === 0 ? -1 : Math.min(
      originIndex * 2, current.origins.length - 2);
  trace += "origin:" + (coordinates & 0xffff).toString(16)
      .padStart(4, "0") + ";";
  originIndex += 1;
  if (index < 0) return 0n;
  const low = current.origins[index] >>> 0;
  const high = current.origins[index + 1] >>> 0;
  trace += "return=" + hex32(low) + "," + hex32(high) + ";";
  return (BigInt(high) << 32n) | BigInt(low);
}, "uint64", ["uint"], "mscdecl");

const screenWidth = new NativeCallback(() => {
  trace += "width;";
  return current.width | 0;
}, "int", ["pointer"], "thiscall");

const screenHeight = new NativeCallback(() => {
  trace += "height;";
  return current.height | 0;
}, "int", ["pointer"], "thiscall");

const addRecords = new NativeCallback((scene, count, positions) => {
  count &= 0xff;
  trace += "add:count=" + hex2(count) + ":";
  if (count !== 0) {
    trace += "first=" + hex32(positions.readS32()) + "," +
        hex32(positions.add(4).readS32()) + ":positions=";
    for (let index = 0; index < count; index += 1) {
      if (index !== 0) trace += ",";
      trace += hex32(positions.add(index * 8).readS32()) + "," +
          hex32(positions.add(index * 8 + 4).readS32());
    }
  }
  trace += ";";
  return current.addResult & 0xff;
}, "uint8", ["pointer", "uint", "pointer"], "thiscall");

keepAlive.push(recordOffset, tileOrigin, screenWidth, screenHeight, addRecords);
Interceptor.replace(address(0x403360), recordOffset);
Interceptor.replace(address(0x44fa7e), tileOrigin);
Interceptor.replace(address(0x455e44), screenWidth);
Interceptor.replace(address(0x455e6b), screenHeight);
Interceptor.replace(address(0x4019a4), addRecords);

const addGroupRecords = new NativeFunction(
    address(0x401c88), "uint", ["pointer", "uint", "pointer"], "thiscall");
const addSingleRecord = new NativeFunction(
    address(0x401e3c), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(addGroupRecords, addSingleRecord);

function makeSeed(kind) {
  const bytes = new Uint8Array(bufferSize);
  if (kind === "pattern") {
    for (let index = 0; index < bufferSize; index += 1)
      bytes[index] = (index * 37 + 11) & 0xff;
  } else {
    bytes.fill(parseInt(kind, 16));
  }
  return bytes;
}

function applyPatch(buffer, patch) {
  if (!patch) return;
  for (const token of patch.split(";")) {
    const fields = token.split(":");
    if (fields.length !== 3) continue;
    const offset = parseInt(fields[0], 16);
    const length = parseInt(fields[1], 16);
    const value = fields[2];
    for (let index = 0; index < length; index += 1)
      buffer.add(offset + index).writeU8(
          parseInt(value.slice(index * 2, index * 2 + 2), 16));
  }
}

function encode(buffer) {
  const bytes = new Uint8Array(buffer.readByteArray(bufferSize));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  const fields = vector.parameter.split(":");
  const origins = fields[1]
      ? fields[1].split(",").map(value => parseInt(value, 16) >>> 0) : [];
  current = {
    origins: origins,
    width: parseInt(fields[2], 16) | 0,
    height: parseInt(fields[3], 16) | 0,
    addResult: parseInt(fields[4], 16) & 0xff,
  };
  trace = "";
  originIndex = 0;
  const buffer = Memory.alloc(bufferSize);
  buffer.writeByteArray(makeSeed(vector.seed));
  applyPatch(buffer, vector.argument);
  let result = 0;
  if (vector.operation === 0x401c88) {
    result = addGroupRecords(
        buffer, parseInt(fields[0], 16), buffer.add(0xe00));
  } else if (vector.operation === 0x401e3c) {
    result = addSingleRecord(buffer, parseInt(fields[0], 16));
  } else {
    throw new Error("unsupported scene group operation");
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " buffer=" + encode(buffer) + " trace=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
"""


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
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "seed": row["seed"],
          "argument": row.get("argument", ""),
          "parameter": row.get("parameter", ""),
      })
  return vectors


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError("Frida is required for native differential tests") from error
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
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
          "__BUFFER_SIZE__", hex(BUFFER_SIZE))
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
      raise RuntimeError("scene group worker produced no snapshot")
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
        mismatch = next((offset for offset, (left, right) in
                         enumerate(zip(actual, expected)) if left != right),
                        min(len(actual), len(expected)))
        start = max(0, mismatch - 80)
        print("character " + str(mismatch))
        print("C++:    " + actual[start:mismatch + 160] + "...")
        print("native: " + expected[start:mismatch + 160] + "...")
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "scene-group-record-addition",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " scene group record addition snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
