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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_effect_sequence.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
function address(rva) { return moduleBase.add(rva - 0x400000); }
let current = null;
let containers = 0;
let destroys = 0;
let loads = [];
let adds = [];
let presents = [];
const fakeContainer = Memory.alloc(0x40);
const containerCallback = new NativeCallback((_this) => {
  containers += 1;
  return fakeContainer;
}, "pointer", ["pointer"], "thiscall");
const loadCallback = new NativeCallback((_this, path, index, _output, _limit) => {
  const sceneIndex = index & 0xff;
  loads.push(path.readUtf8String() + ":" + sceneIndex);
  return sceneIndex;
}, "uint", ["pointer", "pointer", "uint", "pointer", "uint"], "thiscall");
const addCallback = new NativeCallback((_this, unitIndex) => {
  const id = unitIndex >>> 0;
  adds.push(id);
  return id === current.failId ? 0 : 1;
}, "uint", ["pointer", "uint"], "thiscall");
const presentCallback = new NativeCallback((_this, receiver, _finalize) => {
  presents.push(receiver.add(0x254).readU8());
}, "void", ["pointer", "pointer", "uint"], "thiscall");
const destroyCallback = new NativeCallback((_this) => {
  destroys += 1;
}, "void", ["pointer"], "thiscall");
for (const [entry, callback] of [
  [0x0047fa40, containerCallback],
  [0x004f4014f8, loadCallback],
  [0x004f401e3c, addCallback],
  [0x004f401e5c, presentCallback],
  [0x004f4016ab, destroyCallback],
]) {
  if (entry !== 0x004f4014f8 && entry !== 0x004f401e3c &&
      entry !== 0x004f401e5c && entry !== 0x004f4016ab)
    Interceptor.replace(address(entry), callback);
}
Interceptor.replace(address(0x004014f8), loadCallback);
Interceptor.replace(address(0x00401e3c), addCallback);
Interceptor.replace(address(0x00401e5c), presentCallback);
Interceptor.replace(address(0x004016ab), destroyCallback);
keepAlive.push(containerCallback, loadCallback, addCallback, presentCallback, destroyCallback);
const callCode = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08, 0x31, 0xd2,
                  0xb8, 0, 0, 0, 0, 0xff, 0xd0, 0x5d, 0xc3];
const callStub = Memory.alloc(callCode.length);
Memory.patchCode(callStub, callCode.length, cursor => cursor.writeByteArray(callCode));
callStub.add(9).writePointer(address(0x00421ce5));
const runNative = new NativeFunction(callStub, "void", ["pointer"], "mscdecl");
keepAlive.push(callStub, runNative);
const receiver = Memory.alloc(0x1000);
function snapshot(vector) {
  current = vector;
  containers = 0; destroys = 0; loads = []; adds = []; presents = [];
  receiver.writeByteArray(new Array(0x1000).fill(0));
  vector.ids.forEach((value, index) => receiver.add(0x0d + index).writeU8(value & 0xff));
  receiver.add(0x0d + vector.ids.length).writeU8(0xff);
  vector.effects.forEach((value, index) => receiver.add(0x255 + index).writeU8(value & 0xff));
  runNative(receiver);
  return "name=" + vector.name + " containers=" + containers +
      " loads=" + loads.join(",") + " adds=" + adds.join(",") +
      " presents=" + presents.join(",") + " destroys=" + destroys +
      " final=" + receiver.add(0x254).readU8();
}
try { send({done: true, rows: vectors.map(snapshot)}); }
catch (error) { send({error: String(error && error.stack || error)}); }
'''
def load_vectors(path):
  rows = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      rows.append({"name": row["name"],
          "ids": [int(x, 16) for x in row["ids"].split(",") if x],
          "effects": [int(x, 16) for x in row["effects"].split(",") if x],
          "failId": int(row["fail_id"], 16)})
  if not rows: raise ValueError("action effect sequence vectors are empty")
  return rows
def digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe": return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")
def run_native(rows, executable, cwd):
  finished = threading.Event(); payloads = []; errors = []
  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description")); finished.set(); return
    if message.get("type") != "send": return
    payload = message.get("payload", {})
    if "error" in payload: errors.append(payload["error"]); finished.set()
    elif payload.get("done"): payloads.append(payload); finished.set()
  source = FRIDA_SOURCE.replace("__VECTORS__", json.dumps(rows, separators=(",", ":")))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio="pipe")
  session = None
  try:
    session = device.attach(pid); script = session.create_script(source)
    script.on("message", on_message); script.load()
    if not finished.wait(30): raise RuntimeError("action effect worker produced no snapshot")
    if errors: raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    if session is not None: session.detach()
    try: device.kill(pid)
    except frida.ProcessNotFoundError: pass
def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--exe", type=Path, required=True)
  parser.add_argument("--working-directory", type=Path)
  parser.add_argument("--cxx-probe", type=Path, required=True)
  parser.add_argument("--vectors", type=Path, default=DEFAULT_VECTORS)
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()
  executable = args.exe.resolve(); cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve(); vectors = load_vectors(args.vectors.resolve())
  native_digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if native_digest != digest(): raise ValueError("Ekd5.exe digest mismatch")
  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run([str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (cxx, native) in enumerate(zip(cxx_rows, native_rows)):
      if cxx != native: print(f"mismatch at row {index}: C++={cxx!r} native={native!r}"); break
    return 1
  output_digest = hashlib.sha256(("\n".join(cxx_rows) + "\n").encode()).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({"schemaVersion": 1,
        "suite": "action-effect-sequence", "nativeImage": "Ekd5.exe",
        "nativeImageSha256": native_digest,
        "cxxProbeSha256": hashlib.sha256(probe.read_bytes()).hexdigest(),
        "vectorCount": len(vectors), "outputSha256": output_digest,
        "functions": ["0x00421CE5"]}, indent=2) + "\n", encoding="utf-8")
  print(f"PASS: {len(vectors)} action effect sequence snapshots match")
  print(f"output sha256: {output_digest}")
  return 0
if __name__ == "__main__": raise SystemExit(main())
