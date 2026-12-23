#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "exit_dispatch.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00481670, 0x00481720)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function u32(rva) { return address(rva).readU32(); }
function writeU32(rva, value) { address(rva).writeU32(value >>> 0); }

const callbackA = new NativeCallback(() => { events += "A;"; return 0; },
    "uint", [], "mscdecl");
const callbackB = new NativeCallback(() => { events += "B;"; return 0; },
    "uint", [], "mscdecl");
const callbackC = new NativeCallback(() => { events += "C;"; return 0; },
    "uint", [], "mscdecl");
const callbackD = new NativeCallback(() => { events += "D;"; return 0; },
    "uint", [], "mscdecl");
const getProcessHook = new NativeCallback(
    () => ptr(0xcafebabe), "pointer", [], "stdcall");
const terminateHook = new NativeCallback((process, code) => {
  events += "terminate:" + hex32(process.toUInt32()) + ":" +
      hex32(code) + ";";
  return 0xa5;
}, "uint", ["pointer", "uint"], "stdcall");
const exitHook = new NativeCallback((code) => {
  events += "exit:" + hex32(code) + ";";
  return 0x5a;
}, "uint", ["uint"], "stdcall");

keepAlive.push(
    callbackA, callbackB, callbackC, callbackD,
    getProcessHook, terminateHook, exitHook);

function replaceImport(dllName, functionName, replacement) {
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    if (moduleBase.add(nameRva).readUtf8String().toLowerCase() !== dllName) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === functionName) imports.add(index * 4).writePointer(replacement);
    }
  }
}

const noWinmm = new NativeCallback(
    () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
const noSound = new NativeCallback(
    () => 0, "int", ["pointer", "uint"], "stdcall");
const noKoei = new NativeCallback(
    () => 0, "int", [], "stdcall");
keepAlive.push(noWinmm, noSound, noKoei);

for (const functionName of ["GetCurrentProcess"]) {
  replaceImport("kernel32.dll", functionName, getProcessHook);
}
replaceImport("kernel32.dll", "TerminateProcess", terminateHook);
replaceImport("kernel32.dll", "ExitProcess", exitHook);

function muteAudioImports() {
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
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noKoei;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noWinmm;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

muteAudioImports();

function callbackPointer(name) {
  if (name === "A") return callbackA;
  if (name === "B") return callbackB;
  if (name === "C") return callbackC;
  if (name === "D") return callbackD;
  return ptr(0);
}

function callbackName(value) {
  if (value.equals(ptr(0))) return "0";
  if (value.equals(callbackA)) return "A";
  if (value.equals(callbackB)) return "B";
  if (value.equals(callbackC)) return "C";
  if (value.equals(callbackD)) return "D";
  return hex32(value.toUInt32());
}

const dynamicMemory = Memory.alloc(16 * 4);
const rangeFunction = new NativeFunction(
    address(0x00481720), "void", ["pointer", "pointer"], "mscdecl");
const dispatchFunction = new NativeFunction(
    address(0x00481670), "void", ["uint", "uint", "uint"], "mscdecl");

function configure(vector) {
  writeU32(0x004bcc94, vector.exit_initialized);
  writeU32(0x004bcc90, 0);
  address(0x004bcc8c).writeU8(0xcc);
  for (let index = 0; index < 16; index += 1) {
    const name = index < vector.dynamic_callbacks.length ?
        vector.dynamic_callbacks[index] : "0";
    dynamicMemory.add(index * 4).writePointer(callbackPointer(name));
  }
  if (vector.dynamic_begin === 0xffffffff) {
    address(0x004bd88c).writePointer(ptr(0));
    address(0x004bd890).writePointer(ptr(0));
  } else {
    address(0x004bd88c).writePointer(
        dynamicMemory.add(vector.dynamic_end * 4));
    address(0x004bd890).writePointer(
        dynamicMemory.add(vector.dynamic_begin * 4));
  }
  address(0x0048b130).writePointer(callbackPointer(vector.first_callback));
  address(0x0048b138).writePointer(callbackPointer(vector.second_callback_a));
  address(0x0048b13c).writePointer(callbackPointer(vector.second_callback_b));
}

function snapshot(vector) {
  let dynamic = "";
  for (let index = 0; index < 16; index += 1) {
    if (index !== 0) dynamic += ",";
    dynamic += callbackName(dynamicMemory.add(index * 4).readPointer());
  }
  return "name=" + vector.name + " events=" + events +
      " initialized=" + hex32(u32(0x004bcc94)) +
      " started=" + hex32(u32(0x004bcc90)) +
      " mode=" + hex32(address(0x004bcc8c).readU8()) +
      " begin=" + hex32(vector.dynamic_begin) +
      " end=" + hex32(vector.dynamic_end) +
      " dynamic=" + dynamic +
      " first=" + callbackName(address(0x0048b130).readPointer()) +
      " second=" + callbackName(address(0x0048b138).readPointer()) + "," +
      callbackName(address(0x0048b13c).readPointer());
}

const rows = [];
for (const vector of vectors) {
  try {
    events = "";
    configure(vector);
    if (vector.function === 0x00481720) {
      rangeFunction(dynamicMemory.add(vector.range_begin * 4),
                    dynamicMemory.add(vector.range_end * 4));
    } else {
      dispatchFunction(vector.code, vector.second, vector.third);
    }
    rows.push(snapshot(vector));
  } catch (error) {
    throw new Error(vector.name + ": " + error.stack);
  }
}
send({rows: rows});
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
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "function": int(row["function"], 16),
          "code": int(row["code"], 16),
          "second": int(row["second"], 16),
          "third": int(row["third"], 16),
          "exit_initialized": int(row["initialized"], 16),
          "dynamic_begin": int(row["dynamic_begin"], 16),
          "dynamic_end": int(row["dynamic_end"], 16),
          "dynamic_callbacks": row["dynamic_callbacks"].split(",")
              if row["dynamic_callbacks"] else [],
          "first_callback": row["first_callback"],
          "second_callback_a": row["second_callback_a"],
          "second_callback_b": row["second_callback_b"],
          "range_begin": int(row["range_begin"], 16),
          "range_end": int(row["range_end"], 16),
          "expected": row["expected"],
      })
  return vectors


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError("Frida is required for native differential tests") from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
    elif message.get("type") == "send":
      payloads.append(message.get("payload", {}))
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
      raise RuntimeError("exit dispatch worker produced no snapshot")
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
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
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
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  for vector, row in zip(vectors, cxx_rows):
    expected = "name=" + vector["name"] + " " + vector["expected"]
    if row != expected:
      print("vector expectation mismatch: " + vector["name"])
      print("actual:   " + row)
      print("expected: " + expected)
      return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "exit-dispatch",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{address:08X}" for address in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " exit dispatch snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
