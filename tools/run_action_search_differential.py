#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_search.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function event(text) { events += text + "/"; }

muteNativeAudioImports();

const globalReplacement = new NativeCallback(() => {
  event("global:" + hex8(current.global));
  return current.global & 0xff;
}, "int", [], "mscdecl");

const findReplacement = new NativeCallback(pointer => {
  const action = Math.floor((pointer.toUInt32() - 0x4a1b68) / 0x48);
  const result = current.findCalls++ === 0 ? current.firstUnit : current.secondUnit;
  event("find:" + hex8(action) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "thiscall");

function side(pointer) {
  if (pointer.toUInt32() === current.firstRecord) return "first";
  if (pointer.toUInt32() === current.secondRecord) return "second";
  return "other";
}

const configurationReplacement = new NativeCallback(pointer => {
  const which = side(pointer);
  const result = which === "first" ? current.firstConfiguration : current.secondConfiguration;
  event("config:" + which + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "thiscall");

const valueReplacement = new NativeCallback(pointer => {
  const which = side(pointer);
  const result = which === "first" ? current.firstValue : current.secondValue;
  event("value:" + which + ":" + hex8(result));
  return result >>> 0;
}, "uint", ["pointer"], "thiscall");

const positionReplacement = new NativeCallback(pointer => {
  event("position:" + side(pointer) + ":" + hex8(current.origin.readU8()) +
        ":" + hex8(current.origin.add(1).readU8()));
  return current.origin;
}, "pointer", ["pointer"], "thiscall");

const neighborReplacement = new NativeCallback((position, direction) => {
  direction &= 0xff;
  const candidate = current.neighbors[direction];
  event("neighbor:" + hex8(direction) + ":" + hex8(position.readU8()) + ":" +
        hex8(position.add(1).readU8()) + ":" + hex8(candidate.readU8()) + ":" +
        hex8(candidate.add(1).readU8()));
  return candidate;
}, "pointer", ["pointer", "uint"], "mscdecl");

const occupantReplacement = new NativeCallback(position => {
  const result = current.occupantCalls < 8
      ? current.occupant[current.occupantCalls] : 0xff;
  current.occupantCalls += 1;
  event("occupant:" + hex8(position.readU8()) + ":" +
        hex8(position.add(1).readU8()) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["pointer"], "mscdecl");

const reachableReplacement = new NativeCallback((source, target) => {
  source &= 0xff;
  target &= 0xff;
  const result = current.reachableCalls < 4
      ? current.reachable[current.reachableCalls] : 0;
  current.reachableCalls += 1;
  event("reachable:" + hex8(source) + ":" + hex8(target) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["uint", "uint"], "mscdecl");

const targetReplacement = new NativeCallback((selector, x, y) => {
  selector >>>= 0;
  x &= 0xff;
  y &= 0xff;
  const result = current.targetCalls < 8 ? current.target[current.targetCalls] : 0;
  current.targetCalls += 1;
  event("target:" + hex8(selector) + ":" + hex8(x) + ":" + hex8(y) + ":" + hex8(result));
  return result & 0xff;
}, "int", ["uint", "uint", "uint"], "mscdecl");

const replacements = [
  [0x40b922, globalReplacement],
  [0x477adc, findReplacement],
  [0x418c90, configurationReplacement],
  [0x472c90, valueReplacement],
  [0x403360, positionReplacement],
  [0x4359f5, neighborReplacement],
  [0x435884, occupantReplacement],
  [0x45b2a8, reachableReplacement],
  [0x45b371, targetReplacement]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const searchFunction = new NativeFunction(
    address(0x45afca), "uint", ["uint", "uint", "int"], "mscdecl");
keepAlive.push(searchFunction);

function snapshot(vector) {
  current = vector;
  events = "";
  current.findCalls = 0;
  current.occupantCalls = 0;
  current.reachableCalls = 0;
  current.targetCalls = 0;
  current.firstRecord = (0x4b2c50 + (vector.firstUnit & 0xff) * 0x24) >>> 0;
  current.secondRecord = (0x4b2c50 + (vector.secondUnit & 0xff) * 0x24) >>> 0;
  const originValues = vector.origin;
  current.origin = Memory.alloc(2);
  current.origin.writeU8(originValues[0] & 0xff);
  current.origin.add(1).writeU8(originValues[1] & 0xff);
  current.neighbors = vector.neighbor.map(pair => {
    const memory = Memory.alloc(2);
    memory.writeU8(pair[0] & 0xff);
    memory.add(1).writeU8(pair[1] & 0xff);
    return memory;
  });
  const result = searchFunction(
      vector.firstAction, vector.secondAction, vector.direct) >>> 0;
  return "name=" + vector.name + " result=" + hex8(result) + " events=" + events;
}

send({rows: vectors.map(snapshot), done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["case"],
          "expected": int(row["expected"], 16),
          "global": int(row["global"], 16),
          "firstAction": int(row["first_action"], 16),
          "secondAction": int(row["second_action"], 16),
          "direct": int(row["direct"], 16),
          "firstUnit": int(row["first_unit"], 16),
          "secondUnit": int(row["second_unit"], 16),
          "firstConfiguration": int(row["first_config"], 16),
          "secondConfiguration": int(row["second_config"], 16),
          "firstValue": int(row["first_value"], 16),
          "secondValue": int(row["second_value"], 16),
          "origin": [int(row["origin_x"], 16), int(row["origin_y"], 16)],
          "neighbor": [[int(row[f"n{i}x"], 16), int(row[f"n{i}y"], 16)]
                       for i in range(8)],
          "occupant": [int(row[f"o{i}"], 16) for i in range(8)],
          "reachable": [int(row[f"reach{i}"], 16) for i in range(4)],
          "target": [int(row[f"t{i}"], 16) for i in range(8)],
      })
  if not rows:
    raise ValueError("action-search vector file is empty")
  return rows


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module
  raise ValueError("Ekd5.exe is absent from the reference manifest")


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
      errors.append(message.get("stack") or message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if "error" in payload:
        errors.append(payload["error"])
      elif payload.get("done"):
        payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError("action-search worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--exe", type=Path, required=True)
  parser.add_argument("--working-directory", type=Path)
  parser.add_argument("--cxx-probe", type=Path, required=True)
  parser.add_argument("--vectors", type=Path, default=DEFAULT_VECTORS)
  parser.add_argument("--case")
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector["name"] == args.case]
    if not vectors:
      raise ValueError("differential case was not found: " + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()["sha256"]:
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows if line.startswith("name=" + args.case + " ")]
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print("mismatch at vector " + str(index))
        print("C++:    " + expected)
        print("native: " + actual)
        break
    if len(cxx_rows) != len(native_rows):
      print("row count mismatch: C++=" + str(len(cxx_rows)) + " native=" + str(len(native_rows)))
    return 1

  output_digest = hashlib.sha256(("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-search",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0045AFCA"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action-search snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
