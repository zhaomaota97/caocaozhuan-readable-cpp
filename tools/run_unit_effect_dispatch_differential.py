#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_effect_dispatch.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0043E69F

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex(value, width) {
  return u32(value).toString(16).padStart(width, "0");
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
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub, callback);
  return stub;
}

const recordCoordinates = new NativeCallback(record => {
  const unitIndex = record.sub(address(0x004B2C50)).toInt32() / 0x24;
  current.trace += "record=" + hex(unitIndex & 0xff, 2) + ";coordinates;";
  return current.record.add(6);
}, "pointer", ["pointer"], "mscdecl");
const configureCamera = new NativeCallback((camera, x, y) => {
  current.trace += "camera=" + hex(x & 0xff, 2) + ":" +
      hex(y & 0xff, 2) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const tileOrigin = new NativeCallback(coordinates => {
  current.trace += "origin=" + hex(coordinates & 0xffff, 4) + ";";
  return current.origin;
}, "uint64", ["uint"], "mscdecl");

function attributeCallback(label) {
  return new NativeCallback(record => {
    current.trace += label + ";";
    return u32(current.attribute) & 0xff;
  }, "uchar", ["pointer"], "mscdecl");
}
const attack = attributeCallback("attr0");
const defense = attributeCallback("attr1");
const spirit = attributeCallback("attr2");
const burst = attributeCallback("attr3");
const morale = attributeCallback("attr4");
const movement = attributeCallback("attr5");

const lookup = new NativeCallback((container, offset, first, count) => {
  current.trace += "lookup=" + hex(offset, 8) + ":" + hex(first, 8) +
      ":" + hex(count, 8) + ";";
  return ptr("0x22220000");
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const loadResource = new NativeCallback((scene, path, index, output, limit) => {
  current.trace += "load=" + hex(scene, 8) + ":" + path.readUtf8String() +
      ":" + hex(index & 0xff, 2) + ":" + hex(output, 8) + ":" + hex(limit, 8) +
      ":" + hex(current.load_result, 8) + ";";
  return u32(current.load_result);
}, "uint", ["pointer", "pointer", "uint", "pointer", "uint"], "mscdecl");
const addRecord = new NativeCallback((scene, unitIndex) => {
  current.trace += "add=" + hex(scene, 8) + ":" + hex(unitIndex & 0xff, 8) +
      ":" + hex(current.append_result, 2) + ";";
  return current.append_result & 0xff;
}, "uchar", ["pointer", "uint"], "mscdecl");
const presentScene = new NativeCallback((scene, renderContext, finalize) => {
  current.trace += "present=" + hex(scene, 8) + ":" +
      hex(renderContext, 8) + ":" + hex(finalize, 8) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const destroyScene = new NativeCallback(scene => {
  current.trace += "destroy=" + hex(scene, 8) + ";";
}, "void", ["pointer"], "mscdecl");
const actionIndex = new NativeCallback(record => {
  current.trace += "action;";
  return u32(current.action);
}, "uint", ["pointer"], "mscdecl");
const toggleAction = new NativeCallback(action => {
  current.trace += "toggle=" + hex(action, 8) + ";";
}, "void", ["uint"], "mscdecl");

function replace(rva, callback, externalArguments) {
  Interceptor.replace(address(rva),
      makeThiscallCallbackWrapper(callback, externalArguments));
}
replace(0x00403360, recordCoordinates, 0);
replace(0x0045503F, configureCamera, 2);
Interceptor.replace(address(0x0044FA7E),
    makeCdeclCallbackWrapper(tileOrigin, 1));
replace(0x0041DF90, attack, 0);
replace(0x0041DFB0, defense, 0);
replace(0x0041DFD0, spirit, 0);
replace(0x0041DFF0, burst, 0);
replace(0x0041E010, morale, 0);
replace(0x00425B30, movement, 0);
replace(0x0047FA40, lookup, 3);
replace(0x004014F8, loadResource, 4);
replace(0x00401E3C, addRecord, 1);
replace(0x00401E5C, presentScene, 2);
replace(0x004016AB, destroyScene, 0);
replace(0x0045F670, actionIndex, 0);
Interceptor.replace(address(0x00479A01),
    makeCdeclCallbackWrapper(toggleAction, 1));

const target = new NativeFunction(address(0x0043E69F), "void",
                                  ["uint", "uint", "uint"], "mscdecl");
const rows = [];
for (const vector of vectors) {
  const record = Memory.alloc(0x24);
  record.writeByteArray(Array(0x24).fill(0));
  record.add(6).writeU16(vector.coordinates);
  current = Object.assign({}, vector, {record: record, trace: ""});
  target(vector.unit_index, vector.mode, vector.comparison);
  rows.push("name=" + vector.name + " trace=" + current.trace);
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
          "unit_index": int(row["unit_index"], 16),
          "mode": int(row["mode"], 16),
          "comparison": int(row["comparison"], 16),
          "attribute": int(row["attribute"], 16),
          "coordinates": int(row["coordinates"], 16),
          "origin": int(row["origin"], 16),
          "load_result": int(row["load_result"], 16),
          "append_result": int(row["append_result"], 16),
          "action": int(row["action"], 16),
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
      raise RuntimeError("unit-effect worker produced no snapshot")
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
      "suite": "unit-effect-dispatch",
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
        " unit-effect dispatch snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
