#!/usr/bin/env python3
import argparse
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "action_panel_main_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURE = 0x004404BD

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const iconBuffers = [Memory.alloc(0x18), Memory.alloc(0x18)];
let current = null;
let events = "";

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index++) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width || 8, "0");
}
function event(text) { events += text + "/"; }
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function install(rva, callback, externalArguments, thiscall) {
  Interceptor.replace(address(rva), thiscall
      ? makeThiscallCallbackWrapper(callback, externalArguments)
      : makeCdeclCallbackWrapper(callback, externalArguments));
}

muteNativeAudioImports();

const clampSelection = new NativeCallback(
    (output, packed, width, height, selected) => {
      event("clamp=" + hex(packed & 0xffff) + ":" + hex(width) + ":" +
            hex(height & 0xff, 2) + ":" + hex(selected & 0xff, 2));
      output.writeU16(current.clamped_x & 0xffff);
      output.add(2).writeU16(current.clamped_y & 0xffff);
      return output;
    }, "pointer", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const retain = new NativeCallback(() => {
  event("retain");
}, "void", [], "mscdecl");
const release = new NativeCallback(() => {
  event("release");
}, "void", [], "mscdecl");
const mapRegion = new NativeCallback((camera, x, y, width, height) => {
  event("map=" + hex(x & 0xff) + ":" + hex(y & 0xff) + ":" + hex(width) + ":" +
        hex(height));
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const surface = new NativeCallback((state, color, tail) => {
  event("surface=" + hex(state) + ":" + hex(color) + ":" + hex(tail));
}, "void", ["uint", "uint", "uint"], "mscdecl");
const cameraX = new NativeCallback(camera => {
  event("camera-x=" + hex(current.camera_x));
  return current.camera_x >>> 0;
}, "uint", ["pointer"], "mscdecl");
const cameraY = new NativeCallback(camera => {
  event("camera-y=" + hex(current.camera_y));
  return current.camera_y >>> 0;
}, "uint", ["pointer"], "mscdecl");
const moveText = new NativeCallback((surface, x, y) => {
  event("move=" + hex(x) + ":" + hex(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const status = new NativeCallback((receiver, highlighted) => {
  event("status=" + hex(highlighted));
}, "void", ["pointer", "uint"], "mscdecl");
function setter(name) {
  return new NativeCallback((surface, value) => {
    event(name + "=" + hex(value));
  }, "void", ["pointer", "uint"], "mscdecl");
}
const stateSetter = setter("state");
const shadowSetter = setter("shadow");
const colorSetter = setter("color");
const tailSetter = setter("tail");
const classCode = new NativeCallback(receiver => {
  event("class-code=" + hex(current.class_code, 2));
  return current.class_code & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const record2c = new NativeCallback(record => {
  event("record-2c=" + hex(current.record_2c, 2));
  return current.record_2c & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const record2d = new NativeCallback(record => {
  event("record-2d=" + hex(current.record_2d, 2));
  return current.record_2d & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const drawText = new NativeCallback((ignored, format, first, second) => {
  const formatAddress = format.toUInt32();
  if (formatAddress === 0x0048e054 || formatAddress === 0x0048e07c) {
    event("draw=" + hex(formatAddress) + ":text");
  } else if (formatAddress === 0x0048e058 ||
             formatAddress === 0x0048e068 ||
             formatAddress === 0x0048e080) {
    event("draw=" + hex(formatAddress) + ":" + hex(first));
  } else {
    event("draw=" + hex(formatAddress));
  }
}, "void", ["pointer", "pointer", "uint", "uint"], "mscdecl");
const dualGauge = new NativeCallback(
    (mode, x, y, record, first, second, label) => {
      event("dual=" + hex(mode) + ":" + hex(x) + ":" + hex(y) + ":" +
            hex(first) + ":" + hex(second) + ":" + hex(label));
    }, "void", ["uint", "uint", "int", "pointer", "uint", "uint", "uint"],
    "mscdecl");
const singleGauge = new NativeCallback((mode, x, y, record, value) => {
  event("single=" + hex(mode) + ":" + hex(x) + ":" + hex(y) + ":" +
        hex(value));
}, "void", ["uint", "uint", "int", "pointer", "uint"], "mscdecl");
const lookup = new NativeCallback((object, offset, first, count) => {
  event("lookup=" + hex(offset) + ":" + hex(first) + ":" + hex(count));
  return offset >>> 0 === 0x180 ? iconBuffers[0] : iconBuffers[1];
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const bitmap = new NativeCallback((x, y, width, height, pixels, state) => {
  event("bitmap=" + hex(x) + ":" + hex(y) + ":" + hex(width) + ":" +
        hex(height) + ":" + hex(state));
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const combat = new NativeCallback((source, target, probability, reduce) => {
  event("combat=" + hex(probability) + ":" + hex(reduce));
  return current.combat_score >>> 0;
}, "uint", ["pointer", "pointer", "int", "int"], "mscdecl");
const relation = new NativeCallback((acting, swapped, enemy, action) => {
  event("relation=" + hex(swapped) + ":" + hex(action & 0xff, 2));
  return current.relation >>> 0;
}, "uint", ["pointer", "int", "pointer", "uint"], "mscdecl");
function predicate(name, property) {
  return new NativeCallback(value => {
    event(name + "=" + hex(value & 0xff, 2) + ":" +
          hex(current[property]));
    return current[property] >>> 0;
  }, "uint", ["uint"], "mscdecl");
}
const predicate449bac = predicate("pred-449bac", "predicate_449bac");
const predicate449c36 = predicate("pred-449c36", "predicate_449c36");
const predicate449c55 = predicate("pred-449c55", "predicate_449c55");
const predicate449c7a = predicate("pred-449c7a", "predicate_449c7a");
const receiverUnit = new NativeCallback(receiver => {
  const value = (current.receiver_04 + 1) & 0xff;
  event("receiver-unit=" + hex(value, 2));
  event("unit=" + hex(value));
  return value;
}, "uchar", ["pointer"], "mscdecl");
const priority = new NativeCallback(
    (acting, target, targetAction, action, deterministic) => {
      event("priority=" + hex(action & 0xff, 2) + ":" +
            hex(deterministic));
      return current.priority >>> 0;
    }, "uint", ["pointer", "pointer", "pointer", "uint", "int"], "mscdecl");
const actionScore = new NativeCallback((acting, swapped, enemy, action) => {
  event("score=" + hex(swapped) + ":" + hex(action & 0xff, 2));
  return current.score >>> 0;
}, "uint", ["pointer", "int", "pointer", "uint"], "mscdecl");
const actionValue = new NativeCallback(
    (receiver, action, unitIndex, adjustment) => {
      event("action-value=" + hex(action & 0xff, 2) + ":" +
            hex(unitIndex) + ":" + hex(adjustment));
      return current.action_value >>> 0;
    }, "uint", ["pointer", "uint", "uint", "int"], "mscdecl");
const itemCondition = new NativeCallback(record => {
  event("item-condition=" + hex(current.item_condition, 2));
  return current.item_condition & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const displayDelta = new NativeCallback((receiver, itemIndex) => {
  event("display-delta=" + hex(itemIndex & 0xff));
  return current.display_delta >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const itemValue = new NativeCallback(record => {
  event("item-value=" + hex(current.item_value, 2));
  return current.item_value & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const availability = new NativeCallback((itemIndex, unitIndex, suppress) => {
  event("availability=" + hex(itemIndex & 0xff) + ":" +
        hex(unitIndex & 0xff) + ":" + hex(suppress));
  return current.availability >>> 0;
}, "uint", ["uint", "uint", "int"], "mscdecl");
const actionCode = new NativeCallback(coordinates => {
  event("action-code=" + hex(current.action_code, 2));
  return current.action_code & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const receiverZero = new NativeCallback(receiver => {
  const value = current.receiver_05 === 0 ? 1 : 0;
  event("receiver-zero=" + hex(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const receiverBelow23 = new NativeCallback(receiver => {
  const value = current.receiver_04 < 0x23 ? 1 : 0;
  event("receiver-below-23=" + hex(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const chance = new NativeCallback(receiver => {
  event("chance=" + hex(current.chance, 2));
  return current.chance >>> 0;
}, "uint", ["pointer"], "mscdecl");
const secondary = new NativeCallback(
    (x, y, display, result, mode, selected) => {
      event("secondary=" + hex(x) + ":" + hex(y) + ":" + hex(display) +
            ":" + hex(result) + ":" + hex(mode & 0xff) + ":" +
            hex(selected & 0xff, 2));
    }, "void", ["int", "int", "uint", "uint", "uint", "uint"], "mscdecl");
const storeCamera = new NativeCallback((camera, value) => {
  event("store-camera=" + hex(value));
}, "void", ["pointer", "uint"], "mscdecl");

install(0x0044fc4b, clampSelection, 5, false);
install(0x0041e5db, retain, 0, false);
install(0x00453c17, mapRegion, 4, true);
install(0x0047d1f1, surface, 3, false);
install(0x00451a4f, cameraX, 0, true);
install(0x00451a60, cameraY, 0, true);
install(0x0040ebd7, moveText, 2, true);
install(0x004403aa, status, 1, true);
install(0x0040ed36, stateSetter, 1, true);
install(0x0040ed0a, shadowSetter, 1, true);
install(0x0040ec84, colorSetter, 1, true);
install(0x0040ecbc, tailSetter, 1, true);
install(0x0041df70, classCode, 0, true);
install(0x004065d0, record2c, 0, true);
install(0x0040faa0, drawText, 3, false);
install(0x00450ed5, dualGauge, 7, false);
install(0x0045119f, singleGauge, 5, false);
install(0x0043bc4b, combat, 3, true);
install(0x0043b50d, relation, 3, true);
install(0x00449bac, predicate449bac, 1, false);
install(0x0041c2b0, receiverUnit, 0, true);
install(0x0043bfaa, priority, 4, true);
install(0x00449c36, predicate449c36, 1, false);
install(0x0043b73f, actionScore, 3, true);
install(0x00449c55, predicate449c55, 1, false);
install(0x00449c7a, predicate449c7a, 1, false);
install(0x0043c548, actionValue, 3, true);
install(0x00409540, itemCondition, 0, true);
install(0x0043c42e, displayDelta, 1, true);
install(0x0041dd70, itemValue, 0, true);
install(0x0041c4e9, availability, 3, false);
install(0x0047fa40, lookup, 3, true);
install(0x00451913, bitmap, 6, false);
install(0x00435991, actionCode, 1, false);
install(0x0043ff54, receiverZero, 0, true);
install(0x00406650, record2d, 0, true);
install(0x00406710, receiverBelow23, 0, true);
install(0x0043f84d, chance, 0, true);
install(0x00440e89, secondary, 6, false);
install(0x00453e81, storeCamera, 1, true);
install(0x0041e5f6, release, 0, false);

const target = new NativeFunction(
    address(0x004404bd), "void",
    ["pointer", "uint", "uint", "uint"], "thiscall");
keepAlive.push(target);
const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "unit=" + hex(vector.unit_index) + "/camera/";
  const receiver = Memory.alloc(0x20);
  receiver.writeByteArray(Array(0x20).fill(0));
  receiver.add(4).writeU8(vector.receiver_04 & 0xff);
  receiver.add(5).writeU8(vector.receiver_05 & 0xff);
  receiver.add(6).writeU16(vector.packed_coordinate & 0xffff);
  receiver.add(0x10).writeU32(vector.sent_value >>> 0);
  receiver.add(0x14).writeU32(vector.spirit_value >>> 0);
  target(receiver, vector.mode & 0xff, vector.unit_index & 0xff,
         vector.selected_index & 0xff);
  rows.push("name=" + vector.name + " events=" + events);
}
current = null;
send({rows: rows, done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def load_vectors(path):
  vectors = []
  properties = (
      "mode", "unit_index", "selected_index", "receiver_04",
      "receiver_05", "packed_coordinate", "clamped_x", "clamped_y",
      "camera_x", "camera_y", "sent_value", "spirit_value", "class_code",
      "record_2c", "record_2d", "action_code", "action_value",
      "item_condition", "item_value", "display_delta", "availability",
      "predicate_449bac", "predicate_449c36", "predicate_449c55",
      "predicate_449c7a", "combat_score", "relation", "priority", "score",
      "chance",
  )
  lines = Path(path).read_text(encoding="utf-8").splitlines()[1:]
  for line in lines:
    fields = line.split()
    if not fields:
      continue
    if len(fields) != len(properties) + 1:
      raise ValueError("invalid action-panel-main-render vector: " + line)
    vector = {"name": fields[0]}
    for target, value in zip(properties, fields[1:]):
      vector[target] = int(value, 16)
    vectors.append(vector)
  if not vectors:
    raise ValueError("differential vector file is empty")
  return vectors


def load_reference_image():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module
  raise ValueError("Ekd5.exe is absent from the reference manifest")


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
      if "error" in payload:
        errors.append(payload["error"])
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
    if not finished.wait(60):
      raise RuntimeError("action-panel-main-render worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--exe", type=Path, required=True)
  parser.add_argument("--working-directory", type=Path)
  parser.add_argument("--cxx-probe", type=Path, required=True)
  parser.add_argument("--vectors", type=Path, default=DEFAULT_VECTORS)
  parser.add_argument("--case")
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  if args.case:
    vectors = [vector for vector in vectors if vector["name"] == args.case]
    if not vectors:
      raise ValueError("differential case was not found: " + args.case)
  digest = sha256(executable)
  if digest != load_reference_image()["sha256"]:
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    cxx_rows = [line for line in cxx_rows
                if line.startswith("name=" + args.case + " ")]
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
      "suite": "action-panel-main-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorFileSha256": sha256(vectors_path),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{PROCEDURE:08X}"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " action-panel-main-render snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
