#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_gauge_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00450ED5, 0x0045119F)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const fakePalette = Memory.alloc(16);
let current = null;
let events = "";
let lastOffset = 0;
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
function cString(pointer) {
  let output = "";
  for (let index = 0; index < 128; index++) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += String.fromCharCode(byte);
  }
  throw new Error("format string exceeded 127 bytes");
}

const retain = new NativeCallback(() => {
  events += "retain/";
}, "void", [], "mscdecl");
const release = new NativeCallback(() => {
  events += "release/";
}, "void", [], "mscdecl");
const fill = new NativeCallback((x, y, width, height, mode, color) => {
  events += "fill=" + (x | 0) + ":" + (y | 0) + ":" + (width | 0) +
      ":" + (height | 0) + ":" + (mode | 0) + ":" + hex(color, 8) + "/";
}, "void", ["int", "int", "int", "int", "int", "uint"], "mscdecl");
const lookup = new NativeCallback((object, offset, first, count) => {
  lastOffset = offset >>> 0;
  events += "lookup=" + hex(offset, 8) + "/";
  return fakePalette;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const palette = new NativeCallback((first, count, source) => {
  events += "palette=" + hex(first, 8) + ":" + (count | 0) + ":" +
      hex(lastOffset, 8) + "/";
}, "void", ["uint", "int", "pointer"], "mscdecl");
const rectangle = new NativeCallback((left, top, right, bottom, mode) => {
  events += "rect=" + (left | 0) + ":" + (top | 0) + ":" +
      (right | 0) + ":" + (bottom | 0) + ":" + (mode | 0) + "/";
}, "void", ["int", "int", "int", "int", "int"], "mscdecl");
const textValue = new NativeCallback((surface, value) => {
  events += "set=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const moveText = new NativeCallback((surface, x, y) => {
  events += "move=" + hex(x, 8) + ":" + hex(y, 8) + "/";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const score500 = new NativeCallback(record => {
  events += "score=500/";
  return current.limit_500 >>> 0;
}, "uint", ["pointer"], "mscdecl");
const score250 = new NativeCallback(record => {
  events += "score=250/";
  return current.limit_250 >>> 0;
}, "uint", ["pointer"], "mscdecl");
const drawFormatted = new NativeCallback((ignored, format, first, second) => {
  const formatText = cString(format);
  events += "draw=" + formatText + ":" + hex(first, 8);
  if (formatText.includes("MAX")) {
    events += "/";
  } else {
    events += ":" + hex(second, 8) + "/";
  }
}, "void", ["pointer", "pointer", "uint", "uint"], "mscdecl");

keepAlive.push(retain, release, fill, lookup, palette, rectangle, textValue,
               moveText, score500, score250, drawFormatted);
Interceptor.replace(address(0x0041E5DB),
                    makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x0041E5F6),
                    makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x0041E6A3),
                    makeCdeclCallbackWrapper(fill, 6));
Interceptor.replace(address(0x0047FA40),
                    makeThiscallCallbackWrapper(lookup, 3));
Interceptor.replace(address(0x0047D38D),
                    makeCdeclCallbackWrapper(palette, 3));
Interceptor.replace(address(0x0047DBC3),
                    makeCdeclCallbackWrapper(rectangle, 5));
Interceptor.replace(address(0x0040ED36),
                    makeThiscallCallbackWrapper(textValue, 1));
Interceptor.replace(address(0x0040ED0A),
                    makeThiscallCallbackWrapper(textValue, 1));
Interceptor.replace(address(0x0040ECBC),
                    makeThiscallCallbackWrapper(textValue, 1));
Interceptor.replace(address(0x0040EC84),
                    makeThiscallCallbackWrapper(textValue, 1));
Interceptor.replace(address(0x0040ECF4),
                    makeThiscallCallbackWrapper(textValue, 1));
Interceptor.replace(address(0x0040EBD7),
                    makeThiscallCallbackWrapper(moveText, 2));
Interceptor.replace(address(0x0040721B),
                    makeThiscallCallbackWrapper(score500, 0));
Interceptor.replace(address(0x0040724A),
                    makeThiscallCallbackWrapper(score250, 0));
Interceptor.replace(address(0x0040FAA0),
                    makeCdeclCallbackWrapper(drawFormatted, 4));

const dual = new NativeFunction(address(0x00450ED5), "void",
    ["uint", "uint", "int", "pointer", "uint", "uint", "uint"], "mscdecl");
const single = new NativeFunction(address(0x0045119F), "void",
    ["uint", "uint", "int", "pointer", "uint"], "mscdecl");
keepAlive.push(dual, single);
const record = Memory.alloc(0x24);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  lastOffset = 0;
  if (vector.operation === "dual") {
    dual(vector.mode >>> 0, vector.x >>> 0, vector.y | 0, record,
         vector.first_value >>> 0, vector.second_value >>> 0,
         vector.label_mode >>> 0);
  } else {
    single(vector.mode >>> 0, vector.x >>> 0, vector.y | 0, record,
           vector.first_value >>> 0);
  }
  rows.push("name=" + vector.name + " events=" + events);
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
          "operation": row["operation"],
          "mode": int(row["mode"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "first_value": int(row["first_value"], 16),
          "second_value": int(row["second_value"], 16),
          "label_mode": int(row["label_mode"], 16),
          "limit_500": int(row["limit_500"], 16),
          "limit_250": int(row["limit_250"], 16),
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
    if not finished.wait(45):
      raise RuntimeError("action-gauge-render worker produced no snapshot")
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
      "suite": "action-gauge-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorFileSha256": sha256(vectors_path),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " action-gauge-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
