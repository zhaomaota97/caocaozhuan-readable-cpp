#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import struct
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "thread_lifecycle.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const globalThreadObject = moduleBase.add(0x4b7558 - 0x400000);
let currentVector = null;
let currentObject = null;
let pumpIndex = 0;
let runningPollIndex = 0;
let events = [];

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function asU32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}

function recordEvent(operation, argument0, argument1, result) {
  events.push({
    operation: operation >>> 0,
    argument0: argument0 >>> 0,
    argument1: argument1 >>> 0,
    result: result >>> 0
  });
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);

  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const createThreadReplacement = new NativeCallback(
    (_attributes, _stackSize, start, _parameter, flags, threadId) => {
      threadId.writeU32(currentVector.threadId >>> 0);
      recordEvent(1, flags, asU32(start), currentVector.handle);
      return ptr(currentVector.handle >>> 0);
    }, "pointer",
    ["pointer", "uint", "pointer", "pointer", "uint", "pointer"], "stdcall");
const priorityReplacement = new NativeCallback((handle, priority) => {
  recordEvent(2, asU32(handle), priority, currentVector.priorityResult);
  return currentVector.priorityResult;
}, "int", ["pointer", "int"], "stdcall");
const getExitCodeReplacement = new NativeCallback((handle, output) => {
  const value = currentVector.runningPolls > 0
      ? (runningPollIndex < currentVector.runningPolls
             ? currentVector.exitCode : 0)
      : currentVector.exitCode;
  runningPollIndex += 1;
  output.writeU32(value >>> 0);
  recordEvent(3, asU32(handle), value, 1);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const suspendReplacement = new NativeCallback((handle) => {
  recordEvent(4, asU32(handle), 0, currentVector.suspendResult);
  return currentVector.suspendResult;
}, "uint", ["pointer"], "stdcall");
const resumeReplacement = new NativeCallback((handle) => {
  recordEvent(5, asU32(handle), 0, currentVector.resumeResult);
  return currentVector.resumeResult;
}, "uint", ["pointer"], "stdcall");
const terminateReplacement = new NativeCallback((handle, exitCode) => {
  recordEvent(6, asU32(handle), exitCode, currentVector.terminateResult);
  return currentVector.terminateResult;
}, "int", ["pointer", "uint"], "stdcall");
const exitThreadReplacement = new NativeCallback((exitCode) => {
  recordEvent(8, exitCode, 0, 0);
}, "void", ["uint"], "stdcall");
keepAlive.push(createThreadReplacement, priorityReplacement,
               getExitCodeReplacement, suspendReplacement,
               resumeReplacement, terminateReplacement,
               exitThreadReplacement);

const appendCleanupReplacement = new NativeCallback((callback) => {
  recordEvent(9, asU32(callback), 0, 0);
  return 0;
}, "int", ["uint"], "mscdecl");
const stringCopyReplacement = new NativeCallback((destination, _source) => {
  destination.writeUtf8String("thread-fixture.dat");
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const createFileReplacement = new NativeCallback(
    (_name, _access, _share, _security, _disposition, _flags, _template) => {
      recordEvent(10, currentVector.argument0, 0, currentVector.handle);
      return ptr(currentVector.handle >>> 0);
    }, "pointer",
    ["pointer", "uint", "uint", "pointer", "uint", "uint", "pointer"],
    "stdcall");
const readFileReplacement = new NativeCallback(
    (handle, _buffer, bytes, transferred, _overlapped) => {
      transferred.writeU32(currentVector.fileReadResult >>> 0);
      recordEvent(11, asU32(handle), asU32(_buffer), currentVector.fileReadResult);
      return 1;
    }, "int", ["pointer", "pointer", "uint", "pointer", "pointer"],
    "stdcall");
const closeHandleReplacement = new NativeCallback((handle) => {
  recordEvent(12, asU32(handle), 0, currentVector.fileCloseResult);
  return currentVector.fileCloseResult;
}, "int", ["pointer"], "stdcall");
const cleanupWrapperReplacement = new NativeCallback(() => {
  recordEvent(9, 0x47c638, 0, 0);
}, "void", [], "mscdecl");
const openDataReplacement = new NativeCallback((self, _source, _mode) => {
  self.writeU32(currentVector.fileOpenResult !== 0
                    ? (currentVector.handle >>> 0) : 0);
  recordEvent(10, currentVector.argument0, 0, currentVector.handle);
  return currentVector.fileOpenResult;
}, "int", ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(appendCleanupReplacement, stringCopyReplacement,
               createFileReplacement, readFileReplacement,
               closeHandleReplacement, cleanupWrapperReplacement,
               openDataReplacement);

function replaceIat(name, replacement) {
  const address = moduleBase.add(iat[name]);
  Memory.protect(address, Process.pointerSize, "rw-");
  address.writePointer(replacement);
}

function pumpOnce() {
  const field = currentObject.add(currentVector.pumpField);
  const value = field.readU32();
  recordEvent(7, pumpIndex, value, 0);
  pumpIndex += 1;
  if (currentVector.pumpMode === 1) {
    currentObject.writeU32(0);
  } else if (currentVector.pumpMode === 2) {
    currentObject.add(0x10).writeU32(0);
  } else if (currentVector.pumpMode === 3) {
    currentObject.add(0x14).writeU32(1);
  } else if (currentVector.pumpMode === 4) {
    currentObject.writeU32(0);
  }
}

const peekMessageReplacement = new NativeCallback(
    (_message, _window, _minimum, _maximum, _remove) => {
      pumpOnce();
      return 0;
    }, "int", ["pointer", "pointer", "uint", "uint", "uint"], "stdcall");
keepAlive.push(peekMessageReplacement);
const mapLookupReplacement = new NativeCallback((_object) => {
  return ptr(currentVector.argument1 >>> 0);
}, "pointer", ["pointer"], "mscdecl");
keepAlive.push(mapLookupReplacement);

let hooksInstalled = false;

function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) {
    code.push(0xc3);
  } else {
    code.push(0xc2, 0, 0);
  }
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) {
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  }
  keepAlive.push(stub);
  return stub;
}

function installTestHooks() {
  if (hooksInstalled) return;
  hooksInstalled = true;
  replaceIat("CreateThread", createThreadReplacement);
  replaceIat("SetThreadPriority", priorityReplacement);
  replaceIat("GetExitCodeThread", getExitCodeReplacement);
  replaceIat("SuspendThread", suspendReplacement);
  replaceIat("ResumeThread", resumeReplacement);
  replaceIat("TerminateThread", terminateReplacement);
  replaceIat("ExitThread", exitThreadReplacement);
  replaceIat("PeekMessageA", peekMessageReplacement);
  const patchIatAddress = (rva, replacement) => {
    const address = moduleBase.add(rva);
    Memory.protect(address, Process.pointerSize, "rw-");
    address.writePointer(replacement);
  };
  patchIatAddress(iat.CreateFileA, createFileReplacement);
  patchIatAddress(iat.ReadFile, readFileReplacement);
  patchIatAddress(iat.CloseHandle, closeHandleReplacement);
  const replaceCode = (address, replacement) => {
    const target = moduleBase.add(address - 0x400000);
    const destination = ptr(replacement);
    Memory.patchCode(target, 5, cursor => {
      cursor.writeU8(0xe9);
      cursor.add(1).writeS32(destination.sub(target.add(5)).toInt32());
    });
  };
  replaceCode(0x47c626, cleanupWrapperReplacement);
  replaceCode(0x418f5c, openDataReplacement);
  Interceptor.replace(
      moduleBase.add(0x40e090 - 0x400000),
      makeThiscallCallbackWrapper(mapLookupReplacement, 0));
}

function makeThiscallWrapper(address, stackArguments) {
  let code;
  let callOffset;
  if (stackArguments === 0) {
    code = [0x55, 0x89, 0xe5, 0x8b, 0x4d, 0x08, 0xe8, 0, 0, 0, 0,
            0xc9, 0xc2, 0x04, 0x00];
    callOffset = 6;
  } else if (stackArguments === 1) {
    code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x0c, 0x8b, 0x4d, 0x08,
            0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x08, 0x00];
    callOffset = 9;
  } else if (stackArguments === 2) {
    code = [0x55, 0x89, 0xe5, 0xff, 0x75, 0x10, 0xff, 0x75, 0x0c,
            0x8b, 0x4d, 0x08, 0xe8, 0, 0, 0, 0, 0xc9, 0xc2, 0x0c, 0x00];
    callOffset = 12;
  } else {
    throw new Error("unsupported thiscall stack argument count");
  }
  const trampoline = Memory.alloc(64);
  keepAlive.push(trampoline);
  Memory.patchCode(trampoline, code.length, cursor => {
    cursor.writeByteArray(code);
  });
  const nextInstruction = trampoline.add(callOffset + 5);
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(target.sub(nextInstruction).toInt32());
  const argumentTypes = ["pointer"];
  for (let index = 0; index < stackArguments; index += 1) {
    argumentTypes.push("uint32");
  }
  return new NativeFunction(trampoline, "uint32", argumentTypes, "stdcall");
}

const calls = {
  0x44c2e3: { fn: makeThiscallWrapper(0x44c2e3, 1), voidResult: true },
  0x44c36b: { fn: makeThiscallWrapper(0x44c36b, 0), voidResult: true },
  0x47c2aa: { fn: makeThiscallWrapper(0x47c2aa, 2), voidResult: true },
  0x47c2ff: { fn: makeThiscallWrapper(0x47c2ff, 1), voidResult: true },
  0x47c32a: { fn: makeThiscallWrapper(0x47c32a, 0), voidResult: false },
  0x47c368: { fn: makeThiscallWrapper(0x47c368, 0), voidResult: true },
  0x47c39a: { fn: makeThiscallWrapper(0x47c39a, 0), voidResult: true },
  0x47c3cc: { fn: makeThiscallWrapper(0x47c3cc, 0), voidResult: true },
  0x47c434: { fn: makeThiscallWrapper(0x47c434, 0), voidResult: true },
  0x47c468: { fn: makeThiscallWrapper(0x47c468, 0), voidResult: true },
  0x47c4a5: { fn: makeThiscallWrapper(0x47c4a5, 1), voidResult: true },
  0x47c4da: { fn: makeThiscallWrapper(0x47c4da, 0), voidResult: false },
  0x47c521: { fn: makeThiscallWrapper(0x47c521, 0), voidResult: false },
  0x47c534: { fn: makeThiscallWrapper(0x47c534, 0), voidResult: false },
  0x47c545: { fn: makeThiscallWrapper(0x47c545, 0), voidResult: false },
  0x47c556: { fn: makeThiscallWrapper(0x47c556, 0), voidResult: false },
  0x47c567: { fn: makeThiscallWrapper(0x47c567, 1), voidResult: true },
  0x47c57d: { fn: makeThiscallWrapper(0x47c57d, 1), voidResult: true },
  0x47c593: { fn: makeThiscallWrapper(0x47c593, 1), voidResult: true },
  0x47c5a9: { fn: makeThiscallWrapper(0x47c5a9, 0), voidResult: true },
  0x47c5b4: { fn: makeThiscallWrapper(0x47c5b4, 2), voidResult: false },
  0x47c608: { fn: new NativeFunction(moduleBase.add(0x47c608 - 0x400000),
                                    "void", [], "mscdecl"), voidResult: true },
  0x47c617: { fn: new NativeFunction(moduleBase.add(0x47c617 - 0x400000),
                                    "void", [], "mscdecl"), voidResult: true },
  0x47c626: { fn: new NativeFunction(moduleBase.add(0x47c626 - 0x400000),
                                    "void", [], "mscdecl"), voidResult: true },
  0x47c647: { fn: new NativeFunction(moduleBase.add(0x47c647 - 0x400000),
                                    "uint32", ["uint32"], "stdcall"),
              voidResult: false },
  0x47c66b: { fn: new NativeFunction(moduleBase.add(0x47c66b - 0x400000),
                                    "uint32", [], "mscdecl"),
              voidResult: false },
};

function crc32(bytes) {
  let crc = 0xffffffff;
  for (let index = 0; index < bytes.length; index += 1) {
    crc ^= bytes[index];
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function formatEvents() {
  if (events.length === 0) return "none";
  return events.map(event => hex8(event.operation) + ":" +
                           hex8(event.argument0) + ":" +
                           hex8(event.argument1) + ":" +
                           hex8(event.result)).join(",");
}

function invoke(vector, object) {
  const call = calls[vector.address];
  if (!call) throw new Error("unsupported function address");
  let result;
  if (vector.address === 0x47c2aa) {
    result = call.fn(object, vector.argument0, vector.argument1);
  } else if (vector.address === 0x44c2e3) {
    result = call.fn(object, vector.argument0);
  } else if (vector.address === 0x47c5b4) {
    result = call.fn(object, vector.argument0, vector.argument1);
  } else if (vector.address === 0x47c647) {
    result = call.fn(0);
  } else if (vector.address === 0x47c608 ||
             vector.address === 0x47c617 ||
             vector.address === 0x47c626 ||
             vector.address === 0x47c66b) {
    result = call.fn();
  } else if (vector.address === 0x47c2ff ||
             vector.address === 0x47c4a5 ||
             vector.address === 0x47c567 ||
             vector.address === 0x47c57d ||
             vector.address === 0x47c593) {
    result = call.fn(object, vector.argument0);
  } else {
    result = call.fn(object);
  }
  if (vector.address === 0x47c4da) {
    return (result >>> 0) === object.toUInt32() ? 0 : 1;
  }
  return call.voidResult ? 0 : (result >>> 0);
}

function snapshot(vector) {
  currentVector = vector;
  const usesGlobalObject = vector.address === 0x47c608 ||
                           vector.address === 0x47c617 ||
                           vector.address === 0x47c626 ||
                           vector.address === 0x47c647 ||
                           vector.address === 0x47c66b ||
                           vector.address === 0x44c36b;
  currentObject = usesGlobalObject ? globalThreadObject : Memory.alloc(0x40);
  currentObject.writeByteArray(vector.initial);
  if (vector.address === 0x44c2e3) {
    globalThreadObject.writeByteArray(new Uint8Array(0x40));
    const filename = moduleBase.add(0x48e1f0 - 0x400000);
    const selection = moduleBase.add(0x48baec - 0x400000);
    Memory.protect(filename, 8, "rw-");
    Memory.protect(selection, 4, "rw-");
    filename.writeByteArray(new Uint8Array([
      0x48, 0x4d, 0x30, 0x30, 0x2e, 0x45, 0x35, 0x00
    ]));
    selection.writeU32(0xffffffff);
  }
  events = [];
  pumpIndex = 0;
  runningPollIndex = 0;
  const result = invoke(vector, currentObject);
  if (vector.address === 0x44c2e3) {
    const filename = moduleBase.add(0x48e1f0 - 0x400000);
    recordEvent(14, currentObject.readU8(), 0, filename.readU32());
    recordEvent(15, filename.add(4).readU32(),
                moduleBase.add(0x48baec - 0x400000).readU32(), 0);
  }
  const objectBytes = new Uint8Array(currentObject.readByteArray(0x40));
  return "name=" + vector.name + " result=" + hex8(result) +
         " object=" + hex8(crc32(objectBytes)) +
         " events=" + formatEvents();
}

Interceptor.attach(moduleBase.add(0x483bc0 - 0x400000), {
  onEnter() {
    try {
      installTestHooks();
      send({ rows: vectors.map(snapshot), done: true });
    } catch (error) {
      send({ error: String(error && error.stack || error) +
                     " during " + (currentVector && currentVector.name) });
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def parse_hex(text):
    raw = text[2:] if text.lower().startswith("0x") else text
    return int(raw, 16)


def parse_initial(text):
    result = bytearray(0x40)
    if text:
        for item in text.split(","):
            offset_text, value_text = item.replace("=", ":").split(":", 1)
            offset = parse_hex(offset_text)
            value = parse_hex(value_text)
            if offset % 4 or offset > 0x3C:
                raise ValueError("invalid initial-object offset: " + item)
            struct.pack_into("<I", result, offset, value)
    return list(result)


def load_vectors(path):
    rows = []
    with path.open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            rows.append({
                "name": row["case"],
                "address": parse_hex(row["address"]),
                "argc": parse_hex(row["argc"]),
                "argument0": parse_hex(row["argument0"]),
                "argument1": parse_hex(row["argument1"]),
                "handle": parse_hex(row["handle"]),
                "threadId": parse_hex(row["thread_id"]),
                "exitCode": parse_hex(row["exit_code"]),
                "priorityResult": parse_hex(row["priority_result"]),
                "suspendResult": parse_hex(row["suspend_result"]),
                "resumeResult": parse_hex(row["resume_result"]),
                "terminateResult": parse_hex(row["terminate_result"]),
                "pumpField": parse_hex(row["pump_field"]),
                "pumpMode": parse_hex(row["pump_mode"]),
                "initial": parse_initial(row["initial"]),
            })
            rows[-1].update({
                "fileReadResult": parse_hex(
                    row.get("file_read_result") or "0x384000"),
                "fileCloseResult": parse_hex(
                    row.get("file_close_result") or "0x1"),
                "fileOpenResult": parse_hex(
                    row.get("file_open_result") or "0x1"),
                "runningPolls": parse_hex(
                    row.get("running_polls") or "0x0"),
            })
    if not rows:
        raise ValueError("differential vector file is empty")
    return rows


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
    for module in data["modules"]:
        if module["file"] == "Ekd5.exe":
            return module["sha256"]
    raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]]
    )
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
            errors.append(message.get("description", "native worker failed"))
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

    import_names = (
        "CreateThread", "SetThreadPriority", "GetExitCodeThread",
        "SuspendThread", "ResumeThread", "TerminateThread", "ExitThread",
        "PeekMessageA",
    )
    import_names += ("CreateFileA", "ReadFile", "CloseHandle")
    iat = {name: find_import_iat(executable, name) for name in import_names}
    source = (FRIDA_SOURCE
              .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
              .replace("__IAT__", json.dumps(iat, separators=(",", ":"))))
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
        if not finished.wait(60):
            raise RuntimeError("thread-lifecycle worker produced no snapshot")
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
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vector_path = args.vectors.resolve()
    vectors = load_vectors(vector_path)
    digest = sha256(executable)
    if digest != load_reference_digest():
        raise ValueError("Ekd5.exe digest does not match the reference manifest")

    completed = subprocess.run(
        [str(probe), str(vector_path)], check=True, capture_output=True,
        text=True, encoding="utf-8")
    cxx_rows = completed.stdout.splitlines()
    native_rows = run_native(vectors, executable, working_directory)
    if cxx_rows != native_rows:
        for index, (cxx, native) in enumerate(zip(cxx_rows, native_rows)):
            if cxx != native:
                print(f"mismatch at row {index}: C++={cxx!r} native={native!r}")
                break
        if len(cxx_rows) != len(native_rows):
            print(f"row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}")
        return 1

    output_digest = hashlib.sha256(
        ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
    report = {
        "schemaVersion": 1,
        "suite": "thread-lifecycle",
        "nativeImage": "Ekd5.exe",
        "nativeImageSha256": digest,
        "cxxProbeSha256": sha256(probe),
        "vectorCount": len(vectors),
        "objectBytes": 0x40,
        "outputSha256": output_digest,
        "functions": [
            "0x0044C2E3",
            "0x0044C36B",
            "0x0047C2AA", "0x0047C2FF", "0x0047C32A", "0x0047C368",
            "0x0047C39A", "0x0047C3CC", "0x0047C434", "0x0047C468",
            "0x0047C4A5", "0x0047C4DA", "0x0047C521",
            "0x0047C534", "0x0047C545", "0x0047C556", "0x0047C567",
            "0x0047C57D", "0x0047C593", "0x0047C5A9",
            "0x0047C5B4", "0x0047C608", "0x0047C617", "0x0047C626",
            "0x0047C647", "0x0047C66B",
        ],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + "\n",
                               encoding="utf-8")
    print(f"PASS: {len(vectors)} thread-lifecycle snapshots match")
    print("output sha256: " + output_digest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
