#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_camera.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0047BF83,)

IAT = {
    "SendMessageA": 0x000862F4,
    "InvalidateRect": 0x000862A4,
    "UpdateWindow": 0x000862A8,
}

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function setWord(rva, value) { address(rva).writeU32(value >>> 0); }
function readWord(rva) { return address(rva).readU32() >>> 0; }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  trace += "send:" + hex32(window) + ":" + hex32(message) + ":" +
           hex32(wparam) + ":" + hex32(lparam) + "/";
  return current.send_result;
}, "int", ["pointer", "uint", "uint", "uint"], "stdcall");

const invalidateRect = new NativeCallback((window, rectangle, erase) => {
  trace += "invalidate:" + hex32(window) + ":" + hex32(rectangle) + ":" +
           hex32(erase) + "/";
  return 1;
}, "int", ["pointer", "pointer", "int"], "stdcall");

const updateWindow = new NativeCallback(window => {
  trace += "update:" + hex32(window) + "/";
  return 1;
}, "int", ["pointer"], "stdcall");

const refreshState = new NativeCallback(object => {
  trace += "refresh:" + hex32(object) + "/";
}, "void", ["pointer"], "thiscall");

const moveCamera = new NativeCallback((object, x, y, mode) => {
  trace += "move:" + hex32(object) + ":" + hex32(x) + ":" + hex32(y) + ":" +
           hex32(mode) + "/";
}, "void", ["pointer", "int", "int", "uint"], "thiscall");

keepAlive.push(sendMessage, invalidateRect, updateWindow, refreshState,
               moveCamera);
replaceIat("SendMessageA", sendMessage);
replaceIat("InvalidateRect", invalidateRect);
replaceIat("UpdateWindow", updateWindow);
const refreshHook = Interceptor.replace(address(0x00453E32), refreshState);
const moveHook = Interceptor.replace(address(0x00454B7E), moveCamera);
keepAlive.push(refreshHook, moveHook);

const resizeHandler = new NativeFunction(
    address(0x0047BF83), "void", ["pointer", "uint", "uint"], "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  address(0x004B4250).writeByteArray(new Uint8Array(0x54));
  setWord(0x004B4250 + 0x00, vector.present);
  setWord(0x004B4250 + 0x04, vector.origin_x);
  setWord(0x004B4250 + 0x08, vector.origin_y);
  setWord(0x004B4250 + 0x34, vector.limit_x);
  setWord(0x004B4250 + 0x38, vector.limit_y);
  setWord(0x004B4250 + 0x40, vector.top_trim);
  setWord(0x004B4250 + 0x50, vector.state_flag);
  setWord(0x004B6A8C, vector.active_window);
  resizeHandler(ptr(vector.window), vector.wparam, vector.lparam);
  return "name=" + vector.name + " events=" + trace + " fields=" +
      hex32(readWord(0x004B4250 + 0x00)) + ":" +
      hex32(readWord(0x004B4250 + 0x04)) + ":" +
      hex32(readWord(0x004B4250 + 0x08)) + ":" +
      hex32(readWord(0x004B4250 + 0x14)) + ":" +
      hex32(readWord(0x004B4250 + 0x18)) + ":" +
      hex32(readWord(0x004B4250 + 0x34)) + ":" +
      hex32(readWord(0x004B4250 + 0x38)) + ":" +
      hex32(readWord(0x004B4250 + 0x40)) + ":" +
      hex32(readWord(0x004B4250 + 0x50));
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
          "window": int(row["window"], 16),
          "active_window": int(row["active_window"], 16),
          "send_result": int(row["send_result"], 16),
          "present": int(row["present"], 16),
          "state_flag": int(row["state_flag"], 16),
          "wparam": int(row["wparam"], 16),
          "lparam": int(row["lparam"], 16),
          "origin_x": int(row["origin_x"], 16),
          "origin_y": int(row["origin_y"], 16),
          "limit_x": int(row["limit_x"], 16),
          "limit_y": int(row["limit_y"], 16),
          "top_trim": int(row["top_trim"], 16),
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
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
          "__IAT__", json.dumps(IAT, separators=(",", ":")))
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
      raise RuntimeError("map-camera worker produced no snapshot")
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
      "suite": "map-camera",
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
  print("PASS: " + str(len(vectors)) + " map-camera snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
