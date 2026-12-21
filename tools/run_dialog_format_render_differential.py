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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_format_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverObject = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function makeThiscallCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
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

function bytesHex(text) {
  let result = "";
  for (;;) {
    const byte = text.readU8();
    if (byte === 0) return result;
    result += byte.toString(16).padStart(2, "0");
    text = text.add(1);
  }
}

muteNativeAudioImports();

const renderCallback = new NativeCallback((object, text) => {
  const receiver = object.equals(receiverObject.add(0x0c))
      ? current.receiver : u32(object);
  event("render:object=" + hex32(receiver) + ":text=" + bytesHex(text));
}, "void", ["pointer", "pointer"], "mscdecl");
Interceptor.replace(address(0x46d43a),
                    makeThiscallCallbackWrapper(renderCallback, 1));

const callNoArgs = new NativeFunction(
    address(0x46dcbb), "void", ["pointer", "pointer"], "mscdecl");
const callInt = new NativeFunction(
    address(0x46dcbb), "void", ["pointer", "pointer", "int"], "mscdecl");
const callUint = new NativeFunction(
    address(0x46dcbb), "void", ["pointer", "pointer", "uint"], "mscdecl");
const callString = new NativeFunction(
    address(0x46dcbb), "void", ["pointer", "pointer", "pointer"], "mscdecl");
const callMixed = new NativeFunction(
    address(0x46dcbb), "void",
    ["pointer", "pointer", "int", "uint", "pointer"], "mscdecl");
keepAlive.push(renderCallback, callNoArgs, callInt, callUint, callString,
               callMixed);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const bytes = [];
  for (let index = 0; index < vector.format_hex.length; index += 2)
    bytes.push(parseInt(vector.format_hex.substr(index, 2), 16));
  const format = Memory.alloc(bytes.length + 1);
  format.writeByteArray(bytes);
  format.add(bytes.length).writeU8(0);
  receiverObject = Memory.alloc(4);
  const sample = Memory.allocUtf8String("sample");
  const x = Memory.allocUtf8String("X");
  keepAlive.push(format, receiverObject, sample, x);

  switch (vector.kind) {
    case 0:
    case 6:
      callNoArgs(receiverObject, format);
      break;
    case 1:
      callInt(receiverObject, format, vector.arg0 | 0);
      break;
    case 2:
    case 3:
      callUint(receiverObject, format, vector.arg0 >>> 0);
      break;
    case 4:
      callString(receiverObject, format, sample);
      break;
    case 5:
      callMixed(receiverObject, format, vector.arg0 | 0, vector.arg1 >>> 0, x);
      break;
    default:
      throw new Error("unknown format kind " + vector.kind);
  }
  return "name=" + vector.name + " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
"""


def load_vectors(path):
    result = []
    with path.open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            result.append({
                "name": row["name"],
                "operation": int(row["operation"], 16),
                "receiver": int(row["receiver"], 16),
                "kind": int(row["kind"], 16),
                "format_hex": row["format_hex"],
                "arg0": int(row["arg0"], 16),
                "arg1": int(row["arg1"], 16),
                "arg2": int(row["arg2"], 16),
                "arg3": int(row["arg3"], 16),
            })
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
            raise RuntimeError("dialog format worker produced no snapshot")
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
    vectors = load_vectors(args.vectors.resolve())
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
        capture_output=True, text=True, encoding="utf-8")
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
            "suite": "dialog-format-render",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0046DCBB"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} dialog format snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
