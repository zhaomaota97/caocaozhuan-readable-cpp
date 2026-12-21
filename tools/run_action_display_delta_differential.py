#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_display_delta.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0043C42E

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function makeThiscallCallbackWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0x51, 0xB8, 0, 0, 0, 0,
                0xFF, 0xD0, 0x83, 0xC4, 4, 0xC9, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
const condition = new NativeCallback(record => {
  events += "condition=" + hex(current.condition, 8) + "/";
  return current.condition & 0xff;
}, "uint", ["pointer"], "mscdecl");
const itemValue = new NativeCallback(record => {
  events += "item=" + hex(current.item_value, 8) + "/";
  return current.item_value & 0xff;
}, "uint", ["pointer"], "mscdecl");
const limit500 = new NativeCallback(record => {
  events += "limit=500/";
  return current.limit_500 >>> 0;
}, "uint", ["pointer"], "mscdecl");
const limit250 = new NativeCallback(record => {
  events += "limit=250/";
  return current.limit_250 >>> 0;
}, "uint", ["pointer"], "mscdecl");
keepAlive.push(condition, itemValue, limit500, limit250);
Interceptor.replace(address(0x00409540),
                    makeThiscallCallbackWrapper(condition));
Interceptor.replace(address(0x0041DD70),
                    makeThiscallCallbackWrapper(itemValue));
Interceptor.replace(address(0x0040721B),
                    makeThiscallCallbackWrapper(limit500));
Interceptor.replace(address(0x0040724A),
                    makeThiscallCallbackWrapper(limit250));

const target = new NativeFunction(address(0x0043C42E), "uint",
                                  ["pointer", "uint"], "thiscall");
keepAlive.push(target);
const object = Memory.alloc(0x18);
const rows = [];
for (const vector of vectors) {
  object.writeByteArray(new Uint8Array(0x18));
  object.add(0x10).writeU32(vector.attack_used >>> 0);
  object.add(0x14).writeU32(vector.spirit_used >>> 0);
  current = vector;
  events = "";
  const result = target(object, 1) >>> 0;
  rows.push("name=" + vector.name + " result=" + hex(result, 8) +
            " events=" + events);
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
          "condition": int(row["condition"], 16),
          "item_value": int(row["item_value"], 16),
          "limit_500": int(row["limit_500"], 16),
          "limit_250": int(row["limit_250"], 16),
          "attack_used": int(row["attack_used"], 16),
          "spirit_used": int(row["spirit_used"], 16),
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
      raise RuntimeError("action-display-delta worker produced no snapshot")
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
      "suite": "action-display-delta",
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
        " action-display-delta snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
