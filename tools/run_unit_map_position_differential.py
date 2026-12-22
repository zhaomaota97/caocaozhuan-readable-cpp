#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "unit_map_position.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00442B03

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let record = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value & 0xff).toString(16).padStart(2, "0"); }
function event(text) { events += text + ";"; }

const initialize = new NativeCallback(pointer => pointer, "pointer",
                                      ["pointer"], "thiscall");
const readState = new NativeCallback(() => {
  event("state=" + (current.state & 0xff));
  return current.state & 0xff;
}, "uchar", ["pointer"], "thiscall");
const refreshImage = new NativeCallback((_record, value) => {
  event("image=" + (value >>> 0));
}, "void", ["pointer", "uint"], "thiscall");
const storePair = new NativeCallback((output, x, y) => {
  output.writeU8(x & 0xff);
  output.add(1).writeU8(y & 0xff);
  event("pair=" + hex8(x) + ":" + hex8(y));
  return output;
}, "pointer", ["pointer", "uint", "uint"], "thiscall");
const actionClass = new NativeCallback(() => {
  event("class=" + (current.action_class >>> 0));
  return current.action_class >>> 0;
}, "uint", ["pointer"], "thiscall");
const nearest = new NativeCallback((output, packed, requested) => {
  output.writeU8(current.candidate_x & 0xff);
  output.add(1).writeU8(current.candidate_y & 0xff);
  event("candidate=" + hex8(packed) + ":" + hex8(packed >>> 8) + ":" +
        (requested >>> 0));
  return output;
}, "pointer", ["pointer", "uint", "uint"], "mscdecl");
const copyPair = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event("copy=" + hex8(destination.readU8()) + ":" +
        hex8(destination.add(1).readU8()));
  return destination;
}, "pointer", ["pointer", "pointer"], "thiscall");
const marker = new NativeCallback((coordinate, unit) => {
  event("marker=" + coordinate.sub(record).toInt32() + ":" +
        hex8(coordinate.readU8()) + ":" +
        hex8(coordinate.add(1).readU8()) + ":" + hex8(unit));
}, "void", ["pointer", "uchar"], "mscdecl");
const refresh = new NativeCallback(() => event("refresh"),
                                   "void", ["pointer"], "thiscall");

keepAlive.push(initialize, readState, refreshImage, storePair, actionClass,
               nearest, copyPair, marker, refresh);
Interceptor.replace(address(0x45f710), initialize);
Interceptor.replace(address(0x418c90), readState);
Interceptor.attach(address(0x443120), {
  onEnter(args) { event("store_state=" + args[0].toUInt32()); }
});
Interceptor.replace(address(0x43fd34), refreshImage);
Interceptor.replace(address(0x418cd0), storePair);
Interceptor.replace(address(0x43b470), actionClass);
Interceptor.replace(address(0x43f040), nearest);
Interceptor.replace(address(0x4065a0), copyPair);
Interceptor.replace(address(0x435900), marker);
Interceptor.replace(address(0x43fcc9), refresh);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x442b03), "uint",
    ["pointer", "uchar", "uchar", "uint", "uint"], "thiscall");
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  record = Memory.alloc(0x24);
  record.writeByteArray(new Uint8Array(0x24));
  record.add(4).writeU8(vector.unit & 0xff);
  record.add(6).writeU8(vector.old_coordinate & 0xff);
  record.add(7).writeU8((vector.old_coordinate >>> 8) & 0xff);
  const result = invoke(record, vector.x, vector.y, vector.image_state,
                        vector.skip_state_update) >>> 0;
  rows.push("ret=" + result + ";events=" + events + "record=" +
            hex8(record.add(6).readU8()) + ":" +
            hex8(record.add(7).readU8()) + "unit=" +
            hex8(record.add(4).readU8()));
}
send({rows: rows});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    source = list(csv.DictReader(stream, delimiter="\t"))
  if not source:
    raise ValueError("unit map position vector file is empty")
  return [{
      "name": row["case"],
      "x": int(row["x"], 16),
      "y": int(row["y"], 16),
      "image_state": int(row["image_state"], 16),
      "skip_state_update": int(row["skip"], 16),
      "state": int(row["state"], 16),
      "unit": int(row["unit"], 16),
      "old_coordinate": int(row["old_coordinate"], 16),
      "candidate_x": int(row["candidate_x"], 16),
      "candidate_y": int(row["candidate_y"], 16),
      "action_class": int(row["action_class"], 16),
  } for row in source]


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
    if not finished.wait(60):
      raise RuntimeError("unit map position worker produced no snapshot")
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
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else "<missing>"
      expected = native_rows[index] if index < len(native_rows) else "<missing>"
      if actual != expected:
        print("mismatch at row " + str(index) + ": " + vectors[index]["name"])
        print("C++:    " + actual)
        print("native: " + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "unit-map-position",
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
  print("PASS: " + str(len(vectors)) + " unit map position snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
