#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_status_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x004403AA

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const recordText = Memory.allocUtf8String("RECORD");
let current = null;
let events = "";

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
  for (let index = 0; index < 256; index++) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) return output;
    output += String.fromCharCode(byte);
  }
  throw new Error("action status text exceeded 255 bytes");
}

const state = new NativeCallback(receiver => {
  return current.state_05 < 4 ? current.state_05 : 0;
}, "uint", ["pointer"], "mscdecl");
const mask = new NativeCallback((receiver, value) => {
  const result = (current.flags_0d & value) === value ? 1 : 0;
  events += "mask=" + hex(value, 8) + ":" + hex(result, 8) + "/";
  return result;
}, "uint", ["pointer", "uint"], "mscdecl");
const surfaceState = new NativeCallback((surface, value) => {
  events += "state=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const shadowEnabled = new NativeCallback((surface, value) => {
  events += "shadow=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const color = new NativeCallback((surface, value) => {
  events += "color=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const shadowIndex = new NativeCallback((surface, value) => {
  events += "shadowIndex=" + hex(value, 8) + "/";
}, "void", ["pointer", "uint"], "mscdecl");
const copyRecord = new NativeCallback(object => {
  events += "copy=object/";
  return recordText;
}, "pointer", ["pointer"], "mscdecl");
const drawFormatted = new NativeCallback((ignored, format, value) => {
  events += "draw=" + cString(format) + ":" + cString(value) + "/";
}, "void", ["pointer", "pointer", "pointer"], "mscdecl");

keepAlive.push(state, mask, surfaceState, shadowEnabled, color, shadowIndex,
               copyRecord, drawFormatted);
Interceptor.replace(address(0x0043FC1A),
                    makeThiscallCallbackWrapper(state, 0));
Interceptor.replace(address(0x00425AF0),
                    makeThiscallCallbackWrapper(mask, 1));
Interceptor.replace(address(0x0040ED36),
                    makeThiscallCallbackWrapper(surfaceState, 1));
Interceptor.replace(address(0x0040ED0A),
                    makeThiscallCallbackWrapper(shadowEnabled, 1));
Interceptor.replace(address(0x0040EC84),
                    makeThiscallCallbackWrapper(color, 1));
Interceptor.replace(address(0x0040ECF4),
                    makeThiscallCallbackWrapper(shadowIndex, 1));
Interceptor.replace(address(0x004430E0),
                    makeThiscallCallbackWrapper(copyRecord, 0));
Interceptor.replace(address(0x0040FAA0),
                    makeCdeclCallbackWrapper(drawFormatted, 3));

const target = new NativeFunction(address(0x004403AA), "void",
                                  ["pointer", "uint"], "thiscall");
keepAlive.push(target);
const rows = [];
for (const vector of vectors) {
  const object = Memory.alloc(0x10);
  object.writeByteArray(new Uint8Array(0x10));
  object.add(5).writeU8(vector.state_05 & 0xff);
  object.add(0x0d).writeU8(vector.flags_0d & 0xff);
  current = vector;
  events = "";
  target(object, vector.highlighted >>> 0);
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
          "state_05": int(row["state_05"], 16),
          "flags_0d": int(row["flags_0d"], 16),
          "highlighted": int(row["highlighted"], 16),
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
      raise RuntimeError("action-status-render worker produced no snapshot")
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
      "suite": "action-status-render",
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
        " action-status-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
