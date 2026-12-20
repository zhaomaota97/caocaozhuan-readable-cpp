#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_action_lookup.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const sendMessageIat = __SEND_MESSAGE_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let observedMessage = { window: 0, wparam: 0, request: [0, 0, 0] };

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }

const sendMessage = new NativeCallback(
    (window, value, wparam, lparam) => {
      observedMessage = { window: ptr(window).toUInt32(), wparam: wparam >>> 0,
                          request: [0, 0, 0] };
      const request = ptr(lparam);
      observedMessage.request = [request.readU32(), request.add(4).readU32(),
                                 request.add(8).readU32()];
      request.add(0x20).writeU32(
          (request.add(4).readU32() ^ 0x12345678) >>> 0);
      return current.message_result;
    }, "int", ["pointer", "uint", "uint", "int"], "stdcall");
keepAlive.push(sendMessage);
const slot = moduleBase.add(sendMessageIat);
Memory.protect(slot, Process.pointerSize, "rw-");
slot.writePointer(sendMessage);

const queryIdentity = new NativeFunction(
    address(0x00463F9C), "uint", ["pointer", "int"], "thiscall");
const rebuildTable = new NativeFunction(
    address(0x004768C0), "uint", [], "mscdecl");
keepAlive.push(queryIdentity, rebuildTable);

function seedRecords(clean) {
  const base = address(0x004A1B68);
  for (let index = 0; index < 0xAE; index += 1) {
    const word = clean[Math.floor(index / 32)] >>> 0;
    const selected = ((word >>> (index % 32)) & 1) !== 0;
    base.add(index * 0x48 + 0x2A).writeU8(selected ? 0 : 1);
  }
}

function snapshot(vector) {
  current = vector;
  if (vector.operation === 0x00463F9C) {
    const object = Memory.alloc(0x20);
    object.add(0x10).writePointer(ptr(vector.object_window));
    const result = queryIdentity(object, vector.identity | 0);
    return "name=" + vector.case + " result=" + hex8(result) +
        " window=" + hex8(observedMessage.window) +
        " message=" + hex8(0x1005) +
        " wparam=" + hex8(observedMessage.wparam) +
        " command=" + hex8(observedMessage.request[0]) +
        " index=" + hex8(observedMessage.request[1]) +
        " reserved=" + hex8(observedMessage.request[2]);
  }
  if (vector.operation === 0x004768C0) {
    seedRecords(vector.clean);
    const result = rebuildTable();
    const table = address(0x004B6CF0);
    let values = "";
    for (let index = 0; index < 0x200; index += 1) {
      values += hex8(table.add(index * 4).readU32());
    }
    return "name=" + vector.case + " result=" + hex8(result) +
        " table=" + values;
  }
  throw new Error("unknown action lookup operation");
}

send({ done: true, rows: vectors.map(snapshot) });
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def parse_hex(text):
  value = int(text, 16)
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("action lookup vector file is empty")
  return [{
      "case": row["case"],
      "operation": int(row["operation"], 16),
      "object_window": int(row["object_window"], 16),
      "identity": parse_hex(row["identity"]),
      "clean": [int(row["clean" + str(index)], 16) for index in range(6)],
      "message_result": parse_hex(row["message_result"]),
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, send_message_iat):
  finished = threading.Event()
  rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", ""))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  source = (FRIDA_SOURCE
            .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
            .replace("__SEND_MESSAGE_IAT__", str(send_message_iat)))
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
      raise RuntimeError("action lookup worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return rows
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
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  send_message_iat = find_import_iat(executable, "SendMessageA")
  native_rows = run_native(
      vectors, executable, working_directory, send_message_iat)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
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
      print("row count mismatch")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "native-action-lookup",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00463F9C", "0x004768C0"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action lookup snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
