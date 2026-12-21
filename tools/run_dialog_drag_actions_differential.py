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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "dialog_drag_actions.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function pointer(value) { return value === 0 ? NULL : ptr(value >>> 0); }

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

const getCaptureCallback = new NativeCallback(() => {
  event("get-capture:result=" + hex32(current.capture));
  return pointer(current.capture);
}, "pointer", [], "stdcall");
const clientToScreenCallback = new NativeCallback((window, point) => {
  event("client-to-screen:window=" + hex32(window) + ":point=" +
        hex32(point.readS32()) + "," + hex32(point.add(4).readS32()));
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const setWindowPosCallback = new NativeCallback(
    (window, after, x, y, width, height, flags) => {
      event("set-window-pos:window=" + hex32(window) + ":after=" + hex32(after) +
            ":x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
            ":height=" + hex32(height) + ":flags=" + hex32(flags));
      return 1;
    }, "int", ["pointer", "pointer", "int", "int", "int", "int", "uint"],
    "stdcall");
const sendMessageCallback = new NativeCallback(
    (window, message, wparam, lparam) => {
      event("send-message:window=" + hex32(window) + ":message=" +
            hex32(message) + ":wparam=" + hex32(wparam) + ":lparam=" +
            hex32(lparam));
      return 0;
    }, "int", ["pointer", "uint", "uint", "uint"], "stdcall");
const setCaptureCallback = new NativeCallback(window => {
  event("set-capture:window=" + hex32(window));
  return window;
}, "pointer", ["pointer"], "stdcall");
const loadCursorCallback = new NativeCallback((instance, resource) => {
  event("load-cursor:instance=" + hex32(instance) + ":resource=" +
        hex32(resource));
  return ptr(0x7f860001);
}, "pointer", ["pointer", "pointer"], "stdcall");
const setCursorCallback = new NativeCallback(cursor => {
  event("set-cursor:cursor=" + hex32(cursor));
  return ptr(0xcf000001);
}, "pointer", ["pointer"], "stdcall");
const releaseCaptureCallback = new NativeCallback(() => {
  event("release-capture");
  return 1;
}, "int", [], "stdcall");

keepAlive.push(getCaptureCallback, clientToScreenCallback,
               setWindowPosCallback, sendMessageCallback, setCaptureCallback,
               loadCursorCallback, setCursorCallback, releaseCaptureCallback);
replaceIat("GetCapture", getCaptureCallback);
replaceIat("ClientToScreen", clientToScreenCallback);
replaceIat("SetWindowPos", setWindowPosCallback);
replaceIat("SendMessageA", sendMessageCallback);
replaceIat("SetCapture", setCaptureCallback);
replaceIat("LoadCursorA", loadCursorCallback);
replaceIat("SetCursor", setCursorCallback);
replaceIat("ReleaseCapture", releaseCaptureCallback);

const callDrag = new NativeFunction(
    address(0x46e81f), "uint", ["pointer", "uint", "uint", "uint"],
    "thiscall");
keepAlive.push(callDrag);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x40);
  object.writeByteArray(new Array(0x40).fill(0));
  object.add(0x04).writePointer(pointer(vector.window));
  address(0x4b68c0).writePointer(pointer(vector.saved_cursor));
  address(0x4b68f0).writeU32(vector.origin_x >>> 0);
  address(0x4b68f4).writeU32(vector.origin_y >>> 0);
  keepAlive.push(object);

  const result = callDrag(object, vector.message >>> 0,
                          vector.wparam >>> 0, vector.lparam >>> 0);
  return "name=" + vector.name + " result=" + hex32(result) +
      " state=cursor=" + hex32(address(0x4b68c0).readPointer()) +
      ":origin-x=" + hex32(address(0x4b68f0).readU32()) +
      ":origin-y=" + hex32(address(0x4b68f4).readU32()) + " events=" + events;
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
            result.append({name: int(value, 16) if name != "name" else value
                           for name, value in row.items()})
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

    imports = ["GetCapture", "ClientToScreen", "SetWindowPos", "SendMessageA",
               "SetCapture", "LoadCursorA", "SetCursor", "ReleaseCapture"]
    iat = {name: find_import_iat(executable, name) for name in imports}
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
            raise RuntimeError("dialog drag worker produced no snapshot")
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
            "suite": "dialog-drag-actions",
            "nativeImage": "Ekd5.exe",
            "nativeImageSha256": digest,
            "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
            "vectorCount": len(vectors),
            "outputSha256": output_digest,
            "functions": ["0x0046E81F"],
        }, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(vectors)} dialog drag snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
