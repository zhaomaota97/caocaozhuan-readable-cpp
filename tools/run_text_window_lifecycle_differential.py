#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "text_window_lifecycle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040DEC0, 0x0040DF20)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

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

function makeReceiverStub(capture, resultOffset) {
  const code = [0x89, 0x0d, 0, 0, 0, 0,
                0xa1, 0, 0, 0, 0, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(2).writePointer(capture);
  stub.add(7).writePointer(capture.add(resultOffset));
  keepAlive.push(stub);
  return stub;
}

function patchCall(callAddress, replacement) {
  Memory.patchCode(address(callAddress), 5, code => {
    code.writeByteArray([0xe8, 0, 0, 0, 0]);
    code.add(1).writeS32(
        replacement.sub(address(callAddress + 5)).toInt32());
  });
}

function makeThiscallInvoker(target) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x04, 0x00];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(7).writeS32(target.sub(stub.add(11)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
const firstCapture = Memory.alloc(16);
const secondCapture = Memory.alloc(16);
keepAlive.push(firstCapture, secondCapture);
patchCall(0x40dedf, makeReceiverStub(firstCapture, 4));
patchCall(0x40def1, makeReceiverStub(secondCapture, 4));
patchCall(0x40df49, makeReceiverStub(firstCapture, 4));
patchCall(0x40df58, makeReceiverStub(secondCapture, 4));
Interceptor.flush();

const invokers = {
  0x40dec0: new NativeFunction(
      makeThiscallInvoker(address(0x40dec0)), "pointer",
      ["pointer"], "stdcall"),
  0x40df20: new NativeFunction(
      makeThiscallInvoker(address(0x40df20)), "uint",
      ["pointer"], "stdcall"),
};
keepAlive.push(...Object.values(invokers));

function snapshot(vector) {
  firstCapture.writeByteArray(new Uint8Array(16));
  secondCapture.writeByteArray(new Uint8Array(16));
  const object = Memory.alloc(0x34);
  object.writeByteArray(Array(0x34).fill(0xa5));
  object.writeU32(vector.initialVtable);
  let result = 0;
  let events = "";
  function objectValue(capture, offset) {
    return capture.readPointer().equals(object.add(offset))
        ? (vector.receiver + offset) >>> 0
        : capture.readU32();
  }
  if (vector.operation === 0x40dec0) {
    firstCapture.add(4).writeU32(vector.baseResult);
    secondCapture.add(4).writeU32(vector.memberResult);
    invokers[vector.operation](object);
    result = vector.receiver;
    events = "base:object=" + hex32(objectValue(firstCapture, 0)) +
        ";member:object=" + hex32(objectValue(secondCapture, 0x2c)) + ";";
  } else {
    firstCapture.add(4).writeU32(vector.memberResult);
    secondCapture.add(4).writeU32(vector.destroyResult);
    result = invokers[vector.operation](object) >>> 0;
    events = "member:object=" + hex32(objectValue(firstCapture, 0x2c)) +
        ";base:object=" + hex32(objectValue(secondCapture, 0)) + ";";
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " vtable=" + hex32(object.readU32()) + " events=" + events;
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
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "initialVtable": int(row["initial_vtable"], 16),
          "baseResult": int(row["base_result"], 16),
          "memberResult": int(row["member_result"], 16),
          "destroyResult": int(row["destroy_result"], 16),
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
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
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
      raise RuntimeError("text-window lifecycle worker produced no snapshot")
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
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "text-window-lifecycle",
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
        " text-window lifecycle snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
