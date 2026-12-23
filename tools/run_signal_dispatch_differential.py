#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "signal_dispatch.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00484C60,)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function u32(rva) { return address(rva).readU32(); }
function writeU32(rva, value) { address(rva).writeU32(value >>> 0); }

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
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const handlerA = new NativeCallback((signal) => {
  events += "handler:A:" + hex32(signal) + ";";
  return 0;
}, "uint", ["uint"], "mscdecl");

const handlerB = new NativeCallback((signal, signalContext) => {
  events += "handler:B:" + hex32(signal) + ":" +
      hex32(signalContext) + ";";
  return 0;
}, "uint", ["uint", "uint"], "mscdecl");

keepAlive.push(handlerA, handlerB);

function handlerPointer(name) {
  if (name === "A") return handlerA;
  if (name === "B") return handlerB;
  if (name === "1") return ptr(1);
  return ptr(0);
}

function handlerState(value) {
  if (value.equals(ptr(0))) return "zero";
  if (value.equals(ptr(1))) return "one";
  if (value.equals(handlerA)) return "callback-a";
  if (value.equals(handlerB)) return "callback-b";
  return hex32(value.toUInt32());
}

function directSlot(signal) {
  if (signal === 2) return 0x004bd030;
  if (signal === 21) return 0x004bd034;
  if (signal === 22) return 0x004bd038;
  if (signal === 15) return 0x004bd03c;
  return 0;
}

function formatRecords() {
  let output = "";
  for (let index = 0; index < 10; index += 1) {
    if (index !== 0) output += ",";
    const base = address(0x0048f348 + index * 12);
    output += hex32(base.readU32()) + ":" +
        hex32(base.add(4).readU32()) + ":" +
        handlerState(base.add(8).readPointer());
  }
  return output;
}

const dispatchFunction = new NativeFunction(
    address(0x00484c60), "uint", ["uint"], "mscdecl");
const rows = [];

for (const vector of vectors) {
  try {
  current = vector;
  events = "";
  writeU32(0x004bccd4, vector.active_signal);
  writeU32(0x0048f3cc, vector.signal_context);
  writeU32(0x0048f3c0, vector.record_first);
  writeU32(0x0048f3c4, vector.record_count);
  writeU32(0x0048f3c8, vector.registered_count);
  for (let index = 0; index < 10; index += 1) {
    const base = address(0x0048f348 + index * 12);
    base.writeU32(0x1000 + index);
    base.add(4).writeU32(0x2000 + index);
    base.add(8).writeU32(0x3000 + index);
  }
  address(0x004bd030).writePointer(ptr(0));
  address(0x004bd034).writePointer(ptr(0));
  address(0x004bd038).writePointer(ptr(0));
  address(0x004bd03c).writePointer(ptr(0));

  const handler = handlerPointer(vector.handler_initial);
  if (vector.handler_mode === "direct") {
    const slot = directSlot(vector.signal);
    if (slot !== 0) address(slot).writePointer(handler);
  } else if (vector.handler_mode === "registered") {
    const base = address(0x0048f348 + vector.record_index * 12);
    base.add(4).writeU32(vector.signal);
    base.add(8).writePointer(handler);
  }

  const result = dispatchFunction(vector.signal) >>> 0;
  const slots = [
    address(0x004bd030), address(0x004bd034),
    address(0x004bd038), address(0x004bd03c),
  ].map((slot) => handlerState(slot.readPointer())).join(",");
  let row = "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events +
      " active=" + hex32(u32(0x004bccd4)) +
      " context=" + hex32(u32(0x0048f3cc)) +
      " first=" + hex32(u32(0x0048f3c0)) +
      " count=" + hex32(u32(0x0048f3c4)) +
      " registered-count=" + hex32(u32(0x0048f3c8)) +
      " slots=" + slots + " records=" + formatRecords();
  rows.push(row);
  } catch (error) {
    throw new Error(vector.name + ": " + error.stack);
  }
}

send({rows: rows});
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
          "signal": int(row["signal"], 16),
          "handler_mode": row["handler_mode"],
          "handler_initial": row["handler_initial"],
          "active_signal": int(row["active_signal"], 16),
          "signal_context": int(row["signal_context"], 16),
          "record_first": int(row["record_first"], 16),
          "record_count": int(row["record_count"], 16),
          "record_index": int(row["record_index"], 16),
          "registered_count": int(row["registered_count"], 16),
          "expected": "result=" + row["expected"].split("result=", 1)[1],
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
    elif message.get("type") == "send":
      payloads.append(message.get("payload", {}))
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
      raise RuntimeError("signal dispatch worker produced no snapshot")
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
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  for vector, row in zip(vectors, cxx_rows):
    expected = "name=" + vector["name"] + " " + vector["expected"]
    if row != expected:
      print("vector expectation mismatch: " + vector["name"])
      print("actual:   " + row)
      print("expected: " + expected)
      return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "signal-dispatch",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{address:08X}" for address in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " signal dispatch snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
