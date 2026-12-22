#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dialog_list_window.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x0046C065

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverBase = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return typeof value === "number" ? value >>> 0 : value.toUInt32(); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";" }
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function pointerAt(value) { return value === 0 ? ptr(0) : receiverBase.add(value); }
function pointerOrConstant(value) {
  const number = u32(value);
  if (current.message === 0x20 || current.message === 0x200) return number;
  return number < 0x10000 ? number : offset(ptr(number));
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

const dispatchPrimary = new NativeCallback((subobject, window, message, wparam, lparam) => {
  event("window=" + hex32(offset(subobject)) + ":" + hex32(offset(window)) +
        ":" + hex32(message) + ":" + hex32(wparam) + ":" +
        hex32(pointerOrConstant(lparam)) + ":" + hex32(current.primaryResult));
  return current.primaryResult;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "thiscall");
const finalize = new NativeCallback(receiver => {
  event("finalize=" + hex32(offset(receiver)));
}, "void", ["pointer"], "thiscall");
const beginMouse = new NativeCallback((subobject, wparam, low, high) => {
  event("begin-mouse=" + hex32(offset(subobject)) + ":" + hex32(wparam) +
        ":" + hex32(low & 0xffff) + ":" + hex32(high & 0xffff));
  return current.beginResult;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
const reset = new NativeCallback(() => { event("reset"); }, "void", [], "mscdecl");
const storeParent = new NativeCallback((subobject, value) => {
  event("store-parent=" + hex32(offset(subobject)) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "thiscall");
const step = new NativeCallback((subobject, delta) => {
  event("step=" + hex32(offset(subobject)) + ":" + hex32(delta));
}, "void", ["pointer", "int"], "thiscall");
const endDialog = new NativeCallback((window, result) => {
  event("end-dialog=" + hex32(offset(window)) + ":" + hex32(result));
  return result;
}, "int", ["pointer", "int"], "stdcall");
const notify = new NativeCallback((subobject, code, window) => {
  event("notify=" + hex32(offset(subobject)) + ":" + hex32(code) + ":" +
        hex32(offset(window)));
}, "void", ["pointer", "uint", "pointer"], "thiscall");
const paint = new NativeCallback((subobject, lparam) => {
  event("paint=" + hex32(offset(subobject)) + ":" +
        hex32(pointerOrConstant(lparam)));
  return current.paintResult;
}, "uint", ["pointer", "uint"], "thiscall");
const sizing = new NativeCallback((subobject, wparam, lparam) => {
  event("sizing=" + hex32(offset(subobject)) + ":" + hex32(wparam) + ":" +
        hex32(pointerOrConstant(lparam)));
  return current.sizingResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
const updateMouse = new NativeCallback((subobject, wparam, low, high) => {
  event("update-mouse=" + hex32(offset(subobject)) + ":" + hex32(wparam) +
        ":" + hex32(low & 0xffff) + ":" + hex32(high & 0xffff));
  return current.updateResult;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
const getCapture = new NativeCallback(() => {
  event("get-capture");
  return pointerAt(current.captureMatches ? 0x300 : 0x380);
}, "pointer", [], "stdcall");
const increment = new NativeCallback(subobject => {
  event("increment=" + hex32(offset(subobject)));
}, "void", ["pointer"], "thiscall");
const hitTest = new NativeCallback(subobject => {
  event("hit-test=" + hex32(offset(subobject)));
  return current.hitResult;
}, "uint8", ["pointer"], "thiscall");
const leftUp = new NativeCallback((subobject, selection) => {
  event("left-up=" + hex32(offset(subobject)) + ":" + hex32(selection));
}, "void", ["pointer", "uint8"], "thiscall");
const rightUp = new NativeCallback((subobject, selection) => {
  event("right-up=" + hex32(offset(subobject)) + ":" + hex32(selection));
}, "void", ["pointer", "uint8"], "thiscall");
const decrement = new NativeCallback(subobject => {
  event("decrement=" + hex32(offset(subobject)));
}, "void", ["pointer"], "thiscall");
const color = new NativeCallback((subobject, wparam, lparam) => {
  event("color=" + hex32(offset(subobject)) + ":" + hex32(wparam) + ":" +
        hex32(pointerOrConstant(lparam)));
  return 1;
}, "uint", ["pointer", "uint", "uint"], "thiscall");

keepAlive.push(dispatchPrimary, finalize, beginMouse, reset, storeParent,
               step, endDialog, notify, paint, sizing, updateMouse, getCapture,
               increment, hitTest, leftUp, rightUp, decrement, color);
Interceptor.replace(address(0x46c43a), finalize);
Interceptor.replace(address(0x46a7e8), beginMouse);
Interceptor.replace(address(0x469e77), reset);
Interceptor.replace(address(0x44f960), storeParent);
Interceptor.replace(address(0x469adc), step);
Interceptor.replace(address(0x469ecb), notify);
Interceptor.replace(address(0x46a1a3), paint);
Interceptor.replace(address(0x46a118), sizing);
Interceptor.replace(address(0x46a852), updateMouse);
Interceptor.replace(address(0x46a72e), increment);
Interceptor.replace(address(0x469b7e), hitTest);
Interceptor.replace(address(0x46a75c), decrement);
Interceptor.replace(
    Process.getModuleByName("user32.dll").getExportByName("EndDialog"),
    endDialog);
Interceptor.replace(
    Process.getModuleByName("user32.dll").getExportByName("GetCapture"),
    getCapture);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x46c065), "uint",
    ["pointer", "pointer", "uint", "uint", "pointer"], "thiscall");
const receiver = Memory.alloc(0x1000);
receiverBase = receiver;
const primaryObject = receiver.add(8);
const primaryVtable = Memory.alloc(0x40);
primaryVtable.add(0x24).writePointer(dispatchPrimary);
primaryObject.writePointer(primaryVtable);
const secondaryObject = receiver.add(0x6a0);
const secondaryVtable = Memory.alloc(0x20);
secondaryVtable.writePointer(color);
secondaryVtable.add(8).writePointer(leftUp);
secondaryVtable.add(12).writePointer(rightUp);
secondaryObject.writePointer(secondaryVtable);
keepAlive.push(receiver, primaryVtable, secondaryVtable);
const window = receiver.add(0x300);
receiver.writePointer(window);
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = "";
  const lparam = vector.message === 0x20 || vector.message === 0x200
      ? ptr(vector.lparam)
      : receiver.add(vector.lparam);
  const result = invoke(receiver, window, vector.message, vector.wparam,
                        lparam) >>> 0;
  rows.push(events + "result=" + hex32(result));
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


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    source = list(csv.DictReader(stream, delimiter="\t"))
  if not source:
    raise ValueError("action dialog list window vector file is empty")
  vectors = []
  for row in source:
    vectors.append({
        "name": row["case"],
        "message": int(row["message"], 16),
        "wparam": int(row["wparam"], 16),
        "lparam": int(row["lparam"], 16),
        "primaryResult": int(row["primary_result"], 16),
        "captureMatches": int(row["capture_matches"], 16),
        "hitResult": int(row["hit_result"], 16),
        "beginResult": int(row["begin_result"], 16),
        "paintResult": int(row["paint_result"], 16),
        "sizingResult": int(row["sizing_result"], 16),
        "updateResult": int(row["update_result"], 16),
        "expected": row["expected"],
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
      raise RuntimeError("action dialog list window worker produced no snapshot")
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
      "suite": "action-dialog-list-window",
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
  print("PASS: " + str(len(vectors)) + " action dialog list snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
