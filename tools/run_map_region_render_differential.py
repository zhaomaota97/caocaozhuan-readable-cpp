#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "map_region_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0045218F

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function containerFor(object) {
  const value = u32(object);
  if (value === u32(address(0x4ae4a8))) return "M";
  if (value === u32(address(0x4aeb38))) return "L";
  if (value === u32(address(0x4af4a8))) return "K";
  if (value === u32(address(0x4aeb50))) return "T";
  return "?";
}
function filledByte(container, offset, index) {
  if (container === "L" && index >= 0xc80 && index < 0x12c0) {
    return current.unit_index & 0xff;
  }
  if (container === "L" && index >= 0x12c0 && index < 0x1f40) {
    return current.marker_layer_value & 0xff;
  }
  if (container === "L" && index >= 0x1f40 && index < 0x2340) {
    return current.overlay_layer_value & 0xff;
  }
  if (container === "K") return current.fixed_marker_value & 0xff;
  const code = container.charCodeAt(0);
  return (current.seed + code * 0x1d + offset * 3 + index * 0x11) & 0xff;
}
function makeBuffer(container, offset) {
  const buffer = Memory.alloc(0x10000);
  const bytes = new Uint8Array(0x10000);
  for (let index = 0; index < bytes.length; index += 1) {
    bytes[index] = filledByte(container, offset, index);
  }
  buffer.writeByteArray(bytes);
  current.buffers.push(buffer);
  return buffer;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(() => 0, "int", ["pointer", "uint"], "stdcall");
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2).readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const lookup = new NativeCallback((object, offset, first, count) => {
  const container = containerFor(object);
  current.trace += "lookup=" + container + ":" + hex32(offset) + ";";
  return makeBuffer(container, u32(offset));
}, "pointer", ["pointer", "uint", "uint", "uint"], "thiscall");
const mapWidth = new NativeCallback(() => current.map_width & 0xff,
                                    "uchar", [], "mscdecl");
const retain = new NativeCallback(() => { current.trace += "retain;"; },
                                  "void", [], "mscdecl");
const pump = new NativeCallback(() => { current.trace += "pump;"; },
                                "void", [], "mscdecl");
const release = new NativeCallback(() => { current.trace += "release;"; },
                                   "void", [], "mscdecl");
const occupied = new NativeCallback((object, x, y) => {
  const call = current.occupancy_call++;
  const result = (current.occupied_mask >>> call) & 1;
  current.trace += "occupy=" + hex32(x) + ":" + hex32(y) + ":" + hex32(result) + ";";
  return result;
}, "uint", ["pointer", "int", "int"], "thiscall");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap, state) => {
  current.trace += "bitmap=" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) +
      ":" + hex32(height) + ":" + hex32(state) + ":" + hex32(bitmap.readU32()) + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const marker = new NativeCallback((object, x, y, value) => {
  current.trace += "marker=" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(value & 0xff) + ";";
}, "void", ["pointer", "int", "int", "uchar"], "thiscall");
const selection = new NativeCallback((object, x, y) => {
  current.trace += "selection=" + hex32(x) + ":" + hex32(y) + ";";
  return current.selection_result | 0;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
const overlay = new NativeCallback((x, y, value) => {
  current.trace += "overlay=" + hex32(x) + ":" + hex32(y) + ":" +
      hex32(value & 0xff) + ";";
}, "void", ["int", "int", "uchar"], "mscdecl");
const unit = new NativeCallback((x, y, index) => {
  current.trace += "unit=" + hex32(x) + ":" + hex32(y) + ":" + hex32(index) + ";";
}, "void", ["int", "int", "uint"], "mscdecl");

keepAlive.push(lookup, mapWidth, retain, pump, release, occupied,
               drawBitmap, marker, selection, overlay, unit);
Interceptor.replace(address(0x47fa40), lookup);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x47eac4), pump);
Interceptor.replace(address(0x453b6d), occupied);
Interceptor.replace(address(0x451913), drawBitmap);
Interceptor.replace(address(0x451dbd), marker);
Interceptor.replace(address(0x451ecd), selection);
Interceptor.replace(address(0x452744), overlay);
Interceptor.replace(address(0x43eb1f), unit);
Interceptor.replace(address(0x41e5f6), release);

const renderRegion = new NativeFunction(
    address(0x45218f), "void", ["pointer", "uchar", "uchar", "uchar", "uchar"],
    "thiscall");
keepAlive.push(renderRegion);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {trace: "", occupancy_call: 0, buffers: []});
  const object = Memory.alloc(0x1b90);
  object.writeByteArray(new Uint8Array(0x1b90));
  object.add(0x04).writeU32(u32(vector.camera_x));
  object.add(0x08).writeU32(u32(vector.camera_y));
  object.add(0x3c).writeU32(0x100);
  object.add(0x40).writeU32(0x200);
  object.add(0x64).writeU32(u32(vector.object_64));
  object.add(0x68).writeU32(u32(vector.object_68));
  object.add(0x54).writeU8(vector.selection_x & 0xff);
  object.add(0x55).writeU8(vector.selection_y & 0xff);
  object.add(0x61).writeU8(vector.selection_mode & 0xff);
  object.add(0x6c).writeU8(vector.marker_6c & 0xff);
  object.add(0x6d).writeU8(vector.layer_6d & 0xff);
  object.add(0x1b85).writeU8(vector.visible_1b85 & 0xff);
  address(0x4b422c).writeU8(vector.map_width & 0xff);
  renderRegion(object, vector.region_x & 0xff, vector.region_y & 0xff,
               vector.region_width & 0xff, vector.region_height & 0xff);
  return "name=" + vector.name + " trace=" + current.trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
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
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      value = {"name": row["case"]}
      for field in ("camera_x", "camera_y", "object_64", "object_68",
                    "occupied_mask", "selection_result"):
        value[field] = int(row[field], 16)
      for field in ("region_x", "region_y", "region_width", "region_height",
                    "map_width", "visible_1b85", "selection_mode",
                    "selection_x", "selection_y", "marker_6c", "layer_6d",
                    "fixed_marker_value", "marker_layer_value",
                    "overlay_layer_value", "unit_index", "seed"):
        value[field] = int(row[field], 16)
      result.append(value)
  if not result:
    raise ValueError("differential vector file is empty")
  return result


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
      if "error" in payload:
        errors.append(payload["error"])
        finished.set()
      elif payload.get("done"):
        payloads.append(payload)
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
    if not finished.wait(90):
      raise RuntimeError("map-region worker produced no snapshot")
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
        print("mismatch at row " + str(index) + ": " + vectors[index]["name"])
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
      "suite": "map-region-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " map-region snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
