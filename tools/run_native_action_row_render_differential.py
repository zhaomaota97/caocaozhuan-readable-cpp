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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_action_row_render.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
const nameSource = Memory.allocUtf8String("Hero");
const classSource = Memory.allocUtf8String("Caval");
let current = null;
let events = "";
let activeTextColor = 0;
let lastClass = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex8(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function event(value) { events += value; }
function widthFor(column) {
  return (current.width_seed + (column >>> 0) * 5) >>> 0;
}
function styleFor(column) {
  return (current.style_seed >>> ((column * 2) & 31)) & 3;
}
function attributeFor(column) {
  return [2, 3, 4, 1, 5][column - 6];
}
function hexText(text) {
  let result = "";
  for (let index = 0; index < text.length; index += 1) {
    result += (text.charCodeAt(index) & 0xff).toString(16).padStart(2, "0");
  }
  return result;
}

const queryIdentity = new NativeCallback((object, index) => {
  event("q:" + hex8(index) + "/");
  return current.identity >>> 0;
}, "uint", ["pointer", "int"], "thiscall");
const findUnit = new NativeCallback(record => {
  event("f:" + hex8(current.unit_index) + "/");
  return current.unit_index & 0xff;
}, "uchar", ["pointer"], "thiscall");
const prepareRow = new NativeCallback((object, row) => {
  event("p/");
}, "void", ["pointer", "pointer"], "thiscall");
const recordClass = new NativeCallback(record => {
  event("b:0000002b/");
  lastClass = 3;
  return 3;
}, "uchar", ["pointer"], "thiscall");
const recordLevel = new NativeCallback(record => {
  event("b:0000002c/");
  return 12;
}, "uchar", ["pointer"], "thiscall");
const recordExperience = new NativeCallback(record => {
  event("b:0000002d/");
  return current.experience & 0xff;
}, "uchar", ["pointer"], "thiscall");
const recordFlag = new NativeCallback((record, mask) => {
  event("g:" + hex8(mask) + "/");
  return current.flag_result & 0xff;
}, "uchar", ["pointer", "uint"], "thiscall");
const recordIdentity = new NativeCallback(record => {
  event("i:" + hex8(current.record_identity) + "/");
  return current.record_identity & 0xffff;
}, "uint", ["pointer"], "thiscall");
const threshold = new NativeCallback((value, limit) => {
  event("t:" + hex8(value) + ":" + hex8(limit) + "/");
  return current.threshold_result >>> 0;
}, "uint", ["uint", "uint"], "mscdecl");
const score500 = new NativeCallback(record => {
  event("s:00000004/");
  return (current.action_score_seed + 0) >>> 0;
}, "uint", ["pointer"], "thiscall");
const score250 = new NativeCallback(record => {
  event("s:00000005/");
  return (current.action_score_seed + 3) >>> 0;
}, "uint", ["pointer"], "thiscall");
const actionAttack = new NativeCallback(record => {
  event("a:00000006/");
  return (current.action_stat_seed + 6) >>> 0;
}, "uint", ["pointer"], "thiscall");
const actionSpirit = new NativeCallback(record => {
  event("a:00000007/");
  return (current.action_stat_seed + 7) >>> 0;
}, "uint", ["pointer"], "thiscall");
const actionDefense = new NativeCallback(record => {
  event("a:00000008/");
  return (current.action_stat_seed + 8) >>> 0;
}, "uint", ["pointer"], "thiscall");
const actionBurst = new NativeCallback(record => {
  event("a:00000009/");
  return (current.action_stat_seed + 9) >>> 0;
}, "uint", ["pointer"], "thiscall");
const actionMorale = new NativeCallback(record => {
  event("a:0000000a/");
  return (current.action_stat_seed + 10) >>> 0;
}, "uint", ["pointer"], "thiscall");
const hpValue = new NativeCallback(record => {
  event("v:00000004/");
  return current.hp >>> 0;
}, "uint", ["pointer"], "thiscall");
const mpValue = new NativeCallback(record => {
  event("v:00000005/");
  return current.mp >>> 0;
}, "uint", ["pointer"], "thiscall");
const attackAttribute = new NativeCallback(record => {
  event("h:00000006/");
  return attributeFor(6);
}, "uchar", ["pointer"], "thiscall");
const spiritAttribute = new NativeCallback(record => {
  event("h:00000007/");
  return attributeFor(7);
}, "uchar", ["pointer"], "thiscall");
const defenseAttribute = new NativeCallback(record => {
  event("h:00000008/");
  return attributeFor(8);
}, "uchar", ["pointer"], "thiscall");
const burstAttribute = new NativeCallback(record => {
  event("h:00000009/");
  return attributeFor(9);
}, "uchar", ["pointer"], "thiscall");
const moraleAttribute = new NativeCallback(record => {
  event("h:0000000a/");
  return attributeFor(10);
}, "uchar", ["pointer"], "thiscall");
const attackStat = new NativeCallback(record => {
  event("u:00000006/");
  return (current.unit_stat_seed + 6) >>> 0;
}, "uint", ["pointer"], "thiscall");
const spiritStat = new NativeCallback(record => {
  event("u:00000007/");
  return (current.unit_stat_seed + 7) >>> 0;
}, "uint", ["pointer"], "thiscall");
const defenseStat = new NativeCallback(record => {
  event("u:00000008/");
  return (current.unit_stat_seed + 8) >>> 0;
}, "uint", ["pointer"], "thiscall");
const burstStat = new NativeCallback(record => {
  event("u:00000009/");
  return (current.unit_stat_seed + 9) >>> 0;
}, "uint", ["pointer"], "thiscall");
const moraleStat = new NativeCallback(record => {
  event("u:0000000a/");
  return (current.unit_stat_seed + 10) >>> 0;
}, "uint", ["pointer"], "thiscall");
const nondigitName = new NativeCallback(record => {
  event("n/");
  return nameSource;
}, "pointer", ["pointer"], "thiscall");
const copyString = new NativeCallback((output, source) => {
  const sourceValue = ptr(source);
  let text = null;
  if (sourceValue.equals(classSource)) {
    event("c:" + hex8(lastClass) + "/");
    text = "Caval";
  } else if (sourceValue.equals(nameSource)) {
    text = "Hero";
  } else {
    throw new Error("unexpected native string source " + sourceValue);
  }
  for (let index = 0; index < text.length; index += 1) {
    ptr(output).add(index).writeU8(text.charCodeAt(index) & 0xff);
  }
  ptr(output).add(text.length).writeU8(0);
  return output;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const copyFixedString = new NativeCallback((output, source) => {
  event("x/");
  const text = ptr(source).readUtf8String();
  for (let index = 0; index < text.length; index += 1) {
    ptr(output).add(index).writeU8(text.charCodeAt(index) & 0xff);
  }
  ptr(output).add(text.length).writeU8(0);
  return output;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const drawActionText = new NativeCallback((object, row, text, rectangleWidget,
    flags) => {
  let shadow = 0xffffffff;
  if (activeTextColor !== 0x00ffffff) {
    shadow = ptr(object).add(0x3c).readU32() === 0x01000015
        ? 0x01000013 : 0x00ffffff;
  }
  const rectangle = ptr(rectangleWidget);
  event("d:" + hexText(ptr(text).readUtf8String()) + ":" + hex8(flags) +
      ":" + hex8(rectangle.readS32()) +
      ":" + hex8(rectangle.add(4).readS32()) +
      ":" + hex8(rectangle.add(8).readS32()) +
      ":" + hex8(rectangle.add(12).readS32()) +
      ":" + hex8(activeTextColor) + ":" + hex8(shadow) + "/");
}, "void", ["pointer", "pointer", "pointer", "pointer", "uint"], "thiscall");
const setTextColor = new NativeCallback((deviceContext, color) => {
  event("z:" + hex8(color) + "/");
  const previous = activeTextColor;
  activeTextColor = color >>> 0;
  return previous >>> 0;
}, "uint", ["pointer", "uint"], "stdcall");
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if ((message >>> 0) === 0x102c) {
    event("m:102c:" + hex8(wparam) + "/");
    return current.selected ? 2 : 1;
  }
  if ((message >>> 0) === 0x1019) {
    const style = ptr(lparam);
    const column = wparam >>> 0;
    const value = styleFor(column);
    style.add(4).writeU32(value);
    event("m:1019:" + hex8(column) + ":" + hex8(style.readU32()) +
        ":" + hex8(value) + "/");
    return 1;
  }
  if ((message >>> 0) === 0x101d) {
    const column = wparam >>> 0;
    event("m:101d:" + hex8(column) + "/");
    return widthFor(column);
  }
  throw new Error("unexpected action-row message " + hex8(message));
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

keepAlive.push(queryIdentity, findUnit, prepareRow, recordClass, recordLevel,
    recordExperience, recordFlag, recordIdentity, threshold, score500, score250,
    actionAttack, actionSpirit, actionDefense, actionBurst, actionMorale,
    hpValue, mpValue, attackAttribute, spiritAttribute, defenseAttribute,
    burstAttribute, moraleAttribute, attackStat, spiritStat, defenseStat,
    burstStat, moraleStat, nondigitName, copyString, copyFixedString,
    drawActionText, setTextColor, sendMessage);

const replacements = [
  [0x00463f9c, queryIdentity], [0x00477adc, findUnit],
  [0x00406610, recordClass], [0x004065d0, recordLevel],
  [0x00406650, recordExperience], [0x004066e0, recordFlag],
  [0x00409500, recordIdentity], [0x00468c7d, threshold],
  [0x0040721b, score500], [0x0040724a, score250],
  [0x00407126, actionAttack], [0x00407188, actionSpirit],
  [0x00407157, actionDefense], [0x004071b9, actionBurst],
  [0x004071ea, actionMorale], [0x00472c90, hpValue],
  [0x00472840, mpValue], [0x0041df90, attackAttribute],
  [0x0041dfd0, spiritAttribute], [0x0041dfb0, defenseAttribute],
  [0x0041dff0, burstAttribute], [0x0041e010, moraleAttribute],
  [0x0043f4fe, attackStat], [0x0043f5e3, spiritStat],
  [0x0043f595, defenseStat], [0x0043f631, burstStat],
  [0x0043f67f, moraleStat], [0x00407757, nondigitName],
  [0x0047fc7d, copyString], [0x00481190, copyFixedString],
  [0x00464d62, drawActionText],
];
for (const [rva, replacement] of replacements) {
  Interceptor.replace(address(rva), replacement);
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}
replaceIat("SendMessageA", sendMessage);
replaceIat("SetTextColor", setTextColor);

const classTable = address(0x0048bea8);
Memory.protect(classTable, 0x400, "rw-");
for (let index = 0; index < 0x100; index += 1) {
  classTable.add(index * 4).writePointer(classSource);
}
const renderRow = new NativeFunction(
    address(0x0047a64f), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(renderRow);

function snapshot(vector) {
  current = vector;
  events = "";
  activeTextColor = 0x00112233;
  lastClass = 0;

  const object = Memory.alloc(0x60);
  const row = Memory.alloc(0x2c);
  const vtable = Memory.alloc(0x20);
  const columns = Memory.alloc(11 * 4);
  for (let index = 0; index < 11; index += 1) {
    columns.add(index * 4).writeU32(index);
  }
  vtable.add(0x18).writePointer(prepareRow);
  object.writePointer(vtable);
  object.add(0x10).writePointer(ptr(0x7000));
  object.add(0x14).writeU8(11);
  object.add(0x18).writePointer(columns);
  object.add(0x3c).writeU32(vector.special_window >>> 0);
  row.add(0x08).writeS32(9);
  row.add(0x18).writePointer(ptr(0x6000));
  row.add(0x1c).writeS32(vector.left | 0);
  row.add(0x20).writeS32(vector.top | 0);
  row.add(0x24).writeS32(vector.right | 0);
  row.add(0x28).writeS32(vector.bottom | 0);
  renderRow(object, row);
  return "name=" + vector.case + " events=" + events;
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


def signed_hex(value):
  parsed = int(value, 16)
  return parsed - 0x100000000 if parsed & 0x80000000 else parsed


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("action-row vector file is empty")
  return [{
      "case": row["case"],
      "selected": int(row["selected"], 16) != 0,
      "unit_index": int(row["unit_index"], 16),
      "identity": int(row["identity"], 16),
      "record_identity": int(row["record_identity"], 16),
      "threshold_result": int(row["threshold_result"], 16),
      "flag_result": int(row["flag_result"], 16),
      "experience": int(row["experience"], 16),
      "style_seed": int(row["style_seed"], 16),
      "width_seed": int(row["width_seed"], 16),
      "action_score_seed": int(row["action_score_seed"], 16),
      "action_stat_seed": int(row["action_stat_seed"], 16),
      "unit_stat_seed": int(row["unit_stat_seed"], 16),
      "hp": int(row["hp"], 16),
      "mp": int(row["mp"], 16),
      "special_window": int(row["special_window"], 16),
      "left": signed_hex(row["left"]),
      "top": signed_hex(row["top"]),
      "right": signed_hex(row["right"]),
      "bottom": signed_hex(row["bottom"]),
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          "IMAGE_DIRECTORY_ENTRY_IMPORT"]])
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
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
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
      raise RuntimeError("action-row worker produced no snapshot")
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
      for name in ("SendMessageA", "SetTextColor")
  }
  native_rows = run_native(vectors, executable, working_directory, imports)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at vector " + str(index))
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
      "suite": "native-action-row-render",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "totalVectorCount": len(vectors),
      "comparableVectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x0047A64F"],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action-row snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
