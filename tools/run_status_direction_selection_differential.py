#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_direction_selection.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0042836E

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex4(value) {
  return (value & 0xffff).toString(16).padStart(4, "0");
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
let costTable = null;
let trace = "";
function event(value) { trace += value + ";"; }
const query = new NativeCallback((_object, offset, first, count) => {
  event("query=" + hex4(offset) + ":" + hex4(first) + ":" + hex4(count));
  return costTable.toUInt32();
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const mapWord = new NativeCallback(offset => {
  event("word=" + hex4(offset));
  return current.columns;
}, "uint16", ["uint"], "mscdecl");
const validate = new NativeCallback((x, y, width, height, direction) => {
  event("validate=" + hex4(x.readU16()) + ":" + hex4(y.readU16()) +
        ":" + hex4(width) + ":" + hex4(height) + ":" + hex4(direction));
  x.writeU16((direction + 1) & 0xffff);
  y.writeU16(1);
  return ((current.validMask >> direction) & 1) ? 0 : 0xffff;
}, "uint16", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(query, mapWord, validate);
Interceptor.replace(address(0x47fa40),
                    makeReplacement(query, 3, true, true));
replaceWith(0x426bb6, mapWord);
replaceWith(0x42830a, validate);
const select = new NativeFunction(
    address(0x42836e), "uint16", ["uint", "uint", "uint", "uint"],
    "mscdecl");
keepAlive.push(select);

const rows = [];
for (const vector of vectors) {
  current = vector;
  trace = "";
  costTable = Memory.alloc(0x1000);
  costTable.writeByteArray(new Uint8Array(0x1000));
  costTable.add((vector.y * vector.columns + vector.x) * 2)
      .writeU16(vector.initial);
  for (let direction = 0; direction < 4; direction++) {
    costTable.add((vector.columns + direction + 1) * 2)
        .writeU16(vector.costs[direction]);
  }
  address(0x498058).writeU16(vector.base);
  const result = select(vector.x, vector.y, vector.width, vector.height) &
      0xffff;
  rows.push("name=" + vector.name + " result=" + hex4(result) + " " + trace);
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
    result = []
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["name"],
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "base": int(row["base"], 16),
          "validMask": int(row["valid_mask"], 16),
          "costs": [int(row["c" + str(index)], 16) for index in range(4)],
          "initial": int(row["initial"], 16),
          "columns": int(row["columns"], 16),
      })
    return result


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
      raise RuntimeError("status direction worker produced no snapshot")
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
      "suite": "status-direction-selection",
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
        " status direction selection snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
