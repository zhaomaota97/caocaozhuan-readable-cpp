#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_transition.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0").toUpperCase();
}
function event(text) { events += text + ";"; }

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub, callback);
  return stub;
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

const state = address(0x4ac63c);
const transition = address(0x4abf9c);
const cache = address(0x48bae0);
const holder1 = Memory.alloc(0x40);
const holder2 = Memory.alloc(0x40);
keepAlive.push(holder1, holder2);

function holderLabel(value) {
  if (value === holder1.toUInt32()) return "holder1";
  if (value === holder2.toUInt32()) return "holder2";
  return "holder0";
}

const readSecond = new NativeCallback((_object, _unused) => {
  const value = state.add(1).readU8();
  event("read-second=" + hex32(value));
  return value;
}, "uchar", ["pointer", "pointer"], "fastcall");

const readFirst = new NativeCallback((_object, _unused) => {
  const value = state.readU8();
  event("read-first=" + hex32(value));
  return value;
}, "uchar", ["pointer", "pointer"], "fastcall");

const initializeMenu = new NativeCallback(value => {
  event("menu=" + hex32(u32(value)));
}, "void", ["uint"], "mscdecl");

const queryHolder = new NativeCallback(
    (receiver, offset, first, count) => {
      const result = holder1;
      event("query=" + hex32(receiver.toUInt32()) + ":" +
            hex32(u32(offset)) + ":" + hex32(u32(first)) + ":" +
            hex32(u32(count)) + ":result=" + holderLabel(result.toUInt32()));
      return result;
    }, "pointer", ["pointer", "uint", "uint", "uint"], "thiscall");

const decodeResource = new NativeCallback((index, data) => {
  event("decode=" + hex32(0x4ac640) + ":" + hex32(u32(index)) +
        ":" + holderLabel(data.toUInt32()) + ":cache=" +
        hex32(cache.readU32()) + ":" + hex32(cache.add(4).readU32()) + ":" +
        hex32(cache.add(8).readU32()));
}, "void", ["uint", "pointer"], "mscdecl");

function noArgCallback(label, action) {
  return new NativeCallback(() => {
    event(label);
    if (action) action();
  }, "void", [], "mscdecl");
}

const resetLayout = noArgCallback("reset-layout", null);
const retainFrame = noArgCallback("retain-frame", null);
const refreshSurface = noArgCallback("refresh-surface", null);
const waitTick = noArgCallback("wait-tick", null);
const waitTransition = noArgCallback("wait-transition", () => {
  transition.writeU32(current.wait_result >>> 0);
});

const loadPalette = new NativeCallback((first, second) => {
  event("palette=" + hex32(u32(first) & 0xffff) + ":" +
        hex32(u32(second)));
}, "void", ["uint", "uint"], "mscdecl");

const selectSurface = new NativeCallback(value => {
  event("surface-select=" + hex32(u32(value)));
}, "void", ["uint"], "mscdecl");

const setSurface = new NativeCallback(value => {
  event("surface-mode=" + hex32(u32(value)));
}, "void", ["uint"], "mscdecl");

const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  event("draw=" + hex32(u32(x)) + ":" + hex32(u32(y)) + ":" +
        hex32(u32(width)) + ":" + hex32(u32(height)) + ":" +
        holderLabel(bitmap.toUInt32()));
}, "void", ["uint", "uint", "uint", "uint", "pointer"], "mscdecl");

const replacements = [
  [0x44f9a0, readSecond],
  [0x40b8b0, readFirst],
  [0x42b81b, makeCdeclReplacement(initializeMenu, 1)],
  [0x47fa40, queryHolder],
  [0x40bc1a, makeCdeclReplacement(decodeResource, 2)],
  [0x47cae3, makeCdeclReplacement(selectSurface, 1)],
  [0x47b4f7, makeCdeclReplacement(resetLayout, 0)],
  [0x41e5db, makeCdeclReplacement(retainFrame, 0)],
  [0x41e68f, makeCdeclReplacement(refreshSurface, 0)],
  [0x41e050, makeCdeclReplacement(loadPalette, 2)],
  [0x47d1ca, makeCdeclReplacement(setSurface, 1)],
  [0x41e5f6, makeCdeclReplacement(waitTick, 0)],
  [0x47e09b, makeCdeclReplacement(drawBitmap, 5)],
  [0x40bba8, makeCdeclReplacement(waitTransition, 0)],
];
for (const [target, callback] of replacements) {
  Interceptor.replace(address(target), callback);
  keepAlive.push(callback);
}

const setStartupMode = new NativeFunction(
    address(0x40bbd0), "void", ["uint", "uint"], "mscdecl");
const refreshStartupDisplay = new NativeFunction(
    address(0x40bc37), "void", [], "mscdecl");
const resetAndWaitStartupDisplay = new NativeFunction(
    address(0x40bdd7), "uint", [], "mscdecl");
keepAlive.push(setStartupMode, refreshStartupDisplay,
               resetAndWaitStartupDisplay);

function snapshot(vector) {
  current = Object.assign({}, vector);
  events = "";
  state.writeU8(current.state0 & 0xff);
  state.add(1).writeU8(current.state1 & 0xff);
  transition.writeU32(current.transition >>> 0);
  cache.writeU32(current.cache0 >>> 0);
  cache.add(4).writeU32(current.cache1 >>> 0);
  cache.add(8).writeU32(current.cache2 >>> 0);
  let result = 0;
  if (current.function === 0x0040bbd0) {
    setStartupMode(current.argument0, current.argument1);
  } else if (current.function === 0x0040bc37) {
    refreshStartupDisplay();
  } else if (current.function === 0x0040bdd7) {
    result = resetAndWaitStartupDisplay();
  }
  return "name=" + current.case_name + " result=" + hex32(result) +
         " state=" + hex32(state.readU8()) + ":" +
         hex32(state.add(1).readU8()) + " transition=" +
         hex32(transition.readU32()) + " cache=" +
         hex32(cache.readU32()) + ":" + hex32(cache.add(4).readU32()) +
         ":" + hex32(cache.add(8).readU32()) + " trace=" + events;
}

try {
  const rows = vectors.map(snapshot);
  send({rows: rows, done: true});
} catch (error) {
  send({error: error.stack || String(error), trace: events,
        caseName: current === null ? "" : current.case_name});
}
"""

HEX_FIELDS = (
    "function", "argument0", "argument1", "state0", "state1", "transition",
    "cache0", "cache1", "cache2", "wait_result",
)


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  vectors = []
  for row in rows:
    vector = {"case_name": row["case"]}
    for field in HEX_FIELDS:
      vector[field] = int(row[field], 16)
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"] + " case=" +
                      payload.get("caseName", "") + " trace=" +
                      payload.get("trace", ""))
      else:
        payloads.append(payload)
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
    if not finished.wait(30):
      raise RuntimeError("startup-transition worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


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
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print("mismatch at vector " + str(index))
        print("C++:    " + expected)
        print("native: " + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      (chr(10).join(cxx_rows) + chr(10)).encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "startup-transition",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0040BBD0", "0x0040BC37", "0x0040BDD7"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + chr(10),
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " startup-transition snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())





