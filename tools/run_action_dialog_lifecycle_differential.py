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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dialog_lifecycle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function pointerValue(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() >>> 0);
}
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

const isWindow = new NativeCallback(window => {
  event("i=" + hex32(pointerValue(window)));
  return current.is_window ? 1 : 0;
}, "int", ["pointer"], "stdcall");
const createDialog = new NativeCallback(
    (instance, resource, parent, procedure, parameter) => {
      event("c=" + hex32(pointerValue(instance)) + ":" +
            hex32(pointerValue(resource)) + ":" +
            hex32(pointerValue(parent)) + ":" +
            hex32(pointerValue(procedure)) + ":" +
            hex32(parameter));
      return ptr(current.create_result);
    }, "pointer",
    ["pointer", "pointer", "pointer", "pointer", "pointer"], "stdcall");
const showWindow = new NativeCallback((window, command) => {
  event("s=" + hex32(pointerValue(window)) + ":" + hex32(command));
  return 1;
}, "int", ["pointer", "int"], "stdcall");
const prepare = new NativeCallback(() => event("p"), "void", [], "mscdecl");
const closeSession = new NativeCallback(() => event("x"), "void", [], "mscdecl");
const resetStatus = new NativeCallback(() => event("r"), "void", [], "mscdecl");
keepAlive.push(isWindow, createDialog, showWindow, prepare, closeSession,
               resetStatus);
replaceIat("IsWindow", isWindow);
replaceIat("CreateDialogParamA", createDialog);
replaceIat("ShowWindow", showWindow);
Interceptor.replace(address(0x4607ff), prepare);
Interceptor.replace(address(0x47645e), closeSession);
Interceptor.replace(address(0x426c32), resetStatus);

const openDialog = new NativeFunction(
    address(0x479b59), "uint", [], "mscdecl");
const initializeDialog = new NativeFunction(
    address(0x479bbd), "uchar", [], "mscdecl");
const closeDialog = new NativeFunction(
    address(0x479bd9), "void", [], "mscdecl");
const hideDialog = new NativeFunction(
    address(0x479bf1), "void", [], "mscdecl");
keepAlive.push(openDialog, initializeDialog, closeDialog, hideDialog);

function snapshot(vector) {
  current = vector;
  events = "";
  moduleBase.add(0x4b7504 - 0x400000).writeU32(vector.selected);
  moduleBase.add(0x4b7508 - 0x400000).writeU32(vector.secondary);
  moduleBase.add(0x4b5fd8 - 0x400000).writeU32(vector.popup);
  moduleBase.add(0x4b5fdc - 0x400000).writeU32(vector.auxiliary);
  moduleBase.add(0x4b6a60 - 0x400000).writeU32(vector.instance);
  moduleBase.add(0x4b6a68 - 0x400000).writeU32(vector.parent);
  moduleBase.add(0x48bae0 - 0x400000).writeU32(0x11111111);
  moduleBase.add(0x48bae4 - 0x400000).writeU32(0x22222222);
  moduleBase.add(0x48bae8 - 0x400000).writeU32(0x33333333);

  let result = 0;
  switch (vector.operation) {
    case 0x00479B59: result = openDialog(); break;
    case 0x00479BBD: result = initializeDialog(); break;
    case 0x00479BD9: closeDialog(); break;
    case 0x00479BF1: hideDialog(); break;
    default: throw new Error("unknown lifecycle operation");
  }

  return "name=" + vector.case + " result=" + hex32(result) +
      " selected=" + hex32(moduleBase.add(0x4b7504 - 0x400000).readU32()) +
      " popup=" + hex32(moduleBase.add(0x4b5fd8 - 0x400000).readU32()) +
      " auxiliary=" + hex32(moduleBase.add(0x4b5fdc - 0x400000).readU32()) +
      " secondary=" + hex32(moduleBase.add(0x4b7508 - 0x400000).readU32()) +
      " menu=" + hex32(moduleBase.add(0x48bae0 - 0x400000).readU32()) +
      hex32(moduleBase.add(0x48bae4 - 0x400000).readU32()) +
      hex32(moduleBase.add(0x48bae8 - 0x400000).readU32()) +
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


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("lifecycle vector file is empty")
  fields = (
      "operation", "selected", "secondary", "popup", "auxiliary",
      "instance", "parent", "is_window", "create_result", "expected_result")
  result = []
  for row in rows:
    vector = {"case": row["case"]}
    for field in fields:
      vector[field] = int(row[field], 16)
    result.append(vector)
  return result


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, imports):
  finished = threading.Event()
  rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", ""))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
        rows.extend(payload.get("rows", []))
        finished.set()

  source = (FRIDA_SOURCE
            .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
            .replace("__IAT__", json.dumps(imports)))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("action dialog worker produced no snapshot")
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
  parser.add_argument("--case")
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  if args.case:
    vectors = [vector for vector in vectors if vector["case"] == args.case]
    if not vectors:
      raise ValueError("differential case was not found: " + args.case)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  imports = {
      name: find_import_iat(executable, name)
      for name in ("IsWindow", "CreateDialogParamA", "ShowWindow")
  }
  native_rows = run_native(vectors, executable, working_directory, imports)
  command = [str(probe), str(args.vectors.resolve())]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding="utf-8")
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
      "suite": "action-dialog-lifecycle",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00479B59", "0x00479BBD", "0x00479BD9", "0x00479BF1"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action-dialog snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
