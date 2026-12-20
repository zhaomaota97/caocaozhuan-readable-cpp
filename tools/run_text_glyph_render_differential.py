#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "text_glyph_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040F279, 0x0040F548)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function bitmapHex(pointer, count) {
  let result = "";
  for (let index = 0; index < count; ++index)
    result += pointer.add(index).readU8().toString(16).padStart(2, "0");
  return result;
}
function appendEvent(value) {
  if (events.length !== 0) events += "|";
  events += value;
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

function fillSingle(character, output) {
  appendEvent("B1:" + hex32(character));
  for (let index = 0; index < 0x10; ++index)
    output.add(index).writeU8((character + index * 0x11 + 0x5a) & 0xff);
}

function fillDouble(character, output) {
  appendEvent("B2:" + hex32(character));
  for (let index = 0; index < 0x20; ++index)
    output.add(index).writeU8((character + index * 0x13 + 0xa5) & 0xff);
}

function makeGlyphRenderInvoker(target) {
  const code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08,
                0xff, 0x75, 0x18, 0xff, 0x75, 0x14,
                0xff, 0x75, 0x10, 0xff, 0x75, 0x0c,
                0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x14, 0x00];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(19).writeS32(target.sub(stub.add(23)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
const buildSingle = new NativeCallback((character, output) => {
  fillSingle(character, output);
}, "void", ["uint", "pointer"], "mscdecl");
const buildDouble = new NativeCallback((character, output) => {
  fillDouble(character, output);
}, "void", ["uint", "pointer"], "mscdecl");
const configure = new NativeCallback((state, color, tail) => {
  appendEvent("C:" + hex32(state) + ":" + hex32(color) + ":" + hex32(tail));
}, "void", ["uint", "uint", "uint"], "mscdecl");
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  const byteCount = (width / 8) * height;
  appendEvent("D:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
              ":" + hex32(height) + ":" + bitmapHex(bitmap, byteCount));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
keepAlive.push(buildSingle, buildDouble, configure, draw);
Interceptor.replace(address(0x47e79b), buildSingle);
Interceptor.replace(address(0x47e698), buildDouble);
Interceptor.replace(address(0x47d239), configure);
Interceptor.replace(address(0x47e382), draw);
Interceptor.flush();

const renderGlyph = new NativeFunction(
    makeGlyphRenderInvoker(address(0x40f548)), "uint",
    ["pointer", "uint", "uint", "uint", "uint"], "stdcall");
keepAlive.push(renderGlyph);

function snapshot(vector) {
  events = "";
  const object = Memory.alloc(0x4a);
  keepAlive.push(object);
  object.writeByteArray(new Uint8Array(0x4a));
  object.writeU8(vector.surfaceState & 0xff);
  object.add(1).writeU8(vector.color & 0xff);
  object.add(2).writeU8(vector.tailColor & 0xff);
  object.add(0x20).writeU32(vector.shadowIndex);
  object.add(0x34).writeU32(vector.shadowEnabled);
  const result = renderGlyph(
      object, vector.x, vector.y, vector.character,
      vector.renderMode) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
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
          "character": int(row["character"], 16),
          "x": int(row["x"], 16),
          "y": int(row["y"], 16),
          "renderMode": int(row["render_mode"], 16),
          "surfaceState": int(row["surface_state"], 16),
          "color": int(row["color"], 16),
          "tailColor": int(row["tail"], 16),
          "shadowEnabled": int(row["shadow_enabled"], 16),
          "shadowIndex": int(row["shadow_index"], 16),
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
      raise RuntimeError("text-glyph renderer produced no snapshot")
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
      "suite": "text-glyph-render",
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
        " text-glyph renderer snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
