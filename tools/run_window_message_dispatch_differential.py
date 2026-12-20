#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_message_dispatch.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00470686,)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let eventParts = [];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const baseEntry = new NativeCallback((message, wparam, lparam) => {
  eventParts.push("base=" + hex32(u32(message)) + ":" +
      hex32(u32(wparam)) + ":" + hex32(u32(lparam)) + ";");
}, "void", ["uint", "uint", "uint"], "mscdecl");

const notifyEntry = new NativeCallback((first, second) => {
  eventParts.push("notify=" + hex32(u32(first)) + ":" +
      hex32(u32(second)) + ";");
}, "void", ["uint", "uint"], "mscdecl");

const mouseEntry = new NativeCallback((object, x, y) => {
  const objectValue = u32(object);
  const first = u32(x);
  const highMatches =
      (first & 0xffff0000) === (objectValue & 0xffff0000) ? 1 : 0;
  eventParts.push("mouse=" + hex32(first & 0xffff) + ":" +
      hex32(u32(y)) + ":hi=" + highMatches + ";");
}, "void", ["pointer", "uint", "uint"], "thiscall");

const commandEntry = new NativeCallback((identifier, code) => {
  eventParts.push("command=" + hex32(u32(identifier)) + ":" +
      hex32(u32(code)) + ";");
}, "void", ["uint", "uint"], "mscdecl");

keepAlive.push(baseEntry, notifyEntry, mouseEntry, commandEntry);

const vtable = Memory.alloc(0x40);
vtable.writeByteArray(new Array(0x40).fill(0));
vtable.add(0x04).writePointer(baseEntry);
vtable.add(0x28).writePointer(notifyEntry);
vtable.add(0x2c).writePointer(mouseEntry);
vtable.add(0x30).writePointer(commandEntry);
const object = Memory.alloc(4);
object.writePointer(vtable);
keepAlive.push(vtable, object);

const dispatch = new NativeFunction(
    address(0x470686), "void", ["pointer", "uint", "uint", "uint"],
    "thiscall");
keepAlive.push(dispatch);

function snapshot(vector) {
  eventParts = [];
  dispatch(object, vector.message, vector.wparam, vector.lparam);
  return "name=" + vector.name + " events=" + eventParts.join("");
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
          "message": int(row["message"], 16),
          "wparam": int(row["wparam"], 16),
          "lparam": int(row["lparam"], 16),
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
      raise RuntimeError("window dispatch worker produced no snapshot")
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
      "suite": "window-message-dispatch",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " window-dispatch snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
