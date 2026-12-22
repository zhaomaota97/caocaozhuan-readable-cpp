#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_unit_group_assignment.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0045A46E

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let events = '';
let sourceConfigurationSeen = false;
let freeConfigurationSeen = false;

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
function unitIndex(record) {
  return ((record.toUInt32() - 0x4b2c50) >>> 0) / 0x24;
}
function reuseSource() {
  return current.found !== 0 && current.sourceGroup !== 0 &&
      (current.group & 0xff) === 0;
}

muteNativeAudioImports();

const roster = new NativeCallback(identity => {
  const result = (0x4a1b68 + identity * 0x48) >>> 0;
  event('roster=' + hex32(identity) + ':' + hex32(result));
  return ptr(result);
}, 'pointer', ['uint'], 'mscdecl');
const findUnit = new NativeCallback(identity => {
  const result = current.found
      ? (0x4b2c50 + current.sourceIndex * 0x24) >>> 0 : 0xffffffff;
  event('find=' + hex32(identity) + ':' + hex32(result));
  return ptr(result);
}, 'pointer', ['uint'], 'mscdecl');
const readRosterGroup = new NativeCallback(record => {
  const value = current.rosterGroup & 0xff;
  event('roster-group=' + hex32(record) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const writeRosterGroup = new NativeCallback((record, value) => {
  event('write-roster=' + hex32(record) + ':' + hex32(value & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const configuration = new NativeCallback(record => {
  const index = unitIndex(record);
  let value = 2;
  if (index === current.freeIndex) {
    if (reuseSource()) {
      value = sourceConfigurationSeen
          ? current.freeConfiguration : current.sourceConfiguration;
    } else if (!freeConfigurationSeen) {
      freeConfigurationSeen = true;
      value = 0;
    } else {
      value = current.freeConfiguration;
    }
  } else if (index === current.sourceIndex && !sourceConfigurationSeen) {
    sourceConfigurationSeen = true;
    value = current.sourceConfiguration;
  }
  value &= 0xff;
  event('config=' + hex32(record) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const identityGroup = new NativeCallback(record => {
  const index = unitIndex(record);
  const value = index === current.freeIndex
      ? current.freeGroup : current.sourceGroup;
  event('group=' + hex32(record) + ':' + hex32(value & 0xff));
  return value & 0xff;
}, 'uint', ['pointer'], 'mscdecl');
const resetUnit = new NativeCallback((record, first, second) => {
  event('reset=' + hex32(record) + ':' + hex32(first) + ':' + hex32(second));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const refreshSourceForm = new NativeCallback(record => {
  event('refresh-form=' + hex32(record));
  return 0x11111111;
}, 'uint', ['pointer'], 'mscdecl');
const copyUnitRecord = new NativeCallback((destination, source) => {
  event('copy=' + hex32(destination) + ':' + hex32(source));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const readUnitByte = new NativeCallback(record => {
  const value = current.unitByte & 0xff;
  event('read-byte=' + hex32(record) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const initializeUnitRecord = new NativeCallback((record, value) => {
  event('initialize=' + hex32(record) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const storeUnitByte = new NativeCallback((record, value) => {
  event('store-byte=' + hex32(record) + ':' + hex32(value & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const availableState = new NativeCallback(_record => {
  event('available=' + hex32(current.availableState));
  return current.availableState;
}, 'uint', ['pointer'], 'mscdecl');
const chooseUnitMode = new NativeCallback((record, mode) => {
  event('mode=' + hex32(record) + ':' + hex32(mode & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const refreshUnitImage = new NativeCallback(record => {
  event('refresh-image=' + hex32(record));
  return 0x22222222;
}, 'uint', ['pointer'], 'mscdecl');
const refreshUnitMap = new NativeCallback(record => {
  event('refresh-map=' + hex32(record));
  return 0x33333333;
}, 'uint', ['pointer'], 'mscdecl');
const storeUnitStatus = new NativeCallback((record, value) => {
  event('status=' + hex32(record) + ':' + hex32(value & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const initializeMap = new NativeCallback(_record => {
  event('map');
  return 0x44444444;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(roster, findUnit, readRosterGroup, writeRosterGroup,
               configuration, identityGroup, resetUnit, refreshSourceForm,
               copyUnitRecord, readUnitByte, initializeUnitRecord,
               storeUnitByte, availableState, chooseUnitMode,
               refreshUnitImage, refreshUnitMap, storeUnitStatus,
               initializeMap);

const replacements = [
  [0x456079, makeReplacement(findUnit, 1, false, false)],
  [0x418d80, makeReplacement(readRosterGroup, 0, true, false)],
  [0x40dfb0, makeReplacement(writeRosterGroup, 1, true, true)],
  [0x418c90, makeReplacement(configuration, 0, true, false)],
  [0x406710, makeReplacement(identityGroup, 0, true, false)],
  [0x441744, makeReplacement(resetUnit, 2, true, true)],
  [0x442ae4, makeReplacement(refreshSourceForm, 0, true, false)],
  [0x45b700, makeReplacement(copyUnitRecord, 1, true, true)],
  [0x41c2b0, makeReplacement(readUnitByte, 0, true, false)],
  [0x442613, makeReplacement(initializeUnitRecord, 1, true, true)],
  [0x443120, makeReplacement(storeUnitByte, 1, true, true)],
  [0x43f935, makeReplacement(availableState, 0, true, false)],
  [0x43fbd0, makeReplacement(chooseUnitMode, 1, true, true)],
  [0x43fe2c, makeReplacement(refreshUnitImage, 0, true, false)],
  [0x442abb, makeReplacement(refreshUnitMap, 0, true, false)],
  [0x442669, makeReplacement(storeUnitStatus, 1, true, true)],
  [0x44a88a, makeReplacement(initializeMap, 0, true, false)]
];
for (const [rva, replacement] of replacements) {
  keepAlive.push(replacement);
  Interceptor.replace(address(rva), replacement);
}

const assignGroup = new NativeFunction(
    address(0x45a46e), 'uint', ['pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(assignGroup);

function snapshot(vector) {
  current = vector;
  events = '';
  sourceConfigurationSeen = false;
  freeConfigurationSeen = false;
  const result = assignGroup(ptr(0x12345678), vector.identity, vector.group);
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
      "identity", "group", "roster_group", "found", "source_index",
      "source_configuration", "source_group", "free_index", "free_group",
      "free_configuration", "available_state", "unit_byte",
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
    raise ValueError("action unit group assignment vector file is empty")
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
      raise RuntimeError("action unit group assignment worker produced no snapshot")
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
      mismatch = next(
          (offset for offset, (left, right) in
           enumerate(zip(actual, expected)) if left != right),
          min(len(actual), len(expected)))
      start = max(0, mismatch - 180)
      print(f"mismatch at row {index}: {name}, character {mismatch}")
      print("C++:    " + actual[start:mismatch + 360])
      print("native: " + expected[start:mismatch + 360])
      break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "action-unit-group-assignment",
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
  print(f"PASS: {len(vectors)} action unit group assignment snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
