#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "text_character_parser.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040EDC0,)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let currentVector = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, "0");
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

function patchCall(callAddress, replacement) {
  Memory.patchCode(address(callAddress), 5, code => {
    code.writeByteArray([0xe8, 0, 0, 0, 0]);
    code.add(1).writeS32(
        replacement.sub(address(callAddress + 5)).toInt32());
  });
}

function makeRenderStub(capture) {
  const code = [];
  const relocations = [];
  code.push(0x89, 0x0d, 0, 0, 0, 0);
  relocations.push({offset: 2, pointer: capture});
  for (let index = 0; index < 4; ++index) {
    code.push(0x8b, 0x44, 0x24, 4 + index * 4, 0xa3, 0, 0, 0, 0);
    relocations.push({offset: code.length - 4,
                      pointer: capture.add(4 + index * 4)});
  }
  code.push(0xa1, 0, 0, 0, 0, 0xc2, 0x10, 0x00);
  relocations.push({offset: code.length - 6, pointer: capture.add(20)});
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  for (const relocation of relocations)
    stub.add(relocation.offset).writePointer(relocation.pointer);
  keepAlive.push(stub);
  return stub;
}

function makeNoticeStub(capture) {
  const code = [0x8b, 0x44, 0x24, 0x04, 0xa3, 0, 0, 0, 0,
                0xc2, 0x04, 0x00];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(capture);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
let glyphEvent = "none";
let noticeEvent = "none";
const renderReplacement = new NativeCallback((receiver, x, y, character, mode) => {
  glyphEvent = "x=" + hex32(x) + ":y=" + hex32(y) +
      ":char=" + hex32(character) + ":mode=" + hex32(mode) +
      ":object=" + (receiver.isNull() ? "null" : "match");
  return currentVector.renderResult;
}, "uint", ["pointer", "uint", "uint", "uint", "uint"], "thiscall");
const noticeReplacement = new NativeCallback(value => {
  noticeEvent = hex32(value);
}, "void", ["uint"], "mscdecl");
keepAlive.push(renderReplacement, noticeReplacement);
Interceptor.replace(address(0x40f548), renderReplacement);
Interceptor.replace(address(0x42c540), noticeReplacement);
Interceptor.flush();

function makeThiscallInvoker(target) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xff, 0x75, 0x10, 0xff, 0x75, 0x0c,
                0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x0c, 0x00];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(13).writeS32(target.sub(stub.add(17)).toInt32());
  keepAlive.push(stub);
  return stub;
}

const parseCharacter = new NativeFunction(
    makeThiscallInvoker(address(0x40edc0)), "uint",
    ["pointer", "uint", "uint"], "stdcall");
keepAlive.push(parseCharacter);

function resetGlobals(surfaceMode) {
  address(0x4bd044).writeU32(0);
  address(0x4b88b8).writeU32(surfaceMode);
  address(0x4b75c0).writeU32(0);
  address(0x4b80e8).writeU32(0);
  address(0x4b8408).writeU32(0);
}

function makeObject(vector) {
  const object = Memory.alloc(0x4a);
  keepAlive.push(object);
  object.writeByteArray(new Uint8Array(0x4a).fill(0xa5));
  object.writeU8(vector.flags);
  object.add(1).writeU8(vector.color);
  object.add(2).writeU8(vector.tailColor);
  object.add(4).writeU32(vector.cursorX);
  object.add(8).writeU32(vector.cursorY);
  object.add(0x0c).writeU32(vector.left);
  object.add(0x10).writeU32(vector.right);
  object.add(0x14).writeU32(vector.top);
  object.add(0x18).writeU32(vector.bottom);
  object.add(0x1c).writeU32(vector.lineStart);
  object.add(0x20).writeU32(vector.shadowIndex);
  object.add(0x24).writeU8(vector.lineHeight);
  object.add(0x25).writeU8(vector.pending);
  object.add(0x34).writeU32(vector.shadowEnabled);
  object.add(0x38).writeU32(vector.renderMode);
  object.add(0x3c).writeU32(vector.state);
  return object;
}

function objectHex(object) {
  let result = "";
  for (let index = 0; index < 0x4a; ++index)
    result += object.add(index).readU8().toString(16).padStart(2, "0");
  return result;
}

function snapshot(vector) {
  currentVector = vector;
  glyphEvent = "none";
  noticeEvent = "none";
  resetGlobals(vector.surfaceMode);
  const object = makeObject(vector);
  const result = parseCharacter(
      object, vector.character, vector.renderMode) >>> 0;

  return "name=" + vector.name + " result=" + hex32(result) +
      " state=" + hex32(object.add(0x3c).readU32()) +
      " x=" + hex32(object.add(4).readU32()) +
      " y=" + hex32(object.add(8).readU32()) +
      " line=" + hex32(object.add(0x1c).readU32()) +
      " pending=" + hex8(object.add(0x25).readU8()) +
      " surface=" + hex8(object.readU8()) + ":" +
      hex8(object.add(1).readU8()) + ":" + hex8(object.add(2).readU8()) +
      " shadow=" + hex32(object.add(0x20).readU32()) + ":" +
      hex32(object.add(0x34).readU32()) +
      " glyph=" + glyphEvent + " notice=" + noticeEvent +
      " renderer=" + hex32(address(0x4b75c0).readU32()) + ":" +
      hex32(address(0x4b80e8).readU32()) + ":" +
      hex32(address(0x4b8408).readU32()) +
      " object=" + objectHex(object);
}

send({rows: vectors.map(vector => {
  try {
    return snapshot(vector);
  } catch (error) {
    throw new Error(vector.name + ": " + (error.stack || String(error)));
  }
}), done: true});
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
          "state": int(row["state"], 16),
          "flags": int(row["flags"], 16),
          "color": int(row["color"], 16),
          "tailColor": int(row["tail"], 16),
          "renderMode": int(row["render_mode"], 16),
          "character": int(row["character"], 16),
          "cursorX": int(row["cursor_x"], 16),
          "cursorY": int(row["cursor_y"], 16),
          "left": int(row["left"], 16),
          "right": int(row["right"], 16),
          "top": int(row["top"], 16),
          "bottom": int(row["bottom"], 16),
          "lineStart": int(row["line_start"], 16),
          "shadowIndex": int(row["shadow_index"], 16),
          "lineHeight": int(row["line_height"], 16),
          "pending": int(row["pending"], 16),
          "shadowEnabled": int(row["shadow_enabled"], 16),
          "surfaceMode": int(row["surface_mode"], 16),
          "renderResult": int(row["render_result"], 16),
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
      raise RuntimeError("text-character parser worker produced no snapshot")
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
      "suite": "text-character-parser",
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
        " text-character parser snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
