#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_object_initialization.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00401000, 0x00401386, 0x004017AF, 0x004018BD, 0x004019A4,
              0x004033B0, 0x00401265, 0x00403510)
BUFFER_SIZE = 0xFE0
ARGUMENT_SIZE = 0x40000

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const bufferSize = __BUFFER_SIZE__;
const argumentSize = __ARGUMENT_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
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

const functions = {
  0x401000: new NativeFunction(
      address(0x401000), "uint", ["pointer", "pointer"], "thiscall"),
  0x401386: new NativeFunction(
      address(0x401386), "uint", ["pointer", "uint"], "thiscall"),
  0x4017af: new NativeFunction(
      address(0x4017af), "void", ["pointer"], "fastcall"),
  0x4018bd: new NativeFunction(
      address(0x4018bd), "void", ["pointer"], "fastcall"),
  0x4019a4: new NativeFunction(
      address(0x4019a4), "uint",
      ["pointer", "uint", "pointer"], "thiscall"),
  0x4033b0: new NativeFunction(
      address(0x4033b0), "pointer", ["pointer"], "fastcall"),
  0x401265: new NativeFunction(
      address(0x401265), "pointer", ["pointer"], "fastcall"),
  0x403510: new NativeFunction(
      address(0x403510), "pointer", ["pointer"], "fastcall"),
};
keepAlive.push(...Object.values(functions));

let registrationTrace = "";
let registrationRetryResult = 0;
let registrationAllocationResult = 0;
let registrationAllocationResults = [];
let registrationAllocationIndex = 0;
const swapRetry = new NativeCallback(value => {
  registrationTrace += "swap-" + value + ";";
  return registrationRetryResult >>> 0;
}, "uint", ["uint"], "mscdecl");
const allocate = new NativeCallback(size => {
  registrationTrace += "allocate-" + size + ";";
  if (registrationAllocationResults.length === 0)
    return registrationAllocationResult >>> 0;
  const index = Math.min(
      registrationAllocationIndex, registrationAllocationResults.length - 1);
  registrationAllocationIndex += 1;
  return registrationAllocationResults[index] >>> 0;
}, "uint", ["uint"], "mscdecl");
keepAlive.push(swapRetry, allocate);
Interceptor.replace(address(0x480ff0), swapRetry);
Interceptor.replace(address(0x480fe0), allocate);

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

function encode(buffer) {
  const bytes = new Uint8Array(buffer.readByteArray(bufferSize));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function makeArgument(argument) {
  const bytes = new Uint8Array(argumentSize);
  for (let index = 0; index < bytes.length; index += 1)
    bytes[index] = (index * 53 + 7) & 0xff;
  const descriptor = argument || "";
  for (let index = 0; index * 2 < descriptor.length; index += 1)
    bytes[index] = parseInt(descriptor.slice(index * 2, index * 2 + 2), 16);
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

function normalizePointerSlots(buffer, base) {
  const tables = [0x014, 0x0b4, 0x154, 0x1f4];
  const written = new Uint8Array(bufferSize / 4);
  for (let table = 0; table < tables.length; table += 1) {
    const count = buffer.add(table).readU8();
    for (let index = 0; index < count; index += 1)
      written[tables[table] / 4 + index] = 1;
  }
  for (let index = 0; index < written.length; index += 1) {
    if (!written[index]) continue;
    const field = buffer.add(index * 4);
    field.writeU32((field.readU32() - base) >>> 0);
  }
}

function snapshot(vector) {
  const buffer = Memory.alloc(bufferSize);
  buffer.writeByteArray(makeSeed(vector.seed));
  if (vector.operation !== 0x401000 && vector.operation !== 0x401386)
    applyPatch(buffer, vector.argument);
  let resultValue;
  let traceSuffix = "";
  if (vector.operation === 0x401386) {
    const fields = vector.argument.split(":").map(value => parseInt(value, 16));
    registrationTrace = "";
    registrationAllocationResults = [];
    registrationAllocationIndex = 0;
    registrationRetryResult = fields[1];
    registrationAllocationResult = fields[2];
    resultValue = functions[vector.operation](buffer, fields[0]) >>> 0;
    traceSuffix = " trace=" + registrationTrace;
  } else if (vector.operation === 0x4017af) {
    functions[vector.operation](buffer);
    resultValue = 0;
  } else if (vector.operation === 0x4018bd) {
    functions[vector.operation](buffer);
    resultValue = 0;
  } else if (vector.operation === 0x4019a4) {
    const fields = vector.parameter.split(":");
    registrationTrace = "";
    registrationRetryResult = parseInt(fields[1], 16);
    registrationAllocationResults = fields[2]
        ? fields[2].split(",").map(value => parseInt(value, 16)) : [];
    registrationAllocationIndex = 0;
    resultValue = functions[vector.operation](
        buffer, parseInt(fields[0], 16), buffer.add(0xe00)) & 0xff;
    traceSuffix = " trace=" + registrationTrace;
  } else if (vector.operation === 0x401000) {
    const argument = Memory.alloc(argumentSize);
    argument.writeByteArray(makeArgument(vector.argument));
    resultValue = functions[vector.operation](buffer, argument) >>> 0;
    if (resultValue !== 0) {
      const base = argument.toUInt32();
      normalizePointerSlots(buffer, base);
      const relativeResult = (resultValue - base) >>> 0;
      if (relativeResult < argumentSize) resultValue = relativeResult;
    }
  } else {
    const result = functions[vector.operation](buffer);
    resultValue = result.equals(buffer) ? 0 : result.sub(buffer).toUInt32();
  }
  return "name=" + vector.name + " result=" + hex32(resultValue) +
      " buffer=" + encode(buffer) + traceSuffix;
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
          "__BUFFER_SIZE__", hex(BUFFER_SIZE)).replace(
          "__ARGUMENT_SIZE__", hex(ARGUMENT_SIZE))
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
      raise RuntimeError("startup object worker produced no snapshot")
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
      "suite": "startup-object-initialization",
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
        " startup object initialization snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
