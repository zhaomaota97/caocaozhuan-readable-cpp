#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dialog_record_fill.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0046677D, 0x004668E1, 0x00466B2D)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let reads = 0;
let classReads = 0;
let evaluations = 0;
let bands = 0;
let notifyCount = 0;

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
    const imports = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      imports.add(index * 4).writePointer(replacement);
    }
  }
}

function fnv1a(bytes) {
  let hash = 0x811c9dc5;
  for (const byte of bytes) {
    hash = Math.imul((hash ^ byte) >>> 0, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}

function fnv1aText(text) {
  const bytes = new Uint8Array(text.length);
  for (let index = 0; index < text.length; index += 1) {
    bytes[index] = text.charCodeAt(index) & 0xff;
  }
  return fnv1a(bytes);
}

function actionByte(index) {
  if (current.function === 0x0046677d) {
    return index % 7 === 3 ? 0xff : (index + 1) & 0x7f;
  }
  if (current.function === 0x004668e1) {
    return index % 9 === 4 ? 0xff : (index * 7 + 3) & 0x5f;
  }
  return index % 5 === 2 ? 0xff : (index * 2 + 1) & 0x7f;
}

muteNativeAudioImports();

const actionNameHook = new NativeCallback((_table, index) => {
  reads += 1;
  return actionByte(index);
}, "uint8", ["pointer", "uint8"], "thiscall");
const actionKindHook = new NativeCallback((_table, index) => {
  reads += 1;
  return (index * 3 + 7) & 0xff;
}, "uint8", ["pointer", "uint8"], "thiscall");
const actionExtraHook = new NativeCallback((_table, index) => {
  reads += 1;
  return (index * 5 + 11) & 0xff;
}, "uint8", ["pointer", "uint8"], "thiscall");
const actionIndexHook = new NativeCallback((_table, index) => {
  reads += 1;
  return actionByte(index);
}, "uint8", ["pointer", "uint8"], "thiscall");
const classIndexHook = new NativeCallback(() => {
  classReads += 1;
  return current.class_index;
}, "uint", ["pointer"], "thiscall");
const evaluateHook = new NativeCallback((_owner, action) => {
  evaluations += 1;
  return (action * 3 + current.band_bias) >>> 0;
}, "uint", ["pointer", "uint8"], "thiscall");
const bandHook = new NativeCallback((condition) => {
  bands += 1;
  const index = condition.sub(address(0x4a1140)).toUInt32() / 0x19;
  return (index * 7 + current.band_bias) & 0xff;
}, "uint8", ["pointer"], "thiscall");
const notifyHook = new NativeCallback(() => {
  const result = (current.notify_start + notifyCount) >>> 0;
  events += "notify:" + hex32(result) + ";";
  notifyCount += 1;
  return result;
}, "uint", ["pointer"], "thiscall");
const insertHook = new NativeCallback((_receiver, action, record) => {
  const stride = current.function === 0x004668e1 ? 12 : 8;
  const index = record.sub(current.records).toUInt32() / stride;
  events += "insert:" + hex32(index) + ":" + hex32(action) + ";";
  return 1;
}, "uint", ["pointer", "uint", "pointer"], "thiscall");

keepAlive.push(actionNameHook, actionKindHook, actionExtraHook,
               actionIndexHook, classIndexHook, evaluateHook, bandHook,
               notifyHook, insertHook);
Interceptor.replace(address(0x472bd0), actionNameHook);
Interceptor.replace(address(0x472bf0), actionKindHook);
Interceptor.replace(address(0x472c10), actionExtraHook);
Interceptor.replace(address(0x472c30), actionIndexHook);
Interceptor.replace(address(0x40d28f), classIndexHook);
Interceptor.replace(address(0x407907), evaluateHook);
Interceptor.replace(address(0x40c6ea), bandHook);
Interceptor.replace(address(0x41c3c0), notifyHook);
Interceptor.replace(address(0x463d83), insertHook);
Interceptor.flush();

const generalFill = new NativeFunction(
    address(0x46677d), "int",
    ["pointer", "pointer", "uint", "pointer", "int"], "thiscall");
const classFill = new NativeFunction(
    address(0x466b2d), "int",
    ["pointer", "pointer", "uint", "pointer", "int"], "thiscall");
const selectionFill = new NativeFunction(
    address(0x4668e1), "int",
    ["pointer", "pointer", "uint", "pointer", "int"], "thiscall");
const receiver = Memory.alloc(0x40);
const rows = [];

for (const vector of vectors) {
  current = vector;
  reads = 0;
  classReads = 0;
  evaluations = 0;
  bands = 0;
  notifyCount = 0;
  events = "";
  const storage = Memory.alloc(0x1000);
  storage.writeByteArray(new Uint8Array(0x1000).fill(0xcc));
  current.records = storage;
  const general = vector.function === 0x0046677d;
  const selection = vector.function === 0x004668e1;
  if (vector.fill_values === 0) {
    const count = vector.function === 0x00466b2d ? 16 : 200;
    const stride = selection ? 12 : 8;
    for (let index = 0; index < count; index += 1) {
      const record = storage.add(index * stride);
      record.writeU8(actionByte(index));
      record.add(1).writeU8(index & 0xff);
      record.add(2).writeU8((index + 0x20) & 0xff);
      record.add(3).writeU8((index + 0x40) & 0xff);
      record.add(4).writeU8(0xa0);
      record.add(5).writeU8(0xa1);
      record.add(6).writeU8(0xa2);
      record.add(7).writeU8(0xa3);
      if (stride === 12) {
        record.add(8).writeU8(0xa4);
        record.add(9).writeU8(0xa5);
        record.add(10).writeU8(0xa6);
        record.add(11).writeU8(0xa7);
      }
    }
  }
  const predicate = vector.predicate_present ? Memory.alloc(4) : ptr(0);
  const invoke = general ? generalFill : selection ? selectionFill : classFill;
  const result = invoke(receiver, storage, vector.filter, predicate,
                        vector.fill_values) >>> 0;
  const byteCount = general ? 0xa00 : selection ? 0x960 : 0x80;
  const hash = fnv1a(new Uint8Array(storage.readByteArray(byteCount)));
  rows.push("name=" + vector.name + " result=" + hex32(result) +
      " records=" + hex32(hash) + " reads=" + hex32(reads) +
      " class_reads=" + hex32(classReads) +
      " evaluations=" + hex32(evaluations) +
      " bands=" + hex32(bands) +
      " events=" + hex32(fnv1aText(events)));
}

send({rows: rows});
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
  lines = Path(path).read_text(encoding="utf-8").splitlines()[1:]
  for line in lines:
    name, function, fill, filt, predicate, class_index, notify_start, \
        band_bias, expected = line.split(" ", 8)
    vectors.append({
        "name": name,
        "function": int(function, 16),
        "fill_values": int(fill, 16),
        "filter": int(filt, 16),
        "predicate_present": int(predicate, 16),
        "class_index": int(class_index, 16),
        "notify_start": int(notify_start, 16),
        "band_bias": int(band_bias, 16),
        "expected": expected,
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
    if not finished.wait(60):
      raise RuntimeError("action dialog record worker produced no snapshot")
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
        print("mismatch at row " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) +
            " native=" + str(len(native_rows)))
    return 1

  for vector, row in zip(vectors, cxx_rows):
    expected = "name=" + vector["name"] + " " + vector["expected"]
    if row != expected:
      print("vector expectation mismatch: " + vector["name"])
      print("actual:   " + row)
      print("expected: " + expected)
      return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-dialog-record-fill",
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
  print("PASS: " + str(len(vectors)) + " action dialog record snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
