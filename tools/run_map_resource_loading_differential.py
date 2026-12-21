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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_resource_loading.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let calls = "";
let currentIndex = 0xffffffff;
const container = Memory.alloc(8, {lifeTime: "script"});

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) { calls += text + ">"; }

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

const readSelector = new NativeCallback(pointer => {
  event("select:4ac63c");
  return current.selector;
}, "int", ["pointer"], "thiscall");

const constructHolder = new NativeCallback(pointer => {
  pointer.writeU32(0x11111111);
  event("construct:11111111");
  return pointer;
}, "pointer", ["pointer"], "thiscall");

const openResource = new NativeCallback((pointer, path) => {
  event("open:" + path.readUtf8String() + ":" + hex(pointer.readU32(), 8));
  return 1;
}, "int", ["pointer", "pointer"], "thiscall");

const probeContainer = new NativeCallback(pointer => {
  event("probe:4aeb38");
  return container;
}, "pointer", ["pointer"], "thiscall");

const decodeResource = new NativeCallback((pointer, index, output) => {
  currentIndex = index >>> 0;
  event("decode:" + hex(index, 4) + ":" + hex(pointer.readU32(), 8) + ":" +
        (output.equals(container) ? "match" : "mismatch"));
  return 0xcafe;
}, "uint", ["pointer", "uint", "pointer"], "thiscall");

const closeHolder = new NativeCallback(pointer => {
  event("close:" + hex(pointer.readU32(), 8));
  pointer.writeU32(0);
  return 1;
}, "uint", ["pointer"], "thiscall");

const queryContainer = new NativeCallback((pointer, offset, first, count) => {
  event("query:4aeb38:" + hex(offset, 8) + ":" + hex(first, 8) + ":" +
        hex(count, 8));
  return container;
}, "pointer", ["pointer", "uint", "uint", "uint"], "thiscall");

const refreshDisplay = new NativeCallback(() => {
  event("refresh");
}, "void", [], "mscdecl");

const initializeGrid = new NativeCallback(() => {
  event("grid");
}, "void", [], "mscdecl");

const destroyHolder = new NativeCallback(pointer => {
  event("destroy:" + hex(pointer.readU32(), 8));
  pointer.writeU32(0);
  return 1;
}, "uint", ["pointer"], "thiscall");

for (const [rva, callback] of [
  [0x44f9a0, readSelector], [0x4032b0, constructHolder],
  [0x41fb35, openResource], [0x40e090, probeContainer],
  [0x41fc89, decodeResource], [0x4192c5, closeHolder],
  [0x47fa40, queryContainer], [0x40bc37, refreshDisplay],
  [0x4276f3, initializeGrid], [0x4032d0, destroyHolder],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}

const loadMap = new NativeFunction(
    address(0x428857), "void", [], "mscdecl");
keepAlive.push(loadMap);

function snapshot(vector) {
  current = vector;
  calls = "";
  currentIndex = 0xffffffff;
  container.writeU16(0xcccc);
  container.add(2).writeU16(0xdddd);
  loadMap();
  return "case=" + vector.name + " selector=" + hex(vector.selector, 2) +
      " index=" + hex(currentIndex, 4) +
      " container=" + hex(container.readU16(), 4) +
      " preserved=" + hex(container.add(2).readU16(), 4) +
      " calls=" + calls.slice(0, -1);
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

def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = [{"name": row["case"], "selector": int(row["selector"], 16)}
            for row in csv.DictReader(stream, delimiter="\t")]
  if not rows:
    raise ValueError("map-resource vector file is empty")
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
      raise RuntimeError("map-resource worker produced no snapshot")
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
      "suite": "map-resource-loading",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00428857"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " map-resource loading snapshots match")
  print("output sha256: " + output_digest)
  return 0

if __name__ == "__main__":
  raise SystemExit(main())
