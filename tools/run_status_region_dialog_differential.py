#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_region_dialog.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00449CEC

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let trace = "";
let current = null;

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function textHex(pointer) {
  if (pointer.isNull()) return "null";
  let result = "";
  for (let index = 0; index < 0x400; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, "0");
  }
  return result;
}
function titleFor(vector) {
  if (vector.title_mode === 0) return "status-title";
  if (vector.title_mode === 1) return "";
  if (vector.title_mode === 2) return "A".repeat(0xF9);
  return "A".repeat(0xFA);
}

const editorMode = new NativeCallback(() => current.editor_mode,
                                      "uint8", [], "mscdecl");
const setStatusUi = new NativeCallback((enabled) => {
  trace += enabled === 0 ? "hide;" : "show;";
}, "void", ["uint"], "mscdecl");
const showDialog = new NativeCallback((title, caption, field) => {
  trace += "dialog=" + textHex(title) + ":" + hex32(caption) + ":" +
      hex32(field) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const releaseFrame = new NativeCallback(() => {
  const addressValue = address(0x00497A70);
  if (addressValue.readU8() !== 0) addressValue.writeU8(addressValue.readU8() - 1);
  trace += "release;";
}, "void", [], "mscdecl");
const centerMap = new NativeCallback((object, force) => {
  trace += "center=" + hex32(force) + ";";
}, "void", ["pointer", "uint"], "thiscall");

keepAlive.push(editorMode, setStatusUi, showDialog,
               releaseFrame, centerMap);
keepAlive.push(Interceptor.replace(address(0x0040B922), editorMode));
keepAlive.push(Interceptor.replace(address(0x00449DE6), setStatusUi));
let currentTitle = null;
keepAlive.push(Interceptor.attach(address(0x0041C370), {
  onEnter() {
    trace += "title;";
    currentTitle = Memory.allocUtf8String(titleFor(current));
  },
  onLeave(retval) {
    retval.replace(currentTitle);
  }
}));
keepAlive.push(Interceptor.replace(address(0x00474B59), showDialog));
keepAlive.push(Interceptor.replace(address(0x0041E5F6), releaseFrame));
keepAlive.push(Interceptor.replace(address(0x0045A0CE), centerMap));

const showRegionDialog = new NativeFunction(address(0x00449CEC), "void", [],
                                            "mscdecl");

function snapshot(vector) {
  current = vector;
  trace = "";
  address(0x004B3D08).writeU8(vector.state_byte);
  address(0x00497A70).writeU8(vector.lock_count);
  showRegionDialog();
  return "name=" + vector.name + " trace=" + trace + " frames=" +
      hex32(address(0x00497A70).readU8());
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
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["case"],
          "editor_mode": int(row["editor_mode"], 16),
          "state_byte": int(row["state_byte"], 16),
          "title_mode": int(row["title_mode"], 16),
          "lock_count": int(row["lock_count"], 16),
      })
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
      raise RuntimeError("status-region worker produced no snapshot")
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
      "suite": "status-region-dialog",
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
  print("PASS: " + str(len(vectors)) + " status-region snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
