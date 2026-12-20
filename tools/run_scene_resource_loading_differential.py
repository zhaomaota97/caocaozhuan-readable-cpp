#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "scene_resource_loading.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x004016AB, 0x004032B0, 0x0041FB35, 0x0041FC89,
              0x004192C5, 0x00401000, 0x004032D0, 0x004014F8)
BUFFER_SIZE = 0xFE0

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const bufferSize = __BUFFER_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }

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

let config = {};
let trace = "";

const destroyScene = new NativeCallback(function() {
  trace += "destroy-scene;";
}, "void", ["pointer"], "thiscall");
const initializeRecord = new NativeCallback(function(resource) {
  trace += "initialize-record;";
  return resource;
}, "pointer", ["pointer"], "thiscall");
const openResource = new NativeCallback(function(resource, path) {
  trace += "open:path=" + hex32(path.toUInt32()) +
      ":result=" + hex32(config.open) + ";";
  return config.open >>> 0;
}, "uint", ["pointer", "pointer"], "thiscall");
const decodeResource = new NativeCallback(function(resource, index, output) {
  trace += "decode:index=" + hex32(index) +
      ":output=" + hex32(output.toUInt32()) +
      ":result=" + hex32(config.decode) + ";";
  return config.decode >>> 0;
}, "uint", ["pointer", "uint", "pointer"], "thiscall");
const closeResource = new NativeCallback(function() {
  trace += "close:result=" + hex32(config.close) + ";";
  return config.close >>> 0;
}, "uint", ["pointer"], "thiscall");
const initializeLayout = new NativeCallback(function(scene, output) {
  trace += "initialize-layout:output=" + hex32(output.toUInt32()) +
      ":result=" + hex32(config.layout) + ";";
  return config.layout >>> 0;
}, "uint", ["pointer", "pointer"], "thiscall");
const destroyRecord = new NativeCallback(function() {
  trace += "destroy-record;";
}, "void", ["pointer"], "thiscall");
keepAlive.push(destroyScene, initializeRecord, openResource, decodeResource,
               closeResource, initializeLayout, destroyRecord);
Interceptor.replace(address(0x4016ab), destroyScene);
Interceptor.replace(address(0x4032b0), initializeRecord);
Interceptor.replace(address(0x41fb35), openResource);
Interceptor.replace(address(0x41fc89), decodeResource);
Interceptor.replace(address(0x4192c5), closeResource);
Interceptor.replace(address(0x401000), initializeLayout);
Interceptor.replace(address(0x4032d0), destroyRecord);

const loadResource = new NativeFunction(
    address(0x4014f8), "uint",
    ["pointer", "pointer", "uint", "uint", "uint"], "thiscall");
keepAlive.push(loadResource);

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
  const fields = vector.parameter.split(":").map(value => parseInt(value, 16));
  config = {
    open: fields[0], decode: fields[1], close: fields[2],
    layout: fields[3], index: fields[4], output: fields[5],
    limit: fields[6], path: fields[7]
  };
  trace = "";
  const buffer = Memory.alloc(bufferSize);
  buffer.writeByteArray(makeSeed(vector.seed));
  applyPatch(buffer, vector.argument);
  const result = loadResource(
      buffer, ptr(config.path), config.index, config.output, config.limit);
  return "name=" + vector.name + " result=" + hex32(result >>> 0) +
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
      raise RuntimeError("scene resource worker produced no snapshot")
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
      "suite": "scene-resource-loading",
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
        " scene resource loading snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
