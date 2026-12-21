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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "battle_phase_process.tsv"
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
function marker(value) { return u32(value).toString(16); }
function unitIndex(record) {
  return u32(u32(record) - u32(address(0x4b2c50))) / 0x24;
}
function actionIndexFor(action) {
  return u32(u32(action) - u32(address(0x4a1b68))) / 0x48;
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
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const updateTitle = new NativeCallback((object, selector) => {
  current.events += "update-title:" + hex32(object) + ":" + selector + ";";
}, "void", ["pointer", "int"], "thiscall");
const menu = new NativeCallback(value => {
  current.events += "menu:" + hex32(value) + ";";
}, "void", ["uint"], "mscdecl");
const clearState = new NativeCallback(() => {
  current.events += "clear;";
}, "void", ["pointer"], "thiscall");
const hide = new NativeCallback(() => {
  current.events += "hide;";
}, "void", [], "mscdecl");
const updateWindow = new NativeCallback(window => {
  current.events += "update-window:" + hex32(window) + ";";
  return 1;
}, "int", ["pointer"], "stdcall");
const sequence = new NativeCallback((object, value) => {
  current.events += "sequence:" + hex32(object) + ":" + hex32(value) + ";";
  return current.sequence_result | 0;
}, "uint", ["pointer", "uint"], "thiscall");
const pump = new NativeCallback(() => {
  current.events += "pump;";
}, "void", [], "mscdecl");
const recordState = new NativeCallback(record => {
  const index = unitIndex(record);
  const state = ((current.unit_mask >>> index) & 1) ? 2 : 0;
  current.events += "unit:" + index + ":" + state + ";";
  return state;
}, "uchar", ["pointer"], "thiscall");
const actionIndex = new NativeCallback(record => {
  const index = unitIndex(record);
  current.events += "action-index:" + index + ";";
  return index >>> 0;
}, "uint", ["pointer"], "thiscall");
const configuration = new NativeCallback(index => {
  const clear = (index & current.clear_mask) === 0;
  current.events += "configuration:" + index + ":" + (clear ? 1 : 0) + ";";
  return clear ? 1 : 0;
}, "uint", ["uint"], "mscdecl");
const actionByte = new NativeCallback(action => {
  current.events += "byte:" + actionIndexFor(action) + ";";
  return current.action_byte & 0xff;
}, "uchar", ["pointer"], "thiscall");
const sum = new NativeCallback((first, second, limit) => {
  const value = ((first & 0xff) + (second & 0xff));
  const bounded = limit & 0xff;
  const result = value < bounded ? value : bounded;
  current.events += "sum:" + marker(first & 0xff) + ":" +
      marker(second & 0xff) + ":" + marker(bounded) + ":" +
      marker(result) + ";";
  return result;
}, "uint", ["uint", "uint", "uint"], "mscdecl");
const store = new NativeCallback((action, value) => {
  current.events += "store:" + actionIndexFor(action) + ":" + marker(value) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const resetSession = new NativeCallback(() => {
  current.events += "reset-session;";
}, "void", [], "mscdecl");
const resetLayout = new NativeCallback(() => {
  current.events += "reset-layout;";
}, "void", [], "mscdecl");
const prompt = new NativeCallback(() => {
  current.events += "prompt;";
}, "void", [], "mscdecl");

keepAlive.push(
    updateTitle, menu, clearState, hide, updateWindow, sequence, pump,
    recordState, actionIndex, configuration, actionByte, sum, store,
    resetSession, resetLayout, prompt);
Interceptor.replace(address(0x476176), updateTitle);
Interceptor.replace(address(0x4759bc), menu);
Interceptor.replace(address(0x44a421), clearState);
Interceptor.replace(address(0x479bf1), hide);
address(0x4862a8).writePointer(updateWindow);
Interceptor.replace(address(0x4180c1), sequence);
Interceptor.replace(address(0x47eac4), pump);
Interceptor.replace(address(0x418c90), recordState);
Interceptor.replace(address(0x45f670), actionIndex);
Interceptor.replace(address(0x41a190), configuration);
Interceptor.replace(address(0x44f9c0), actionByte);
Interceptor.replace(address(0x47fab5), sum);
Interceptor.replace(address(0x443180), store);
Interceptor.replace(address(0x4764b8), resetSession);
Interceptor.replace(address(0x47b4f7), resetLayout);
Interceptor.replace(address(0x44ed5b), prompt);

const processBattlePhase = new NativeFunction(
    address(0x44ebfd), "void", ["pointer"], "thiscall");
keepAlive.push(processBattlePhase);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {events: ""});
  address(0x4b6a68).writeU32(vector.game_window >>> 0);
  const receiver = Memory.alloc(4);
  receiver.writeU32(0);
  receiver.add(1).writeU8(vector.receiver_state & 0xff);
  processBattlePhase(receiver);
  return "name=" + vector.name + " events=" + current.events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
  result = []
  fields = (
      "receiver_state", "sequence_result", "unit_mask", "clear_mask",
      "action_byte", "game_window",
  )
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
    if not finished.wait(45):
      raise RuntimeError("battle phase worker produced no snapshot")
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
        "suite": "battle-phase-process",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x0044EBFD"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} battle phase snapshots match")
  print(f"output sha256: {output_digest}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
