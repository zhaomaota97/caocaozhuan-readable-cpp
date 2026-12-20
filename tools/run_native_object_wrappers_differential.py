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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_object_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";
const currentObjectStorage = Memory.alloc(4);
let sequenceSurface = false;
let sequenceMedium = false;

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

function makeThiscallCallbackWrapper(callback) {
  const code = [0x55, 0x89, 0xE5, 0x51, 0xB8, 0, 0, 0, 0,
                0xFF, 0xD0, 0x83, 0xC4, 0x04, 0xC9, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function objectHex(object, size) {
  const bytes = new Uint8Array(object.readByteArray(size));
  return Array.from(bytes, value => value.toString(16).padStart(2, "0"))
      .join("");
}

muteNativeAudioImports();
const destroySurfaceBoundary = new NativeCallback(surface => {
  event("s=" + surface.sub(currentObjectStorage.readPointer()).toInt32());
}, "void", ["pointer"], "mscdecl");
const destroyBaseBoundary = new NativeCallback(object => {
  event("b=" + object.sub(currentObjectStorage.readPointer()).toInt32());
}, "void", ["pointer"], "mscdecl");
const destroyBaseSubobjectBoundary = new NativeCallback(() => {
  event("B=0");
}, "void", ["pointer"], "mscdecl");
keepAlive.push(destroySurfaceBoundary, destroyBaseBoundary,
               destroyBaseSubobjectBoundary);
Interceptor.replace(address(0x0040B890),
                    makeThiscallCallbackWrapper(destroySurfaceBoundary));
Interceptor.replace(address(0x0046279F),
                    makeThiscallCallbackWrapper(destroyBaseBoundary));
Interceptor.replace(address(0x0040E1F0),
                    makeThiscallCallbackWrapper(destroyBaseSubobjectBoundary));

Interceptor.attach(address(0x004758F8), {
  onEnter() { if (sequenceSurface) event("I"); }
});
Interceptor.attach(address(0x00475937), {
  onEnter() { if (sequenceMedium) event("H"); }
});
const registerSurfaceExit = new NativeCallback(() => {
  if (sequenceSurface) event("R");
  return 0;
}, "int", [], "mscdecl");
const registerMediumExit = new NativeCallback(() => {
  if (sequenceMedium) event("Q");
  return 0;
}, "int", [], "mscdecl");
keepAlive.push(registerSurfaceExit, registerMediumExit);
Interceptor.replace(address(0x00475907), registerSurfaceExit);
Interceptor.replace(address(0x00475946), registerMediumExit);

const constructSurface = new NativeFunction(
    address(0x0047B2D0), "pointer", ["pointer"], "thiscall");
const constructSmall = new NativeFunction(
    address(0x0047B350), "pointer", ["pointer"], "thiscall");
const destroySurface = new NativeFunction(
    address(0x0047B120), "void", ["pointer"], "thiscall");
const destroySmall = new NativeFunction(
    address(0x0047B170), "void", ["pointer"], "thiscall");
const constructComposite = new NativeFunction(
    address(0x0047B080), "pointer", ["pointer"], "thiscall");
const destroyComposite = new NativeFunction(
    address(0x0047AFF0), "void", ["pointer"], "thiscall");
const constructMedium = new NativeFunction(
    address(0x0047B230), "pointer", ["pointer"], "thiscall");
const destroyMedium = new NativeFunction(
    address(0x0047B1C0), "void", ["pointer"], "thiscall");
const initializeFixedSurface = new NativeFunction(
    address(0x004758F8), "void", [], "mscdecl");
const destroyFixedSurface = new NativeFunction(
    address(0x00475919), "void", [], "mscdecl");
const initializeFixedMedium = new NativeFunction(
    address(0x00475937), "void", [], "mscdecl");
const destroyFixedMedium = new NativeFunction(
    address(0x00475958), "void", [], "mscdecl");
const sequenceFixedSurface = new NativeFunction(
    address(0x004758E9), "void", [], "mscdecl");
const sequenceFixedMedium = new NativeFunction(
    address(0x00475928), "void", [], "mscdecl");
const constructLayoutWrapper = new NativeFunction(
    address(0x0047B2B0), "pointer", ["pointer"], "thiscall");
const layoutControlName = new NativeFunction(
    address(0x0047B340), "pointer", ["pointer"], "thiscall");
keepAlive.push(constructSurface, constructSmall, destroySurface, destroySmall);
keepAlive.push(constructComposite, destroyComposite);
keepAlive.push(constructMedium, destroyMedium);
keepAlive.push(initializeFixedSurface, destroyFixedSurface,
               initializeFixedMedium, destroyFixedMedium,
               sequenceFixedSurface, sequenceFixedMedium);
keepAlive.push(constructLayoutWrapper, layoutControlName);

function snapshot(vector) {
  events = "";
  const fixedSurface = vector.operation === 0x004758F8 ||
                       vector.operation === 0x00475919 ||
                       vector.operation === 0x004758E9;
  const fixedMedium = vector.operation === 0x00475937 ||
                      vector.operation === 0x00475958 ||
                      vector.operation === 0x00475928;
  const composite = vector.operation === 0x0047B080 ||
                    vector.operation === 0x0047AFF0 ||
                    vector.operation === 0x0047B230 ||
                    vector.operation === 0x0047B1C0 ||
                    vector.operation === 0x0047B2B0;
  let object;
  let stateSize = composite ? 0x120 : 0x40;
  if (fixedSurface) {
    object = address(0x004B6A98);
    stateSize = 0x120;
  } else if (fixedMedium) {
    object = address(0x004B6BC0);
    stateSize = 0xB4;
  } else {
    object = Memory.alloc(0x120);
  }
  object.writeByteArray(new Array(stateSize).fill(vector.seed));
  currentObjectStorage.writePointer(object);
  sequenceSurface = false;
  sequenceMedium = false;
  address(0x4B68C8).writeU32(vector.count);
  let result = "void";
  if (vector.operation === 0x0047B2D0) {
    result = constructSurface(object).equals(object) ? "self" : "other";
  } else if (vector.operation === 0x0047B350) {
    result = constructSmall(object).equals(object) ? "self" : "other";
  } else if (vector.operation === 0x0047B120) {
    destroySurface(object);
  } else if (vector.operation === 0x0047B170) {
    destroySmall(object);
  } else if (vector.operation === 0x0047B080) {
    result = constructComposite(object).equals(object) ? "self" : "other";
  } else if (vector.operation === 0x0047AFF0) {
    destroyComposite(object);
  } else if (vector.operation === 0x0047B230) {
    result = constructMedium(object).equals(object) ? "self" : "other";
  } else if (vector.operation === 0x0047B1C0) {
    destroyMedium(object);
  } else if (vector.operation === 0x004758F8) {
    initializeFixedSurface();
  } else if (vector.operation === 0x00475919) {
    destroyFixedSurface();
  } else if (vector.operation === 0x00475937) {
    initializeFixedMedium();
  } else if (vector.operation === 0x00475958) {
    destroyFixedMedium();
  } else if (vector.operation === 0x004758E9) {
    sequenceSurface = true;
    sequenceFixedSurface();
  } else if (vector.operation === 0x00475928) {
    sequenceMedium = true;
    sequenceFixedMedium();
  } else if (vector.operation === 0x0047B2B0) {
    result = constructLayoutWrapper(object).equals(object) ? "self" : "other";
  } else if (vector.operation === 0x0047B340) {
    result = hex32(layoutControlName(object).toUInt32());
  } else {
    result = "unknown";
  }
  sequenceSurface = false;
  sequenceMedium = false;
  return "name=" + vector.case + " result=" + result +
      " count=" + hex32(address(0x4B68C8).readU32()) +
      " object=" + objectHex(object, stateSize) +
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
    raise ValueError("object-wrapper vector file is empty")
  return [{
      "case": row["case"],
      "operation": int(row["operation"], 16),
      "count": int(row["count"], 16),
      "seed": int(row["seed"], 16),
  } for row in rows]


def run_native(vectors, executable, working_directory):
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

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("object-wrapper worker produced no snapshot")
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

  native_rows = run_native(vectors, executable, working_directory)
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
      "suite": "native-object-wrappers",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [
          "0x0047AFF0", "0x0047B080", "0x0047B120", "0x0047B170",
          "0x0047B1C0", "0x0047B230", "0x0047B2D0", "0x0047B350",
          "0x0047B2B0", "0x0047B340",
          "0x004758E9", "0x004758F8", "0x00475919", "0x00475928",
          "0x00475937", "0x00475958",
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " object-wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
