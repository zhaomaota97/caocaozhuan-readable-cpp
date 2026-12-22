#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "icon_image_list.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const imageListCreateIat = __IMAGE_LIST_CREATE_IAT__;
const imageListDestroyIat = __IMAGE_LIST_DESTROY_IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function rva(offset) { return moduleBase.add(offset); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hexPointer(pointer) {
  return pointer.toString().replace(/^0x/, "").padStart(8, "0");
}

function makeReturnStub(resultPointer, cleanBytes) {
  const code = [0xa1, 0, 0, 0, 0];
  if (cleanBytes < 0) {
    code.push(0xc3);
  } else {
    code.push(0xc2, cleanBytes & 0xff, (cleanBytes >>> 8) & 0xff);
  }
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writePointer(resultPointer);
  keepAlive.push(stub);
  return stub;
}

function patchCall(callAddress, replacement) {
  Memory.patchCode(address(callAddress), 5, code => {
    code.writeByteArray([0xe8, 0, 0, 0, 0]);
    code.add(1).writeS32(
        replacement.sub(address(callAddress + 5)).toInt32());
  });
}
function patchIndirectCall(callAddress, replacement) {
  Memory.patchCode(address(callAddress), 6, code => {
    code.writeByteArray([0xe8, 0, 0, 0, 0, 0x90]);
    code.add(1).writeS32(
        replacement.sub(address(callAddress + 5)).toInt32());
  });
}

function protectPointer(pointer) {
  Memory.protect(pointer, Process.pointerSize, "rw-");
}

const createResult = Memory.alloc(4);
const loadResult = Memory.alloc(4);
const maskResult = Memory.alloc(4);
const colorResult = Memory.alloc(4);
const addRecords = Memory.alloc(16 * 64);
const addCount = Memory.alloc(4);
maskResult.writeU32(0xA0000000);
colorResult.writeU32(0xB0000000);
addCount.writeU32(0);

const createStub = makeReturnStub(createResult, -1);
const loadStub = makeReturnStub(loadResult, 8);
const maskStub = makeReturnStub(maskResult, 4);
const colorStub = makeReturnStub(colorResult, -1);
const destroySurfaceStub = makeReturnStub(createResult, -1);
const destroySurfaceContainerStub = makeReturnStub(createResult, -1);
const errorStub = makeReturnStub(createResult, -1);
const addStub = (() => {
  const code = [0xa1, 0, 0, 0, 0, 0x89, 0xc2, 0x40, 0xa3, 0, 0, 0, 0,
                0xc1, 0xe2, 0x04, 0x81, 0xc2, 0, 0, 0, 0];
  const relocations = [
    {offset: 1, pointer: addCount},
    {offset: 9, pointer: addCount},
    {offset: 18, pointer: addRecords},
  ];
  for (const [source, destination] of [[4, 0], [8, 4], [12, 8]]) {
    code.push(0x8b, 0x44, 0x24, source, 0x89, 0x42, destination);
  }
  code.push(0xb8, 1, 0, 0, 0, 0xc2, 12, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  for (const relocation of relocations)
    stub.add(relocation.offset).writePointer(relocation.pointer);
  keepAlive.push(stub, addRecords, addCount);
  return stub;
})();

patchCall(0x40b267, errorStub);
patchCall(0x40b2bd, loadStub);
patchCall(0x40b2cd, maskStub);
patchCall(0x40b2d6, colorStub);
patchCall(0x40b2ef, colorStub);
patchIndirectCall(0x40b2e2, addStub);
patchIndirectCall(0x40b2fb, addStub);
patchCall(0x40b304, destroySurfaceStub);
patchCall(0x40b320, destroySurfaceContainerStub);

Interceptor.attach(errorStub, {
  onEnter() {
    events += "error=" + hex32(this.context.esp.add(4).readU32()) + ";";
  }
});
Interceptor.attach(loadStub, {
  onEnter() {
    const stack = this.context.esp;
    events += "load=module=" + hex32(stack.add(4).readU32()) +
        ":id=" + hex32(stack.add(8).readU32()) +
        ":result=" + hex32(current.loadResult) + ";";
  }
});
Interceptor.attach(maskStub, {
  onEnter() {
    events += "mask=value=" + hex32(this.context.esp.add(4).readU32()) +
        ":result=a0000000;";
  }
});
Interceptor.attach(colorStub, {
  onEnter() { events += "color=b0000000;"; }
});
Interceptor.attach(destroySurfaceStub, {
  onEnter() { events += "destroysurface;"; }
});
Interceptor.attach(destroySurfaceContainerStub, {
  onEnter() { events += "destroysurfacecontainer;"; }
});

const imageListCreate = new NativeCallback(
    (width, height, flags, initial, grow) => {
      events += "create=" + width + ":" + height + ":" + hex32(flags) +
          ":" + initial + ":" + grow + ";";
      return ptr(current.createResult >>> 0);
    }, "pointer", ["int", "int", "uint", "int", "int"], "stdcall");
const imageListDestroy = new NativeCallback(list => {
  events += "destroyold=" + hexPointer(list) + ";";
  return 1;
}, "int", ["pointer"], "stdcall");
keepAlive.push(imageListCreate, imageListDestroy,
               createStub);

protectPointer(rva(imageListCreateIat));
protectPointer(rva(imageListDestroyIat));
rva(imageListCreateIat).writePointer(imageListCreate);
rva(imageListDestroyIat).writePointer(imageListDestroy);
Interceptor.flush();

const invoker = new NativeFunction(
    address(0x40b19e), "uint",
    ["pointer", "pointer", "int", "uint", "int", "int"],
    "thiscall");
keepAlive.push(invoker);

function snapshot(vector) {
  current = vector;
  events = "";
  createResult.writeU32(vector.createResult >>> 0);
  loadResult.writeU32(vector.loadResult >>> 0);
  const receiver = Memory.alloc(4);
  receiver.writeU32(vector.receiverValue >>> 0);
  addCount.writeU32(0);
  const result = invoker(
      receiver, ptr(vector.module >>> 0), vector.count | 0,
      vector.masked >>> 0, vector.sizeKind | 0, vector.firstResource | 0);
  let addIndex = 0;
  events = events.replace(/destroysurface;/g, () => {
    const record = addRecords.add(addIndex * 16);
    addIndex += 1;
    return "add=list=" + hex32(record.readU32()) +
        ":color=" + hex32(record.add(4).readU32()) +
        ":mask=" + hex32(record.add(8).readU32()) + ";destroysurface;";
  });
  if (addIndex !== addCount.readU32())
    throw new Error("captured add count=" + addCount.readU32() +
        " cleanups=" + addIndex + " events=" + events);
  return "name=" + vector.name + " result=" + hex32(result) +
      " receiver=" + hex32(receiver.readU32()) + " events=" + events;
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


def signed32(value):
  value &= 0xffffffff
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  result = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      result.append({
          "name": row["case"],
          "receiverValue": int(row["receiver_value"], 16),
          "module": int(row["module"], 16),
          "count": signed32(int(row["count"], 16)),
          "masked": int(row["masked"], 16),
          "sizeKind": signed32(int(row["size_kind"], 16)),
          "firstResource": signed32(int(row["first_resource"], 16)),
          "createResult": int(row["create_result"], 16),
          "loadResult": int(row["load_result"], 16),
      })
  return result


def import_iat(path, import_name):
  import pefile
  image = pefile.PE(str(path), fast_load=True)
  image.parse_data_directories(directories=[
      pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for descriptor in image.DIRECTORY_ENTRY_IMPORT:
    for imported in descriptor.imports:
      if imported.name and imported.name.decode("ascii") == import_name:
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise ValueError(import_name + " import is absent")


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

  source = (FRIDA_SOURCE
      .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
      .replace("__IMAGE_LIST_CREATE_IAT__",
               str(import_iat(executable, "ImageList_Create")))
      .replace("__IMAGE_LIST_DESTROY_IAT__",
               str(import_iat(executable, "ImageList_Destroy"))))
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
      raise RuntimeError("icon image-list worker produced no snapshot")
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
  vectors = load_vectors(args.vectors.resolve())
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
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
      "suite": "icon-image-list",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0040B19E"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " icon image-list snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
