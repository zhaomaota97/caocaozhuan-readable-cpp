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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_teardown_chain.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
FIELDS = (
    "operation", "receiver", "tracked_handle", "fixed_window_1",
    "fixed_window_2", "main_window", "tracker_map", "child_result",
    "unlink_result", "show_result_1", "show_result_2",
    "set_parent_result_1", "set_parent_result_2", "teardown_byte",
)
FUNCTIONS = ["0x0046D207", "0x0046E9DB", "0x00470036"]

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";
let showCalls = 0;
let setParentCalls = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

const showReplacement = new NativeCallback((window, command) => {
  const result = showCalls++ === 0 ? current.show_result_1
                                   : current.show_result_2;
  trace += "show=" + pointerHex(window) + ":" + hex32(command) + ":" +
      hex32(result) + ";";
  return result | 0;
}, "int", ["pointer", "int"], "stdcall");

const parentReplacement = new NativeCallback((window, parent) => {
  const result = setParentCalls++ === 0 ? current.set_parent_result_1
                                       : current.set_parent_result_2;
  trace += "parent=" + pointerHex(window) + ":" + pointerHex(parent) + ":" +
      hex32(result) + ";";
  return ptr(result >>> 0);
}, "pointer", ["pointer", "pointer"], "stdcall");

const childReplacement = new NativeCallback(child => {
  trace += "destroy_child=self;";
  return current.child_result >>> 0;
}, "uint", ["pointer"], "fastcall");

const unlinkReplacement = new NativeCallback((map, key) => {
  trace += "unlink_tracker=" + pointerHex(map) + ":" + hex32(key) + ";";
  return current.unlink_result >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");

keepAlive.push(showReplacement, parentReplacement, childReplacement,
               unlinkReplacement);
replaceIat("ShowWindow", showReplacement);
replaceIat("SetParent", parentReplacement);
Interceptor.replace(address(0x46e77e), childReplacement);
Interceptor.replace(address(0x462696), unlinkReplacement);

const originalTeardown = new NativeFunction(
    address(0x46e9db), "void", ["pointer"], "fastcall");
keepAlive.push(originalTeardown);
const teardownReplacement = new NativeCallback(receiver => {
  if (current.operation === 0x470036) {
    trace += "teardown=self;";
    receiver.add(0x1f).writeU8(current.teardown_byte & 0xff);
  } else {
    originalTeardown(receiver);
  }
}, "void", ["pointer"], "fastcall");
keepAlive.push(teardownReplacement);
Interceptor.replace(address(0x46e9db), teardownReplacement);

const functions = {
  0x46d207: new NativeFunction(address(0x46d207), "void", ["pointer"],
                                "thiscall"),
  0x470036: new NativeFunction(address(0x470036), "void",
                                ["pointer"], "fastcall"),
};
keepAlive.push(functions[0x46d207], functions[0x470036]);

const results = vectors.map(vector => {
  current = vector;
  trace = "";
  showCalls = 0;
  setParentCalls = 0;
  address(0x4b5ff8).writePointer(ptr(vector.fixed_window_1 >>> 0));
  address(0x4b5ffc).writePointer(ptr(vector.fixed_window_2 >>> 0));
  address(0x4b6a68).writePointer(ptr(vector.main_window >>> 0));
  address(0x4b68e8).writePointer(ptr(vector.tracker_map >>> 0));
  const receiver = Memory.alloc(0x20);
  const initial = new Uint8Array(0x20);
  for (let index = 0; index < initial.length; index += 1) {
    initial[index] = (index * 5 + 3) & 0xff;
  }
  receiver.writeByteArray(initial);
  receiver.add(4).writeU32(vector.tracked_handle >>> 0);
  if (vector.operation === 0x46d207) {
    functions[0x46d207](receiver);
  } else if (vector.operation === 0x470036) {
    functions[0x470036](receiver);
  } else {
    originalTeardown(receiver);
  }
  const memory = Array.from(
      new Uint8Array(receiver.readByteArray(0x20)),
      value => value.toString(16).padStart(2, "0")).join("");
  return "name=" + vector.case + " memory=" + memory + " trace=" + trace;
});
send({done: true, rows: results});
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
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{"case": row["case"], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def find_import_iat(executable, name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(name + " import is absent")


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", ""))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
      elif payload.get("done"):
        payloads.append(payload)
      finished.set()

  iat = {name: find_import_iat(executable, name)
         for name in ("ShowWindow", "SetParent")}
  source = (FRIDA_SOURCE
      .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
      .replace("__IAT__", json.dumps(iat, separators=(",", ":"))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError("window teardown worker produced no snapshot")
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
  if sha256(executable) != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run([str(probe), str(vectors_path)], check=True,
                             capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        print(f"mismatch at row {index}: C++={cxx_rows[index]!r} "
              f"native={native_rows[index]!r}")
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
        "suite": "window-teardown-chain",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": sha256(executable),
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": FUNCTIONS,
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} window-teardown-chain snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())

