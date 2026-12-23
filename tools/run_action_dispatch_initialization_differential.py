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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_dispatch_initialization.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function filled(buffer, offset, count, value) {
  const bytes = buffer.add(offset).readByteArray(count);
  const view = new Uint8Array(bytes);
  for (let index = 0; index < view.length; index += 1) {
    if (view[index] !== value) return false;
  }
  return true;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(() => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(() => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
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
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, "rw-");
      table.add(index * 4).writePointer(replacement);
    }
  }
}
muteNativeAudioImports();
const receiver = Memory.alloc(0x2000);
const initialize = address(0x004251e1);
const code = [
  0x55, 0x89, 0xe5, 0x52, 0x51,
  0x8b, 0x4d, 0x08,
  0xff, 0x75, 0x10,
  0xff, 0x75, 0x0c,
  0xba, 0, 0, 0, 0,
  0xb8, 0, 0, 0, 0,
  0xff, 0xd0,
  0x83, 0xc4, 0x08,
  0x59, 0x5a, 0x89, 0xec, 0x5d, 0xc3,
];
const stub = Memory.alloc(code.length);
Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
stub.add(20).writePointer(initialize);
const callInitialize = new NativeFunction(stub, "void",
    ["pointer", "uint", "uint"], "mscdecl");
keepAlive.push(stub, callInitialize);
function snapshot(vector) {
  const unitIndex = vector.unitIndex & 0xff;
  const action = vector.action & 0xff;
  const unit = address(0x004b2c50 + unitIndex * 0x24);
  const actionType = address(0x004af4c0 + action * 0x46);
  unit.writeU8(vector.record & 0xff);
  unit.add(5).writeU8(vector.classSelector & 0xff);
  unit.add(0x0e).writeU8(vector.status & 0xff);
  actionType.add(0x0c).writeU8(vector.actionClass & 0xff);
  actionType.add(0x0d).writeU8(vector.actionBranch & 0xff);
  receiver.writeByteArray(new Array(0x2000).fill(0xcc));
  callInitialize(receiver, action, unitIndex);
  const recordPointer = receiver.add(4).readPointer();
  const recordOffset = u32(recordPointer.sub(address(0x004a1b68)));
  return "name=" + vector.name +
      " action=" + receiver.readU8() +
      " index=" + receiver.add(1).readU8() +
      " sentinel=" + receiver.add(0x0c).readU8() +
      " unitBound=" + ((receiver.add(8).readPointer().equals(unit)) ? 1 : 0) +
      " recordOffset=" + recordOffset +
      " flag=" + receiver.add(0x4a8).readU32() +
      " class=" + receiver.add(0x2c9).readU8() +
      " branch=" + receiver.add(0x2ca).readU8() +
      " result=" + receiver.add(0x4ac).readU32() +
      " zeroA=" + receiver.add(0x2d0).readU32() +
      " zeroB=" + receiver.add(0x2d4).readU32() +
      " clearA=" + (filled(receiver, 0x2d8, 0x74, 0) ? 1 : 0) +
      " clearB=" + (filled(receiver, 0x0d, 0x74, 0xff) ? 1 : 0) +
      " clearC=" + (filled(receiver, 0x84, 0x74, 0) ? 1 : 0) +
      " clearD=" + (filled(receiver, 0x255, 0x74, 0) ? 1 : 0) +
      " linked=" + address(0x004b5df0).add(4).readU32();
}
try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
'''

def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({
          "name": row["name"],
          "action": int(row["action"], 16),
          "unitIndex": int(row["unit_index"], 16),
          "record": int(row["record"], 16),
          "classSelector": int(row["class_selector"], 16),
          "status": int(row["status"], 16),
          "actionClass": int(row["action_class"], 16),
          "actionBranch": int(row["action_branch"], 16),
      })
  if not rows:
    raise ValueError("action dispatch initialization vector file is empty")
  return rows

def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")

def run_native(rows, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []
  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", "native worker failed"))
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
  source = FRIDA_SOURCE.replace("__VECTORS__", json.dumps(rows, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError("action dispatch initialization worker produced no snapshot")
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
  completed = subprocess.run([str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (cxx, native) in enumerate(zip(cxx_rows, native_rows)):
      if cxx != native:
        print(f"mismatch at row {index}: C++={cxx!r} native={native!r}")
        break
    if len(cxx_rows) != len(native_rows):
      print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
    return 1
  output_digest = hashlib.sha256(("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        "schemaVersion": 1,
        "suite": "action-dispatch-initialization",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors),
        "outputSha256": output_digest,
        "functions": ["0x004251E1"],
    }, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action dispatch initialization snapshots match")
  print(f"output sha256: {output_digest}")
  return 0

if __name__ == "__main__":
  raise SystemExit(main())
