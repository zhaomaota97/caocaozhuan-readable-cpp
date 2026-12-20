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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_message_helpers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function event(text) { events += text + "/"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const sendMessage = new NativeCallback(
    (window, message, wparam, lparam) => {
      event("m=" + hex32(window.toUInt32()) + ":" + hex32(message) + ":" +
            hex32(wparam) + ":" + hex32(lparam));
      return current.message_result;
    }, "int", ["pointer", "uint", "uint", "int"], "stdcall");
keepAlive.push(sendMessage);
Interceptor.attach(address(0x004746AD), {
  onEnter(args) {
    event("p=" + hex32(this.context.ecx.toUInt32()) + ":" +
          hex32(args[0].toUInt32()));
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(8);
  }
});
replaceIat("SendMessageA", sendMessage);

const updateFixed = new NativeFunction(
    address(0x00465392), "void", [], "mscdecl");
const choiceBias = new NativeFunction(
    address(0x00465453), "int", ["pointer", "int"], "thiscall");
keepAlive.push(updateFixed, choiceBias);

function snapshot(vector) {
  current = vector;
  events = "";
  const choiceStorage = Memory.alloc(0x100);
  choiceStorage.writeByteArray(new Array(0x100).fill(0));
  const array = choiceStorage.add(0x80);
  array.add(vector.index * 4).writeU32(vector.choice);
  const object = Memory.alloc(0x20);
  object.add(0x10).writePointer(ptr(0x61000000));
  object.add(0x18).writePointer(array);
  let result = 0;
  if (vector.operation === 0x00465392) updateFixed();
  else if (vector.operation === 0x00465453) result = choiceBias(object, vector.index);
  else throw new Error("unknown rich-edit operation");
  return "name=" + vector.case + " result=" + hex32(result) +
      " events=" + events;
}

send({done: true, rows: vectors.map(snapshot)});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def signed32(value):
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("rich-edit vector file is empty")
  return [{
      "case": row["case"],
      "operation": int(row["operation"], 16),
      "index": signed32(int(row["index"], 16)),
      "choice": int(row["choice"], 16),
      "message_result": signed32(int(row["message_result"], 16)),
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


def run_native(vectors, executable, working_directory, iat):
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
            .replace("__IAT__", json.dumps(iat)))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("rich-edit worker produced no snapshot")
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

  iat = {"SendMessageA": find_import_iat(executable, "SendMessageA")}
  native_rows = run_native(vectors, executable, working_directory, iat)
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
      "suite": "rich-edit-message-helpers",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00465392", "0x00465453"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " rich-edit snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
