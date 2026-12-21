#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "scene_render_loop.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
BUFFER_SIZE = 0x1000

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const bufferSize = __BUFFER_SIZE__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hex2(value) {
  return (value >>> 0).toString(16).padStart(8, "0").slice(6);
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
let recording = false;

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

function parseList(text) {
  return text.length === 0 ? [] : text.split(",").map(parseHex);
}

function pointerOffset(pointer) {
  return hex32((pointer.toUInt32() - scene.toUInt32()) >>> 0);
}

function append(text) {
  if (recording) trace += text;
}

const sortRecords = new NativeCallback((_object, _edx) => {
  append("sort;");
}, "void", ["pointer", "pointer"], "fastcall");

const markCollisions = new NativeCallback((_object, _edx) => {
  append("collisions;");
}, "void", ["pointer", "pointer"], "fastcall");

const retainFrame = new NativeCallback(() => {
  append("retain;");
}, "void", [], "mscdecl");

const presentLayer = new NativeCallback((_object, layer, capture) => {
  append("present:layer=" + hex2(layer) + ":capture=" + hex2(capture) +
         ":result=" + hex32(current.present));
  append(";");
  return current.present;
}, "uint", ["pointer", "uint", "uint"], "thiscall");

const refreshCharacter = new NativeCallback((context, character, frame) => {
  append("refresh:context=" + pointerOffset(context) + ":character=" +
         hex2(character) + ":frame=" + pointerOffset(frame) + ";");
}, "void", ["pointer", "int", "pointer"], "thiscall");

const captureRecord = new NativeCallback((_object, index) => {
  append("capture:index=" + hex2(index) + ";");
}, "void", ["pointer", "uint"], "thiscall");

const renderRecord = new NativeCallback((_object, layer, record) => {
  append("render:layer=" + hex2(layer) + ":record=" + hex2(record) + ";");
}, "void", ["pointer", "uint", "uint"], "thiscall");

const cursorInteraction = new NativeCallback(() => {
  append("cursor=" + current.cursor + ";");
  return current.cursor;
}, "uint", [], "mscdecl");

const waitForTiming = new NativeCallback(() => {
  append("wait;");
}, "void", [], "mscdecl");

const recordAvailable = new NativeCallback((_object, layer) => {
  append("available:layer=" + hex2(layer) + ":result=" +
         current.available + ";");
  return current.available;
}, "uint", ["pointer", "uint"], "thiscall");

const updateSound = new NativeCallback(_object => {
  append("sound;");
}, "void", ["pointer"], "thiscall");

const releaseFrame = new NativeCallback(() => {
  append("release;");
}, "void", [], "mscdecl");

const setDeadline = new NativeCallback((object, amount) => {
  append("deadline:object=" + hex32(object.toUInt32()) + ":amount=" +
         hex32(amount) + ";");
}, "void", ["pointer", "uint"], "thiscall");

const destroyMembers = new NativeCallback((_object, _edx) => {
  append("destroy;");
}, "void", ["pointer", "pointer"], "fastcall");

const raiseException = new NativeCallback((object, typeInfo) => {
  append("raise=" + hex32(object) + ":" + hex32(typeInfo) + ";");
}, "void", ["uint", "uint"], "stdcall");

keepAlive.push(sortRecords, markCollisions, retainFrame, presentLayer,
               refreshCharacter, captureRecord, renderRecord, cursorInteraction,
               waitForTiming, recordAvailable, updateSound, releaseFrame,
               setDeadline, destroyMembers, raiseException);
Interceptor.replace(address(0x4017af), sortRecords);
Interceptor.replace(address(0x4018bd), markCollisions);
Interceptor.replace(address(0x41e5db), retainFrame);
Interceptor.replace(address(0x40208b), presentLayer);
Interceptor.replace(address(0x421f04), refreshCharacter);
Interceptor.replace(address(0x402221), captureRecord);
Interceptor.replace(address(0x40227f), renderRecord);
Interceptor.replace(address(0x42c56b), cursorInteraction);
Interceptor.replace(address(0x42c4e0), waitForTiming);
Interceptor.replace(address(0x4031e8), recordAvailable);
Interceptor.replace(address(0x40205e), updateSound);
Interceptor.replace(address(0x41e5f6), releaseFrame);
Interceptor.replace(address(0x403340), setDeadline);
Interceptor.replace(address(0x4016ab), destroyMembers);
Interceptor.replace(address(0x481030), raiseException);

const sendMessageAddress = address(0x4862f4).readPointer();
Interceptor.attach(sendMessageAddress, {
  onEnter(args) {
    if (!recording) return;
    append("message:window=" + hex32(args[0].toUInt32()) +
           ":msg=" + hex32(args[1].toUInt32()) +
           ":wparam=" + hex32(args[2].toUInt32()) +
           ":lparam=" + hex32(args[3].toUInt32()) + ";");
  }
});

const runLoop = new NativeFunction(
    address(0x401e5c), "void", ["pointer", "pointer", "uint"], "thiscall");
keepAlive.push(runLoop);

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

function buildScene(vector) {
  const buffer = Memory.alloc(bufferSize);
  buffer.writeByteArray(makeSeed(vector.seed));
  current = vector;
  scene = buffer;

  buffer.add(0).writeU8(vector.layers & 0xff);
  buffer.add(4).writeU32(vector.deadline);
  buffer.add(0x10).writeU8(0x5a);
  buffer.add(0x2a4).writeU8(vector.records & 0xff);
  buffer.add(0xfd0).writeU32(
      vector.target === 0 ? 0 : buffer.add(0xe00).toUInt32());

  for (let layer = 0; layer < vector.layers; layer += 1) {
    const descriptor = buffer.add(0x400 + layer * 0x20);
    buffer.add(0x14 + layer * 4).writeU32(descriptor.toUInt32());
    const flag = layer < vector.descriptorFlags.length
        ? vector.descriptorFlags[layer] : 0;
    descriptor.add(0x10).writeU8(flag & 0xff);
  }
  for (let record = 0; record < vector.records; record += 1) {
    const collision = record < vector.collisions.length
        ? vector.collisions[record] : 0;
    buffer.add(0xa5c + record * 4).writeU32(collision);
  }
  address(0x4b6a68).writeU32(0x12345678);
  return buffer;
}

function normalize(buffer) {
  for (let offset = 0x10; offset < 0x30; offset += 4)
    buffer.add(offset).writeU32(0);
  buffer.add(0xfd0).writeU32(0);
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
  recording = true;
  const context = vector.context === 0 ? ptr(0) : buffer.add(0xf00);
  runLoop(buffer, context, vector.cleanup);
  recording = false;
  normalize(buffer);
  return "name=" + vector.name + " buffer=" + encode(buffer) +
      " trace=" + trace;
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
          "seed": row["seed"],
          "target": int(row["target"], 16),
          "layers": int(row["layers"], 16),
          "records": int(row["records"], 16),
          "context": int(row["context"], 16),
          "cleanup": int(row["cleanup"], 16),
          "present": int(row["present"], 16),
          "cursor": int(row["cursor"], 16),
          "available": int(row["available"], 16),
          "deadline": int(row["deadline"], 16),
          "collisions": [int(value, 16) for value in
                         row["collisions"].split(",") if value],
          "descriptorFlags": [int(value, 16) for value in
                              row["descriptor_flags"].split(",") if value],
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
      raise RuntimeError("scene render loop worker produced no snapshot")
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
      "suite": "scene-render-loop",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorFileSha256": sha256(args.vectors.resolve()),
      "rowCount": len(cxx_rows),
      "outputSha256": output_digest,
  }
  text = json.dumps(report, indent=2) + "\n"
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(text, encoding="utf-8")
  print(text, end="")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
