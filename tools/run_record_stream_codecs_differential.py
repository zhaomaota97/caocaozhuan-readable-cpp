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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "record_stream_codecs.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function bytesHex(bytes) {
  return Array.from(new Uint8Array(bytes),
                    value => value.toString(16).padStart(2, "0")).join("");
}
function objectBytes(size, fill) {
  const result = [];
  for (let index = 0; index < size; index += 1)
    result.push((fill + index * 3) & 0xff);
  return result;
}
function streamBytes(size, fill) {
  const result = [];
  for (let index = 0; index < size; index += 1)
    result.push((fill + index * 5) & 0xff);
  return result;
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

const callUnitWrite = new NativeFunction(
    address(0x44f153), "pointer", ["pointer", "pointer"], "thiscall");
const callUnitRead = new NativeFunction(
    address(0x44f384), "pointer", ["pointer", "pointer"], "thiscall");
const callClassWrite = new NativeFunction(
    address(0x442bf6), "pointer", ["pointer", "pointer"], "thiscall");
const callClassRead = new NativeFunction(
    address(0x442e26), "pointer", ["pointer", "pointer"], "thiscall");
keepAlive.push(callUnitWrite, callUnitRead, callClassWrite, callClassRead);
Interceptor.flush();

function snapshot(vector) {
  const fill = vector.fill & 0xff;
  let result = "name=" + vector.name + " ";

  {
    const object = Memory.alloc(0x520);
    const stream = Memory.alloc(0x500);
    object.writeByteArray(objectBytes(0x520, fill));
    stream.writeByteArray(streamBytes(0x500, fill));
    const end = callUnitWrite(object, stream);
    result += "unit-write:result=" + hex32(u32(end) - u32(stream)) +
        ":stream=" + bytesHex(stream.readByteArray(0x4f2)) + ";";
  }

  {
    const object = Memory.alloc(0x520);
    const stream = Memory.alloc(0x500);
    object.writeByteArray(objectBytes(0x520, fill));
    stream.writeByteArray(streamBytes(0x500, fill));
    const end = callUnitRead(object, stream);
    result += "unit-read:result=" + hex32(u32(end) - u32(stream)) +
        ":object=" + bytesHex(object.readByteArray(0x520)) + ";";
  }

  {
    const object = Memory.alloc(0x24);
    const stream = Memory.alloc(0x20);
    object.writeByteArray(objectBytes(0x24, fill));
    stream.writeByteArray(streamBytes(0x20, fill));
    const end = callClassWrite(object, stream);
    result += "class-write:result=" + hex32(u32(end) - u32(stream)) +
        ":stream=" + bytesHex(stream.readByteArray(0x1a)) + ";";
  }

  {
    const object = Memory.alloc(0x24);
    const stream = Memory.alloc(0x20);
    object.writeByteArray(objectBytes(0x24, fill));
    stream.writeByteArray(streamBytes(0x20, fill));
    const end = callClassRead(object, stream);
    result += "class-read:result=" + hex32(u32(end) - u32(stream)) +
        ":object=" + bytesHex(object.readByteArray(0x24)) + ";";
  }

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
      result.append({"name": row["name"], "fill": int(row["fill"], 16)})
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
      raise RuntimeError("record stream worker produced no snapshot")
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
        "suite": "record-stream-codecs",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": [
            "0x0044F153", "0x0044F384", "0x00442BF6", "0x00442E26"
        ],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} record stream snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
