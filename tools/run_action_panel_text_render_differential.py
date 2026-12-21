#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_panel_text_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00440E89

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let lastActionClass = 0;
let lastCondition = 0;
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
function formatName(pointer) {
  const staticNames = new Map([
    [0x48e088, "0048e088"], [0x48e090, "0048e090"],
    [0x48e094, "0048e094"], [0x48e09c, "0048e09c"],
    [0x48e0a4, "0048e0a4"], [0x48e0ac, "0048e0ac"],
    [0x48e0b0, "0048e0b0"], [0x48e0b8, "0048e0b8"],
    [0x48e0c0, "0048e0c0"], [0x48e0c4, "0048e0c4"],
    [0x48e0cc, "0048e0cc"], [0x48e0d4, "0048e0d4"],
    [0x48e0d8, "0048e0d8"],
    [0x48e0dc, "0048e0dc"], [0x48e0e4, "0048e0e4"],
  ]);
  for (const [rva, name] of staticNames) {
    if (pointer.equals(address(rva))) return name;
  }
  if (pointer.equals(address(0x48bd40 + lastActionClass * 4).readPointer())) {
    return "action";
  }
  if (pointer.equals(address(0x48bc08 + lastCondition * 4).readPointer())) {
    return "weather";
  }
  return cString(pointer);
}

const detailSet = new NativeCallback(value => {
  const result = current.detail_set & 0xff;
  events += "detail=" + hex(value & 0xff, 8) + ":" + hex(result, 8) + "/";
  return result;
}, "uint", ["uint"], "mscdecl");
const class16 = new NativeCallback(value => {
  const result = current.class_16 & 0xff;
  events += "class16=" + hex(value & 0xff, 8) + ":" + hex(result, 8) + "/";
  return result;
}, "uint", ["uint"], "mscdecl");
const stateClass = new NativeCallback(_record => {
  const result = current.state_class & 0xff;
  lastActionClass = result;
  events += "state=" + hex(result, 8) + "/";
  return result;
}, "uint", ["pointer"], "mscdecl");
const itemCondition = new NativeCallback(_record => {
  const result = current.condition & 0xff;
  lastCondition = result;
  events += "condition=" + hex(result, 8) + "/";
  return result;
}, "uint", ["pointer"], "mscdecl");
const textLength = new NativeCallback(_text => {
  events += "length=" + hex(current.text_length, 8) + "/";
  return current.text_length >>> 0;
}, "uint", ["pointer"], "mscdecl");
const moveText = new NativeCallback((_surface, x, y) => {
  events += "move=" + hex(x, 8) + ":" + hex(y, 8) + "/";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const setColor = new NativeCallback((_surface, value) => {
  events += "color=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const drawFormatted = new NativeCallback((_ignored, format, value) => {
  const name = formatName(format);
  if (cString(format).includes("%")) {
    events += "value=" + name + ":" + hex(value, 8) + "/";
  } else {
    events += "draw=" + name + "/";
  }
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

Interceptor.replace(address(0x00449BAC),
                    makeCdeclCallbackWrapper(detailSet, 1));
Interceptor.replace(address(0x00449C36),
                    makeCdeclCallbackWrapper(class16, 1));
Interceptor.replace(address(0x0043E320),
                    makeThiscallCallbackWrapper(stateClass, 0));
Interceptor.replace(address(0x00409540),
                    makeThiscallCallbackWrapper(itemCondition, 0));
Interceptor.replace(address(0x0047FC5A),
                    makeCdeclCallbackWrapper(textLength, 1));
Interceptor.replace(address(0x0040EBD7),
                    makeThiscallCallbackWrapper(moveText, 2));
Interceptor.replace(address(0x0040EC84),
                    makeThiscallCallbackWrapper(setColor, 1));
Interceptor.replace(address(0x0040FAA0),
                    makeCdeclCallbackWrapper(drawFormatted, 3));

const target = new NativeFunction(address(0x00440E89), "void",
    ["int", "int", "uint", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(target);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  lastActionClass = vector.state_class & 0xff;
  lastCondition = vector.condition & 0xff;
  target(vector.x | 0, vector.y | 0, vector.display_value >>> 0,
         vector.result_value >>> 0, vector.mode >>> 0,
         vector.index >>> 0);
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
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "display_value": int(row["display_value"], 16),
          "result_value": int(row["result_value"], 16),
          "mode": int(row["mode"], 16),
          "index": int(row["index"], 16),
          "detail_set": int(row["detail_set"], 16),
          "class_16": int(row["class_16"], 16),
          "state_class": int(row["state_class"], 16),
          "condition": int(row["condition"], 16),
          "text_length": int(row["text_length"], 16),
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
      raise RuntimeError("action-panel-text-render worker produced no snapshot")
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
      "suite": "action-panel-text-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorFileSha256": sha256(vectors_path),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " action-panel-text-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
