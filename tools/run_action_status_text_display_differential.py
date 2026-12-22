#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_status_text_display.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00459777

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const recordTable = moduleBase.add(0x4b2c50 - 0x400000);
const mapReceiver = moduleBase.add(0x4b4250 - 0x400000);
const coordinates = Memory.alloc(0x73 * 2);
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex8(value) { return (value & 0xff).toString(16).padStart(2, "0"); }
function event(text) { events += text + ";"; }
function recordIndex(record) {
  const difference = record.toUInt32() - recordTable.toUInt32();
  if (difference < 0 || difference % 0x24 !== 0) return 0xffffffff;
  const index = (difference / 0x24) >>> 0;
  return index < 0x73 ? index : 0xffffffff;
}
function recordFor(index) {
  if (current.record0.index === index) return current.record0;
  if (current.record1.index === index) return current.record1;
  return {identity: 0, state: 0, coordinate: 0, flags: 0};
}
function textHex(text) {
  let output = "";
  for (let index = 0; index < 32; index += 1) {
    const value = text.add(index).readU8();
    if (value === 0) break;
    output += hex8(value);
  }
  return output;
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

muteNativeAudioImports();

const identity = new NativeCallback(record => {
  const index = recordIndex(record);
  return index < 0x73 ? recordFor(index).identity >>> 0 : 0;
}, "uint", ["pointer"], "thiscall");
const state = new NativeCallback(record => {
  const index = recordIndex(record);
  const value = index < 0x73 ? recordFor(index).state & 0xff : 0;
  event("state=" + index + ":" + value);
  return value;
}, "uint", ["pointer"], "thiscall");
const coordinate = new NativeCallback(record => {
  const index = recordIndex(record);
  return coordinates.add((index < 0x73 ? index : 0) * 2);
}, "pointer", ["pointer"], "thiscall");
const origin = new NativeCallback((receiver, x, y) => {
  event("origin=" + (receiver.equals(mapReceiver) ? "fixed" : "other") +
        ":" + hex8(x) + ":" + hex8(y));
}, "void", ["pointer", "uint", "uint"], "thiscall");
const mask = new NativeCallback((record, requested) => {
  const index = recordIndex(record);
  const flags = index < 0x73 ? recordFor(index).flags & 0xff : 0;
  const value = (flags & requested) === requested ? 1 : 0;
  event("identity=" + hex32(index < 0x73 ? recordFor(index).identity : 0) +
        ":mask=" + index + ":" + requested + ":" + value);
  return value;
}, "uint", ["pointer", "uint"], "thiscall");
const clearBits = new NativeCallback((record, requested) => {
  event("clear=" + recordIndex(record) + ":" + requested);
}, "void", ["pointer", "uint"], "thiscall");
const setBits = new NativeCallback((record, requested) => {
  event("set=" + recordIndex(record) + ":" + requested);
}, "void", ["pointer", "uint"], "thiscall");
const refresh = new NativeCallback(record => {
  event("refresh=" + recordIndex(record));
}, "void", ["pointer"], "thiscall");
const wait = new NativeCallback(() => event("wait"), "void", [], "mscdecl");
const display = new NativeCallback((text, action, flags) => {
  event("display=" + hex32(action) + ":" + flags + ":" + textHex(text));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

keepAlive.push(identity, state, coordinate, origin, mask, clearBits, setBits,
               refresh, wait, display, coordinates);
Interceptor.replace(address(0x45f670), identity);
Interceptor.replace(address(0x418c90), state);
Interceptor.replace(address(0x403360), coordinate);
Interceptor.replace(address(0x45503f), origin);
Interceptor.replace(address(0x425af0), mask);
Interceptor.replace(address(0x406690), clearBits);
Interceptor.replace(address(0x442718), setBits);
Interceptor.replace(address(0x43fcc9), refresh);
Interceptor.replace(address(0x42c557), wait);
Interceptor.replace(address(0x42d5f1), display);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x459777), "void",
    ["pointer", "pointer", "int", "uint"], "thiscall");
const textBuffer = Memory.alloc(64);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  for (let index = 0; index < 0x73; index += 1) {
    coordinates.add(index * 2).writeU16(0);
  }
  for (const record of [vector.record0, vector.record1]) {
    if (record.index < 0x73) {
      coordinates.add(record.index * 2).writeU16(record.coordinate);
    }
  }
  for (let index = 0; index < vector.text.length; index += 1) {
    textBuffer.add(index).writeU8(vector.text[index]);
  }
  textBuffer.add(vector.text.length).writeU8(0);
  invoke(address(0x4b5df0), textBuffer, vector.first, vector.second);
  rows.push(events);
}

send({rows: rows});
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def parse_hex_bytes(value):
  return list(bytes.fromhex(value))


def parse_signed(value):
  result = int(value, 16)
  return result - 0x100000000 if result >= 0x80000000 else result


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    source = list(csv.DictReader(stream, delimiter="\t"))
  if not source:
    raise ValueError("action status text display vector file is empty")
  vectors = []
  for row in source:
    source_records = [{
        "index": int(row["first_index"], 16),
        "identity": int(row["first_identity"], 16),
        "state": int(row["first_state"], 16),
        "coordinate": int(row["first_coordinate"], 16),
        "flags": int(row["first_flags"], 16),
    }, {
        "index": int(row["second_index"], 16),
        "identity": int(row["second_identity"], 16),
        "state": int(row["second_state"], 16),
        "coordinate": int(row["second_coordinate"], 16),
        "flags": int(row["second_flags"], 16),
    }]
    vectors.append({
        "name": row["case"],
        "first": parse_signed(row["first"]),
        "second": int(row["second"], 16),
        "record0": source_records[0],
        "record1": source_records[1],
        "text": parse_hex_bytes(row["text"]),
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
      raise RuntimeError("action status text display worker produced no snapshot")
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
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else "<missing>"
      expected = native_rows[index] if index < len(native_rows) else "<missing>"
      if actual != expected:
        print("mismatch at row " + str(index) + ": " + vectors[index]["name"])
        print("C++:    " + actual)
        print("native: " + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-status-text-display",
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
  print("PASS: " + str(len(vectors)) + " action status text snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
