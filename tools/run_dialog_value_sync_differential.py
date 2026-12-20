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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_value_sync.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x30);
let active = null;
let events = "";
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

const getInteger = new NativeCallback((dialog, control, translated, signed) => {
  events += "g";
  translated.writeS32(active.translated);
  return active.current_value;
}, "uint", ["pointer", "int", "pointer", "int"], "stdcall");
const setInteger = new NativeCallback((dialog, control, value, signed) => {
  events += "s=" + hex32(value) + "/";
  return active.set_result;
}, "int", ["pointer", "int", "uint", "int"], "stdcall");
const getText = new NativeCallback((window, output, capacity) => {
  events += "x";
  output.writeUtf8String(active.current_text);
  return active.window_text_result;
}, "int", ["pointer", "pointer", "int"], "stdcall");
const setText = new NativeCallback((window, value) => {
  events += "t=" + value.readUtf8String() + "/";
  return active.set_result;
}, "int", ["pointer", "pointer"], "stdcall");
const getCapture = new NativeCallback(() => {
  events += "c=" + hex32(active.captured) + "/";
  return ptr(active.captured);
}, "pointer", [], "stdcall");
const releaseCapture = new NativeCallback(() => {
  events += "r/";
  return 1;
}, "int", [], "stdcall");
keepAlive.push(getInteger, setInteger, getText, setText, getCapture,
               releaseCapture);
replaceIat("GetDlgItemInt", getInteger);
replaceIat("SetDlgItemInt", setInteger);
replaceIat("GetWindowTextA", getText);
replaceIat("SetWindowTextA", setText);
replaceIat("GetCapture", getCapture);
replaceIat("ReleaseCapture", releaseCapture);

const syncUint = new NativeFunction(
    address(0x468e1a), "int",
    ["pointer", "int", "uint", "int"], "mscdecl");
const syncText = new NativeFunction(
    address(0x468e67), "int", ["pointer", "pointer"], "mscdecl");
const incrementCapture = new NativeFunction(
    address(0x46a72e), "void", ["pointer"], "thiscall");
keepAlive.push(syncUint, syncText, incrementCapture);

function snapshot(vector) {
  active = vector;
  events = "";
  object.writeU32(0);
  object.add(4).writeU32(vector.object4);
  object.add(0x2c).writeU32(vector.object2c);
  const text = Memory.allocUtf8String(vector.new_text);
  let result = 0;
  if (vector.operation === 0x00468e1a) {
    result = syncUint(ptr(0), 0x123, vector.expected, vector.signed_mode);
  } else if (vector.operation === 0x00468e67) {
    result = syncText(ptr(0), text);
  } else if (vector.operation === 0x0046a72e) {
    incrementCapture(object);
  } else {
    result = 0xffffffff;
  }
  return "name=" + vector.case + " result=" + hex32(result) +
      " field2c=" + hex32(object.add(0x2c).readU32()) +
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
  fields = (
      "current_value", "expected", "signed_mode", "translated",
      "set_result", "captured", "object4", "object2c",
      "window_text_result")
  result = []
  for row in rows:
    vector = {
        "case": row["case"],
        "operation": int(row["operation"], 16),
        "current_text": row["current_text"],
        "new_text": row["new_text"],
    }
    for field in fields:
      vector[field] = int(row[field], 16)
    result.append(vector)
  return result


def imports(executable):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  wanted = (
      "GetDlgItemInt", "SetDlgItemInt", "GetWindowTextA", "SetWindowTextA",
      "GetCapture", "ReleaseCapture")
  result = {}
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      name = imported.name.decode("ascii") if imported.name else ""
      if name in wanted:
        result[name] = imported.address - image.OPTIONAL_HEADER.ImageBase
  missing = [name for name in wanted if name not in result]
  if missing:
    raise RuntimeError("missing imports: " + ",".join(missing))
  return result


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
            .replace("__IAT__", json.dumps(iat)))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("dialog worker produced no snapshot")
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")
  native_rows = run_native(vectors, executable, working_directory,
                           imports(executable))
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
      "suite": "dialog-value-sync",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00468E1A", "0x00468E67", "0x0046A72E"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " dialog-value snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
