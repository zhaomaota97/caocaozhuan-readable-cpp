#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "rich_edit_container_message.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x004680E7

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let receiverBase = null;
let notificationBase = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function offset(pointer) {
  return pointer.isNull() ? 0 : (pointer.toUInt32() - receiverBase.toUInt32()) >>> 0;
}
function pointerValue(pointer) { return pointer.isNull() ? 0 : pointer.toUInt32(); }
function pointerOrConstant(pointer) {
  const value = pointer.toUInt32();
  return value < 0x10000 ? value : offset(pointer);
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

const initialize = new NativeCallback(receiver => {
  event("initialize=" + hex32(offset(receiver)));
}, "void", ["pointer"], "thiscall");
const dispatch = new NativeCallback(
    (subobject, window, message, wparam, lparam) => {
      const primary = offset(subobject) === 0x5c;
      event((primary ? "primary=" : "secondary=") +
            hex32(offset(subobject)) + ":" + hex32(offset(window)) + ":" +
            hex32(message) + ":" + hex32(wparam) + ":" +
            hex32(pointerOrConstant(lparam)) +
            ":" + hex32(primary ? current.primaryResult : current.secondaryResult));
      return (primary ? current.primaryResult : current.secondaryResult) | 0;
    }, "uint", ["pointer", "pointer", "uint", "uint", "pointer"], "thiscall");
const switchMode = new NativeCallback((receiver, mode) => {
  event("switch=" + hex32(offset(receiver)) + ":" + hex32(mode & 0xff));
}, "void", ["pointer", "uint"], "thiscall");
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event("send=" + hex32(pointerValue(window)) + ":" + hex32(message) + ":" +
        hex32(wparam) + ":" + hex32(lparam) + ":" +
        hex32(current.sendResult));
  return current.sendResult | 0;
}, "int", ["pointer", "uint", "uint", "uint"], "stdcall");
const endDialog = new NativeCallback((window, result) => {
  event("end=" + hex32(offset(window)) + ":" + hex32(result));
  return result | 0;
}, "int", ["pointer", "int"], "stdcall");

keepAlive.push(initialize, dispatch, switchMode, sendMessage, endDialog);
Interceptor.replace(address(0x4682d6), switchMode);
Interceptor.replace(
    Process.getModuleByName("user32.dll").getExportByName("SendMessageA"),
    sendMessage);
Interceptor.replace(
    Process.getModuleByName("user32.dll").getExportByName("EndDialog"),
    endDialog);
Interceptor.flush();

const invoke = new NativeFunction(
    address(0x4680e7), "uint",
    ["pointer", "pointer", "uint", "uint", "pointer"], "thiscall");
const receiver = Memory.alloc(0x10000);
receiverBase = receiver;
const primaryTable = Memory.alloc(0x40);
const secondaryTable = Memory.alloc(0x40);
const receiverTable = Memory.alloc(0x40);
primaryTable.add(0x24).writePointer(dispatch);
secondaryTable.add(0x24).writePointer(dispatch);
receiverTable.add(0x28).writePointer(initialize);
receiver.writePointer(receiverTable);
receiver.add(0x5c).writePointer(primaryTable);
receiver.add(0xdb4).writePointer(secondaryTable);
const window = receiver.add(0x300);
receiver.add(0x50).writePointer(window);
const notification = receiver.add(0x800);
keepAlive.push(receiver, primaryTable, secondaryTable, receiverTable,
               notification);
notificationBase = notification;
const rows = [];

for (const vector of vectors) {
  current = vector;
  events = "";
  notification.writePointer(ptr(vector.notifyWindow));
  notification.add(8).writeU32(vector.notifyCode);
  const result = invoke(receiver, window, vector.message, vector.wparam,
                        notification) >>> 0;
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
    raise ValueError("rich-edit container message vector file is empty")
  return [{
      "name": row["case"],
      "message": int(row["message"], 16),
      "wparam": int(row["wparam"], 16),
      "notifyWindow": int(row["notify_window"], 16),
      "notifyCode": int(row["notify_code"], 16),
      "primaryResult": int(row["primary_result"], 16),
      "secondaryResult": int(row["secondary_result"], 16),
      "sendResult": int(row["send_result"], 16),
      "expected": row["expected"],
  } for row in source]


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
      raise RuntimeError("rich-edit container worker produced no snapshot")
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
      "suite": "rich-edit-container-message",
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
  print("PASS: " + str(len(vectors)) + " rich-edit container snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
