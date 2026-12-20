#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "draw_state_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x0040E310, 0x0040E340, 0x0040E370,
    0x0040D910, 0x0040E460,
)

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

function makeCaptureStub(capture, argumentCount, cleanBytes, hasReceiver,
                         resultOffset) {
  const code = [];
  const relocations = [];
  if (hasReceiver) {
    code.push(0x89, 0x0d, 0, 0, 0, 0);
    relocations.push({offset: 2, pointer: capture});
  }
  for (let index = 0; index < argumentCount; index += 1) {
    code.push(0x8b, 0x44, 0x24, 4 + index * 4,
              0xa3, 0, 0, 0, 0);
    relocations.push({
      offset: code.length - 4,
      pointer: capture.add((hasReceiver ? 4 : 0) + index * 4),
    });
  }
  code.push(0xa1, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4,
                    pointer: capture.add(resultOffset)});
  if (cleanBytes < 0) code.push(0xc3);
  else code.push(0xc2, cleanBytes & 0xff, (cleanBytes >>> 8) & 0xff);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  for (const relocation of relocations)
    stub.add(relocation.offset).writePointer(relocation.pointer);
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

function makeThiscallInvoker(target, argumentCount) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 12 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const externalBytes = (argumentCount + 1) * 4;
  code.push(0xc9, 0xc2, externalBytes & 0xff,
            (externalBytes >>> 8) & 0xff);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      target.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
const draw7128Capture = Memory.alloc(40);
const draw7158Capture = Memory.alloc(40);
const draw71981Capture = Memory.alloc(40);
const tripletCapture = Memory.alloc(40);
const cleanupCapture = Memory.alloc(40);
const captures = [draw7128Capture, draw7158Capture, draw71981Capture,
                  tripletCapture, cleanupCapture];
keepAlive.push(...captures);
patchCall(0x40e323, makeCaptureStub(draw7128Capture, 4, 16, false, 16));
patchCall(0x40e353, makeCaptureStub(draw7158Capture, 4, 16, false, 16));
patchCall(0x40e385, makeCaptureStub(draw71981Capture, 5, 20, false, 20));
patchCall(0x40d926, makeCaptureStub(tripletCapture, 3, 12, true, 16));
patchCall(0x40e46d, makeCaptureStub(cleanupCapture, 0, -1, true, 4));
Interceptor.flush();

const invokers = {
  0x40e310: new NativeFunction(
      makeThiscallInvoker(address(0x40e310), 2), "uint",
      ["pointer", "uint", "uint"], "stdcall"),
  0x40e340: new NativeFunction(
      makeThiscallInvoker(address(0x40e340), 2), "uint",
      ["pointer", "uint", "uint"], "stdcall"),
  0x40e370: new NativeFunction(
      makeThiscallInvoker(address(0x40e370), 2), "uint",
      ["pointer", "uint", "uint"], "stdcall"),
  0x40d910: new NativeFunction(
      makeThiscallInvoker(address(0x40d910), 1), "uint",
      ["pointer", "uint"], "stdcall"),
  0x40e460: new NativeFunction(
      makeThiscallInvoker(address(0x40e460), 0), "uint",
      ["pointer"], "stdcall"),
};
keepAlive.push(...Object.values(invokers));

function clearAll() { for (const capture of captures) capture.writeByteArray(new Uint8Array(32)); }
function drawEvent(capture, fifth) {
  return "draw:first=" + hex32(capture.readU32()) +
      ":second=" + hex32(capture.add(4).readU32()) +
      ":third=" + hex32(capture.add(8).readU32()) +
      ":fourth=" + hex32(capture.add(12).readU32()) +
      (fifth === undefined ? "" : ":fifth=" + hex32(capture.add(16).readU32())) +
      ";";
}

function snapshot(vector) {
  clearAll();
  const receiver = ptr(vector.receiver >>> 0);
  let result = 0;
  let events = "";
  if (vector.operation === 0x40e310) {
    draw7128Capture.add(16).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver, vector.argument0,
                                        vector.argument1) >>> 0;
    events = drawEvent(draw7128Capture);
  } else if (vector.operation === 0x40e340) {
    draw7158Capture.add(16).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver, vector.argument0,
                                        vector.argument1) >>> 0;
    events = drawEvent(draw7158Capture);
  } else if (vector.operation === 0x40e370) {
    draw71981Capture.add(20).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver, vector.argument0,
                                        vector.argument1) >>> 0;
    events = drawEvent(draw71981Capture, true);
  } else if (vector.operation === 0x40d910) {
    tripletCapture.add(16).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver,
                                        vector.argument0) >>> 0;
    events = "triplet:object=" + hex32(tripletCapture.readU32()) +
        ":first=" + hex32(tripletCapture.add(4).readU8()) +
        ":second=" + hex32(tripletCapture.add(8).readU8()) +
        ":third=" + hex32(tripletCapture.add(12).readU8()) + ";";
  } else {
    cleanupCapture.add(4).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver) >>> 0;
    events = "cleanup:object=" + hex32(cleanupCapture.readU32()) + ";";
  }
  return "name=" + vector.name + " result=" + hex32(result) +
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
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "argument0": int(row["argument0"], 16),
          "argument1": int(row["argument1"], 16),
          "calleeResult": int(row["callee_result"], 16),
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
      raise RuntimeError("draw-state worker produced no snapshot")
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
      "suite": "draw-state-wrappers",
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
        " draw-state wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
