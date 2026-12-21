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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_camera_alignment.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const originCallback = new NativeCallback((object, x, y) => {
  trace += "origin:x=" + hex8(x) + ":y=" + hex8(y) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");

keepAlive.push(originCallback);
Interceptor.replace(address(0x454cef),
                    makeThiscallCallbackWrapper(originCallback, 2, 2));

const align = new NativeFunction(
    address(0x454f10), "void",
    ["pointer", "uint", "uint"], "thiscall");
const setOrigin = new NativeFunction(
    address(0x45503f), "void",
    ["pointer", "uint", "uint"], "thiscall");
const followUnit = new NativeFunction(
    address(0x455123), "void",
    ["pointer", "uint", "uint", "uint"], "thiscall");
keepAlive.push(align, setOrigin, followUnit);
Interceptor.flush();

function snapshot(vector) {
  trace = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  object.add(0x04).writeU32(vector.object_x >>> 0);
  object.add(0x08).writeU32(vector.object_y >>> 0);
  object.add(0x14).writeU32(vector.extent_x >>> 0);
  object.add(0x18).writeU32(vector.extent_y >>> 0);
  const record = address(0x4b2c50).add((vector.unit_index & 0xff) * 0x24);
  record.add(6).writeU16(((vector.unit_x & 0xff) |
                          ((vector.unit_y & 0xff) << 8)) & 0xffff);
  address(0x4b422c).writeU8(vector.map_width & 0xff);
  address(0x4b422d).writeU8(vector.map_height & 0xff);
  if (vector.function === "align") {
    align(object, vector.unit_index >>> 0, vector.mode >>> 0);
  } else if (vector.function === "wrap") {
    setOrigin(object, vector.unit_x & 0xff, vector.unit_y & 0xff);
  } else {
    followUnit(object, vector.param1 & 0xff, vector.param2 & 0xff,
               vector.unit_index >>> 0);
  }
  return "name=" + vector.name + " trace=" + trace;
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
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["case"],
          "function": row["function"],
          **{
              key: int(row[key], 16) for key in (
                  "object_x", "object_y", "extent_x", "extent_y",
                  "unit_index", "unit_x", "unit_y", "mode",
                  "map_width", "map_height", "param1", "param2")
          },
      })
  if not result:
    raise ValueError("differential vector file is empty")
  return result


def run_native(vectors, executable, working_directory):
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
      raise RuntimeError("map-camera-alignment worker produced no snapshot")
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
      "suite": "map-camera-alignment",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00454F10", "0x0045503F", "0x00455123"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " map-camera-alignment snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
