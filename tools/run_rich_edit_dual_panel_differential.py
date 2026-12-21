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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_dual_panel.tsv"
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
function normalizedReceiver(value) {
  return receiverObject !== null && value.equals(receiverObject)
      ? current.receiver : u32(value);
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

const centerWindow = new NativeCallback((window, anchor) => {
  event("center:window=" + hex32(window) + ":anchor=" + hex32(anchor));
}, "void", ["pointer", "pointer"], "mscdecl");

const getDlgItem = new NativeCallback((window, id) => {
  let resolved = 0;
  if (id === 0x402) resolved = current.first_control;
  else if (id === 0x403) resolved = current.second_control;
  else if (id === 0x405) resolved = current.list_control;
  event("control:id=" + hex32(id) + ":window=" + hex32(resolved));
  return ptr(resolved);
}, "pointer", ["pointer", "int"], "stdcall");

const installTracker = new NativeCallback((holder, window) => {
  const object = receiverObject !== null &&
          u32(holder) === u32(receiverObject.add(0x0c))
      ? current.receiver : u32(holder);
  event("tracker:object=" + hex32(object) +
        ":window=" + hex32(window));
}, "void", ["pointer", "uint"], "mscdecl");

const formatItem = new NativeCallback((output, format, label) => {
  let index = 0;
  if (u32(label) === u32(address(0x00486cb8))) index = 1;
  else if (u32(label) !== u32(address(0x00486ca8)))
    throw new Error("unexpected item label pointer");
  event("format:index=" + hex32(index));
  const text = "label-" + index;
  output.writeUtf8String(text);
  return text.length;
}, "int", ["pointer", "pointer", "pointer"], "mscdecl");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  let text = "send:window=" + hex32(window) + ":message=" + hex32(message) +
      ":wparam=" + hex32(wparam);
  if (message === 0x1307) {
    const format = ptr(lparam);
    const label = format.add(0x0c).readPointer().readUtf8String();
    text += ":size=" + hex32(format.readU32()) + ":text=" + label;
  }
  event(text);
  return current.send_result | 0;
}, "int", ["pointer", "uint", "uint", "pointer"], "stdcall");

const switchMode = new NativeCallback((receiver, mode) => {
  event("switch:object=" + hex32(normalizedReceiver(receiver)) +
        ":mode=" + hex32(mode));
}, "void", ["pointer", "uint"], "mscdecl");

const nestedMethod = new NativeCallback((object, window, message, wparam, lparam) => {
  const first = object.equals(receiverObject.add(0x18));
  event("editor:index=" + hex32(first ? 1 : 2) + ":object=" +
        hex32(current.receiver) + ":window=" + hex32(window) +
        ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
        ":lparam=" + hex32(lparam));
  return (first ? current.nested1_result : current.nested2_result) | 0;
}, "int", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const trackerStub = makeThiscallCallbackWrapper(installTracker, 1);
const switchStub = makeThiscallCallbackWrapper(switchMode, 1);
const nestedStub = makeThiscallCallbackWrapper(nestedMethod, 4);
keepAlive.push(centerWindow, getDlgItem, formatItem, sendMessage,
               nestedMethod);
Interceptor.replace(address(0x004623A6), centerWindow);
Interceptor.replace(address(0x0046280A), trackerStub);
Interceptor.replace(address(0x0046EDBA), switchStub);
replaceIat("GetDlgItem", getDlgItem);
replaceIat("wsprintfA", formatItem);
replaceIat("SendMessageA", sendMessage);

const callInitialize = new NativeFunction(
    makeThiscallCaller(0), "void", ["pointer", "pointer"], "mscdecl");
keepAlive.push(callInitialize);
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
  address(0x004b6a68).writePointer(ptr(vector.anchor));
  const object = zeroed(0x80);
  const firstTable = zeroed(0x30);
  const secondTable = zeroed(0x30);
  firstTable.add(0x24).writePointer(nestedStub);
  secondTable.add(0x24).writePointer(nestedStub);
  object.add(0x04).writePointer(ptr(vector.window));
  object.add(0x18).writePointer(firstTable);
  object.add(0x28).writePointer(ptr(vector.first_editor));
  object.add(0x68).writePointer(secondTable);
  object.add(0x78).writePointer(ptr(vector.second_editor));
  receiverObject = object;
  callInitialize(address(0x0046EC96), object);
  return "name=" + vector.name + " events=" + events;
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
    raise ValueError("dual-panel vector file is empty")
  return [{
      "name": row["name"],
      **{
          key: int(value, 16)
          for key, value in row.items()
          if key != "name"
      },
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
      raise RuntimeError("dual-panel worker produced no snapshot")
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

  iat = {
      name: find_import_iat(executable, name)
      for name in ("GetDlgItem", "SendMessageA", "wsprintfA")
  }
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
      "suite": "rich-edit-dual-panel",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0046EC96"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " dual-panel snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
