#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "status_ui_toggle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const sourceAddress = address(0x4b3d08);
const storeAddress = address(0x4b5f80);
const fieldAddress = sourceAddress.add(0x520);
const storedAddress = storeAddress.add(0x04);

const readField = new NativeCallback(object => {
  current.events += "read:" + hex32(fieldAddress.readU32()) + ";";
  return fieldAddress.readU32() | 0;
}, "uint", ["pointer"], "thiscall");
const setBorder = new NativeCallback((enabled, unused) => {
  current.events += "border:" + hex32(enabled) + ":" + hex32(unused) + ";";
  if (current.border_mutation !== 0xffffffff) {
    fieldAddress.writeU32(current.border_mutation);
  }
}, "void", ["uint", "uint"], "mscdecl");
const setMenu = new NativeCallback(value => {
  current.events += "menu:" + hex32(value) + ";";
  if (current.menu_mutation !== 0xffffffff) {
    fieldAddress.writeU32(current.menu_mutation);
  }
}, "void", ["uint"], "mscdecl");
const storeValue = new NativeCallback((object, value) => {
  current.events += "store:" + hex32(u32(object)) + ":" +
      hex32(value) + ";";
  object.add(4).writeU32(value);
}, "void", ["pointer", "uint"], "thiscall");
keepAlive.push(readField, setBorder, setMenu, storeValue);

Interceptor.replace(address(0x44f920), readField);
Interceptor.replace(address(0x47bc88), setBorder);
Interceptor.replace(address(0x4759bc), setMenu);
Interceptor.replace(address(0x44f960), storeValue);
const toggleStatus = new NativeFunction(
    address(0x449de6), "void", ["uint"], "mscdecl");
keepAlive.push(toggleStatus);
Interceptor.flush();

const rows = new Array(vectors.length);
for (let index = 0; index < vectors.length; index += 1) {
  current = Object.assign({}, vectors[index], {events: ""});
  fieldAddress.writeU32(current.initial_value);
  storedAddress.writeU32(0);
  toggleStatus(current.enabled);
  rows[index] = "name=" + current.name + " events=" + current.events +
      "stored=" + hex32(storedAddress.readU32());
}

try {
  send({done: true, rows: rows});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  result = []
  fields = ("enabled", "initial_value", "border_mutation", "menu_mutation")
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      item = {"name": row["name"]}
      item.update({field: int(row[field], 16) for field in fields})
      result.append(item)
  if not result:
    raise ValueError("differential vector file is empty")
  return result


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get(
          "description", "native worker failed"))
      finished.set()
      return
    if message.get("type") != "send":
      return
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
    device.resume(pid)
    if not finished.wait(30):
      raise RuntimeError("status UI worker produced no snapshot")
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
  cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f"mismatch at row {index}: C++={expected!r} native={actual!r}")
        break
    if len(cxx_rows) != len(native_rows):
      print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "status-ui-toggle",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x00449DE6"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} status UI snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
