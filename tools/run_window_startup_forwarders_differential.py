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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "window_startup_forwarders.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x00403147, 0x0044F840, 0x0044F880,
    0x004519E6, 0x0045F850, 0x0045F85F,
)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const fixedSoundState = moduleBase.add(0x4b69b0 - 0x400000);
const fixedWindowObject = moduleBase.add(0x4b5f80 - 0x400000);
const fixedExitCallback = moduleBase.add(0x45f880 - 0x400000);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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

const playSoundReset = new NativeCallback(
    (state, unused, sound, restart) => {
      trace += state.equals(fixedSoundState) ? "state=fixed" : "state=other";
      trace += ":sound=" + hex32(sound) + ":restart=" + hex32(restart) + ";";
    }, "void", ["pointer", "pointer", "int", "int"], "fastcall");
const copyIndexed = new NativeCallback(
    (object, unused, index, source, count) => {
      trace += object.equals(current.object)
          ? "copy=object=self" : "copy=object=other";
      trace += ":index=" + hex32(index);
      trace += ":value=" + hex32(source.readU32());
      trace += ":count=" + hex32(count) + ";";
    }, "void", ["pointer", "pointer", "uint", "pointer", "uint"],
    "fastcall");
const captureSurface = new NativeCallback(
    (x, y, width, height, bitmap) => {
      trace += "capture=x=" + hex32(x) + ":y=" + hex32(y);
      trace += ":width=" + hex32(width) + ":height=" + hex32(height);
      trace += bitmap.equals(current.bitmap)
          ? ":bitmap=self;" : ":bitmap=other;";
    }, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const resetDistance = new NativeCallback((object, unused) => {
  trace += object.equals(fixedWindowObject) ? "reset=fixed" : "reset=other";
  trace += ";";
  return ptr(0);
}, "pointer", ["pointer", "pointer"], "fastcall");
const registerExit = new NativeCallback(callback => {
  trace += callback.equals(fixedExitCallback)
      ? "register=0045f880;" : "register=" + hex32(callback) + ";";
  return 0;
}, "int", ["pointer"], "mscdecl");
keepAlive.push(playSoundReset, copyIndexed, captureSurface,
    resetDistance, registerExit);
Interceptor.replace(address(0x47467a), playSoundReset);
Interceptor.replace(address(0x410077), copyIndexed);
Interceptor.replace(address(0x47e251), captureSurface);
Interceptor.replace(address(0x461c20), resetDistance);
Interceptor.replace(address(0x481100), registerExit);

const functions = {
  0x403147: new NativeFunction(
      address(0x403147), "void", ["pointer"], "fastcall"),
  0x44f840: new NativeFunction(
      address(0x44f840), "void", ["pointer", "uint"], "thiscall"),
  0x44f880: new NativeFunction(
      address(0x44f880), "void", ["pointer", "uint"], "thiscall"),
  0x4519e6: new NativeFunction(
      address(0x4519e6), "void",
      ["int", "int", "uint", "int", "pointer"], "mscdecl"),
  0x45f85f: new NativeFunction(
      address(0x45f85f), "void", [], "mscdecl"),
  0x45f850: new NativeFunction(
      address(0x45f850), "void", [], "mscdecl"),
};
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  trace = "";
  const unit = Memory.alloc(0x40);
  current.object = Memory.alloc(0x40);
  current.bitmap = Memory.alloc(0x40);
  unit.add(0x2c).writeU8(vector.object_byte & 0xff);
  if (vector.operation === 0x403147) {
    functions[0x403147](unit);
  } else if (vector.operation === 0x44f840) {
    functions[0x44f840](current.object, vector.value);
  } else if (vector.operation === 0x44f880) {
    functions[0x44f880](current.object, vector.value);
  } else if (vector.operation === 0x4519e6) {
    functions[0x4519e6](vector.x, vector.y, vector.width,
        vector.height, current.bitmap);
  } else if (vector.operation === 0x45f85f) {
    functions[0x45f85f]();
  } else if (vector.operation === 0x45f850) {
    functions[0x45f850]();
  } else {
    throw new Error("unknown startup operation");
  }
  return "name=" + vector.case + " trace=" + trace;
}

send({done: true, rows: vectors.map(snapshot)});
"""

FIELDS = ("operation", "object_byte", "value", "x", "y", "width", "height")


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{"case": row["case"], **{
      field: int(row[field], 16) for field in FIELDS
  }} for row in rows]


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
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
    if not finished.wait(45):
      raise RuntimeError("startup forwarder worker produced no snapshot")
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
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
      "suite": "window-startup-forwarders",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " window startup forwarder snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
