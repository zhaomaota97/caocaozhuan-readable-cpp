#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_unit_selection_commit.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x00459D8B

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function makeReplacement(callback, externalArguments, passEcx, calleeCleans) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  if (passEcx) code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + (passEcx ? 1 : 0)) * 4, 0xc9);
  if (calleeCleans && externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (calleeCleans && externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const findUnit = new NativeCallback(identity => {
  const result = current.found ? 0x51001000 : 0xffffffff;
  event('find=' + hex32(identity) + ':' + hex32(result));
  return ptr(result);
}, 'pointer', ['uint'], 'mscdecl');
const recordClear = new NativeCallback(identity => {
  event('record-clear=' + hex32(identity));
  return current.recordClear ? 1 : 0;
}, 'int', ['uint'], 'mscdecl');
const clearBits = new NativeCallback((record, bits) => {
  event('clear=' + hex32(record) + ':' + hex32(bits));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const storeMode = new NativeCallback((record, value) => {
  event('store=' + hex32(record) + ':' + hex32(value & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const copyConfiguration = new NativeCallback((receiver, first, second) => {
  event('copy=' + hex32(receiver) + ':' + hex32(first) + ':' + hex32(second));
  return 0x11111111;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');
const configurePosition = new NativeCallback((receiver, identity, x, y) => {
  event('position=' + hex32(receiver) + ':' + hex32(identity) + ':' +
        hex32(x & 0xff) + ':' + hex32(y & 0xff));
  return 0x22222222;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(findUnit, recordClear, clearBits, storeMode,
               copyConfiguration, configurePosition);

const replacements = [
  [0x456079, makeReplacement(findUnit, 1, false, false)],
  [0x41a190, makeReplacement(recordClear, 1, false, false)],
  [0x406690, makeReplacement(clearBits, 1, true, true)],
  [0x442669, makeReplacement(storeMode, 1, true, true)],
  [0x45a751, makeReplacement(copyConfiguration, 2, true, true)],
  [0x45a6bf, makeReplacement(configurePosition, 3, true, true)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const commit = new NativeFunction(
    address(0x459d8b), 'uint',
    ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(commit);

function snapshot(vector) {
  current = vector;
  events = '';
  address(0x48e380 + (vector.selector & 0xff) * 4)
      .writeU32(vector.modeValue >>> 0);
  const result = commit(ptr(0x12345678), vector.identity, vector.selector,
                        vector.configurationIdentity, vector.x, vector.y);
  event('result=' + hex32(result));
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  fields = (
      "identity", "selector", "configuration_identity", "x", "y",
      "found", "record_clear", "mode_value",
  )
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vector = {"name": row["name"]}
      for field in fields:
        pascal = "".join(
            word if index == 0 else word.capitalize()
            for index, word in enumerate(field.split("_")))
        vector[pascal] = int(row[field], 16)
      result.append(vector)
  if not result:
    raise ValueError("action unit selection commit vector file is empty")
  return result


def run_native(vectors, executable, working_directory):
  import frida
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get(
          "description", "native worker failed"))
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
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("action unit selection commit worker produced no snapshot")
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
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")
  vectors = load_vectors(vectors_path)
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(max(len(cxx_rows), len(native_rows))):
      actual = cxx_rows[index] if index < len(cxx_rows) else "<missing>"
      expected = native_rows[index] if index < len(native_rows) else "<missing>"
      if actual == expected:
        continue
      name = vectors[index]["name"] if index < len(vectors) else "<missing>"
      print(f"mismatch at row {index}: {name}")
      print("C++:    " + actual)
      print("native: " + expected)
      break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-unit-selection-commit",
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
  print(f"PASS: {len(vectors)} action unit selection commit snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
