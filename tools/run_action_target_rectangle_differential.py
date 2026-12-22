#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_target_rectangle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function event(text) { events += text + "/"; }
function unitIndex(pointer) {
  return ((pointer.toUInt32() - 0x4b2c50) / 0x24) >>> 0;
}

const globalReplacement = new NativeCallback(() => {
  event("global:" + hex8(current.global));
  return current.global & 0xff;
}, "int", [], "mscdecl");

const occupantReplacement = new NativeCallback(position => {
  const call = current.occupantCalls++;
  const result = call < current.occupants.length ? current.occupants[call] : 0xff;
  event("occupant:" + hex8(position.readU8()) + ":" +
        hex8(position.add(1).readU8()) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "mscdecl");

const configurationReplacement = new NativeCallback(pointer => {
  const unit = unitIndex(pointer);
  const result = unit < current.configurations.length
      ? current.configurations[unit] : 0;
  event("config:" + hex8(unit) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "thiscall");

const valueReplacement = new NativeCallback(pointer => {
  const unit = unitIndex(pointer);
  const result = unit < current.values.length ? current.values[unit] : 0;
  event("value:" + hex8(unit) + ":" + hex8(result));
  return result >>> 0;
}, "uint", ["pointer"], "thiscall");

const identityReplacement = new NativeCallback(pointer => {
  const unit = unitIndex(pointer);
  const result = unit < current.identities.length
      ? current.identities[unit] : 0;
  event("identity:" + hex8(unit) + ":" + hex8(result));
  return result >>> 0;
}, "uint", ["pointer"], "thiscall");

const classReplacement = new NativeCallback(pointer => {
  const unit = unitIndex(pointer);
  const result = unit < current.classes.length ? current.classes[unit] : 0;
  event("class:" + hex8(unit) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "thiscall");

const replacements = [
  [0x40b922, globalReplacement],
  [0x418c90, configurationReplacement],
  [0x472c90, valueReplacement],
  [0x45f670, identityReplacement],
  [0x406710, classReplacement],
  [0x435884, occupantReplacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const rectangle = new NativeFunction(
    address(0x45b4a5), "uint",
    ["pointer", "uint", "uint", "uint", "uint", "uint"], "thiscall");
keepAlive.push(rectangle);

function snapshot(vector) {
  current = vector;
  events = "";
  current.occupantCalls = 0;
  const result = rectangle(
      address(0x4b5df0), vector.selector, vector.coordinates[0],
      vector.coordinates[1], vector.coordinates[2],
      vector.coordinates[3]) >>> 0;
  return "name=" + vector.name + " result=" + hex8(result) +
         " events=" + events;
}

send({rows: vectors.map(snapshot), done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def sequence(text):
  return [] if not text else [int(value, 16) for value in text.split(",")]


def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["case"],
          "expected": int(row["expected"], 16),
          "global": int(row["global"], 16),
          "selector": int(row["selector"], 16),
          "coordinates": [int(row[name], 16) for name in
                          ("x_begin", "y_begin", "x_end", "y_end")],
          "occupants": sequence(row["occupants"]),
          "configurations": sequence(row["configurations"]),
          "values": sequence(row["values"]),
          "identities": sequence(row["identities"]),
          "classes": sequence(row["class_below"]),
      })
  if not rows:
    raise ValueError("action rectangle vector file is empty")
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module
  raise ValueError("Ekd5.exe is absent from the reference manifest")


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
      errors.append(message.get("stack") or message.get("description"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
      elif payload.get("done"):
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError("action rectangle worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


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
  if digest != load_reference_image()["sha256"]:
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print("mismatch at vector " + str(index))
        print("C++:    " + expected)
        print("native: " + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-target-rectangle",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0045B4A5"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " action-target-rectangle snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
