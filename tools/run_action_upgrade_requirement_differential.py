#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_upgrade_requirement.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0041C4E9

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
function makeThiscallWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0x51, 0xB8, 0, 0, 0, 0,
                0xFF, 0xD0, 0x83, 0xC4, 4, 0xC9, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function makeThiscallMaskWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0xFF, 0x75, 0x08, 0x51,
                0xB8, 0, 0, 0, 0, 0xFF, 0xD0, 0x83, 0xC4, 8,
                0xC9, 0xC2, 4, 0];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(8).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclThreeWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0xFF, 0x75, 0x10, 0xFF, 0x75, 0x0C,
                0xFF, 0x75, 0x08, 0xB8, 0, 0, 0, 0,
                0xFF, 0xD0, 0x83, 0xC4, 0x0C, 0xC9, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(13).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

const condition = new NativeCallback(_record => {
  const value = current.condition & 0xff;
  events += "condition=" + hex(value, 8) + "/";
  return value;
}, "uint", ["pointer"], "mscdecl");
const index = new NativeCallback(_unit => {
  events += "index=" + hex(current.action_index, 8) + "/";
  return current.action_index >>> 0;
}, "uint", ["pointer"], "mscdecl");
const level = new NativeCallback(_record => {
  const value = current.level & 0xff;
  events += "level=" + hex(value, 8) + "/";
  return value;
}, "uint", ["pointer"], "mscdecl");
const source = new NativeCallback(_record => {
  const value = current.source & 0xff;
  events += "source=" + hex(value, 8) + "/";
  return value;
}, "uint", ["pointer"], "mscdecl");
const bits = new NativeCallback((_record, mask) => {
  const value = (current.bits & (mask >>> 0)) & 0xff;
  events += "bits=" + hex(mask, 8) + "/" + hex(value, 8) + "/";
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");
const state = new NativeCallback(_record => {
  const value = current.state & 0xff;
  events += "state=" + hex(value, 8) + "/";
  return value;
}, "uint", ["pointer"], "mscdecl");
const dispatchError = new NativeCallback((mode, format, threshold) => {
  events += "error=" + hex(mode, 8) + "/" + hex(format, 8) + "/";
  if ((format >>> 0) === 0x0048b67c) {
    events += "threshold=" + hex(threshold, 8) + "/";
  }
  return 0;
}, "uint", ["uint", "uint", "uint"], "mscdecl");

Interceptor.replace(address(0x00409540), makeThiscallWrapper(condition));
Interceptor.replace(address(0x0045F670), makeThiscallWrapper(index));
Interceptor.replace(address(0x004065D0), makeThiscallWrapper(level));
Interceptor.replace(address(0x00406610), makeThiscallWrapper(source));
Interceptor.replace(address(0x004066E0), makeThiscallMaskWrapper(bits));
Interceptor.replace(address(0x0041E030), makeThiscallWrapper(state));
Interceptor.replace(address(0x0042F699), makeCdeclThreeWrapper(dispatchError));

const target = new NativeFunction(address(0x0041C4E9), "uint",
                                  ["uint", "uint", "int"], "mscdecl");
keepAlive.push(target);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  const result = target(vector.item >>> 0, vector.unit >>> 0,
                        vector.suppress_errors | 0) >>> 0;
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
          "item": int(row["item"], 16),
          "unit": int(row["unit"], 16),
          "suppress_errors": int(row["suppress_errors"], 16),
          "condition": int(row["condition"], 16),
          "action_index": int(row["action_index"], 16),
          "level": int(row["level"], 16),
          "source": int(row["source"], 16),
          "bits": int(row["bits"], 16),
          "state": int(row["state"], 16),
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
      raise RuntimeError("action-upgrade-requirement worker produced no snapshot")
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
      "suite": "action-upgrade-requirement",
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
        " action-upgrade-requirement snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
