#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_state_refresh.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00453B13, 0x00453B48, 0x00453E32)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let trace = "";
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }

const renderRegion = new NativeCallback((object, x, y, width, height) => {
  if (current.operation !== 0) {
    x >>>= 0; y >>>= 0; width >>>= 0; height >>>= 0;
    x &= 0xff; y &= 0xff; width &= 0xff; height &= 0xff;
  }
  trace += "region:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
           hex32(height) + "/";
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "thiscall");
const retainFrame = new NativeCallback(() => { trace += "frame+/"; },
                                       "void", [], "mscdecl");
const releaseFrame = new NativeCallback(() => { trace += "frame-/"; },
                                        "void", [], "mscdecl");
keepAlive.push(renderRegion, retainFrame, releaseFrame);
const renderHook = Interceptor.replace(address(0x0045218F), renderRegion);
const retainHook = Interceptor.replace(address(0x0041E5DB), retainFrame);
const releaseHook = Interceptor.replace(address(0x0041E5F6), releaseFrame);
keepAlive.push(renderHook, retainHook, releaseHook);

const region = new NativeFunction(address(0x00453B13), "void", ["pointer"],
                                  "thiscall");
const subregion = new NativeFunction(
    address(0x00453B48), "void", ["pointer", "uint", "uint", "uint", "uint"],
    "thiscall");
const stateRefresh = new NativeFunction(address(0x00453E32), "void", ["pointer"],
                                        "thiscall");

function snapshot(vector) {
  current = vector;
  trace = "";
  const object = Memory.alloc(0x54);
  object.writeByteArray(new Uint8Array(0x54));
  object.add(0x14).writeU32(vector.field_14 >>> 0);
  object.add(0x18).writeU32(vector.field_18 >>> 0);
  object.add(0x44).writeU8(vector.x);
  object.add(0x45).writeU8(vector.y);
  object.add(0x46).writeU8(vector.width);
  object.add(0x47).writeU8(vector.height);
  object.add(0x50).writeU32(vector.field_50 >>> 0);

  if (vector.operation === 0) {
    region(object);
  } else if (vector.operation === 1) {
    subregion(object, vector.x, vector.y, vector.width, vector.height);
  } else {
    stateRefresh(object);
  }
  return "name=" + vector.name + " trace=" + trace + " fields=" +
         hex32(object.add(0x50).readU32());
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
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "field_14": int(row["field_14"], 16),
          "field_18": int(row["field_18"], 16),
          "field_50": int(row["field_50"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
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
      raise RuntimeError("map-state worker produced no snapshot")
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
      "suite": "map-state-refresh",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " map-state snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
