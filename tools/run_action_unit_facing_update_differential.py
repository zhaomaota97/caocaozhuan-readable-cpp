#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_unit_facing_update.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00457428

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const recordTable = moduleBase.add(0x4b2c50 - 0x400000);
const mapReceiver = moduleBase.add(0x4b4250 - 0x400000);
const timingReceiver = moduleBase.add(0x4b1b18 - 0x400000);
const soundReceiver = moduleBase.add(0x4b69b0 - 0x400000);
const coordinates = Memory.alloc(0x73 * 2);
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value & 0xff).toString(16).padStart(2, "0"); }
function event(text) { events += text + ";"; }
function recordIndex(record) {
  const difference = record.toUInt32() - recordTable.toUInt32();
  if (difference < 0 || difference % 0x24 !== 0) return 0xffffffff;
  const index = (difference / 0x24) >>> 0;
  return index < 0x73 ? index : 0xffffffff;
}
function recordFor(index) {
  if (current.record0.index === index) return current.record0;
  if (current.record1.index === index) return current.record1;
  return {identity: 0, state: 0, direction: 0, flags: 0, unit: 0};
}
function recordName(record) {
  const index = recordIndex(record);
  return index < 0x73 ? String(index) : "invalid";
}
function receiverName(receiver, expected) {
  return receiver.equals(expected) ? "fixed:" : "other:";
}

const identity = new NativeCallback(record => {
  const index = recordIndex(record);
  return index < 0x73 ? recordFor(index).identity >>> 0 : 0;
}, "uint", ["pointer"], "thiscall");
const state = new NativeCallback(record => {
  const index = recordIndex(record);
  const value = index < 0x73 ? recordFor(index).state & 0xff : 0;
  event("state=" + recordName(record) + ":" + value);
  return value;
}, "uchar", ["pointer"], "thiscall");
const direction = new NativeCallback(record => {
  const index = recordIndex(record);
  const value = index < 0x73 ? recordFor(index).direction & 0xff : 0;
  event("direction=" + recordName(record) + ":" + value);
  return value;
}, "uchar", ["pointer"], "thiscall");
const unit = new NativeCallback(record => {
  const index = recordIndex(record);
  return index < 0x73 ? recordFor(index).unit & 0xff : 0;
}, "uchar", ["pointer"], "thiscall");
const coordinate = new NativeCallback(record => {
  const index = recordIndex(record);
  return coordinates.add((index < 0x73 ? index : 0) * 2);
}, "pointer", ["pointer"], "thiscall");
const relative = new NativeCallback(
    (first, second, diagonal, storeFirst, storeSecond) => {
      event("relative=" + first + ":" + second + ":" + diagonal + ":" +
            storeFirst + ":" + storeSecond);
      return current.relative & 0xff;
    }, "uchar", ["uchar", "uchar", "int", "int", "int"], "mscdecl");
const selectImage = new NativeCallback((value, mode) => {
  event("select=" + value + ":" + mode);
}, "void", ["uchar", "uchar"], "mscdecl");
const mask = new NativeCallback((record, requested) => {
  const index = recordIndex(record);
  const flags = index < 0x73 ? recordFor(index).flags & 0xff : 0;
  const value = (flags & requested) === requested ? 1 : 0;
  event("mask=" + recordName(record) + ":" + requested + ":" + value);
  return value;
}, "uint", ["pointer", "uint"], "thiscall");
const clearBits = new NativeCallback((record, value) => {
  event("clear=" + recordName(record) + ":" + value);
}, "void", ["pointer", "uint"], "thiscall");
const setBits = new NativeCallback((record, value) => {
  event("setbits=" + recordName(record) + ":" + value);
}, "void", ["pointer", "uint"], "thiscall");
const refresh = new NativeCallback(record => {
  event("refresh=" + recordName(record));
}, "void", ["pointer"], "thiscall");
const origin = new NativeCallback((receiver, x, y) => {
  event("origin=" + receiverName(receiver, mapReceiver) + hex8(x) + ":" +
        hex8(y));
}, "void", ["pointer", "uint", "uint"], "thiscall");
const deadline = new NativeCallback((receiver, amount) => {
  event("deadline=" + receiverName(receiver, timingReceiver) + amount);
}, "void", ["pointer", "uint"], "thiscall");
const wait = new NativeCallback(() => event("wait"), "void", [], "mscdecl");
const image = new NativeCallback((record, value) => {
  event("image=" + recordName(record) + ":" + value);
}, "void", ["pointer", "uint"], "thiscall");

keepAlive.push(identity, state, direction, unit, coordinate, relative,
               selectImage, mask, clearBits, setBits, refresh,
               origin, deadline, wait, image, coordinates);
Interceptor.replace(address(0x45f670), identity);
Interceptor.replace(address(0x418c90), state);
Interceptor.replace(address(0x43e320), direction);
Interceptor.replace(address(0x41c2b0), unit);
Interceptor.replace(address(0x403360), coordinate);
Interceptor.replace(address(0x4351da), relative);
Interceptor.replace(address(0x435829), selectImage);
Interceptor.attach(address(0x406670), {
  onEnter(args) {
    event("set=" + recordName(this.context.ecx) + ":" +
          this.context.esp.add(4).readU32());
  }
});
Interceptor.replace(address(0x425af0), mask);
Interceptor.replace(address(0x406690), clearBits);
Interceptor.replace(address(0x442718), setBits);
Interceptor.replace(address(0x43fcc9), refresh);
Interceptor.replace(address(0x45503f), origin);
Interceptor.replace(address(0x403340), deadline);
Interceptor.replace(address(0x42c4e0), wait);
Interceptor.attach(address(0x47467a), {
  onEnter() {
    event("sound=" + receiverName(this.context.ecx, soundReceiver) +
          this.context.esp.add(4).readU32() + ":" +
          this.context.esp.add(8).readU32());
  }
});
Interceptor.replace(address(0x43fd34), image);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x457428), "void",
    ["pointer", "uint", "int", "uint", "int", "int", "int"], "thiscall");
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  for (let index = 0; index < 0x73; index += 1) {
    coordinates.add(index * 2).writeU16(0);
  }
  for (const record of [vector.record0, vector.record1]) {
    if (record.index < 0x73) {
      coordinates.add(record.index * 2)
          .writeU16((record.x & 0xff) | ((record.y & 0xff) << 8));
    }
  }
  invoke(mapReceiver, vector.action, vector.target, vector.direction,
         vector.rotate, vector.center_map, vector.wait_after);
  rows.push(events);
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
    raise ValueError("action unit facing vector file is empty")
  vectors = []
  for row in source:
    records = []
    for prefix in ("first", "second"):
      records.append({
          "index": int(row[prefix + "_index"], 16),
          "identity": int(row[prefix + "_identity"], 16),
          "state": int(row[prefix + "_state"], 16),
          "x": int(row[prefix + "_x"], 16),
          "y": int(row[prefix + "_y"], 16),
          "direction": int(row[prefix + "_direction"], 16),
          "flags": int(row[prefix + "_flags"], 16),
          "unit": int(row[prefix + "_unit"], 16),
      })
    vector = {
        "name": row["case"],
        "action": int(row["action"], 16),
        "target": int(row["target"], 16),
        "direction": int(row["direction"], 16),
        "rotate": int(row["rotate"], 16),
        "center_map": int(row["center_map"], 16),
        "wait_after": int(row["wait_after"], 16),
        "record0": records[0],
        "record1": records[1],
        "relative": int(row["relative"], 16),
    }
    if vector["target"] >= 0x80000000:
      vector["target"] -= 0x100000000
    vectors.append(vector)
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
      raise RuntimeError("action unit facing worker produced no snapshot")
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
      "suite": "action-unit-facing-update",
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
  print("PASS: " + str(len(vectors)) + " action unit facing snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
