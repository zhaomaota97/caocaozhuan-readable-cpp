#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "tile_text_helpers.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040F501, 0x0040F9CF, 0x0040FA1A, 0x0040FA39)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;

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

function makeCaptureStub(capture, argumentCount, cleanBytes, resultOffset,
                         order = null, tag = 0) {
  const code = [];
  const relocations = [];
  for (let index = 0; index < argumentCount; index += 1) {
    code.push(0x8b, 0x44, 0x24, 4 + index * 4, 0xa3, 0, 0, 0, 0);
    relocations.push({offset: code.length - 4,
                      pointer: capture.add(index * 4)});
  }
  if (order !== null) {
    code.push(0xa1, 0, 0, 0, 0);
    relocations.push({offset: code.length - 4, pointer: order});
    code.push(0xc6, 0x80, 0, 0, 0, 0, tag);
    relocations.push({offset: code.length - 5, pointer: order.add(4)});
    code.push(0xff, 0x05, 0, 0, 0, 0);
    relocations.push({offset: code.length - 4, pointer: order});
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

function makeTextWalkStub(state) {
  const code = [];
  const relocations = [];
  code.push(0x89, 0x0d, 0, 0, 0, 0);
  relocations.push({offset: 2, pointer: state});
  code.push(0xa1, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(12)});
  code.push(0x8b, 0x54, 0x24, 0x04);
  code.push(0xb9, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state});
  code.push(0x89, 0x94, 0x81, 0x10, 0, 0, 0);
  code.push(0x8b, 0x54, 0x24, 0x08);
  code.push(0x89, 0x94, 0x81, 0xa0, 0, 0, 0);
  code.push(0x40, 0xa3, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(12)});
  code.push(0x8b, 0x54, 0x24, 0x04);
  code.push(0x81, 0xe2, 0xff, 0, 0, 0);
  code.push(0x3b, 0x15, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(4)});
  const mismatch = code.length;
  code.push(0x75, 0);
  code.push(0xa1, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(8)});
  code.push(0xc2, 0x08, 0x00);
  const matchedFallthrough = code.length;
  code[mismatch + 1] = matchedFallthrough - (mismatch + 2);
  code.push(0x33, 0xc0, 0xc2, 0x08, 0x00);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  for (const relocation of relocations)
    stub.add(relocation.offset).writePointer(relocation.pointer);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
const configureCapture = Memory.alloc(40);
const drawCapture = Memory.alloc(40);
const beginCapture = Memory.alloc(40);
const appendCapture = Memory.alloc(40);
const endCapture = Memory.alloc(40);
const textOrder = Memory.alloc(32);
const walkState = Memory.alloc(256);
const captures = [configureCapture, drawCapture, beginCapture,
                  appendCapture, endCapture, textOrder, walkState];
keepAlive.push(...captures);
patchCall(0x40f51c, makeCaptureStub(configureCapture, 3, -1, 12));
patchCall(0x40f53e, makeCaptureStub(drawCapture, 5, -1, 20));
patchCall(0x40fa1d, makeCaptureStub(beginCapture, 0, -1, 0, textOrder, 1));
patchCall(0x40fa2a,
    makeCaptureStub(appendCapture, 2, -1, 8, textOrder, 2));
patchCall(0x40fa32, makeCaptureStub(endCapture, 0, -1, 0, textOrder, 3));
patchCall(0x40fa82, makeCaptureStub(beginCapture, 0, -1, 0, textOrder, 1));
patchCall(0x40fa8f,
    makeCaptureStub(appendCapture, 2, -1, 8, textOrder, 2));
patchCall(0x40fa97, makeCaptureStub(endCapture, 0, -1, 0, textOrder, 3));
patchCall(0x40fa01, makeTextWalkStub(walkState));
Interceptor.flush();

const functions = {
  0x40f501: new NativeFunction(address(0x40f501), "uint",
      ["uint", "uint", "uint", "uint", "uint", "uint"], "mscdecl"),
  0x40f9cf: new NativeFunction(address(0x40f9cf), "uint",
      ["pointer", "pointer"], "mscdecl"),
  0x40fa1a: new NativeFunction(address(0x40fa1a), "uint",
      ["pointer", "pointer"], "mscdecl"),
  0x40fa39: new NativeFunction(address(0x40fa39), "void",
      ["pointer", "uint", "pointer"], "mscdecl"),
};
keepAlive.push(...Object.values(functions));

function clearAll() {
  for (const capture of captures) capture.writeByteArray(new Uint8Array(32));
}
function textOrderSnapshot() {
  const count = textOrder.readU32();
  let value = "";
  for (let index = 0; index < count; index += 1)
    value += textOrder.add(4 + index).readU8().toString(16).padStart(2, "0");
  return value;
}
function textBuffer(vector) {
  const bytes = [];
  for (let index = 0; index < vector.text.length; index += 2)
    bytes.push(parseInt(vector.text.substr(index, 2), 16));
  bytes.push(0);
  const buffer = Memory.alloc(bytes.length);
  buffer.writeByteArray(bytes);
  return buffer;
}

function snapshot(vector) {
  clearAll();
  currentVector = vector;
  currentVector.events = "";
  const receiver = ptr(vector.receiver >>> 0);
  const text = textBuffer(vector);
  let result = 0;
  if (vector.operation === 0x40f501) {
    drawCapture.add(20).writeU32(vector.result);
    result = functions[vector.operation](
        vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3],
        vector.arguments[4], vector.arguments[5]) >>> 0;
    currentVector.events =
        "configure:first=" + hex32(configureCapture.readU32()) +
        ":second=" + hex32(configureCapture.add(4).readU32()) +
        ":third=" + hex32(configureCapture.add(8).readU32()) +
        ";draw:first=" + hex32(drawCapture.readU32()) +
        ":second=" + hex32(drawCapture.add(4).readU32()) +
        ":third=" + hex32(drawCapture.add(8).readU32()) +
        ":fourth=" + hex32(drawCapture.add(12).readU32()) +
        ":fifth=" + hex32(drawCapture.add(16).readU32()) + ";";
  } else if (vector.operation === 0x40f9cf) {
    walkState.add(4).writeU32(vector.stopChar);
    walkState.add(8).writeU32(vector.result);
    result = functions[vector.operation](receiver, text) >>> 0;
    const count = walkState.add(12).readU32();
    currentVector.events = "";
    for (let index = 0; index < count; index += 1) {
      currentVector.events +=
          "walk:object=" + hex32(walkState.readU32()) +
          ":first=" + walkState.add(16 + index * 4).readU8()
              .toString(16).padStart(2, "0") +
          ":second=" + hex32(walkState.add(160 + index * 4).readU32()) +
          ";";
    }
  } else if (vector.operation === 0x40fa1a) {
    beginCapture.writeU32(vector.beginResult);
    appendCapture.add(8).writeU32(vector.result);
    endCapture.writeU32(vector.endResult);
    result = functions[vector.operation](receiver, text) >>> 0;
    currentVector.events =
        "begin;append:object=" + hex32(appendCapture.readU32()) +
        ":text=" + hex32(vector.argument0) + ";end;order=" +
        textOrderSnapshot() + ";";
  } else {
    const object = Memory.alloc(0x4a);
    object.writeByteArray(new Uint8Array(0x4a));
    object.add(4).writeU32(vector.arguments[1]);
    object.add(12).writeU32(vector.arguments[2]);
    object.add(16).writeU32(vector.arguments[3]);
    beginCapture.writeU32(vector.beginResult);
    appendCapture.add(8).writeU32(vector.result);
    endCapture.writeU32(vector.endResult);
    functions[vector.operation](object, vector.arguments[0], text);
    const objectMatch = appendCapture.readPointer().equals(object) ? 1 : 0;
    const textMatch = appendCapture.add(4).readPointer().equals(text) ? 1 : 0;
    result = 0;
    currentVector.events =
        "begin;append:object=" + hex32(objectMatch) +
        ":text=" + hex32(textMatch) + ";end;order=" +
        textOrderSnapshot() + ";cursor=" + hex32(object.add(4).readU32());
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + currentVector.events;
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
          "arguments": [int(row["argument" + str(index)], 16)
                        for index in range(6)],
          "text": row["text"].strip(),
          "stopChar": int(row["stop_char"], 16),
          "result": int(row["result"], 16),
          "beginResult": int(row["begin_result"], 16),
          "endResult": int(row["end_result"], 16),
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
      raise RuntimeError("tile/text worker produced no snapshot")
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
      "suite": "tile-text-helpers",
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
  print("PASS: " + str(len(vectors)) + " tile/text snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
