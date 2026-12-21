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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_choice_dialog.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverObject = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function normalized(object) {
  return receiverObject !== null &&
          (object.equals(receiverObject) || object.equals(receiverObject.add(0x14)))
      ? current.receiver : u32(object);
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeThiscallCaller(stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 16 + index * 4);
  code.push(0x8b, 0x45, 0x08, 0x8b, 0x4d, 0x0c, 0xff, 0xd0, 0x5d);
  const stackBytes = (stackArgumentCount + 2) * 4;
  code.push(0xc2, stackBytes & 0xff, stackBytes >>> 8);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}

muteNativeAudioImports();

const drawDefault = new NativeCallback((item, mode, point) => {
  event("d:" + hex32(item) + ":" + hex32(mode) + ":" + hex32(point));
}, "void", ["pointer", "int", "pointer"], "mscdecl");

const insertChoice = new NativeCallback((object, first, second, third) => {
  event("i:004b0770:" + hex32(first & 0xff) + ":" +
        hex32(second & 0xff) + ":" + hex32(third & 0xff) + ":" +
        hex32(current.insert_result));
  return current.insert_result | 0;
}, "int", ["pointer", "uint", "uint", "uint"], "mscdecl");

const endDialog = new NativeCallback((window, result) => {
  event("x:" + hex32(window) + ":" + hex32(result) + ":" +
        hex32(current.end_result));
  return current.end_result | 0;
}, "int", ["pointer", "int"], "stdcall");

const nestedMethod = new NativeCallback(
    (object, window, message, wparam, lparam) => {
  event("e:" + hex32(normalized(object)) + ":" + hex32(window) + ":" +
        hex32(message) + ":" + hex32(wparam) + ":" + hex32(lparam) + ":" +
        hex32(current.nested_result));
  return current.nested_result | 0;
}, "int", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const outerMethod = new NativeCallback((object, message, wparam, lparam) => {
  event("o:" + hex32(normalized(object)) + ":" + hex32(message) + ":" +
        hex32(wparam) + ":" + hex32(lparam) + ":" +
        hex32(current.outer_result));
  return current.outer_result | 0;
}, "int", ["pointer", "uint", "uint", "uint"], "mscdecl");

const insertStub = makeThiscallCallbackWrapper(insertChoice, 3);
const nestedStub = makeThiscallCallbackWrapper(nestedMethod, 4);
const outerStub = makeThiscallCallbackWrapper(outerMethod, 3);
keepAlive.push(drawDefault, insertChoice, endDialog, nestedMethod, outerMethod);
Interceptor.replace(address(0x00471fde), drawDefault);
Interceptor.replace(address(0x0040d79c), insertStub);
replaceIat("EndDialog", endDialog);

const callHandler = new NativeFunction(
    makeThiscallCaller(3), "int",
    ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(callHandler);
Interceptor.flush();

function zeroed(size) {
  const block = Memory.alloc(size);
  block.writeByteArray(new Array(size).fill(0));
  keepAlive.push(block);
  return block;
}

function snapshot(vector) {
  current = vector;
  events = "";
  const object = zeroed(0x40);
  const outerTable = zeroed(0x20);
  const nestedTable = zeroed(0x30);
  outerTable.add(0x04).writePointer(outerStub);
  nestedTable.add(0x24).writePointer(nestedStub);
  object.writePointer(outerTable);
  object.add(0x04).writePointer(ptr(vector.window));
  object.add(0x0c).writeU8(vector.first_selection & 0xff);
  object.add(0x0e).writeU8(vector.second_selection & 0xff);
  object.add(0x0f).writeU8(vector.third_selection & 0xff);
  object.add(0x14).writePointer(nestedTable);
  receiverObject = object;
  const result = callHandler(address(0x0046f0ac), object, vector.message,
                             vector.wparam, vector.lparam);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("choice-dialog vector file is empty")
  return [{key: value if key == "name" else int(value, 16)
           for key, value in row.items()} for row in rows]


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
            .replace("__IAT__", json.dumps(iat, separators=(",", ":"))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(45):
      raise RuntimeError("choice-dialog worker produced no snapshot")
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

  iat = {"EndDialog": find_import_iat(executable, "EndDialog")}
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
      "suite": "rich-edit-choice-dialog",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0046F0AC"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " choice-dialog snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
