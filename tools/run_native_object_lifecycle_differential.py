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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_object_lifecycle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const ownOperation = __OWN_OPERATION__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x700);
const map = Memory.alloc(4);
const head = Memory.alloc(8);
const tail = Memory.alloc(8);
let active = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function valueOf(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() >>> 0);
}
function pointer(value) { return ptr(value >>> 0); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function event(text) { events += text + "/"; }
function tagValue(value) {
  if (value === 0) return "null";
  if (value === object.toUInt32()) return "obj";
  if (value === object.add(0x0c).toUInt32()) return "obj+c";
  if (value === object.add(0x14).toUInt32()) return "obj+14";
  if (value === object.add(0x18).toUInt32()) return "obj+18";
  if (value === object.add(0x1c).toUInt32()) return "obj+1c";
  if (value === object.add(0x28).toUInt32()) return "obj+28";
  if (value === object.add(0x40).toUInt32()) return "obj+40";
  if (value === object.add(0x68).toUInt32()) return "obj+68";
  if (value === object.add(0x6a8).toUInt32()) return "obj+6a8";
  if (value === map.toUInt32()) return "map";
  if (value === head.toUInt32()) return "head";
  if (value === tail.toUInt32()) return "tail";
  if (value === 0x71000000) return "owned";
  return hex32(value);
}
function tag(pointerValue) { return tagValue(valueOf(pointerValue)); }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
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

const freeBlock = new NativeCallback(block => {
  event("f=" + tagValue(block >>> 0));
}, "void", ["uint"], "mscdecl");
const heapDestroy = new NativeCallback((target, flags) => {
  event("h=" + tag(target) + ":" + hex32(flags));
  return target;
}, "pointer", ["pointer", "uint"], "thiscall");
const baseHeapDestroy = new NativeCallback((target, flags) => {
  event("H=" + tag(target) + ":" + hex32(flags));
  return target;
}, "pointer", ["pointer", "uint"], "thiscall");
const unlinkMap = new NativeCallback((target, key) => {
  event("u=" + tag(target) + ":" + hex32(key));
  return active.target_key === key || active.target_key === 0x99999999 ? 1 : 0;
}, "uint", ["pointer", "uint"], "thiscall");
const owned4624cf = new NativeCallback(target => {
  event("c=" + tag(target));
}, "void", ["pointer"], "thiscall");
const owned46250e = new NativeCallback(target => {
  event("C=" + tag(target));
}, "void", ["pointer"], "thiscall");
const helper4628be = new NativeCallback(target => {
  event("b=" + tag(target));
}, "void", ["pointer"], "thiscall");
const base46279f = new NativeCallback(target => {
  event("p=" + tag(target));
}, "void", ["pointer"], "thiscall");
const subobject40e1f0 = new NativeCallback(target => {
  event("s=" + tag(target));
}, "void", ["pointer"], "thiscall");
const layout463c83 = new NativeCallback(target => {
  event("l=" + tag(target));
}, "void", ["pointer"], "thiscall");
const vtable475830 = new NativeCallback(target => {
  event("v=" + tag(target));
}, "void", ["pointer"], "thiscall");
const windows475790 = new NativeCallback(target => {
  event("w=" + tag(target));
}, "void", ["pointer"], "thiscall");
const layoutRange4814e0 = new NativeCallback(
    (base, stride, count, destructor) => {
      event("r=" + tag(base) + ":" + hex32(stride) + ":" + hex32(count) +
            ":" + hex32(destructor.toUInt32()));
    }, "void", ["pointer", "uint", "int", "pointer"], "stdcall");
const setWindowLong = new NativeCallback((window, index, newValue) => {
  event("L=" + tag(window) + ":" + index + ":" + hex32(newValue >>> 0));
  return 1;
}, "int", ["pointer", "int", "int"], "stdcall");
keepAlive.push(freeBlock, heapDestroy, baseHeapDestroy, unlinkMap,
               owned4624cf, owned46250e, helper4628be, base46279f,
               subobject40e1f0, layout463c83, vtable475830, windows475790,
               layoutRange4814e0, setWindowLong);
replaceIat("SetWindowLongA", setWindowLong);

function install(rva, replacement) {
  if (rva === ownOperation) return;
  Interceptor.replace(address(rva), replacement);
}
install(0x481020, freeBlock);
install(0x4727c0, heapDestroy);
install(0x4727f0, baseHeapDestroy);
install(0x462696, unlinkMap);
install(0x4624cf, owned4624cf);
install(0x46250e, owned46250e);
install(0x4628be, helper4628be);
install(0x46279f, base46279f);
install(0x40e1f0, subobject40e1f0);
install(0x463c83, layout463c83);
install(0x475830, vtable475830);
install(0x475790, windows475790);
install(0x4814e0, layoutRange4814e0);

const oneArg = {};
for (const rva of [0x4624cf, 0x46250e, 0x4628be, 0x46279f,
                   0x40e1f0, 0x463c83, 0x475830, 0x475790,
                   0x475730, 0x4757f0, 0x40e120, 0x4756a0]) {
  oneArg[rva] = new NativeFunction(address(rva), "void", ["pointer"],
                                   "thiscall");
}
const unlinkFunction = new NativeFunction(
    address(0x462696), "uint", ["pointer", "uint"], "thiscall");
const heapFunction = new NativeFunction(
    address(0x4727c0), "pointer", ["pointer", "uint"], "thiscall");
const baseHeapFunction = new NativeFunction(
    address(0x4727f0), "pointer", ["pointer", "uint"], "thiscall");
keepAlive.push(...Object.values(oneArg), unlinkFunction, heapFunction,
               baseHeapFunction);

function invoke(vector) {
  switch (vector.operation) {
    case 0x004624CF: oneArg[0x4624cf](object); return 0;
    case 0x0046250E: oneArg[0x46250e](object); return 0;
    case 0x00462696:
      return unlinkFunction(map, vector.target_key);
    case 0x004628BE: oneArg[0x4628be](object); return 0;
    case 0x0046279F: oneArg[0x46279f](object); return 0;
    case 0x004727C0:
      return heapFunction(object, vector.flags).equals(object) ? 1 : 0;
    case 0x004727F0:
      return baseHeapFunction(object, vector.flags).equals(object) ? 1 : 0;
    case 0x0040E1F0: oneArg[0x40e1f0](object); return 0;
    case 0x00463C83: oneArg[0x463c83](object); return 0;
    case 0x00475830: oneArg[0x475830](object); return 0;
    case 0x00475790: oneArg[0x475790](object); return 0;
    case 0x00475730: oneArg[0x475730](object); return 0;
    case 0x004757F0: oneArg[0x4757f0](object); return 0;
    case 0x0040E120: oneArg[0x40e120](object); return 0;
    case 0x004756A0: oneArg[0x4756a0](object); return 0;
    default: return 0xffffffff;
  }
}

function snapshot(vector) {
  active = vector;
  events = "";
  object.writeByteArray(new Uint8Array(0x700).fill(0xcc));
  object.writeU32(vector.object_member);
  object.add(4).writeU32(vector.field4);
  object.add(8).writeU32(vector.field8);
  object.add(0x0c).writeU32(0x0c0c0c0c);
  object.add(0x14).writeU32(0x14141414);
  object.add(0x18).writeU32(vector.field18);
  object.add(0x40).writeU32(0x40404040);
  object.add(0x68).writeU32(0x68686868);
  object.add(0x6a8).writeU32(0x6a86a86a);
  head.writePointer(vector.include_tail ? tail : ptr(0));
  head.add(4).writeU32(vector.head_key);
  tail.writePointer(ptr(0));
  tail.add(4).writeU32(vector.tail_key);
  map.writePointer(head);
  moduleBase.add(0x4b68c8 - 0x400000).writeU32(vector.count);
  moduleBase.add(0x4b68cc - 0x400000).writePointer(
      vector.map_present ? map : ptr(0));

  const result = invoke(vector);
  const globalMap = moduleBase.add(0x4b68cc - 0x400000).readPointer();
  return "name=" + vector.case + " result=" + hex32(result) +
      " obj=" + hex32(object.readU32()) + ":" +
      hex32(object.add(4).readU32()) + ":" +
      hex32(object.add(8).readU32()) + ":" +
      hex32(object.add(0x18).readU32()) +
      " map=" + tag(map.readPointer()) + ":" + tag(head.readPointer()) + ":" +
      hex32(head.add(4).readU32()) + ":" + tag(tail.readPointer()) + ":" +
      hex32(tail.add(4).readU32()) + " global=" + tag(globalMap) +
      " count=" + hex32(moduleBase.add(0x4b68c8 - 0x400000).readU32()) +
      " events=" + events;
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
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  result = []
  fields = (
      "operation", "flags", "target_key", "count", "map_present",
      "object_member", "field4", "field8", "field18", "head_key",
      "tail_key", "include_tail")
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
  rows = []
  for vector in vectors:
    rows.extend(run_native_vector(vector, executable, working_directory,
                                  imports))
  return rows


def run_native_vector(vector, executable, working_directory, imports):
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
      elif payload.get("done"):
        rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  source = (FRIDA_SOURCE
            .replace("__VECTORS__",
                     json.dumps([vector], separators=(",", ":")))
            .replace("__IAT__", json.dumps(imports))
            .replace("__OWN_OPERATION__",
                     "0x%08X" % vector["operation"]))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("native object lifecycle worker produced no snapshot")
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
  imports = {"SetWindowLongA": find_import_iat(executable,
                                                "SetWindowLongA")}
  native_rows = run_native(vectors, executable, working_directory, imports)
  command = [str(probe), str(args.vectors.resolve())]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(command, check=True, capture_output=True,
                             text=True, encoding="utf-8")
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
      "suite": "native-object-lifecycle",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [
          "0x004624CF", "0x0046250E", "0x00462696", "0x004628BE",
          "0x0046279F", "0x004727C0", "0x004727F0", "0x0040E1F0",
          "0x00463C83", "0x00475830", "0x00475790", "0x0040E120",
          "0x004756A0", "0x00475730", "0x004757F0"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " native object lifecycle snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
