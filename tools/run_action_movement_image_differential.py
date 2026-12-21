#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_movement_image.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0043FE2C

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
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
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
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
  keepAlive.push(stub, callback);
  return stub;
}

const icon = new NativeCallback((receiver, unitClass) => {
  trace += "icon=" + hex(unitClass, 2) + ":" + hex(current.icon, 2) + ";";
  return current.icon & 0xff;
}, "uchar", ["pointer", "uint"], "mscdecl");
const state = new NativeCallback((receiver, mask) => {
  const value = (receiver.add(0x0d).readU8() & (mask & 0xff)) ===
      (mask & 0xff) ? 1 : 0;
  trace += "state=" + hex(mask, 2) + ":" + hex(value, 8) + ";";
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");
const containerAt = new NativeCallback((receiver, offset, first, count) => {
  trace += "container=" + hex(receiver.toUInt32(), 8) + ":" +
      hex(offset, 8) + ":" + hex(first, 8) + ":" + hex(count, 8) + ";";
  return receiver.equals(address(0x004AE4C8)) ?
      (0x22000000) >>> 0 : (0x21000000 + offset) >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const probeImage = new NativeCallback(receiver => {
  trace += "probe=" + hex(receiver.toUInt32(), 8) + ";";
  return receiver.equals(address(0x004AE4C8)) ? 0x22000000 : 0x23000000;
}, "uint", ["pointer"], "mscdecl");
const reverseRows = new NativeCallback((width, rows, source, destination) => {
  trace += "reverse=" + hex(width, 8) + ":" + hex(rows, 8) + ":" +
      hex(source, 8) + ":" + hex(destination, 8) + ";";
}, "void", ["uint", "uint", "pointer", "pointer"], "mscdecl");
const copyImage = new NativeCallback((destination, source, size) => {
  trace += "copy=" + hex(destination.toUInt32(), 8) + ":" +
      hex(source.toUInt32(), 8) + ":" + hex(size, 8) + ";";
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const clearBits = new NativeCallback((receiver, bits) => {
  trace += "clear=" + hex(bits, 8) + ";";
  const byte = receiver.add(0x0d);
  byte.writeU8(byte.readU8() & (~bits & 0xff));
}, "void", ["pointer", "uint"], "mscdecl");
const setBits = new NativeCallback((receiver, bits) => {
  trace += "set=" + hex(bits, 8) + ";";
  const byte = receiver.add(0x0d);
  byte.writeU8(byte.readU8() | (bits & 0xff));
}, "void", ["pointer", "uint"], "mscdecl");
const resetResource = new NativeCallback(() => { trace += "reset;"; },
                                         "void", ["pointer"], "mscdecl");
const openResource = new NativeCallback(() => { trace += "open=UNIT_MOV.E5;"; return 1; },
                                        "int", ["pointer", "pointer"], "mscdecl");
const decodeResource = new NativeCallback((resource, index, output) => {
  trace += "decode=" + hex(index, 8) + ":" + hex(output.toUInt32(), 8) + ";";
  return 0x6300;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");
const closeResource = new NativeCallback(() => { trace += "close;"; return 1; },
                                         "uint", ["pointer"], "mscdecl");
const destroyResource = new NativeCallback(() => { trace += "destroy;"; return 1; },
                                           "uint", ["pointer"], "mscdecl");

Interceptor.replace(address(0x0043FC48),
                    makeThiscallCallbackWrapper(icon, 1));
Interceptor.replace(address(0x004032B0),
                    makeThiscallCallbackWrapper(resetResource, 0));
Interceptor.replace(address(0x0041FB35),
                    makeThiscallCallbackWrapper(openResource, 1));
Interceptor.replace(address(0x0047FA40),
                    makeThiscallCallbackWrapper(containerAt, 3));
Interceptor.replace(address(0x0041FC89),
                    makeThiscallCallbackWrapper(decodeResource, 2));
Interceptor.replace(address(0x004192C5),
                    makeThiscallCallbackWrapper(closeResource, 0));
Interceptor.replace(address(0x0040E090),
                    makeThiscallCallbackWrapper(probeImage, 0));
Interceptor.replace(address(0x0047FCFD),
                    makeCdeclCallbackWrapper(copyImage, 3));
Interceptor.replace(address(0x00425AF0),
                    makeThiscallCallbackWrapper(state, 1));
Interceptor.replace(address(0x00406690),
                    makeThiscallCallbackWrapper(clearBits, 1));
Interceptor.replace(address(0x0041EE53),
                    makeCdeclCallbackWrapper(reverseRows, 4));
Interceptor.replace(address(0x00442718),
                    makeThiscallCallbackWrapper(setBits, 1));
Interceptor.replace(address(0x004032D0),
                    makeThiscallCallbackWrapper(destroyResource, 0));

const target = new NativeFunction(address(0x0043FE2C), "void",
                                  ["pointer"], "thiscall");
keepAlive.push(target);
const rows = [];
for (const vector of vectors) {
  const object = Memory.alloc(0x10);
  object.writeByteArray(new Uint8Array(0x10));
  object.add(4).writeU8(vector.unit_class & 0xff);
  object.add(0x0d).writeU8(vector.initial_bits & 0xff);
  current = vector;
  trace = "";
  target(object);
  rows.push("name=" + vector.name + " trace=" + trace +
            "fieldD=" + hex(object.add(0x0d).readU8(), 2));
}
current = null;
send({rows: rows, done: true});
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
          "unit_class": int(row["unit_class"], 16),
          "initial_bits": int(row["initial_bits"], 16),
          "icon": int(row["icon"], 16),
      })
  if not vectors:
    raise ValueError("differential vector file is empty")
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
    if not finished.wait(60):
      raise RuntimeError("action-movement-image worker produced no snapshot")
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
        print("mismatch at row " + str(index) + ": " + vectors[index]["name"])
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
      "suite": "action-movement-image",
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
        " action-movement-image snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
