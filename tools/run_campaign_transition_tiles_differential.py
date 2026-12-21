#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "campaign_transition_tiles.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00433726, 0x0043378D)


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";
let currentVector = null;
let mapBuffer = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function hexBytes(pointer, count) {
  const bytes = new Uint8Array(pointer.readByteArray(count));
  let result = "";
  for (let index = 0; index < bytes.length; index += 1)
    result += bytes[index].toString(16).padStart(2, "0");
  return result;
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const relativeCallback = new NativeCallback((output, packed) => {
  event("relative:packed=" + hex32(packed & 0xffff));
  output.writeU16((currentVector.relative_x & 0xff) |
                  ((currentVector.relative_y & 0xff) << 8));
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");
const containerCallback = new NativeCallback(
    (object, offset, first, count) => {
  event("container:object=" + hex32(object) + ":offset=" + hex32(offset) +
        ":first=" + hex32(first) + ":count=" + hex32(count));
  return mapBuffer;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const refreshCallback = new NativeCallback(
    (receiver, x, y, width, height) => {
  event("refresh:receiver=" + hex32(receiver) + ":x=" + hex32(x & 0xff) +
        ":y=" + hex32(y & 0xff) + ":width=" + hex32(width & 0xff) +
        ":height=" + hex32(height & 0xff));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(relativeCallback, containerCallback, refreshCallback);

Interceptor.replace(address(0x44fa1f), relativeCallback);
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(containerCallback, 3, 3));
Interceptor.replace(address(0x453b48),
                    makeThiscallCallbackWrapper(refreshCallback, 4, 4));

const markTile = new NativeFunction(
    address(0x433726), "void", ["uint"], "mscdecl");
const clearTile = new NativeFunction(
    address(0x43378d), "void", ["uint"], "mscdecl");
keepAlive.push(markTile, clearTile);
Interceptor.flush();

mapBuffer = Memory.alloc(0x4000);

function snapshot(vector) {
  events = "";
  currentVector = vector;
  address(0x4b422c).writeU8(vector.width & 0xff);
  const seed = new Uint8Array(0x4000);
  for (let index = 0; index < seed.length; index += 1)
    seed[index] = (Math.imul(index, 13) + 7) & 0xff;
  mapBuffer.writeByteArray(seed);
  if (vector.procedure === 0x00433726) markTile(vector.packed >>> 0);
  else clearTile(vector.packed >>> 0);
  return "name=" + vector.name + " buffer=" + hexBytes(mapBuffer, 0x4000) +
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
          "name": row["name"],
          "procedure": int(row["procedure"], 16),
          "packed": int(row["packed"], 16),
          "width": int(row["width"], 16),
          "relative_x": int(row["relative_x"], 16),
          "relative_y": int(row["relative_y"], 16),
      })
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
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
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
      raise RuntimeError("campaign-tile worker produced no snapshot")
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
        difference = next(
            (position for position, (left, right) in enumerate(zip(actual, expected))
             if left != right), min(len(actual), len(expected)))
        print("mismatch at row " + str(index))
        print("first difference: " + str(difference))
        print("C++:    " + actual[max(0, difference - 80):difference + 160])
        print("native: " + expected[max(0, difference - 80):difference + 160])
        print("C++ events:    " + actual[actual.find(" events="):])
        print("native events: " + expected[expected.find(" events="):])
        break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "campaign-transition-tiles",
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
  print("PASS: " + str(len(vectors)) +
        " campaign-transition tile snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
