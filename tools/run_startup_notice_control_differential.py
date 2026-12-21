#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "startup_notice_control.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040BB48, 0x0040BB78, 0x0040BBA8, 0x0044C601)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let eventParts = [];
let pollIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function checksum(pointer, size) {
  const bytes = new Uint8Array(pointer.readByteArray(size));
  let hash = 0x811c9dc5;
  for (const byte of bytes) {
    hash ^= byte;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash >>> 0;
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const copyString = new NativeCallback((destination, source) => {
  const label = u32(destination) === 0x4a1128
      ? "004a1128" : "004b0758";
  const text = source.isNull() ? "<null>" : source.readUtf8String();
  if (!source.isNull()) destination.writeUtf8String(text);
  eventParts.push("copy=" + label + ":source=" + text +
      ":checksum=" + hex32(checksum(destination, 0x16)) + ";");
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const copyStringReplacement = makeCdeclReplacement(copyString, 2);
Interceptor.replace(address(0x47fc7d), copyStringReplacement);
keepAlive.push(copyString, copyStringReplacement);

const actionText = new NativeCallback(argument => {
  eventParts.push("notice=0047650f:text=" +
      ptr(argument).readUtf8String() + ";");
}, "void", ["pointer"], "mscdecl");
const actionTextReplacement = makeCdeclReplacement(actionText, 1);
Interceptor.replace(address(0x47650f), actionTextReplacement);
keepAlive.push(actionText, actionTextReplacement);

const noticeText = new NativeCallback(argument => {
  eventParts.push("notice=00476612:text=" +
      ptr(argument).readUtf8String() + ";");
}, "void", ["pointer"], "mscdecl");
const noticeTextReplacement = makeCdeclReplacement(noticeText, 1);
Interceptor.replace(address(0x476612), noticeTextReplacement);
keepAlive.push(noticeText, noticeTextReplacement);

const titleDispatch = new NativeCallback(mode => {
  eventParts.push("dispatch=0042f699:mode=" + hex32(u32(mode)) + ";");
  return current.calleeResult;
}, "uint", ["uint"], "mscdecl");
const titleDispatchReplacement = makeCdeclReplacement(titleDispatch, 1);
Interceptor.replace(address(0x42f699), titleDispatchReplacement);
keepAlive.push(titleDispatch, titleDispatchReplacement);

const transitionEvent = new NativeCallback((object, argument) => {
  let status = current.transitionAfter;
  if (current.operation === 0x44c601) {
    status = pollIndex < current.pollSequence.length
        ? current.pollSequence[pollIndex++] : 0;
    address(0x492f90).add(8).writeU32(status);
  } else {
    address(0x4abf9c).writeU32(status);
  }
  eventParts.push("event=004180c1:object=" + hex32(u32(object)) +
      ":argument=" + hex32(u32(argument)) + ":status=" + hex32(status) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "pointer"], "thiscall");
Interceptor.replace(address(0x4180c1), transitionEvent);
keepAlive.push(transitionEvent);

const pumpMessage = new NativeCallback(() => {
  eventParts.push("pump=0047eac4;");
}, "void", [], "mscdecl");
Interceptor.replace(address(0x47eac4), pumpMessage);
keepAlive.push(pumpMessage);
Interceptor.flush();

const functions = {
  0x40bb48: new NativeFunction(
      address(0x40bb48), "void", ["pointer"], "mscdecl"),
  0x40bb78: new NativeFunction(
      address(0x40bb78), "void", ["pointer"], "mscdecl"),
  0x40bba8: new NativeFunction(
      address(0x40bba8), "void", [], "mscdecl"),
  0x44c601: new NativeFunction(
      address(0x44c601), "void", ["pointer"], "thiscall"),
};
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  eventParts = [];
  pollIndex = 0;
  address(0x4a1128).writeByteArray(new Array(0x16).fill(0));
  address(0x4b0758).writeByteArray(new Array(0x16).fill(0));
  address(0x4abf9c).writeU32(vector.transitionInitial);
  address(0x492f90).add(0x24).writeU32(vector.count);
  address(0x492f90).add(0x08).writeU32(vector.transitionInitial);
  const text = Memory.allocUtf8String(vector.text);
  if (vector.operation === 0x40bb48)
    functions[0x40bb48](text);
  else if (vector.operation === 0x40bb78)
    functions[0x40bb78](text);
  else if (vector.operation === 0x40bba8)
    functions[0x40bba8]();
  else
    functions[0x44c601](address(0x492f90));
  return "name=" + vector.name +
      " transition=" + hex32(address(0x4abf9c).readU32()) +
      " action_checksum=" + hex32(checksum(address(0x4a1128), 0x16)) +
      " notice_checksum=" + hex32(checksum(address(0x4b0758), 0x16)) +
      " events=" + eventParts.join("");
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
          "operation": int(row["operation"], 16),
          "text": row["text"],
          "transitionInitial": int(row["transition_initial"], 16),
          "transitionAfter": int(row["transition_after"], 16),
          "calleeResult": int(row["callee_result"], 16),
          "count": int(row["count"], 16) if row.get("count") else 0,
          "pollSequence": [
              int(value, 16)
              for value in (row.get("poll_sequence") or "").split(",")
              if value
          ],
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
    if not finished.wait(45):
      raise RuntimeError("startup notice worker produced no snapshot")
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

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "startup-notice-control",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " notice-control snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
