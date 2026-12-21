#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_window_text.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0047650F, 0x00476612)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return u32(value).toString(16).padStart(8, "0");
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ":" + hex32(value);
  trace += ";";
}
function textHex(pointer) {
  if (pointer.isNull()) return "";
  let result = "";
  for (let index = 0; ; index += 1) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) break;
    result += byte.toString(16).padStart(2, "0");
  }
  return result;
}

const editorMode = new NativeCallback(() => {
  const result = current.editorMode ? 1 : 0;
  log("mode", [result]);
  return result;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x40b922), editorMode);
keepAlive.push(editorMode);

const stringLength = new NativeCallback(text => {
  trace += "length:" + hex32(current.textLength) + ":" +
      textHex(ptr(text)) + ";";
  return current.textLength;
}, "uint", ["pointer"], "mscdecl");
Interceptor.replace(address(0x47fc5a), stringLength);
keepAlive.push(stringLength);

const selectSurface = new NativeCallback(surface => {
  log("surface", [surface]);
}, "void", ["int"], "mscdecl");
Interceptor.replace(address(0x47cae3), selectSurface);
keepAlive.push(selectSurface);

const retainFrame = new NativeCallback(() => {
  trace += "frame+;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x41e5db), retainFrame);
keepAlive.push(retainFrame);

const releaseFrame = new NativeCallback(() => {
  trace += "frame-;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x41e5f6), releaseFrame);
keepAlive.push(releaseFrame);

const surfaceMode = new NativeCallback(mode => {
  log("surface-mode", [mode]);
}, "void", ["uint"], "mscdecl");
Interceptor.replace(address(0x47d1ca), surfaceMode);
keepAlive.push(surfaceMode);

const lookupPalette = new NativeCallback((object, offset, firstIndex, count) => {
  log("lookup", [u32(object), offset, firstIndex, count]);
  return current.paletteAddress;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x47fa40), lookupPalette);
keepAlive.push(lookupPalette);

const expandPalette = new NativeCallback((first, count, source) => {
  log("palette", [first, count, u32(source)]);
}, "void", ["uint", "int", "pointer"], "mscdecl");
Interceptor.replace(address(0x47d38d), expandPalette);
keepAlive.push(expandPalette);

const rectangle = new NativeCallback((left, top, right, bottom, mode) => {
  log("rect", [left, top, right, bottom, mode]);
}, "void", ["int", "int", "int", "int", "int"], "mscdecl");
Interceptor.replace(address(0x47dbc3), rectangle);
keepAlive.push(rectangle);

const configure = new NativeCallback((state, color, tail) => {
  log("configure", [state, color, tail]);
}, "void", ["uint", "uint", "uint"], "mscdecl");
Interceptor.replace(address(0x47d1f1), configure);
keepAlive.push(configure);

const setState = new NativeCallback((_surface, value) => {
  log("state", [value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ed36), setState);
keepAlive.push(setState);

const moveText = new NativeCallback((_surface, x, y) => {
  log("move", [x, y]);
}, "void", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x40ebd7), moveText);
keepAlive.push(moveText);

const setColor = new NativeCallback((_surface, value) => {
  log("color", [value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ec84), setColor);
keepAlive.push(setColor);

const setTail = new NativeCallback((_surface, value) => {
  log("tail", [value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ecbc), setTail);
keepAlive.push(setTail);

const drawText = new NativeCallback((surface, text) => {
  trace += "draw:" + hex32(surface) + ":" + textHex(text) + ";";
}, "void", ["pointer", "pointer"], "mscdecl");
Interceptor.replace(address(0x40faa0), drawText);
keepAlive.push(drawText);

const refreshWindow = new NativeCallback((object, selector) => {
  log("refresh", [u32(object), selector]);
}, "void", ["pointer", "int"], "thiscall");
Interceptor.replace(address(0x475fc7), refreshWindow);
keepAlive.push(refreshWindow);

const actionText = new NativeFunction(
    address(0x47650f), "void", ["pointer"], "mscdecl");
const noticeText = new NativeFunction(
    address(0x476612), "void", ["pointer"], "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  address(0x486908).writeU32(vector.width);
  address(0x48690c).writeU32(vector.height);
  address(0x486918).writeU32(vector.width);
  const text = Memory.allocUtf8String(vector.text);
  if (vector.function === 0x47650f) actionText(text);
  else if (vector.function === 0x476612) noticeText(text);
  else throw new Error("unsupported function " + hex32(vector.function));
  return "name=" + vector.name + " trace=" + trace;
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
          "function": int(row["function"], 16),
          "editorMode": int(row["editor_mode"], 16),
          "width": int(row["width"], 16),
          "height": int(row["height"], 16),
          "textLength": int(row["text_length"], 16),
          "paletteAddress": int(row["palette_address"], 16),
          "text": row["text"],
      })
  if not vectors:
    raise ValueError("differential vector file is empty")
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
    elif message.get("type") == "send":
      payloads.append(message.get("payload", {}))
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
      raise RuntimeError("startup window text worker produced no snapshot")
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
      "suite": "startup-window-text",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " startup window text snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
