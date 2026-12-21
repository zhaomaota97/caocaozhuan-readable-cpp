#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_path.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0042869C

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex4(value) {
  return (value & 0xffff).toString(16).padStart(4, "0");
}
function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function replaceWith(target, callback) {
  keepAlive.push(callback);
  Interceptor.replace(address(target), callback);
}
function makeReplacement(callback, externalArguments, passEcx, calleeCleans) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xff, 0x75, 8 + index * 4);
  if (passEcx) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + (passEcx ? 1 : 0)) * 4, 0xc9);
  if (calleeCleans && externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (calleeCleans && externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

let current = null;
let object = null;
let pathBuffer = null;
let step = 0;
let currentX = 0;
let currentY = 0;
let trace = "";
function event(value) { trace += value + ";"; }

const readX = new NativeCallback(_object => {
  event("x=" + hex4(current.x));
  return current.x;
}, "uint16", ["pointer"], "thiscall");
const readY = new NativeCallback(_object => {
  event("y=" + hex4(current.y));
  return current.y;
}, "uint16", ["pointer"], "thiscall");
const readWidth = new NativeCallback(_object => {
  event("width=" + hex4(current.width));
  return current.width;
}, "uint16", ["pointer"], "thiscall");
const readHeight = new NativeCallback(_object => {
  event("height=" + hex4(current.height));
  return current.height;
}, "uint16", ["pointer"], "thiscall");
const allocate = new NativeCallback(() => {
  event("alloc=" + hex4(current.slot));
  return current.slot;
}, "uint16", [], "mscdecl");
const storeSlot = new NativeCallback((_object, value) => {
  event("store3c=" + hex4(value));
  object.add(0x3c).writeU16(value & 0xffff);
}, "void", ["pointer", "uint"], "thiscall");
const storeOffset = new NativeCallback((_object, value) => {
  event("store3e=" + hex4(value));
  object.add(0x3e).writeU16(value & 0xffff);
}, "void", ["pointer", "uint"], "thiscall");
const query = new NativeCallback((_object, offset, first, count) => {
  event("query=" + hex8(_object.toUInt32()) + ":" + hex4(offset) +
        ":" + hex4(first) + ":" + hex4(count));
  return pathBuffer.add(offset & 0xffff).toUInt32();
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const classify = new NativeCallback((x, y, targetX, targetY) => {
  event("classify=" + hex4(x) + ":" + hex4(y) + ":" +
        hex4(targetX) + ":" + hex4(targetY));
  return current.classify;
}, "uint16", ["uint", "uint", "uint", "uint"], "mscdecl");
const selectDirection = new NativeCallback((x, y, width, height) => {
  event("select=" + hex4(x) + ":" + hex4(y) + ":" +
        hex4(width) + ":" + hex4(height));
  if (step >= current.steps) return 0xffff;
  return current.directions[step++];
}, "uint16", ["uint", "uint", "uint", "uint"], "mscdecl");
const place = new NativeCallback((x, y, width, height, direction) => {
  const valueX = x.readU16();
  const valueY = y.readU16();
  event("place=" + hex4(valueX) + ":" + hex4(valueY) + ":" +
        hex4(width) + ":" + hex4(height) + ":" + hex4(direction));
  currentX = (valueX + direction + 1) & 0xffff;
  currentY = (valueY + 1) & 0xffff;
  x.writeU16(currentX);
  y.writeU16(currentY);
  return 1;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");

keepAlive.push(readX, readY, readWidth, readHeight, allocate, storeSlot,
               storeOffset, query, classify, selectDirection, place);
replaceWith(0x42aa20, readX);
replaceWith(0x42add0, readY);
replaceWith(0x42acf0, readWidth);
replaceWith(0x42ad10, readHeight);
replaceWith(0x4284c5, allocate);
replaceWith(0x42aef0, storeSlot);
replaceWith(0x42af10, storeOffset);
Interceptor.replace(address(0x47fa40),
                    makeReplacement(query, 3, true, true));
replaceWith(0x42855f, classify);
replaceWith(0x42836e, selectDirection);
replaceWith(0x4281c7, place);
const build = new NativeFunction(
    address(0x42869c), "uint", ["pointer", "uint", "uint"], "mscdecl");
keepAlive.push(build);

const rows = [];
for (const vector of vectors) {
  current = vector;
  step = 0;
  currentX = vector.x;
  currentY = vector.y;
  trace = "";
  object = Memory.alloc(0x40);
  object.writeByteArray(new Uint8Array(0x40));
  pathBuffer = Memory.alloc(0x8000);
  pathBuffer.writeByteArray(new Uint8Array(0x8000));
  address(0x49cee8).writeU16(vector.targetX);
  address(0x49ceec).writeU16(vector.targetY);
  address(0x498058).writeU16(0);
  const result = build(object, vector.terminal, vector.keep) & 0xffff;
  let path = "-";
  if (vector.slot !== 0xffff) {
    const offset = (vector.slot << 10) & 0xffff;
    let bytes = "";
    for (let index = 0; index < 12; index++)
      bytes += pathBuffer.add(offset + index).readU8().toString(16)
          .padStart(2, "0");
    path = hex4(object.add(0x3c).readU16()) + ":" +
        hex4(object.add(0x3e).readU16()) + ":" + bytes;
  }
  rows.push("name=" + vector.name + " result=" + hex4(result) +
      " dir=" + hex4(address(0x498058).readU16()) +
      " x=" + hex4(currentX) + " y=" + hex4(currentY) +
      " object=" + hex4(object.add(0x3c).readU16()) + ":" +
      hex4(object.add(0x3e).readU16()) + " path=" + path +
      " trace=" + trace);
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
  return next(module["sha256"] for module in data["modules"]
              if module["file"] == "Ekd5.exe")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    return [{
        "name": row["name"],
        "slot": int(row["slot"], 16),
        "terminal": int(row["terminal"], 16),
        "keep": int(row["keep"], 16),
        "x": int(row["x"], 16),
        "y": int(row["y"], 16),
        "width": int(row["width"], 16),
        "height": int(row["height"], 16),
        "targetX": int(row["target_x"], 16),
        "targetY": int(row["target_y"], 16),
        "classify": int(row["classify"], 16),
        "steps": int(row["steps"], 16),
        "directions": [int(row["d" + str(index)], 16)
                       for index in range(4)],
    } for row in csv.DictReader(stream, delimiter="\t")]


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
      raise RuntimeError("status path worker produced no snapshot")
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
      "suite": "status-path-generation",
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
  print("PASS: " + str(len(vectors)) + " status path snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
