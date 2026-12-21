#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "fixed_scene_unit_mode.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0044C658, 0x0044C74D)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const receiver = Memory.alloc(8);
let current = null;
let events = [];
let queryIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function nextQueryResult() {
  if (queryIndex < current.queryResults.length)
    return current.queryResults[queryIndex++];
  return 0;
}

const queryIdentity = new NativeCallback((object, identity) => {
  const result = nextQueryResult();
  events.push("query=0044f7d0:object=" + hex32(u32(object)) +
      ":identity=" + hex32(u32(identity)) +
      ":result=" + hex32(result) + ";");
  return result;
}, "uint", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x44f7d0), queryIdentity);
keepAlive.push(queryIdentity);

const querySecondaryIdentity = new NativeCallback((object, identity) => {
  const result = nextQueryResult();
  events.push("query=0044f860:object=" + hex32(u32(object)) +
      ":identity=" + hex32(u32(identity)) +
      ":result=" + hex32(result) + ";");
  return result;
}, "uint", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x44f860), querySecondaryIdentity);
keepAlive.push(querySecondaryIdentity);

const setModeFive = new NativeCallback((object, value) => {
  events.push("set=0044f840:object=" + hex32(u32(object)) +
      ":value=" + hex32(u32(value)) + ";");
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x44f840), setModeFive);
keepAlive.push(setModeFive);

const setModeSix = new NativeCallback((object, value) => {
  events.push("set=0044f880:object=" + hex32(u32(object)) +
      ":value=" + hex32(u32(value)) + ";");
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x44f880), setModeSix);
keepAlive.push(setModeSix);

const areaMode = new NativeCallback(
    (object, mode, second, third, fourth, maximumX, maximumY) => {
  const result = current.fallbackResult;
  events.push("area=0044c8e6:mode=" + hex32(u32(mode)) +
      ":second=" + hex32(u32(second)) +
      ":third=" + hex32(u32(third)) +
      ":fourth=" + hex32(u32(fourth)) +
      ":max_x=" + hex32(u32(maximumX)) +
      ":max_y=" + hex32(u32(maximumY)) +
      ":result=" + hex32(result) + ";");
  return result & 0xff;
}, "uint", ["pointer", "uint", "uint", "uint", "uint", "uint", "uint"],
   "thiscall");
Interceptor.replace(address(0x44c8e6), areaMode);
keepAlive.push(areaMode);
Interceptor.flush();

const evaluatePrimary = new NativeFunction(
    address(0x44c658), "uint", ["pointer"], "thiscall");
const evaluateSecondary = new NativeFunction(
    address(0x44c74d), "uint", ["pointer"], "thiscall");
keepAlive.push(evaluatePrimary, evaluateSecondary);

function snapshot(vector) {
  current = vector;
  events = [];
  queryIndex = 0;
  receiver.writeByteArray([0, vector.receiverState & 0xff, 0, 0, 0, 0, 0, 0]);
  address(0x4b2c50).writeByteArray(new Array(0x74 * 0x24).fill(0));
  for (const configuration of vector.configurations) {
    const record = address(0x4b2c50).add(configuration.index * 0x24);
    record.writeU32(configuration.identity >>> 0);
    record.add(0x0c).writeU8(configuration.type & 0xff);
  }
  const result = vector.operation === 0x44c658
      ? evaluatePrimary(receiver) : evaluateSecondary(receiver);
  return "name=" + vector.name + " return=" + hex32(result) +
      " events=" + events.join("");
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
      configurations = []
      for entry in (row["configurations"] or "").split(","):
        if not entry:
          continue
        index, kind, identity = entry.split(":")
        configurations.append({
            "index": int(index, 16),
            "type": int(kind, 16),
            "identity": int(identity, 16),
        })
      query_results = [
          int(value, 16)
          for value in (row["query_results"] or "").split(",")
          if value
      ]
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "receiverState": int(row["receiver_state"], 16),
          "configurations": configurations,
          "queryResults": query_results,
          "fallbackResult": int(row["fallback_result"], 16),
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
      raise RuntimeError("fixed-scene unit-mode worker produced no snapshot")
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

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "fixed-scene-unit-mode",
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
  print("PASS: " + str(len(vectors)) + " fixed-scene unit-mode snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
