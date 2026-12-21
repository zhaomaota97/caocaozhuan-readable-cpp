#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "cursor_initialization.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex2(value) { return (value & 0xff).toString(16).padStart(2, "0"); }

const clientToScreen = new NativeCallback((window, point) => {
  const originalX = u32(point.readS32());
  const originalY = u32(point.add(4).readS32());
  current.events += "client-to-screen:" + hex32(window) + ":" +
      hex32(originalX) + ":" + hex32(originalY) + ":" +
      hex32(current.client_result) + ";";
  if (current.client_result !== 0) {
    point.writeS32(current.client_x | 0);
    point.add(4).writeS32(current.client_y | 0);
  }
  return current.client_result | 0;
}, "int", ["pointer", "pointer"], "stdcall");
const setCursorPosition = new NativeCallback((x, y) => {
  current.events += "set-cursor-pos:" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(current.set_cursor_pos_result) + ";";
  return current.set_cursor_pos_result | 0;
}, "int", ["int", "int"], "stdcall");
const setCursor = new NativeCallback(cursor => {
  current.events += "set-cursor:" + hex32(cursor) + ":" +
      hex32(current.set_cursor_result) + ";";
  return ptr(current.set_cursor_result >>> 0);
}, "pointer", ["pointer"], "stdcall");
keepAlive.push(clientToScreen, setCursorPosition, setCursor);

address(0x486320).writePointer(clientToScreen);
address(0x486270).writePointer(setCursorPosition);
address(0x486294).writePointer(setCursor);

const initializeCursor = new NativeFunction(
    address(0x425fe0), "pointer", ["pointer"], "thiscall");
keepAlive.push(initializeCursor);
Interceptor.flush();

function receiverBytes(receiver) {
  let result = "";
  for (let index = 0; index < 0x20; index += 1) {
    result += hex2(receiver.add(index).readU8());
  }
  return result;
}

function snapshot(vector) {
  current = Object.assign({}, vector, {events: ""});
  address(0x4b6a68).writeU32(vector.game_window >>> 0);
  address(0x497ff0).writeU32(vector.cursor >>> 0);
  const receiver = Memory.alloc(0x20);
  for (let index = 0; index < 0x20; index += 1) {
    receiver.add(index).writeU8(
        (vector.receiver_seed >>> ((index & 3) * 8)) & 0xff);
  }
  const returned = initializeCursor(receiver);
  return "name=" + vector.name + " events=" + current.events +
      "return=" + hex32(returned) + ";receiver=" + receiverBytes(receiver);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  result = []
  fields = (
      "receiver_seed", "game_window", "cursor", "client_result", "client_x",
      "client_y", "set_cursor_pos_result", "set_cursor_result",
  )
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      item = {"name": row["name"]}
      item.update({field: int(row[field], 16) for field in fields})
      result.append(item)
  if not result:
    raise ValueError("differential vector file is empty")
  return result


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get(
          "description", "native worker failed"))
      finished.set()
      return
    if message.get("type") != "send":
      return
    payload = message.get("payload", {})
    if "error" in payload:
      errors.append(payload["error"])
      finished.set()
    elif payload.get("done"):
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
    device.resume(pid)
    if not finished.wait(45):
      raise RuntimeError("cursor initialization worker produced no snapshot")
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
  cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f"mismatch at row {index}: C++={expected!r} native={actual!r}")
        break
    if len(cxx_rows) != len(native_rows):
      print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "cursor-initialization",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00425FE0"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} cursor initialization snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
