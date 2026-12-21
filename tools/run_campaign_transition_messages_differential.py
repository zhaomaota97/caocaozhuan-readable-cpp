#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "campaign_transition_messages.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x004333D2, 0x00433404)


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let events = "";
let currentVector = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function textLabel(text) {
  const value = u32(text);
  const names = {
    0x0048c994: "c994", 0x0048c9ac: "c9ac",
    0x0048c9c4: "c9c4", 0x0048c9dc: "c9dc",
    0x0048ca10: "ca10", 0x0048ca48: "ca48",
    0x0048ca98: "ca98", 0x0048cac4: "cac4",
    0x0048cafc: "cafc", 0x0048cb50: "cb50",
    0x0048cb70: "cb70", 0x0048cb94: "cb94",
    0x0048cbe0: "cbe0"
  };
  return names[value] || hex32(value);
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const restoreCallback = new NativeCallback((receiver, text, mode) => {
  event("restore:receiver=" + hex32(receiver) + ":text=" +
        textLabel(text) + ":mode=" + hex32(mode));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const queryCallback = new NativeCallback((text, mode) => {
  event("query:text=" + textLabel(text) + ":mode=" + hex32(mode));
  return currentVector.query >>> 0;
}, "uint32", ["pointer", "int32"], "mscdecl");
const selectionCallback = new NativeCallback(
    (receiver, action, target, state, first, second, third) => {
  event("select:receiver=" + hex32(receiver) + ":action=" + hex32(action) +
        ":target=" + hex32(target) + ":state=" + hex32(state) +
        ":first=" + hex32(first) + ":second=" + hex32(second) +
        ":third=" + hex32(third));
}, "void", ["pointer", "uint", "int32", "uint", "uint", "uint", "uint"],
    "mscdecl");
keepAlive.push(restoreCallback, queryCallback, selectionCallback);

Interceptor.replace(address(0x45965d),
                    makeThiscallCallbackWrapper(restoreCallback, 2, 2));
Interceptor.replace(address(0x42de12), queryCallback);
Interceptor.replace(address(0x457428),
                    makeThiscallCallbackWrapper(selectionCallback, 6, 6));

const queryTransition = new NativeFunction(
    address(0x4333d2), "uint32", [], "mscdecl");
const prepareTransition = new NativeFunction(
    address(0x433404), "uint32", [], "mscdecl");
keepAlive.push(queryTransition, prepareTransition);
Interceptor.flush();

function snapshot(vector) {
  events = "";
  currentVector = vector;
  address(0x4b2c10).writeU8(vector.flag & 0xff);
  const result = vector.procedure === 0x004333d2
      ? queryTransition()
      : prepareTransition();
  return "name=" + vector.name + " result=" + hex32(result) +
      " flag=" + hex32(address(0x4b2c10).readU8()) + " events=" + events;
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
          "name": row["name"],
          "procedure": int(row["procedure"], 16),
          "flag": int(row["flag"], 16),
          "query": int(row["query"], 16),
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
      payload = message.get("payload", {})
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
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
      raise RuntimeError("campaign-transition worker produced no snapshot")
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
        print("mismatch at row " + str(index))
        print("C++:    " + actual)
        print("native: " + expected)
        break
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "campaign-transition-messages",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{procedure:08X}" for procedure in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " campaign-transition message snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
