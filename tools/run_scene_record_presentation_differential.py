#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "scene_record_presentation.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040227F,)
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
let descriptor = null;

const beginFrame = new NativeCallback(() => {
  trace += "begin;";
}, "void", [], "mscdecl");
const endFrame = new NativeCallback(() => {
  trace += "end;";
}, "void", [], "mscdecl");
const selectSurfaceState = new NativeCallback((state, first, second) => {
  trace += "state=" + state + "," + first + "," + second + ";";
}, "void", ["uint", "uint", "uint"], "mscdecl");

function pointerOffset(pointer) {
  if (pointer.isNull()) return "null";
  return hex32((pointer.toUInt32() - scene.toUInt32()) >>> 0);
}

const drawBitmap = new NativeCallback((x, y, width, height, image) => {
  trace += "draw:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":image=" +
      pointerOffset(image) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");

const drawBlended = new NativeCallback(
    (x, y, width, height, image, pixels, target, state, selector, mode,
     overlay, variant) => {
  trace += "blend:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":image=" +
      pointerOffset(image) + ":pixels=" + pointerOffset(pixels) +
      ":target=" + pointerOffset(target) + ":state=" + state +
      ":selector=" + selector + ":mode=" + mode + ":overlay=" +
      pointerOffset(overlay) + ":variant=" + variant + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "pointer", "pointer",
           "uint", "uint8", "int", "pointer", "uint8"], "mscdecl");

const drawCombined = new NativeCallback(
    (x, y, width, height, image, second, pixels, target, state, overlay,
     variant) => {
  trace += "combine:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":image=" +
      pointerOffset(image) + ":second=" + pointerOffset(second) +
      ":pixels=" + pointerOffset(pixels) + ":target=" +
      pointerOffset(target) + ":state=" + state + ":overlay=" +
      pointerOffset(overlay) + ":variant=" + variant + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "pointer", "pointer",
           "pointer", "uint", "pointer", "uint8"], "mscdecl");

keepAlive.push(beginFrame, endFrame, selectSurfaceState, drawBitmap,
               drawBlended, drawCombined);
Interceptor.replace(address(0x41e5db), beginFrame);
Interceptor.replace(address(0x41e5f6), endFrame);
Interceptor.replace(address(0x47d1f1), selectSurfaceState);
Interceptor.replace(address(0x47e09b), drawBitmap);
Interceptor.replace(address(0x43030e), drawBlended);
Interceptor.replace(address(0x430369), drawCombined);

const renderRecord = new NativeFunction(
    address(0x40227f), "void", ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(renderRecord);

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
  current = vector;
  scene = buffer;
  descriptor = Memory.alloc(0x20);
  descriptor.writeByteArray(new Uint8Array(0x20));

  const layer = parseHex(parameter(vector.parameter, "layer")) & 0xff;
  const record = parseHex(parameter(vector.parameter, "record")) & 0xff;
  for (let offset = 0x14; offset < 0x30; offset += 4)
    buffer.add(offset).writeU32(0);
  buffer.add(0x14 + layer * 4).writeU32(descriptor.toUInt32());

  const imageIndex = parseHex(parameter(vector.parameter, "image_index")) & 0xff;
  const overlayIndex = parseHex(
      parameter(vector.parameter, "overlay_index", "28")) & 0xff;
  const selector = parseHex(parameter(vector.parameter, "selector")) & 0xff;
  const variant = parseHex(parameter(vector.parameter, "variant")) & 0xff;
  descriptor.writeU8(imageIndex);
  descriptor.add(1).writeU8(overlayIndex);
  descriptor.add(2).writeU8(selector);
  descriptor.add(3).writeU8(variant);
  descriptor.add(4).writeU32(
      parseHex(parameter(vector.parameter, "layered")));

  const imageOffset = parseHex(parameter(
      vector.parameter, "image_offset", hex32(0xe00 + imageIndex * 0x10)));
  buffer.add(0xb4 + imageIndex * 4).writeU32(
      buffer.add(imageOffset).toUInt32());
  const secondOffset = parseHex(parameter(
      vector.parameter, "second_offset", hex32(0xea0 + selector * 0x10)));
  buffer.add(0x154 + selector * 4).writeU32(
      buffer.add(secondOffset).toUInt32());
  if (overlayIndex < 0x28) {
    const overlayOffset = parseHex(parameter(
        vector.parameter, "overlay_offset",
        hex32(0xec0 + overlayIndex * 0x10)));
    buffer.add(0x1f4 + overlayIndex * 4).writeU32(
        buffer.add(overlayOffset).toUInt32());
  }
  const targetOffset = parseHex(
      parameter(vector.parameter, "target_offset", "0ed0"));
  buffer.add(0xfd0).writeU32(buffer.add(targetOffset).toUInt32());
  const pixelOffset = parseHex(parameter(
      vector.parameter, "pixel_offset", hex32(0xd00 + record * 0x10)));
  buffer.add(0xc2c + record * 4).writeU32(buffer.add(pixelOffset).toUInt32());

  buffer.add(8).writeU32(
      parseHex(parameter(vector.parameter, "width", "00000010")));
  buffer.add(0xc).writeU32(
      parseHex(parameter(vector.parameter, "height", "00000014")));
  buffer.add(0x6bc + record * 8).writeU32(
      parseHex(parameter(vector.parameter, "tail_x", "00000021")));
  buffer.add(0x6c0 + record * 8).writeU32(
      parseHex(parameter(vector.parameter, "tail_y", "00000032")));
  applyPatch(buffer, vector.argument);
  return buffer;
}

function normalizePointers(buffer) {
  for (let offset = 0x14; offset < 0x30; offset += 4)
    buffer.add(offset).writeU32(0);
  for (let offset = 0xb4; offset < 0x294; offset += 4)
    buffer.add(offset).writeU32(0);
  buffer.add(0xfd0).writeU32(0);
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
  renderRecord(
      buffer, parseHex(parameter(vector.parameter, "layer")),
      parseHex(parameter(vector.parameter, "record")));
  normalizePointers(buffer);
  return "name=" + vector.name + " result=00000000 buffer=" +
      encode(buffer) + " trace=" + trace;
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
      raise RuntimeError("scene record worker produced no snapshot")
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
      "suite": "scene-record-presentation",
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
        " scene record presentation snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
