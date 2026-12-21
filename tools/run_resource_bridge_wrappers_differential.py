#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "resource_bridge_wrappers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (
    0x0040B088, 0x0040B127, 0x0040B153, 0x0040B338, 0x0040B5D1,
    0x0040B61D, 0x0040B669, 0x0040B6B5, 0x0040B701,
)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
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
  if (cleanBytes < 0) {
    code.push(0xc3);
  } else {
    code.push(0xc2, cleanBytes & 0xff, (cleanBytes >>> 8) & 0xff);
  }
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

const queryCapture = Memory.alloc(40);
const applyCapture = Memory.alloc(40);
const bridgeCapture = Memory.alloc(40);
const iconCapture = Memory.alloc(40);
const fixedCapture = Memory.alloc(40);
const pathCapture = Memory.alloc(40);
const constructorCapture = Memory.alloc(40);
const loadCapture = Memory.alloc(40);
const freeCapture = Memory.alloc(40);
const captures = [queryCapture, applyCapture, bridgeCapture,
                  iconCapture, fixedCapture, pathCapture,
                  constructorCapture, loadCapture, freeCapture];
keepAlive.push(...captures);

const queryStub = makeCaptureStub(queryCapture, 1, -1, false, 16);
const applyStub = makeCaptureStub(applyCapture, 2, 8, true, 28);
const bridgeStub = makeCaptureStub(bridgeCapture, 5, 20, true, 28);
const iconStub = makeCaptureStub(iconCapture, 5, 20, true, 28);
const fixedStub = makeCaptureStub(fixedCapture, 5, 20, true, 28);
const pathStub = makeCaptureStub(pathCapture, 1, -1, false, 16);
const constructorStub = makeCaptureStub(constructorCapture, 5, 20, true, 28);
const loadStub = makeCaptureStub(loadCapture, 1, 4, false, 16);
const freeStub = makeCaptureStub(freeCapture, 1, 4, false, 16);

patchCall(0x40b093, queryStub);
patchCall(0x40b0af, applyStub);
patchCall(0x40b145, bridgeStub);
patchCall(0x40b171, iconStub);
patchCall(0x40b345, pathStub);
patchCall(0x40b36c, constructorStub);
address(0x486124).writePointer(loadStub);
address(0x48611c).writePointer(freeStub);
for (const callAddress of [0x40b5e6, 0x40b632, 0x40b67e,
                           0x40b6ca, 0x40b716]) {
  patchCall(callAddress, fixedStub);
}
Interceptor.flush();

const functions = {
  0x40b5d1: new NativeFunction(address(0x40b5d1), "uint", [], "mscdecl"),
  0x40b61d: new NativeFunction(address(0x40b61d), "uint", [], "mscdecl"),
  0x40b669: new NativeFunction(address(0x40b669), "uint", [], "mscdecl"),
  0x40b6b5: new NativeFunction(address(0x40b6b5), "uint", [], "mscdecl"),
  0x40b701: new NativeFunction(address(0x40b701), "uint", [], "mscdecl"),
};
keepAlive.push(...Object.values(functions));

const invokers = {
  0x40b088: new NativeFunction(
      makeThiscallInvoker(address(0x40b088), 0), "uint",
      ["pointer"], "stdcall"),
  0x40b127: new NativeFunction(
      makeThiscallInvoker(address(0x40b127), 5), "uint",
      ["pointer", "uint", "uint", "uint", "uint", "uint"], "stdcall"),
  0x40b153: new NativeFunction(
      makeThiscallInvoker(address(0x40b153), 5), "uint",
      ["pointer", "uint", "uint", "uint", "uint", "uint"], "stdcall"),
  0x40b338: new NativeFunction(
      makeThiscallInvoker(address(0x40b338), 5), "uint",
      ["pointer", "pointer", "uint", "uint", "uint", "uint"], "stdcall"),
};
keepAlive.push(...Object.values(invokers));

function clearCapture(capture) {
  capture.writeByteArray(new Uint8Array(40));
}

function captureArguments(capture, constructor, objectValue) {
  return "construct=" + constructor +
      ":object=" + hex32(objectValue === undefined
          ? capture.readU32() : objectValue) +
      ":first=" + hex32(capture.add(4).readU32()) +
      ":second=" + hex32(capture.add(8).readU32()) +
      ":third=" + hex32(capture.add(12).readU32()) +
      ":fourth=" + hex32(capture.add(16).readU32()) +
      ":fifth=" + hex32(capture.add(20).readU32()) + ";";
}

function snapshot(vector) {
  current = vector;
  for (const capture of captures) clearCapture(capture);
  let result = 0;
  let events = "";
  let receiver = ptr(vector.receiver >>> 0);

  if (vector.operation === 0x40b088) {
    receiver = Memory.alloc(4);
    receiver.writeU32(vector.receiverValue >>> 0);
    queryCapture.add(16).writeU32(vector.queryResult);
    applyCapture.add(28).writeU32(vector.calleeResult);
    result = invokers[vector.operation](receiver) >>> 0;
    events = "query:identifier=" + hex32(queryCapture.readU32()) +
        ":result=" + hex32(vector.queryResult) + ";";
    if (applyCapture.readU32() === u32(receiver)) {
      events += "apply:object=" + hex32(vector.receiver) +
          ":value=" + hex32(applyCapture.add(4).readU8()) +
          ":mode=" + hex32(applyCapture.add(8).readU32()) + ";";
      result = vector.calleeResult;
    } else {
      result = vector.receiver;
    }
  } else if (vector.operation === 0x40b127) {
    bridgeCapture.add(28).writeU32(vector.calleeResult);
    result = invokers[vector.operation](
        receiver, vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3],
        vector.arguments[4]) >>> 0;
    events = captureArguments(bridgeCapture, "0040b19e");
  } else if (vector.operation === 0x40b153) {
    iconCapture.add(28).writeU32(vector.calleeResult);
    result = invokers[vector.operation](
        receiver, vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3],
        vector.arguments[4]) >>> 0;
    events = captureArguments(iconCapture, "0040b338");
  } else if (vector.operation === 0x40b338) {
    const iconReceiver = Memory.alloc(4);
    iconReceiver.writeU32(0xcccccccc);
    const resource = hex32(vector.arguments[0]);
    const resourceName = Memory.allocUtf8String(resource);
    const libraryPath = Memory.allocUtf8String('C:/game/' + resource + '.dll');
    pathCapture.add(16).writePointer(libraryPath);
    loadCapture.add(16).writeU32(vector.receiverValue);
    freeCapture.add(16).writeU32(1);
    constructorCapture.add(28).writeU32(vector.calleeResult);
    result = invokers[vector.operation](
        iconReceiver, resourceName, vector.arguments[1],
        vector.arguments[2], vector.arguments[3],
        vector.arguments[4]) >>> 0;
    events = 'path:resource=' +
        pathCapture.readPointer().readUtf8String() + ';load:path=' +
        loadCapture.readPointer().readUtf8String() + ':result=' +
        hex32(vector.receiverValue) + ';' +
        captureArguments(constructorCapture, '0040b19e', vector.receiver) +
        'free:module=' + hex32(freeCapture.readU32()) + ';';
  } else {
    fixedCapture.add(28).writeU32(vector.calleeResult);
    result = functions[vector.operation]() >>> 0;
    events = captureArguments(fixedCapture, "0040b153");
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
          "receiverValue": int(row["receiver_value"], 16),
          "arguments": [int(row["argument" + str(index)], 16)
                        for index in range(5)],
          "queryResult": int(row["query_result"], 16),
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
      raise RuntimeError("resource bridge worker produced no snapshot")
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
      "suite": "resource-bridge-wrappers",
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
        " resource bridge wrapper snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
