#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "text_formatting.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
PROCEDURES = (0x0040E56B, 0x0040FAA0)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function hex8(value) { return (value >>> 0).toString(16).padStart(2, "0"); }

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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function patchCall(callAddress, replacement) {
  Memory.patchCode(address(callAddress), 5, code => {
    code.writeByteArray([0xe8, 0, 0, 0, 0]);
    code.add(1).writeS32(
        replacement.sub(address(callAddress + 5)).toInt32());
  });
}

function makeProcessStub(state) {
  const code = [];
  const relocations = [];
  code.push(0x89, 0x0d, 0, 0, 0, 0);
  relocations.push({offset: 2, pointer: state});
  code.push(0xa1, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(4)});
  code.push(0x8b, 0x54, 0x24, 0x04);
  code.push(0x81, 0xe2, 0xff, 0, 0, 0);
  code.push(0xb9, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state});
  code.push(0x89, 0x94, 0x81, 0x10, 0, 0, 0);
  code.push(0x8b, 0x54, 0x24, 0x08);
  code.push(0x81, 0xe2, 0xff, 0, 0, 0);
  code.push(0x89, 0x94, 0x81, 0x80, 0, 0, 0);
  code.push(0xff, 0x05, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(4)});
  code.push(0xa1, 0, 0, 0, 0);
  relocations.push({offset: code.length - 4, pointer: state.add(8)});
  code.push(0xc2, 0x08, 0x00);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  for (const relocation of relocations)
    stub.add(relocation.offset).writePointer(relocation.pointer);
  keepAlive.push(stub);
  return stub;
}

function makeOrderStub(order, tag) {
  const code = [0xa1, 0, 0, 0, 0, 0xc6, 0x80, 0, 0, 0, 0, tag,
                0xff, 0x05, 0, 0, 0, 0, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writePointer(order);
  stub.add(7).writePointer(order.add(4));
  stub.add(14).writePointer(order);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();
const processState = Memory.alloc(0x200);
const textOrder = Memory.alloc(32);
const processStub = makeProcessStub(processState);
patchCall(0x40e91c, processStub);
patchCall(0x40e974, processStub);
patchCall(0x40e9ac, processStub);
patchCall(0x40e9dd, processStub);
patchCall(0x40faa3, makeOrderStub(textOrder, 1));
patchCall(0x40fab4, makeOrderStub(textOrder, 2));
Interceptor.flush();
keepAlive.push(processState, textOrder);

const functions = {
  0x40e56b: new NativeFunction(address(0x40e56b), "uint",
      ["pointer"], "mscdecl"),
  0x40faa0: new NativeFunction(address(0x40faa0), "void",
      ["pointer", "pointer", "uint", "uint", "uint", "uint", "uint", "uint"],
      "mscdecl"),
};
keepAlive.push(...Object.values(functions));

const buffer = address(0x492e30);
const mode = address(0x492f30);
const fixedLayout = address(0x492f38);

function readOrder() {
  const count = textOrder.readU32();
  let value = "";
  for (let index = 0; index < count; index += 1) {
    const tag = textOrder.add(4 + index).readU8();
    value += tag === 1 ? "begin;" : tag === 2 ? "end;" : hex8(tag) + ";";
  }
  return value;
}

function bufferHex() {
  const bytes = buffer.readByteArray(0x100);
  return Array.from(new Uint8Array(bytes))
      .map(value => value.toString(16).padStart(2, "0")).join("");
}

function pointerToken(vector, index) {
  if ((vector.stringMask & (1 << index)) === 0) return null;
  return vector.strings[0].length === 0 ? 0 : index + 1;
}

function argumentsHex(vector, values) {
  let result = "";
  for (let index = 0; index < values.length; index += 1) {
    const pointer = pointerToken(vector, index);
    result += pointer === null ? hex32(values[index]) : hex32(pointer);
  }
  return result;
}

function snapshot(vector) {
  processState.writeByteArray(new Uint8Array(0x200));
  processState.add(8).writeU32(vector.processResult);
  textOrder.writeByteArray(new Uint8Array(32));
  buffer.writeByteArray(new Uint8Array(0x100).fill(vector.initialByte));
  mode.writeU32(vector.mode);

  const args = vector.arguments.slice();
  let textPointer = null;
  if ((vector.stringMask & 1) !== 0) {
    if (vector.strings[0].length === 0) {
      args[0] = 0;
    } else {
      const bytes = vector.strings[0].slice();
      bytes.push(0);
      textPointer = Memory.alloc(bytes.length);
      textPointer.writeByteArray(bytes);
      args[0] = textPointer.toUInt32();
    }
  }
  const format = Memory.alloc(vector.formatBytes.length + 1);
  format.writeByteArray(vector.formatBytes.concat([0]));

  let result = 0;
  if (vector.operation === 0x40e56b) {
    const argumentBlock = Memory.alloc((args.length + 1) * 4);
    argumentBlock.writePointer(format);
    for (let index = 0; index < args.length; index += 1)
      argumentBlock.add(4 + index * 4).writeU32(args[index]);
    result = functions[vector.operation](argumentBlock) >>> 0;
    for (let index = 0; index < args.length; index += 1)
      args[index] = argumentBlock.add(4 + index * 4).readU32();
  } else {
    functions[vector.operation](
        ptr(0), format, args[0], args[1], args[2], args[3], args[4], args[5]);
  }

  let process = "";
  const count = processState.add(4).readU32();
  const object = processState.readPointer().equals(fixedLayout) ? 1 : 0;
  for (let index = 0; index < count; index += 1) {
    process += "process:object=" + hex32(object) + ":char=" +
        hex8(processState.add(0x10 + index * 4).readU32()) + ":trailing=" +
        hex32(processState.add(0x80 + index * 4).readU32()) + ";";
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " args=" + argumentsHex(vector, args) + " process=" + process +
      " order=" + readOrder() + " buffer=" + bufferHex();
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


def parse_bytes(text):
  return [int(text[index:index + 2], 16)
          for index in range(0, len(text) - 1, 2)]


def load_vectors(path):
  vectors = []
  with path.open(newline="", encoding="utf-8") as stream:
    for row in csv.reader(stream, delimiter="\t"):
      if not row or row[0] == "case":
        continue
      vectors.append({
          "name": row[0],
          "operation": int(row[1], 16),
          "mode": int(row[2], 16),
          "formatBytes": parse_bytes(row[3]),
          "arguments": [int(row[index], 16) for index in range(4, 10)],
          "stringMask": int(row[10], 16),
          "strings": [parse_bytes(row[11])],
          "processResult": int(row[-2], 16),
          "initialByte": int(row[-1], 16),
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
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio="pipe")
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on("message", on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError("text formatting worker produced no snapshot")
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
  parser.add_argument("--case")
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  if args.case:
    vectors = [vector for vector in vectors if vector["name"] == args.case]
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")
  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if args.case:
    prefix = "name=" + args.case + " "
    cxx_rows = [row for row in cxx_rows if row.startswith(prefix)]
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
      "suite": "text-formatting",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [f"0x{operation:08X}" for operation in PROCEDURES],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " text formatting snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
