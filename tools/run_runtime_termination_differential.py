#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "runtime_termination.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x00482770, 0x00483E80)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const callbackSlot = moduleBase.add(0x0bccb0);
const originalCallback = callbackSlot.readPointer();
let current = null;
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
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const registeredCallback = new NativeCallback(() => {
  events += "callback:" + hex32(current.callback_result) + ";";
  return current.callback_result >>> 0;
}, "uint", [], "mscdecl");

const abortHook = new NativeCallback(() => {
  events += "abort:" + hex32(current.abort_result) + ";";
  return current.abort_result >>> 0;
}, "uint", [], "mscdecl");

const reportHook = new NativeCallback((code) => {
  events += "report:" + hex32(code) + ":" +
      hex32(current.report_result) + ";";
  return current.report_result >>> 0;
}, "uint", ["uint"], "mscdecl");

const dispatchHook = new NativeCallback((code) => {
  events += "dispatch:" + hex32(code) + ":" +
      hex32(current.dispatch_result) + ";";
  return current.dispatch_result >>> 0;
}, "uint", ["uint"], "mscdecl");

const exitHook = new NativeCallback((code) => {
  events += "exit:" + hex32(code) + ":" +
      hex32(current.exit_result) + ";";
  return current.exit_result >>> 0;
}, "uint", ["uint"], "mscdecl");

keepAlive.push(registeredCallback, abortHook, reportHook, dispatchHook, exitHook);
Interceptor.replace(address(0x483c40), reportHook);
Interceptor.replace(address(0x484c60), dispatchHook);
Interceptor.replace(address(0x481650), exitHook);
Interceptor.flush();

function invoke(vector, nativeFunction) {
  current = vector;
  events = "";
  callbackSlot.writePointer(
      vector.callback_present ? registeredCallback : ptr(0));
  const results = [];
  for (let index = 0; index < vector.calls; ++index) {
    results.push(nativeFunction() >>> 0);
  }
  let row = "name=" + vector.name + " calls=" + results.length + " results=";
  row += results.map(hex32).join(",");
  row += " events=" + events;
  return row;
}

const rows = [];
const crtFunction = new NativeFunction(
    address(0x483e80), "uint", [], "mscdecl");
for (const vector of vectors) {
  if (vector.function !== 0x483e80) continue;
  rows.push(invoke(vector, crtFunction));
}

Interceptor.replace(address(0x483e80), abortHook);
Interceptor.flush();
const mainFunction = new NativeFunction(
    address(0x482770), "uint", [], "mscdecl");
for (const vector of vectors) {
  if (vector.function !== 0x482770) continue;
  rows.push(invoke(vector, mainFunction));
}

callbackSlot.writePointer(originalCallback);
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
          "callback_present": int(row["callback_present"], 16),
          "callback_result": int(row["callback_result"], 16),
          "abort_result": int(row["abort_result"], 16),
          "report_result": int(row["report_result"], 16),
          "dispatch_result": int(row["dispatch_result"], 16),
          "exit_result": int(row["exit_result"], 16),
          "calls": int(row["calls"], 16),
          "expected": "calls=" + row["expected"].split("calls=", 1)[1],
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
      raise RuntimeError("runtime termination worker produced no snapshot")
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
      "suite": "runtime-termination",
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
  print("PASS: " + str(len(vectors)) + " runtime termination snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
