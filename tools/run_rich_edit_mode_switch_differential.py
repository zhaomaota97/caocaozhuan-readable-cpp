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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_mode_switch.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverObject = null;
let notificationObject = null;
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
function normalizedLparam(value) {
  return notificationObject !== null && u32(value) === u32(notificationObject)
      ? current.notify_window : u32(value);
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

const windowGetter = new NativeCallback(object => {
  const text = u32(object) === u32(receiverObject.add(0x18))
      ? current.first_editor : current.second_editor;
  return text | 0;
}, "int", ["pointer"], "mscdecl");

const updateCharBold = new NativeCallback(() => {
  event("bold");
}, "void", ["pointer", "pointer"], "mscdecl");

const isWindowVisible = new NativeCallback(window => {
  const handle = u32(window);
  let visible = 0;
  if (handle === current.first_editor) visible = current.visible_first;
  else if (handle === current.second_editor) visible = current.visible_second;
  event("visible:window=" + hex32(handle));
  return visible | 0;
}, "int", ["pointer"], "stdcall");

const showWindow = new NativeCallback((window, command) => {
  event("show:window=" + hex32(window) + ":command=" + hex32(command));
  return 0;
}, "int", ["pointer", "int"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("send:window=" + hex32(window) + ":message=" + hex32(message) +
        ":wparam=" + hex32(wparam) + ":lparam=" + hex32(lparam));
  return current.send_result | 0;
}, "int", ["pointer", "uint", "uint", "uint"], "stdcall");

const nestedMethod = new NativeCallback((object, window, message, wparam, lparam) => {
  const first = object.equals(receiverObject.add(0x18));
  const index = first ? 1 : 2;
  event("editor:index=" + hex32(index) + ":object=" + hex32(current.receiver) +
        ":window=" + hex32(window) + ":message=" + hex32(message) +
        ":wparam=" + hex32(wparam) + ":lparam=" +
        hex32(normalizedLparam(ptr(lparam))));
  return (first ? current.nested1_result : current.nested2_result) | 0;
}, "int", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const outerMethod = new NativeCallback((object, message, wparam, lparam) => {
  event("outer:object=" + hex32(normalizedReceiver(object)) +
        ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
        ":lparam=" + hex32(normalizedLparam(ptr(lparam))));
  return current.outer_result | 0;
}, "int", ["pointer", "uint", "uint", "uint"], "mscdecl");

const windowGetterStub = makeThiscallCallbackWrapper(windowGetter, 0);
const updateCharBoldStub = makeThiscallCallbackWrapper(updateCharBold, 1);
const nestedMethodStub = makeThiscallCallbackWrapper(nestedMethod, 4);
const outerMethodStub = makeThiscallCallbackWrapper(outerMethod, 3);
keepAlive.push(windowGetter, updateCharBold, isWindowVisible, showWindow,
               sendMessage, nestedMethod, outerMethod);
Interceptor.replace(address(0x00472C90), windowGetterStub);
Interceptor.replace(address(0x004746AD), updateCharBoldStub);
replaceIat("IsWindowVisible", isWindowVisible);
replaceIat("ShowWindow", showWindow);
replaceIat("SendMessageA", sendMessage);

const callSwitch = new NativeFunction(
    makeThiscallCaller(1), "void",
    ["pointer", "pointer", "int"], "mscdecl");
const callMessage = new NativeFunction(
    makeThiscallCaller(3), "int",
    ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
keepAlive.push(callSwitch, callMessage);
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
  const object = zeroed(0x80);
  const outerTable = zeroed(0x30);
  const firstTable = zeroed(0x30);
  const secondTable = zeroed(0x30);
  outerTable.add(0x04).writePointer(outerMethodStub);
  firstTable.add(0x24).writePointer(nestedMethodStub);
  secondTable.add(0x24).writePointer(nestedMethodStub);
  object.writePointer(outerTable);
  object.add(0x04).writePointer(ptr(vector.window));
  object.add(0x18).writePointer(firstTable);
  object.add(0x28).writePointer(ptr(vector.first_editor));
  object.add(0x68).writePointer(secondTable);
  object.add(0x78).writePointer(ptr(vector.second_editor));
  receiverObject = object;

  const notification = zeroed(0x10);
  notificationObject = notification;
  notification.writePointer(ptr(vector.notify_window));
  notification.add(0x08).writeU32(vector.notify_code);
  let result = 0;
  if (vector.operation === 0x0046EDBA) {
    callSwitch(address(0x0046EDBA), object, vector.mode | 0);
  } else if (vector.operation === 0x0046EBC7) {
    result = callMessage(address(0x0046EBC7), object, vector.message,
                         vector.wparam, u32(notification));
  } else {
    throw new Error("unknown rich-edit mode operation");
  }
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
    raise ValueError("rich-edit mode vector file is empty")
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
      raise RuntimeError("rich-edit mode worker produced no snapshot")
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
      for name in ("IsWindowVisible", "ShowWindow", "SendMessageA")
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
      "suite": "rich-edit-mode-switch",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0046EBC7", "0x0046EDBA"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " rich-edit mode snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
