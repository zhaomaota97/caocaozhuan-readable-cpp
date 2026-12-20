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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_action_layout.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const imports = __IMPORTS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let freeCount = 0;
let firstFree = 0;
let allocationSize = -1;
let messageCalls = 0;
let requestValues = [];
let showCommands = "";
let resizedValues = [];
let clientRectCalls = 0;
let updateRebuilds = [];
let updateInserts = [];
let updateStores = [];
let updateRelayouts = 0;
let updateCount = 0;
let updateSeed = 0;
let updateReplacementsInstalled = false;
let forcedSounds = 0;
let selectionMessageCalls = 0;
let constructionBaseCalls = 0;
let constructionCount = 0;
let constructionValues = [];
let dialogOrder = "";
let dialogObjects = [];
let dialogInstance = 0;
let dialogParent = 0;
let dialogPanel = null;
let dialogDispatches = [];
let dialogEnds = [];
let dialogSelections = [];
let dialogReplacementsInstalled = false;
const allocation = Memory.alloc(0x1000);

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function hex2(value) { return (value & 0xff).toString(16).padStart(2, "0"); }

const allocate = new NativeCallback(size => {
  allocationSize = size >>> 0;
  return allocation;
}, "pointer", ["uint"], "mscdecl");
const freeBlock = new NativeCallback(block => {
  if (freeCount === 0) firstFree = block >>> 0;
  freeCount += 1;
}, "void", ["uint"], "mscdecl");
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  messageCalls += 1;
  if ((message >>> 0) === 0x101d) {
    return (10 + ((wparam & 0xff) * 10)) >>> 0;
  }
  if ((message >>> 0) === 0x101e) {
    resizedValues.push([wparam >>> 0, lparam & 0xffff]);
    return 1;
  }
  if ((message >>> 0) === 0x1009) {
    selectionMessageCalls += 1;
    return current.message_result;
  }
  if ((message >>> 0) === 0x1007) {
    requestValues = [];
    const request = ptr(lparam);
    for (let index = 0; index < 9; index += 1) {
      requestValues.push(request.add(index * 4).readU32());
    }
  }
  return current.message_result;
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");
const widthMethod = new NativeCallback((object, index) => {
  return (10 + ((index & 0xff) * 10)) >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");
const getClientRect = new NativeCallback((window, rectangle) => {
  clientRectCalls += 1;
  ptr(rectangle).writeS32(0);
  ptr(rectangle).add(4).writeS32(0);
  ptr(rectangle).add(8).writeS32(current.client_width);
  ptr(rectangle).add(12).writeS32(0);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const showWindow = new NativeCallback((window, command) => {
  showCommands += String(command);
  return 1;
}, "int", ["pointer", "int"], "stdcall");
function fillUpdateTable() {
  const table = address(0x4b6cf0);
  for (let index = 0; index < updateCount; index += 1) {
    table.add(index * 4).writeU32(
        (updateSeed + index * 3) & 0x1ff);
  }
}
const updateRebuildRecords = new NativeCallback(() => {
  updateRebuilds.push(0xffffffff);
  fillUpdateTable();
  return updateCount;
}, "uint", [], "mscdecl");
const updateRebuildIdentities = new NativeCallback(selector => {
  updateRebuilds.push(selector >>> 0);
  fillUpdateTable();
  return updateCount;
}, "uint", ["uint"], "mscdecl");
const updateInsert = new NativeCallback((object, index, record) => {
  updateInserts.push([index >>> 0,
      ptr(record).sub(address(0x4a1b68)).toUInt32() >>> 0]);
  return 1;
}, "uchar", ["pointer", "uint", "pointer"], "thiscall");
const updateStore = new NativeCallback((object, value, preserve) => {
  updateStores.push(value >>> 0);
}, "void", ["pointer", "uint", "uint"], "thiscall");
const updateRelayout = new NativeCallback(object => {
  updateRelayouts += 1;
}, "void", ["pointer"], "thiscall");
const forcedSound = new NativeCallback((state, sound) => {
  forcedSounds += 1;
}, "void", ["pointer", "int"], "thiscall");
const initializeActionBase = new NativeCallback(object => {
  constructionBaseCalls += 1;
  object.add(0x30).writeU8(0x6b);
  return object;
}, "pointer", ["pointer"], "thiscall");
const assignConstructionLayout = new NativeCallback((object, count, values) => {
  constructionCount = count >>> 0;
  constructionValues = [];
  for (let index = 0; index < constructionCount; index += 1) {
    constructionValues.push(ptr(values).add(index * 4).readU32());
  }
}, "void", ["pointer", "uchar", "pointer"], "thiscall");
const constructDialogPanel = new NativeCallback(object => {
  dialogOrder += "c";
  dialogObjects.push(object);
  return object;
}, "pointer", ["pointer"], "thiscall");
const openDialogPanel = new NativeCallback((object, instance, parent) => {
  dialogOrder += "o";
  dialogObjects.push(object);
  dialogInstance = instance.toUInt32() >>> 0;
  dialogParent = parent.toUInt32() >>> 0;
  return 0;
}, "int", ["pointer", "pointer", "pointer"], "thiscall");
const destroyDialogPanel = new NativeCallback(object => {
  dialogOrder += "d";
  dialogObjects.push(object);
}, "void", ["pointer"], "thiscall");
const dispatchDialogMessage = new NativeCallback(
    (object, window, message, wparam, lparam) => {
  dialogDispatches.push([
    object, window.toUInt32() >>> 0, message >>> 0,
    wparam >>> 0, lparam | 0
  ]);
  return current.message_result | 0;
}, "int", ["pointer", "pointer", "uint", "uint", "int"], "thiscall");
const endDialog = new NativeCallback((window, result) => {
  dialogEnds.push([window.toUInt32() >>> 0, result | 0]);
  return 1;
}, "int", ["pointer", "int"], "stdcall");
const selectDialog = new NativeCallback((object, selector) => {
  dialogSelections.push([object, selector | 0]);
}, "void", ["pointer", "int"], "thiscall");
keepAlive.push(allocate, freeBlock, sendMessage, widthMethod, getClientRect,
               showWindow, updateRebuildRecords, updateRebuildIdentities,
               updateInsert, updateStore, updateRelayout, forcedSound,
               initializeActionBase, assignConstructionLayout,
               constructDialogPanel, openDialogPanel, destroyDialogPanel,
               dispatchDialogMessage, endDialog, selectDialog);
Interceptor.replace(address(0x480fe0), allocate);
Interceptor.replace(address(0x481020), freeBlock);
Interceptor.replace(address(0x4746ad), forcedSound);
function replaceIat(name, replacement) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}
replaceIat("SendMessageA", sendMessage);
replaceIat("GetClientRect", getClientRect);
replaceIat("ShowWindow", showWindow);
replaceIat("EndDialog", endDialog);

const assignArray = new NativeFunction(
    address(0x463cfb), "void", ["pointer", "uchar", "pointer"], "thiscall");
const insertAction = new NativeFunction(
    address(0x463d83), "uchar", ["pointer", "uint", "pointer"], "thiscall");
const relayout = new NativeFunction(
    address(0x4640cd), "void", ["pointer"], "thiscall");
const updatePanel = new NativeFunction(
    address(0x479d12), "void", ["pointer"], "thiscall");
const setSelection = new NativeFunction(
    address(0x47ae51), "void", ["pointer", "int"], "thiscall");
const constructPanel = new NativeFunction(
    address(0x479c45), "pointer", ["pointer"], "thiscall");
const openPanelDialog = new NativeFunction(
    address(0x47af8a), "void", ["pointer", "pointer"], "mscdecl");
const dialogProcedure = new NativeFunction(
    address(0x47ae9c), "int", ["pointer", "uint", "uint", "int"], "stdcall");
keepAlive.push(assignArray, insertAction, relayout, updatePanel, setSelection,
               constructPanel, openPanelDialog, dialogProcedure);

function installUpdateReplacements() {
  if (updateReplacementsInstalled) return;
  Interceptor.replace(address(0x4768c0), updateRebuildRecords);
  Interceptor.replace(address(0x47980d), updateRebuildIdentities);
  Interceptor.replace(address(0x463d83), updateInsert);
  Interceptor.replace(address(0x464d2b), updateStore);
  Interceptor.replace(address(0x4640cd), updateRelayout);
  updateReplacementsInstalled = true;
}

function snapshot(vector) {
  current = vector;
  freeCount = 0;
  firstFree = 0;
  allocationSize = -1;
  messageCalls = 0;
  requestValues = [];
  showCommands = "";
  resizedValues = [];
  clientRectCalls = 0;
  updateRebuilds = [];
  updateInserts = [];
  updateStores = [];
  updateRelayouts = 0;
  forcedSounds = 0;
  selectionMessageCalls = 0;
  constructionBaseCalls = 0;
  constructionCount = 0;
  constructionValues = [];
  dialogOrder = "";
  dialogObjects = [];
  dialogInstance = 0;
  dialogParent = 0;
  dialogPanel = null;
  dialogDispatches = [];
  dialogEnds = [];
  dialogSelections = [];
  const object = Memory.alloc(0x80);
  for (let index = 0; index < 0x80; index += 1) {
    object.add(index).writeU8((index * 7 + 3) & 0xff);
  }

  if (vector.operation === 0x00463CFB) {
    object.add(0x18).writeU32(vector.old_present ? 0x12345678 : 0);
    const values = Memory.alloc(Math.max(4, vector.count * 4));
    for (let index = 0; index < vector.count; index += 1) {
      values.add(index * 4).writeU32(
          (vector.seed + index * 0x01010101) >>> 0);
    }
    assignArray(object, vector.count, values);
    const pointer = object.add(0x18).readU32();
    const allocationValue = allocation.toUInt32() >>> 0;
    let valuesText = "";
    for (let index = 0; index < vector.count; index += 1) {
      valuesText += hex8(allocation.add(index * 4).readU32());
    }
    return "name=" + vector.case + " free=" + freeCount +
        (freeCount ? ":" + hex8(firstFree) : "") +
        " alloc=" + (allocationSize < 0 ? "none" : allocationSize) +
        " count=" + hex2(object.add(0x14).readU8()) +
        " adjacent=" + hex2(object.add(0x15).readU8()) +
        hex2(object.add(0x16).readU8()) + hex2(object.add(0x17).readU8()) +
        " pointer=" + (pointer === 0 ? "none" :
            pointer === allocationValue ? "heap" : "other") +
        " values=" + valuesText;
  }

  if (vector.operation === 0x00463D83) {
    object.add(0x10).writePointer(ptr(vector.object_window));
    const record = 0x004a0000 + ((vector.seed & 0xff) * 0x48);
    const result = insertAction(object, vector.seed >>> 0, ptr(record));
    let requestText = "";
    for (let index = 0; index < requestValues.length; index += 1) {
      requestText += hex8(requestValues[index]);
    }
    return "name=" + vector.case + " calls=" + messageCalls +
        " result=" + (result ? 1 : 0) + " request=" + requestText;
  }

  if (vector.operation === 0x004640CD) {
    const vtable = Memory.alloc(0x20);
    vtable.add(0x14).writePointer(widthMethod);
    object.writePointer(vtable);
    object.add(0x10).writePointer(ptr(vector.object_window));
    object.add(0x14).writeU8(vector.count & 0xff);
    relayout(object);
    let resizeText = "";
    for (let index = 0; index < resizedValues.length; index += 1) {
      if (index) resizeText += ",";
      resizeText += resizedValues[index][0] + ":" + resizedValues[index][1];
    }
    return "name=" + vector.case + " rects=" + clientRectCalls +
        " show=" + showCommands + " resize=" + resizeText;
  }

  if (vector.operation === 0x00479D12) {
    updateCount = vector.count >>> 0;
    updateSeed = vector.seed >>> 0;
    object.add(0x1c).writeU32(vector.object_window >>> 0);
    object.add(0x54).writeU32(vector.old_present >>> 0);
    object.add(0x58).writeU32(vector.message_result >>> 0);
    installUpdateReplacements();
    updatePanel(object);
    let rebuildText = "";
    for (let index = 0; index < updateRebuilds.length; index += 1) {
      if (index) rebuildText += ",";
      rebuildText += hex8(updateRebuilds[index]);
    }
    let insertText = "";
    for (let index = 0; index < updateInserts.length; index += 1) {
      if (index) insertText += ",";
      insertText += updateInserts[index][0] + ":" +
          hex8(updateInserts[index][1]);
    }
    let storeText = "";
    for (let index = 0; index < updateStores.length; index += 1) {
      if (index) storeText += ",";
      storeText += hex8(updateStores[index]);
    }
    return "name=" + vector.case + " rebuild=" + rebuildText +
        " insert=" + insertText + " store=" + storeText +
        " relayout=" + updateRelayouts;
  }

  if (vector.operation === 0x0047AE51) {
    installUpdateReplacements();
    updateCount = vector.count >>> 0;
    updateSeed = vector.seed >>> 0;
    object.add(0x1c).writeU32(vector.object_window >>> 0);
    object.add(0x58).writeU32(vector.old_present >>> 0);
    setSelection(object, vector.message_result | 0);
    let rebuildText = "";
    for (let index = 0; index < updateRebuilds.length; index += 1) {
      if (index) rebuildText += ",";
      rebuildText += hex8(updateRebuilds[index]);
    }
    return "name=" + vector.case + " sound=" + forcedSounds +
        " message=" + selectionMessageCalls +
        " selector=" + hex8(object.add(0x58).readU32()) +
        " rebuild=" + rebuildText +
        " insert=" + updateInserts.length +
        " relayout=" + updateRelayouts;
  }

  if (vector.operation === 0x00479C45) {
    for (let index = 0; index < 0x80; index += 1) {
      object.add(index).writeU8(0xa5);
    }
    Interceptor.replace(address(0x463bad), initializeActionBase);
    Interceptor.replace(address(0x463cfb), assignConstructionLayout);
    const result = constructPanel(object);
    let values = "";
    for (let index = 0; index < constructionValues.length; index += 1) {
      values += hex8(constructionValues[index]);
    }
    return "name=" + vector.case + " return=" +
        (result.equals(object) ? 1 : 0) +
        " base=" + constructionBaseCalls +
        " byte30=" + hex2(object.add(0x30).readU8()) +
        " vtable=" + hex8(object.readU32()) +
        " mode=" + hex8(object.add(0x54).readU32()) +
        " selector=" + hex8(object.add(0x58).readU32()) +
        " selected=" + hex8(object.add(0x1c).readU32()) +
        " count=" + constructionCount + " values=" + values;
  }

  if (vector.operation === 0x0047AF8A) {
    Interceptor.replace(address(0x479c45), constructDialogPanel);
    Interceptor.replace(address(0x479f5f), openDialogPanel);
    Interceptor.replace(address(0x475830), destroyDialogPanel);
    openPanelDialog(ptr(vector.object_window), ptr(vector.old_present));
    let same = dialogObjects.length === 3 ? 1 : 0;
    if (same && (!dialogObjects[0].equals(dialogObjects[1]) ||
        !dialogObjects[1].equals(dialogObjects[2]))) {
      same = 0;
    }
    return "name=" + vector.case + " order=" + dialogOrder +
        " objects=" + dialogObjects.length + " same=" + same +
        " instance=" + hex8(dialogInstance) +
        " parent=" + hex8(dialogParent);
  }

  if (vector.operation === 0x0047AE9C) {
    if (!dialogReplacementsInstalled) {
      Interceptor.replace(address(0x47ae51), selectDialog);
      dialogReplacementsInstalled = true;
    }
    dialogPanel = object;
    const vtable = Memory.alloc(0x40);
    vtable.add(0x24).writePointer(dispatchDialogMessage);
    object.writePointer(vtable);
    address(0x4b7510).writePointer(
        vector.client_width ? object : ptr(0));
    const lparam = vector.count === 0x110
        ? object.toUInt32() >>> 0 : vector.seed >>> 0;
    const result = dialogProcedure(
        ptr(vector.object_window), vector.count >>> 0,
        vector.old_present >>> 0, lparam);
    const global = address(0x4b7510).readPointer();
    let dispatchText = "";
    for (let index = 0; index < dialogDispatches.length; index += 1) {
      if (index) dispatchText += ",";
      const call = dialogDispatches[index];
      dispatchText += call[0].equals(dialogPanel) ? "p:" : "o:";
      dispatchText += hex8(call[1]) + ":" + hex8(call[2]) + ":" +
          hex8(call[3]) + ":" + hex8(call[4]);
    }
    let endText = "";
    for (let index = 0; index < dialogEnds.length; index += 1) {
      if (index) endText += ",";
      endText += hex8(dialogEnds[index][0]) + ":" +
          hex8(dialogEnds[index][1]);
    }
    let selectionText = "";
    for (let index = 0; index < dialogSelections.length; index += 1) {
      if (index) selectionText += ",";
      selectionText += dialogSelections[index][0].equals(dialogPanel) ? "p" : "o";
      selectionText += ":" + hex8(dialogSelections[index][1]);
    }
    return "name=" + vector.case + " result=" + hex8(result) +
        " global=" + (global.isNull() ? "none" :
            global.equals(dialogPanel) ? "panel" : "other") +
        " dispatch=" + dispatchText + " end=" + endText +
        " select=" + selectionText;
  }

  throw new Error("unknown action layout operation");
}

send({ done: true, rows: vectors.map(snapshot) });
"""


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in modules["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def parse_hex(text):
  value = int(text, 16)
  return value - 0x100000000 if value & 0x80000000 else value


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  return [{
      "case": row["case"],
      "operation": int(row["operation"], 16),
      "object_window": int(row["object_window"], 16),
      "old_present": int(row["old_present"], 16),
      "count": int(row["count"], 16),
      "seed": int(row["seed"], 16),
      "message_result": parse_hex(row["message_result"]),
      "client_width": parse_hex(row["client_width"]),
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


def run_native(vectors, executable, working_directory, imports):
  finished = threading.Event()
  rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or message.get("description", ""))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  source = (FRIDA_SOURCE
            .replace("__VECTORS__", json.dumps(vectors, separators=(",", ":")))
            .replace("__IMPORTS__", json.dumps(imports, separators=(",", ":"))))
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
      raise RuntimeError("action layout worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return rows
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
  vector_path = args.vectors.resolve()
  vectors = load_vectors(vector_path)
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  imports = {
      name: find_import_iat(executable, name)
      for name in ("SendMessageA", "GetClientRect", "ShowWindow", "EndDialog")
  }
  native_rows = run_native(
      vectors, executable, working_directory, imports)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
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
      print("row count mismatch")
    return 1

  output_digest = hashlib.sha256(
      ("\n".join(cxx_rows) + "\n").encode("utf-8")).hexdigest()
  report = {
      "schemaVersion": 1,
      "suite": "native-action-layout",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [
          "0x00463CFB", "0x00463D83", "0x004640CD", "0x00479D12",
          "0x0047AE51", "0x00479C45", "0x0047AF8A", "0x0047AE9C"
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action layout snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
