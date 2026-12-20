#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "scene_layer_presentation.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040205E, 0x0040208B, 0x00402221)
BUFFER_SIZE = 0xFE0

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const bufferSize = __BUFFER_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hex4(value) {
  return (value >>> 0).toString(16).padStart(8, "0").slice(4);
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

let current = {};
let trace = "";
let scene = null;
let currentDescriptor = null;
let previousDescriptor = null;

const stopFixedSound = new NativeCallback(object => {
  trace += "stop:object=" + hex4(object.toUInt32()) + ";";
}, "void", ["pointer"], "thiscall");

const playFixedSound = new NativeCallback((object, volume, flags) => {
  trace += "play:object=" + hex4(object.toUInt32()) + ":volume=" +
      hex4(volume) + ":flags=" + flags + ";";
}, "void", ["pointer", "int", "int"], "thiscall");

const selectSurfaceState = new NativeCallback((state, first, second) => {
  trace += "state=" + state + "," + first + "," + second + ";";
}, "void", ["uint", "uint", "uint"], "mscdecl");

const beginFrame = new NativeCallback(() => {
  trace += "begin;";
}, "void", [], "mscdecl");

const endFrame = new NativeCallback(() => {
  trace += "end;";
}, "void", [], "mscdecl");

function pointerOffset(pointer) {
  return hex32((pointer.toUInt32() - scene.toUInt32()) >>> 0);
}

const drawBitmap = new NativeCallback((x, y, width, height, pixels) => {
  trace += "draw:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":pixels=" +
      pointerOffset(pixels) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");

const captureBitmap = new NativeCallback((x, y, width, height, pixels) => {
  trace += "capture:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":pixels=" +
      pointerOffset(pixels) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");

keepAlive.push(stopFixedSound, playFixedSound, selectSurfaceState, beginFrame,
               endFrame, drawBitmap, captureBitmap);
Interceptor.replace(address(0x474652), stopFixedSound);
Interceptor.replace(address(0x47467a), playFixedSound);
Interceptor.replace(address(0x47d1f1), selectSurfaceState);
Interceptor.replace(address(0x41e5db), beginFrame);
Interceptor.replace(address(0x41e5f6), endFrame);
Interceptor.replace(address(0x47e09b), drawBitmap);
Interceptor.replace(address(0x47e251), captureBitmap);

const updateSound = new NativeFunction(
    address(0x40205e), "void", ["pointer"], "thiscall");
const presentLayer = new NativeFunction(
    address(0x40208b), "uint", ["pointer", "uint", "uint"], "thiscall");
const captureRecord = new NativeFunction(
    address(0x402221), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(updateSound, presentLayer, captureRecord);

function parameter(text, key, fallback = "0") {
  for (const token of text.split(";")) {
    const equals = token.indexOf("=");
    if (equals >= 0 && token.slice(0, equals) === key)
      return token.slice(equals + 1);
  }
  return fallback;
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function recordValue(vector, index, field, fallback) {
  const key = "r" + index + "_" + field;
  return parseHex(parameter(vector.parameter, key, hex32(fallback)));
}

function makeSeed(kind) {
  const bytes = new Uint8Array(bufferSize);
  if (kind === "pattern") {
    for (let index = 0; index < bufferSize; index += 1)
      bytes[index] = (index * 37 + 11) & 0xff;
  } else {
    bytes.fill(parseInt(kind, 16));
  }
  return bytes;
}

function applyPatch(buffer, patch) {
  if (!patch) return;
  for (const token of patch.split(";")) {
    const fields = token.split(":");
    if (fields.length !== 3) continue;
    const offset = parseInt(fields[0], 16);
    const length = parseInt(fields[1], 16);
    const value = fields[2];
    for (let index = 0; index < length; index += 1)
      buffer.add(offset + index).writeU8(
          parseInt(value.slice(index * 2, index * 2 + 2), 16));
  }
}

function buildScene(vector) {
  const buffer = Memory.alloc(bufferSize);
  buffer.writeByteArray(makeSeed(vector.seed));
  for (let offset = 0x10; offset < 0x30; offset += 4)
    buffer.add(offset).writeU32(0);

  current = vector;
  scene = buffer;
  currentDescriptor = Memory.alloc(0x20);
  previousDescriptor = Memory.alloc(0x20);
  currentDescriptor.writeByteArray(new Uint8Array(0x20));
  previousDescriptor.writeByteArray(new Uint8Array(0x20));
  const layer = parseHex(parameter(vector.parameter, "layer")) & 0xff;
  buffer.add(0x14 + layer * 4).writeU32(currentDescriptor.toUInt32());
  buffer.add(0x10 + layer * 4).writeU32(previousDescriptor.toUInt32());

  currentDescriptor.add(8).writeU32(
      parseHex(parameter(vector.parameter, "current_x")));
  currentDescriptor.add(0xc).writeU32(
      parseHex(parameter(vector.parameter, "current_y")));
  currentDescriptor.add(0x10).writeU32(
      parseHex(parameter(vector.parameter, "current_flag")));
  previousDescriptor.add(8).writeU32(
      parseHex(parameter(vector.parameter, "previous_x")));
  previousDescriptor.add(0xc).writeU32(
      parseHex(parameter(vector.parameter, "previous_y")));

  buffer.add(8).writeU32(
      parseHex(parameter(vector.parameter, "width", "00000010")));
  buffer.add(0xc).writeU32(
      parseHex(parameter(vector.parameter, "height", "00000014")));
  const count = parseHex(parameter(vector.parameter, "count"));
  buffer.add(0x2a4).writeU8(count & 0xff);
  buffer.add(0x10).writeU8(
      parseHex(parameter(vector.parameter, "sound_byte")) & 0xff);

  for (let index = 0; index < Math.min(count, 8); index += 1) {
    const baseX = recordValue(vector, index, "base_x", index * 0x10);
    const baseY = recordValue(vector, index, "base_y", index * 0x20);
    const tailX = recordValue(vector, index, "tail_x", baseX);
    const tailY = recordValue(vector, index, "tail_y", baseY);
    const collision = recordValue(vector, index, "collision", 0);
    const pixelOffset = recordValue(
        vector, index, "pixel_offset", 0xd00 + index * 0x10);
    buffer.add(0x31c + index * 8).writeU32(baseX);
    buffer.add(0x320 + index * 8).writeU32(baseY);
    buffer.add(0x6bc + index * 8).writeU32(tailX);
    buffer.add(0x6c0 + index * 8).writeU32(tailY);
    buffer.add(0xa5c + index * 4).writeU32(collision);
    buffer.add(0xc2c + index * 4).writeU32(buffer.add(pixelOffset).toUInt32());
  }

  applyPatch(buffer, vector.argument);
  return buffer;
}

function normalizePointers(buffer) {
  for (let offset = 0x10; offset < 0x30; offset += 4)
    buffer.add(offset).writeU32(0);
  for (let index = 0; index < 0x74; index += 1)
    buffer.add(0xc2c + index * 4).writeU32(0);
}

function encode(buffer) {
  const bytes = new Uint8Array(buffer.readByteArray(bufferSize));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  const buffer = buildScene(vector);
  trace = "";
  let result = 0;
  if (vector.operation === 0x40205e) {
    updateSound(buffer);
  } else if (vector.operation === 0x40208b) {
    result = presentLayer(
        buffer, parseHex(parameter(vector.parameter, "layer")),
        parseHex(parameter(vector.parameter, "capture")));
  } else if (vector.operation === 0x402221) {
    captureRecord(buffer, parseHex(parameter(vector.parameter, "index")));
  } else {
    throw new Error("unsupported scene layer operation");
  }
  normalizePointers(buffer);
  return "name=" + vector.name + " result=" + hex32(result) +
      " buffer=" + encode(buffer) + " trace=" + trace;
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
          "seed": row["seed"],
          "argument": row.get("argument", ""),
          "parameter": row.get("parameter", ""),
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
      "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
          "__BUFFER_SIZE__", hex(BUFFER_SIZE))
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
      raise RuntimeError("scene layer worker produced no snapshot")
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
        mismatch = next((offset for offset, (left, right) in
                         enumerate(zip(actual, expected)) if left != right),
                        min(len(actual), len(expected)))
        start = max(0, mismatch - 100)
        print("character " + str(mismatch))
        print("C++:    " + actual[start:mismatch + 180] + "...")
        print("native: " + expected[start:mismatch + 180] + "...")
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "scene-layer-presentation",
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
        " scene layer presentation snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
