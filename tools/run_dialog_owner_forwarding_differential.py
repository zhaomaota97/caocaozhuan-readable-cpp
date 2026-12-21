#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_owner_forwarding.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverObject = null;
let tracker1 = null;
let tracker2 = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function normalizedObject(value) {
  return receiverObject !== null && value.equals(receiverObject)
      ? current.receiver : u32(value);
}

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

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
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

const dispatchCallback = new NativeCallback(
    (object, message, wparam, lparam) => {
      event("dispatch:object=" + hex32(normalizedObject(object)) +
            ":method=00000004:message=" + hex32(message) + ":wparam=" +
            hex32(wparam) + ":lparam=" + hex32(lparam));
      return current.vtable_result >>> 0;
    }, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const sendCallback = new NativeCallback(
    (window, message, wparam, lparam) => {
      event("send:window=" + hex32(window) + ":message=" + hex32(message) +
            ":wparam=" + hex32(wparam) + ":lparam=" + hex32(lparam));
      return current.child_result | 0;
    }, "int", ["pointer", "uint", "uint", "uint"], "stdcall");
const getActiveCallback = new NativeCallback(() => {
  event("active:window=" + hex32(current.active));
  return ptr(current.active);
}, "pointer", [], "stdcall");
const setActiveCallback = new NativeCallback(window => {
  event("set-active:window=" + hex32(window));
  return window;
}, "pointer", ["pointer"], "stdcall");
const findOwnerCallback = new NativeCallback(window => {
  const numeric = u32(window);
  event("find-owner:window=" + hex32(numeric));
  if (current.chain_count >= 1 && numeric === u32(current.child))
    return tracker1;
  if (current.chain_count >= 2 && numeric === u32(current.owner1))
    return tracker2;
  return NULL;
}, "pointer", ["int"], "mscdecl");
const ownerWindowCallback = new NativeCallback(owner => {
  if (tracker1 !== null && owner.equals(tracker1)) {
    event("owner:index=00000001");
    return ptr(current.owner1);
  }
  if (tracker2 !== null && owner.equals(tracker2)) {
    event("owner:index=00000002");
    return ptr(current.owner2);
  }
  event("owner:index=00000000");
  return NULL;
}, "pointer", ["pointer"], "mscdecl");

keepAlive.push(dispatchCallback, sendCallback, getActiveCallback,
               setActiveCallback, findOwnerCallback, ownerWindowCallback);
const dispatchMethod = makeThiscallCallbackWrapper(dispatchCallback, 3);
Interceptor.replace(address(0x46e7e6), findOwnerCallback);
Interceptor.replace(address(0x472c90),
                    makeThiscallCallbackWrapper(ownerWindowCallback, 0));
replaceIat("SendMessageA", sendCallback);
replaceIat("GetActiveWindow", getActiveCallback);
replaceIat("SetActiveWindow", setActiveCallback);

const callOwnerMessage = new NativeFunction(
    address(0x46e3c8), "uint", ["pointer", "uint", "uint", "uint"],
    "thiscall");
keepAlive.push(callOwnerMessage);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x20);
  object.writeByteArray(new Array(0x20).fill(0));
  const table = Memory.alloc(0x20);
  table.writeByteArray(new Array(0x20).fill(0));
  table.add(4).writePointer(dispatchMethod);
  object.writePointer(table);
  object.add(0x10).writePointer(ptr(vector.child));
  tracker1 = Memory.alloc(0x20);
  tracker1.writeByteArray(new Array(0x20).fill(0));
  tracker1.add(0x10).writePointer(ptr(vector.owner1));
  tracker2 = Memory.alloc(0x20);
  tracker2.writeByteArray(new Array(0x20).fill(0));
  tracker2.add(0x10).writePointer(ptr(vector.owner2));
  receiverObject = object;
  keepAlive.push(object, table, tracker1, tracker2);
  const result = callOwnerMessage(
      object, vector.message >>> 0, vector.wparam >>> 0,
      vector.lparam >>> 0);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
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
                **{
                    key: int(value, 16)
                    for key, value in row.items()
                    if key != "name"
                },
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


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode("ascii"):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + " import is absent")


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

    iat = {
        name: find_import_iat(executable, name)
        for name in ("SendMessageA", "GetActiveWindow", "SetActiveWindow")
    }
    source = FRIDA_SOURCE.replace(
        "__VECTORS__", json.dumps(vectors, separators=(",", ":"))).replace(
            "__IAT__", json.dumps(iat, separators=(",", ":")))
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
            raise RuntimeError("dialog owner worker produced no snapshot")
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
            "suite": "dialog-owner-forwarding",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0046E3C8"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} dialog owner snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
