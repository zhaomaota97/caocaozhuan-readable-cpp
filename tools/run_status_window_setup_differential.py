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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_window_setup.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x40, {lifeTime: "script"});
let current = null;
let createIndex = 0;
let peek200Index = 0;
let peek100Index = 0;
let trace = "";
let result = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) {
  if (trace.length !== 0) trace += "/";
  trace += text;
}
function nextPeek(first) {
  if (first === 0x200) {
    return peek200Index < current.peek200.length
        ? current.peek200[peek200Index++] : 0;
  }
  return peek100Index < current.peek100.length
      ? current.peek100[peek100Index++] : 0;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = ntHeaders.add(20).add(0x68);
  const importRva = importDirectory.readU32();
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}
muteNativeAudioImports();

const createDialog = new NativeCallback(
    (instance, resource, parent, procedure, parameter) => {
  const value = createIndex < current.creates.length
      ? current.creates[createIndex++] : 0;
  event("create:" + hex(instance.toUInt32(), 8) + ":" +
        hex(parent.toUInt32(), 8) + ":" + hex(resource.toUInt32(), 8) + ":" +
        hex(procedure.toUInt32(), 8) + ":" + hex(parameter.toUInt32(), 8) +
        ":" + hex(value, 8));
  return ptr(value);
}, "pointer",
   ["pointer", "pointer", "pointer", "pointer", "pointer"], "stdcall");

const peekMessage = new NativeCallback(
    (message, parent, first, last, remove) => {
  const value = nextPeek(first);
  event("peek:" + hex(parent.toUInt32(), 8) + ":" + hex(first, 8) + ":" +
        hex(last, 8) + ":" + hex(remove, 8) + ":" + hex(value, 8));
  return value;
}, "int", ["pointer", "pointer", "uint", "uint", "uint"], "stdcall");

const moveWindow = new NativeCallback(
    (window, x, y, width, height, repaint) => {
  event("move:" + hex(window.toUInt32(), 8) + ":" + hex(x, 8) + ":" + hex(y, 8) + ":" +
        hex(width, 8) + ":" + hex(height, 8) + ":" + hex(repaint, 8));
  return 1;
}, "int",
   ["pointer", "int", "int", "int", "int", "int"], "stdcall");

const showWindow = new NativeCallback((window, command) => {
  event("show:" + hex(window.toUInt32(), 8) + ":" + hex(command, 8));
  return 1;
}, "int", ["pointer", "int"], "stdcall");

const redrawWindow = new NativeCallback((window, rectangle, region, flags) => {
  event("redraw:" + hex(window.toUInt32(), 8) + ":" + hex(flags, 8));
  return 1;
}, "int", ["pointer", "pointer", "pointer", "uint"], "stdcall");

const setDeadline = new NativeCallback((timing, amount) => {
  event("deadline:4b1b18:" + hex(amount, 8));
}, "void", ["pointer", "uint"], "thiscall");

const waitForDeadline = new NativeCallback(() => {
  event("wait");
}, "void", [], "mscdecl");

const rebuildActionTable = new NativeCallback(() => {
  event("rebuild");
  return 0x55;
}, "uint", [], "mscdecl");

const endDialog = new NativeCallback((window, result) => {
  event("end:" + hex(window.toUInt32(), 8) + ":" + hex(result, 8));
  return 1;
}, "int", ["pointer", "int"], "stdcall");

function surfaceWord(surface, index) {
  return surface.add(index * 4).readU32();
}

function storeSurfaceWord(surface, index, value) {
  surface.add(index * 4).writeU32(value);
}

const initializeSurface = new NativeCallback((surface) => {
  for (let index = 0; index < 7; index += 1) {
    storeSurfaceWord(surface, index, 0x11111111 + index);
  }
  event("init");
  return surface;
}, "pointer", ["pointer"], "thiscall");

const loadSurface = new NativeCallback((surface, module, resourceId) => {
  event("load:" + hex(module.toUInt32(), 8) + ":" + hex(resourceId, 8) +
        ":" + hex(surfaceWord(surface, 0), 8) + ":" +
        hex(surfaceWord(surface, 1), 8));
  return current.loadResult;
}, "bool", ["pointer", "pointer", "uint"], "thiscall");

const refreshSurface = new NativeCallback((surface) => {
  event("refresh:" + hex(surfaceWord(surface, 0), 8));
  storeSurfaceWord(surface, 0, 0x33333333);
  return ptr(current.refreshResult);
}, "pointer", ["pointer"], "thiscall");

const detachSurface = new NativeCallback((surface) => {
  event("detach:" + hex(surfaceWord(surface, 0), 8) + ":" +
        hex(surfaceWord(surface, 1), 8));
  storeSurfaceWord(surface, 0, 0);
  return current.detachResult;
}, "uint", ["pointer"], "thiscall");

const destroySurface = new NativeCallback((surface) => {
  event("destroy:" + hex(surfaceWord(surface, 0), 8) + ":" +
        hex(surfaceWord(surface, 1), 8));
}, "void", ["pointer"], "thiscall");

for (const [rva, callback] of [
  [0x4862b0, createDialog], [0x4862ac, peekMessage],
  [0x4862bc, moveWindow], [0x4862e0, showWindow],
  [0x4862b4, redrawWindow], [0x4862d4, endDialog],
]) {
  keepAlive.push(callback);
  const slot = address(rva);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(callback);
}
for (const [rva, callback] of [
  [0x403340, setDeadline], [0x42c4e0, waitForDeadline],
  [0x4768c0, rebuildActionTable],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}
for (const [rva, callback] of [
  [0x40b830, initializeSurface], [0x40971d, loadSurface],
  [0x40a51c, refreshSurface], [0x4096f2, detachSurface],
  [0x40b890, destroySurface],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}

const functions = {
  "0x00419eed": new NativeFunction(
      address(0x419eed), "void", ["uint", "uint"], "mscdecl"),
  "0x00419ec4": new NativeFunction(
      address(0x419ec4), "void", [], "mscdecl"),
  "0x00419f22": new NativeFunction(
      address(0x419f22), "void",
      ["pointer", "uint", "uint", "int", "int", "uint"], "mscdecl"),
  "0x00419d22": new NativeFunction(
      address(0x419d22), "void", ["pointer", "int"], "thiscall"),
  "0x00419fe2": new NativeFunction(
      address(0x419fe2), "void", ["pointer"], "thiscall"),
  "0x004196cc": new NativeFunction(
      address(0x4196cc), "uint", ["uint"], "mscdecl"),
};
keepAlive.push(...Object.values(functions));

function objectText() {
  let result = "";
  for (let index = 0; index < 0x40; index += 1) {
    result += hex(object.add(index).readU8(), 2);
  }
  return result;
}

function snapshot(vector) {
  current = vector;
  createIndex = 0;
  peek200Index = 0;
  peek100Index = 0;
  trace = "";
  result = 0;
  for (let index = 0; index < 0x40; index += 1) object.add(index).writeU8(0xcc);
  for (let index = 0; index < 4; index += 1) {
    object.add(index * 4).writeU32(vector.handles[index]);
  }
  object.add(0x10).writeU8(vector.byte10);
  moduleBase.add(0xb6a60).writePointer(
      ptr(vector.function === 0x4196cc ? vector.module : 0x6000));
  moduleBase.add(0xb6a68).writePointer(ptr(0x7000));

  const key = "0x" + hex(vector.function, 8);
  if (key === "0x00419eed") {
    functions[key](vector.first, vector.last);
  } else if (key === "0x00419ec4") {
    functions[key]();
  } else if (key === "0x00419f22") {
    functions[key](object, 0, 0, vector.x, vector.y, vector.selector);
  } else if (key === "0x00419d22") {
    functions[key](object, vector.waitAfterEach);
  } else if (key === "0x00419fe2") {
    functions[key](object);
  } else if (key === "0x004196cc") {
    result = functions[key](vector.resourceId);
  } else {
    throw new Error("unknown status-window function");
  }
  return "case=" + vector.name + " object=" + objectText() +
      " trace=" + trace + " result=" + hex(result, 8);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
'''

def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()

def parse_list(text):
  if text in ("", "-"):
    return []
  return [int(value, 16) for value in text.split(",")]

def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = [{
        "name": row["case"],
        "function": int(row["function"], 16),
        "handles": parse_list(row["handles"]),
        "byte10": int(row["byte10"], 16),
        "waitAfterEach": int(row["wait_after_each"], 16),
        "creates": parse_list(row["creates"]),
        "peek200": parse_list(row["peek200"]),
        "peek100": parse_list(row["peek100"]),
        "x": int(row["x"], 16),
        "y": int(row["y"], 16),
        "selector": int(row["selector"], 16),
        "first": int(row["first"], 16),
        "last": int(row["last"], 16),
        "module": int(row["module"], 16),
        "resourceId": int(row["resource_id"], 16),
        "loadResult": int(row["load_result"], 16),
        "refreshResult": int(row["refresh_result"], 16),
        "detachResult": int(row["detach_result"], 16),
    } for row in csv.DictReader(stream, delimiter="\t")]
  if not rows:
    raise ValueError("status-window vector file is empty")
  return rows

def load_reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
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
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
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
      raise RuntimeError("status-window worker produced no snapshot")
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
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "status-window-setup",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x004196CC", "0x00419D22", "0x00419EC4",
                    "0x00419EED", "0x00419F22", "0x00419FE2"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " status-window setup snapshots match")
  print("output sha256: " + output_digest)
  return 0

if __name__ == "__main__":
  raise SystemExit(main())
