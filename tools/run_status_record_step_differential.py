#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_record_step.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0042A4F5

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }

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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function digest(bytes) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < bytes.length; ++index) {
    hash = Math.imul(hash ^ bytes[index], 16777619) >>> 0;
  }
  return hash;
}

function fillMemory(pointer, count, expression) {
  for (let index = 0; index < count; ++index) {
    pointer.add(index).writeU8(expression(index) & 0xff);
  }
}

muteNativeAudioImports();

const advance = new NativeFunction(
    address(0x42a4f5), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(advance);

const map = address(0x4a0000);
const mapObject = address(0x4aeb38);
const rows = [];

for (const vector of vectors) {
  fillMemory(map, 0x9c50, () => 0);
  map.add(2).writeU16(10);
  map.add(4).writeU16(10);
  map.add(6).writeU16(1);
  map.add(vector.blockOffset).writeU16(vector.blockValue);
  mapObject.add(4).writeU32(0x9c50);
  mapObject.add(0xc).writePointer(map);
  mapObject.add(0x10).writeU8(1);

  const template = Memory.alloc(0x100);
  fillMemory(template, 0x100,
      index => index === 0 ? vector.templateCount :
          vector.seed * 3 + index * 17);
  const record = Memory.alloc(0x40);
  fillMemory(record, 0x40, index => vector.seed + index * 11);
  record.add(4).writeU16(vector.x);
  record.add(6).writeU16(vector.y);
  record.add(0xa).writeU16(vector.width);
  record.add(0xc).writeU16(vector.height);
  record.add(0x1a).writeU16(vector.templateIndex);
  record.add(0x2e).writeU16(vector.state);
  record.add(0x34).writePointer(template);

  const returned = advance(record, vector.direction) & 1;
  const pointerPreserved = record.add(0x34).readPointer().equals(template);
  const normalized = new Uint8Array(record.readByteArray(0x40));
  normalized.fill(0, 0x34, 0x38);
  const templateBytes = new Uint8Array(template.readByteArray(0x100));
  rows.push("name=" + vector.name + " returned=" + returned +
      " pointer=" + (pointerPreserved ? 1 : 0) +
      " record=" + hex32(digest(normalized)) +
      " template=" + hex32(digest(templateBytes)));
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
          "name": row["name"],
          "templateIndex": int(row["template_index"], 16),
          "templateCount": int(row["template_count"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "state": int(row["state"], 16),
          "direction": int(row["direction"], 16),
          "blockOffset": int(row["block_offset"], 16),
          "blockValue": int(row["block_value"], 16),
          "seed": int(row["seed"], 16),
          "expectedReturn": int(row["expected_return"], 16),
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
      raise RuntimeError("status record step worker produced no snapshot")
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
    expected = "returned=" + str(vector["expectedReturn"]) + " "
    if expected not in row:
      print("vector return expectation mismatch: " + vector["name"])
      print("actual: " + row)
      return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "status-record-step",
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
  print("PASS: " + str(len(vectors)) + " status record step snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
