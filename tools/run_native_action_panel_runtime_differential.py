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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "native_action_panel_runtime.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise RuntimeError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  with Path(path).open(newline="", encoding="utf-8") as stream:
    rows = list(csv.DictReader(stream, delimiter="\t"))
  if not rows:
    raise ValueError("action-panel runtime vector file is empty")
  fields = [
      "function", "availability", "current_item", "capture_window",
      "previous_item", "array_nonnull", "item_index", "value0", "value1",
      "value2", "value3", "query_result",
  ]
  return [{"name": row["case"], **{
      field: int(row[field], 16) for field in fields
  }} for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode("ascii"):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + " import is absent")


FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let cursorMessageSent = false;
let objectBase = null;
let arrayBase = null;
let effectBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function objectLabel(pointer) {
  return pointer.equals(objectBase) ? "object" : hex32(pointer.toUInt32());
}
function valueLabel(value) {
  return arrayBase !== null && value === arrayBase.toUInt32() ? "array" :
      hex32(value);
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
}
function event(value) { events += value; }

const freeBlock = new NativeCallback(block => {
  event("free:" + (block.equals(arrayBase) ? "array" :
      hex32(block.toUInt32())) + "/");
}, "void", ["pointer"], "mscdecl");

const panelAvailable = new NativeCallback(object => {
  event("a:" + hex32(current.availability) + "/");
  return current.availability >>> 0;
}, "uint", ["pointer"], "thiscall");

const currentItem = new NativeCallback(object => {
  event("c:" + hex32(current.current_item) + "/");
  return current.current_item >>> 0;
}, "uint", ["pointer"], "thiscall");

const getCapture = new NativeCallback(() => {
  event("gc:" + hex32(current.capture_window) + "/");
  return ptr(current.capture_window);
}, "pointer", [], "stdcall");

const releaseCapture = new NativeCallback(() => {
  event("rc/");
  return 1;
}, "int", [], "stdcall");

const setCapture = new NativeCallback(window => {
  event("sc:" + hex32(window.toUInt32()) + "/");
  return window;
}, "pointer", ["pointer"], "stdcall");

const getWindowLong = new NativeCallback((window, index) => {
  const handle = window.toUInt32();
  const style = handle === 0x1000 ? current.value0 : 0;
  event("gwl:" + hex32(handle) + ":" + hex32(index >>> 0) + ":" +
        hex32(style) + "/");
  return style | 0;
}, "int", ["pointer", "int"], "stdcall");

const getActiveWindow = new NativeCallback(() => {
  event("ga:" + hex32(current.value2) + "/");
  return ptr(current.value2);
}, "pointer", [], "stdcall");

const getParent = new NativeCallback(window => {
  const handle = window.toUInt32();
  const parent = handle === 0x1000 || handle === current.capture_window ?
      current.value2 : 0;
  event("gp:" + hex32(handle) + ":" + hex32(parent) + "/");
  return ptr(parent);
}, "pointer", ["pointer"], "stdcall");

const findDialogOwner = new NativeCallback(window => {
  event('own:' + hex32(window.toUInt32()) + ':' +
        hex32(current.value2) + '/');
  return ptr(current.value2);
}, 'pointer', ['pointer'], 'mscdecl');

const showWindow = new NativeCallback((window, command) => {
  event('swin:' + hex32(window.toUInt32()) + ':' +
        hex32(command >>> 0) + '/');
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const destroyWindow = new NativeCallback(window => {
  event('dwin:' + hex32(window.toUInt32()) + '/');
  return current.query_result | 0;
}, 'int', ['pointer'], 'stdcall');

const repaintWindow = new NativeCallback((window, context) => {
  event('rep:' + hex32(window.toUInt32()) + ':' + hex32(context >>> 0) + '/');
}, 'void', ['pointer', 'uint'], 'mscdecl');

const playActionSound = new NativeCallback((state, sound) => {
  event('snd:' + hex32(state.toUInt32()) + ':' + hex32(sound >>> 0) + '/');
}, 'void', ['pointer', 'uint'], 'thiscall');

const setFocus = new NativeCallback(window => {
  event("sf:" + hex32(window.toUInt32()) + "/");
  return window;
}, "pointer", ["pointer"], "stdcall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x102c && current.function === 0x00464535) {
    const index = wparam.toUInt32() & 31;
    const result = ((current.value0 >>> index) & 1) === 1 ? 2 : current.value1;
    event('m' + hex32(window.toUInt32()) + ':' + hex32(wparam.toUInt32()) +
          ':' + hex32(lparam.toUInt32()) + ':' + hex32(result) + '/');
    return result;
  }
  if (message === 0x100d) {
    event('m100d:' + hex32(window.toUInt32()) + ':' +
          hex32(lparam.readU32()) + ':' + hex32(lparam.add(8).readU32()) +
          ':' + hex32(current.query_result) + '/');
    return current.query_result | 0;
  }
  if (message === 0x1012) {
    cursorMessageSent = true;
    event('m1012:' + hex32(window.toUInt32()) + ':' +
          hex32(lparam.readU32()) + ':' + hex32(lparam.add(4).readU32()) +
          ':' + hex32(current.query_result) + '/');
    return current.query_result | 0;
  }
  if (message === 0x1030) {
    event("m30:" + hex32(window.toUInt32()) + ":" +
          hex32(wparam.add(4).readU32()) + ":" +
          hex32(wparam.add(8).readU32()) + "/");
  } else if (message === 0x102b) {
    event("m2b:" + hex32(window.toUInt32()) + ":" +
          hex32(wparam.toUInt32()) + ":" +
          hex32(lparam.add(12).readU32()) + ":" +
          hex32(lparam.add(16).readU32()) + "/");
  } else if (message === 0x102c) {
    event("m2c:" + hex32(window.toUInt32()) + ":" +
          hex32(wparam.toUInt32()) + ":" + hex32(lparam.toUInt32()) + ":" +
          hex32(current.query_result) + "/");
  } else if (message === 0x100e) {
    const rectangle = lparam;
    if (!rectangle.isNull()) {
      rectangle.add(4).writeS32(0x10);
      rectangle.add(8).writeS32(0x640);
      rectangle.add(12).writeS32(0x50);
      event("m100e:" + hex32(window.toUInt32()) + ":" +
            hex32(wparam.toUInt32()) + ":" +
            hex32(rectangle.readU32()) + ":" +
            hex32(rectangle.add(4).readU32()) + ":" +
            hex32(rectangle.add(8).readU32()) + ":" +
            hex32(rectangle.add(12).readU32()) + ":" +
            hex32(current.value1) + "/");
    }
  } else if (message === 0x40b) {
    const result = wparam.toUInt32() === current.value3 ?
        current.query_result >>> 0 : 0;
    event("m40b:" + hex32(window.toUInt32()) + ":" +
          hex32(wparam.toUInt32()) + ":" + hex32(result) + "/");
    return result;
  } else {
    event("sm:" + hex32(window.toUInt32()) + ":" + hex32(message) + ":" +
          hex32(wparam.toUInt32()) + ":" + hex32(lparam.toUInt32()) + "/");
  }
  if (message === 0x102c || message === 0x1004) {
    return current.query_result | 0;
  }
  if (message === 0x1027) return current.value0 | 0;
  return message === 0x100e ? current.value1 | 0 : 0;
}, "int", ["pointer", "uint", "pointer", "pointer"], "stdcall");

const updateWindow = new NativeCallback(window => {
  event('uw:' + hex32(window.toUInt32()) + '/');
  return current.query_result | 0;
}, 'int', ['pointer'], 'stdcall');

const getCursorPosition = new NativeCallback(point => {
  point.writeU32(current.value0);
  point.add(4).writeU32(current.value1);
  event('gcp:' + hex32(current.value0) + ':' + hex32(current.value1) + '/');
  return 1;
}, 'int', ['pointer'], 'stdcall');

const windowFromPoint = new NativeCallback((x, y) => {
  event('wfp:' + hex32(x >>> 0) + ':' + hex32(y >>> 0) + ':' +
        hex32(current.capture_window) + '/');
  return ptr(current.capture_window);
}, 'pointer', ['int', 'int'], 'stdcall');

const screenToClient = new NativeCallback((window, point) => {
  point.writeU32(current.value2);
  point.add(4).writeU32(current.value3);
  event('s2c:' + hex32(window.toUInt32()) + ':' + hex32(current.value2) +
        ':' + hex32(current.value3) + ':' +
        hex32(current.availability) + '/');
  return current.availability | 0;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const virtual30 = new NativeCallback((object, argument) => {
  event("v30:" + objectLabel(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");

const virtual10 = new NativeCallback(object => {
  event("v10:" + objectLabel(object) + ":" +
        hex32(current.current_item) + "/");
  return current.current_item >>> 0;
}, "uint", ["pointer"], "thiscall");

const virtual04 = new NativeCallback((object, first, second, third) => {
  event("v04:" + objectLabel(object) + ":" + hex32(first) + ":" +
        hex32(second) + ":" + valueLabel(third) + ":" +
        hex32(current.query_result) + "/");
  return current.query_result >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");

const virtual08 = new NativeCallback((object, argument) => {
  event("v08:" + objectLabel(object) + ":" + hex32(argument) + ":" +
        hex32(current.query_result) + "/");
  return current.query_result >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");

const virtual20 = new NativeCallback((object, argument) => {
  event("v20:" + objectLabel(object) + ":" + hex32(argument) + ":" +
        hex32(current.query_result) + "/");
  return current.function === 0x00464599 ? current.value0 >>> 0 :
      current.query_result >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");

const virtual38 = new NativeCallback((object, argument) => {
  event("v38:" + objectLabel(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");

const virtual34 = new NativeCallback((object, argument) => {
  event("v34:" + objectLabel(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");

const virtual40 = new NativeCallback(object => {
  event("v40:" + objectLabel(object) + "/");
}, "void", ["pointer"], "thiscall");

const virtual48 = new NativeCallback((object, first, second, third) => {
  event("v48:" + objectLabel(object) + ":" + hex32(first) + ":" +
        hex32(second & 0xffff) + ":" + hex32(third) + ":" +
        hex32(current.query_result) + "/");
  return current.query_result >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");

const virtual4c = new NativeCallback((object, first, second, third) => {
  event("v4c:" + objectLabel(object) + ":" + hex32(first) + ":" +
        hex32(second & 0xffff) + ":" + hex32(third) + ":" +
        hex32(current.query_result) + "/");
  return current.query_result >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");

const virtual50 = new NativeCallback((object, first, second, third) => {
  event("v50:" + objectLabel(object) + ":" + hex32(first) + ":" +
        hex32(second) + ":" + hex32(third) + "/");
}, "void", ["pointer", "uint", "uint", "uint"], "thiscall");

const secondary10 = new NativeCallback((object, argument) => {
  event("s10:" + (object.equals(objectBase.add(0x40)) ? "secondary" :
        hex32(object.toUInt32())) + ":" + valueLabel(argument) + ":" +
        hex32(current.query_result) + "/");
  return current.query_result >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");

const applyPalette = new NativeCallback((paletteState, deviceContext,
                                         background) => {
  event("pal:" + hex32(paletteState.toUInt32()) + ":" +
        hex32(deviceContext.toUInt32()) + ":" + hex32(background) + "/");
}, "void", ["pointer", "pointer", "int"], "thiscall");

const setTextColor = new NativeCallback((deviceContext, color) => {
  event('st:' + hex32(deviceContext.toUInt32()) + ':' + hex32(color) + '/');
  return color;
}, 'uint', ['pointer', 'uint'], 'stdcall');

const showScrollBar = new NativeCallback((window, bar, show) => {
  event('ss:' + hex32(window.toUInt32()) + ':' + hex32(bar >>> 0) + ':' +
        hex32(show >>> 0) + '/');
  return 1;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');

const getWindowRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(0x200);
  rectangle.add(4).writeS32(0x300);
  rectangle.add(8).writeS32(0x900);
  rectangle.add(12).writeS32(0x700);
  event('gwr:' + hex32(window.toUInt32()) + ':' +
        hex32(rectangle.readU32()) + ':' + hex32(rectangle.add(4).readU32()) +
        ':' + hex32(rectangle.add(8).readU32()) + ':' +
        hex32(rectangle.add(12).readU32()) + '/');
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const setWindowPos = new NativeCallback((window, insertAfter, x, y, width,
                                          height, flags) => {
  event('sw:' + hex32(window.toUInt32()) + ':' +
        hex32(insertAfter.toUInt32()) + ':' + hex32(x >>> 0) + ':' +
        hex32(y >>> 0) + ':' + hex32(width >>> 0) + ':' +
        hex32(height >>> 0) + ':' + hex32(flags >>> 0) + '/');
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');

const lockWindowUpdate = new NativeCallback(window => {
  event('lw:' + hex32(window.toUInt32()) + '/');
  return 1;
}, 'int', ['pointer'], 'stdcall');

const drawPanel = new NativeCallback((object, deviceContext) => {
  event("draw:" + objectLabel(object) + ":" +
        hex32(deviceContext.toUInt32()) + "/");
}, "void", ["pointer", "pointer"], "thiscall");

const drawActionRow = new NativeCallback((object, deviceContext, rowIndex,
                                          rowColor) => {
  event("row:" + objectLabel(object) + ":" +
        hex32(deviceContext.toUInt32()) + ":" + hex32(rowIndex) + ":" +
        hex32(rowColor) + "/");
}, "void", ["pointer", "pointer", "uint", "uint"], "thiscall");

const findChildAtOrigin = new NativeCallback(parent => {
  event("child:" + hex32(parent.toUInt32()) + ":" +
        hex32(current.capture_window) + "/");
  return ptr(current.capture_window);
}, "pointer", ["pointer"], "stdcall");

const attachChild = new NativeCallback((secondary, child) => {
  event("attach:" + (secondary.equals(objectBase.add(0x40)) ? "secondary" :
        secondary.equals(objectBase) ? "object" :
        hex32(secondary.toUInt32())) + ":" + hex32(child.toUInt32()) + "/");
}, "void", ["pointer", "pointer"], "thiscall");

const destroyActionObject = new NativeCallback(() => {
  event("destroy-object/");
}, "void", ["pointer"], "thiscall");

const destroyActionObjects = new NativeCallback((base, stride, count,
                                                  destructor) => {
  event("destroy-range:" + hex32(base.toUInt32()) + ":" + hex32(stride) +
        ":" + hex32(count >>> 0) + ":destructor/");
}, "void", ["pointer", "uint", "int", "pointer"], "stdcall");

const getSecondaryWindow = new NativeCallback(object => {
  event("gsw:" + (object.equals(objectBase.add(0x40)) ? "secondary" :
        hex32(object.toUInt32())) + ":" +
        hex32(current.capture_window) + "/");
  return ptr(current.capture_window);
}, "pointer", ["pointer"], "thiscall");

const isWindow = new NativeCallback(window => {
  event("iw:" + hex32(window.toUInt32()) + ":" +
        hex32(current.availability) + "/");
  return current.availability | 0;
}, "int", ["pointer"], "stdcall");

const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(0x100);
  rectangle.add(4).writeU32((current.value3 >>> 16) & 0xffff);
  rectangle.add(8).writeS32(0x500);
  rectangle.add(12).writeU32(current.value3 & 0xffff);
  event("gcr:" + hex32(window.toUInt32()) + ":" +
        hex32(rectangle.readU32()) + ":" +
        hex32(rectangle.add(4).readU32()) + ":" +
        hex32(rectangle.add(8).readU32()) + ":" +
        hex32(rectangle.add(12).readU32()) + "/");
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");

const beginSuppressedLayout = new NativeCallback((object, first, second) => {
  event("begin:" + objectLabel(object) + ":" + hex32(first) + ":" +
        hex32(second) + "/");
}, "void", ["pointer", "uint", "uint"], "thiscall");

const endSuppressedLayout = new NativeCallback((object, argument) => {
  event("end:" + objectLabel(object) + ":" + hex32(argument) + "/");
}, "void", ["pointer", "uint"], "thiscall");

const itemCount = new NativeCallback(object => {
  event('q' + hex32(current.query_result) + '/');
  return current.query_result >>> 0;
}, 'uint', ['pointer'], 'thiscall');

keepAlive.push(freeBlock, panelAvailable, currentItem, itemCount, getCapture,
               releaseCapture, setCapture, sendMessage, updateWindow,
               getCursorPosition, windowFromPoint, screenToClient,
               virtual10, virtual30,
               virtual38, virtual40, setTextColor, showScrollBar,
               getWindowRect, setWindowPos, lockWindowUpdate,
               findDialogOwner, showWindow, destroyWindow, repaintWindow,
               playActionSound);

Interceptor.replace(address(0x00481020), freeBlock);
Interceptor.replace(address(0x00463ecd), panelAvailable);
Interceptor.replace(address(0x0046e7e6), findDialogOwner);
Interceptor.replace(address(0x0041c3c0), itemCount);
replaceIat('UpdateWindow', updateWindow);
replaceIat('GetCursorPos', getCursorPosition);
replaceIat('WindowFromPoint', windowFromPoint);
replaceIat('ScreenToClient', screenToClient);
replaceIat("SendMessageA", sendMessage);
replaceIat("GetCapture", getCapture);
replaceIat("ReleaseCapture", releaseCapture);
replaceIat("SetCapture", setCapture);
replaceIat("GetWindowLongA", getWindowLong);
replaceIat("GetActiveWindow", getActiveWindow);
replaceIat("GetParent", getParent);
replaceIat("SetFocus", setFocus);
replaceIat("ChildWindowFromPoint", findChildAtOrigin);
replaceIat("IsWindow", isWindow);
replaceIat("GetClientRect", getClientRect);
replaceIat('SetTextColor', setTextColor);
replaceIat('ShowScrollBar', showScrollBar);
replaceIat('GetWindowRect', getWindowRect);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('LockWindowUpdate', lockWindowUpdate);
replaceIat('ShowWindow', showWindow);
replaceIat('DestroyWindow', destroyWindow);
Interceptor.replace(address(0x0040b540), applyPalette);
Interceptor.replace(address(0x004646af), drawActionRow);
Interceptor.replace(address(0x0046280a), attachChild);
Interceptor.replace(address(0x004814e0), destroyActionObjects);
Interceptor.replace(address(0x00463d83), beginSuppressedLayout);
Interceptor.replace(address(0x00463dfa), endSuppressedLayout);
Interceptor.replace(address(0x0044f7b0), getSecondaryWindow);
Interceptor.replace(address(0x0047257e), repaintWindow);
Interceptor.replace(address(0x004746ad), playActionSound);

const resetState = new NativeFunction(
    address(0x00464fef), "void", ["pointer"], "thiscall");
const updateItem = new NativeFunction(
    address(0x00464e1f), "void", ["pointer", "int"], "thiscall");
const selectCurrent = new NativeFunction(
    address(0x00464f8e), "void", ["pointer"], "thiscall");
const selectedItem = new NativeFunction(
    address(0x00464535), 'uint', ['pointer'], 'thiscall');
const drawItem = new NativeFunction(
    address(0x00464599), 'void', ['pointer', 'pointer'], 'thiscall');
const resizePanel = new NativeFunction(
    address(0x004643df), 'int', ['pointer', 'int'], 'thiscall');
const notifyPanel = new NativeFunction(
    address(0x0046403f), 'void', ['pointer'], 'thiscall');
const panelAvailableAt = new NativeFunction(
    address(0x00463ecd), 'uint', ['pointer'], 'thiscall');
const attachWindowChild = new NativeFunction(
    address(0x00463636), 'void', ['pointer', 'pointer'], 'thiscall');
const destroyWindowAt = new NativeFunction(
    address(0x0046364f), 'void', ['pointer'], 'thiscall');
const routeWindowMessage = new NativeFunction(
    address(0x00463691), 'uint',
    ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
const setWindowVisible = new NativeFunction(
    address(0x0046305a), 'void', ['pointer', 'int'], 'thiscall');
const beginCapture = new NativeFunction(
    address(0x00463e67), 'void', ['pointer'], 'thiscall');
const beginUpdate = new NativeFunction(
    address(0x00463f36), 'void', ['pointer'], 'thiscall');
const endUpdate = new NativeFunction(
    address(0x00463f67), 'void', ['pointer'], 'thiscall');
const validateCapture = new NativeFunction(
    address(0x00465225), "uint", ["pointer"], "thiscall");
const handlePointer = new NativeFunction(
    address(0x00464e90), "uint",
    ["pointer", "pointer", "uint", "uint16"], "thiscall");
const relayPointer = new NativeFunction(
    address(0x004652b9), "void",
    ["pointer", "uint", "pointer", "pointer"], "thiscall");
const dispatchInput = new NativeFunction(
    address(0x00465053), "uint",
    ["pointer", "uint", "pointer", "pointer"], "thiscall");
const paintPanel = new NativeFunction(
    address(0x004651f7), "uint", ["pointer", "pointer"], "thiscall");
const destroyFixedObjects = new NativeFunction(
    address(0x00464994), "void", [], "stdcall");
const attachChildAtOrigin = new NativeFunction(
    address(0x00464a44), "void", ["pointer"], "thiscall");
const queryItemCount = new NativeFunction(
    address(0x0046400e), "int", ["pointer"], "thiscall");
const findByValue = new NativeFunction(
    address(0x00463fda), 'uint', ['pointer', 'uint'], 'thiscall');
const redrawByValue = new NativeFunction(
    address(0x00464060), 'uint', ['pointer', 'uint'], 'thiscall');
const deleteByValue = new NativeFunction(
    address(0x00463dfa), 'uint', ['pointer', 'uint'], 'thiscall');
const handleCursor = new NativeFunction(
    address(0x004644a6), 'uint', ['pointer'], 'thiscall');
const layoutRectangle = new NativeFunction(
    address(0x00464239), "int", ["pointer", "pointer"], "thiscall");
const drawRows = new NativeFunction(
    address(0x004649af), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(resetState, updateItem, selectCurrent, selectedItem, drawItem,
               resizePanel, notifyPanel, panelAvailableAt, attachWindowChild,
               destroyWindowAt, routeWindowMessage, setWindowVisible,
               beginCapture, beginUpdate, endUpdate,
               validateCapture,
               handlePointer, relayPointer, dispatchInput, paintPanel,
               destroyFixedObjects, attachChildAtOrigin, queryItemCount,
               findByValue, redrawByValue, deleteByValue, layoutRectangle,
               handleCursor, drawRows);

const rows = vectors.map(vector => {
  current = vector;
  events = "";
  cursorMessageSent = false;
  const object = Memory.alloc(0x60);
  object.writeByteArray(new Array(0x60).fill(0));
  const values = Memory.alloc(16);
  values.writeU32(vector.value0);
  values.add(4).writeU32(vector.value1);
  values.add(8).writeU32(vector.value2);
  values.add(12).writeU32(vector.value3);
  const rectangle = Memory.alloc(16);
  rectangle.writeU32(0xaaaaaaaa);
  rectangle.add(4).writeU32(0xbbbbbbbb);
  rectangle.add(8).writeU32(0xcccccccc);
  rectangle.add(12).writeU32(0xdddddddd);
  const item = Memory.alloc(0x1c);
  item.writeByteArray(new Array(0x1c).fill(0));
  item.add(0x08).writeU32(vector.item_index);
  item.add(0x18).writeU32(vector.capture_window);
  const effects = Memory.alloc(0x28);
  effects.writeByteArray(new Array(0x28).fill(0));
  objectBase = object;
  arrayBase = values;
  effectBase = effects;
  object.add(0x0c).writeU32(0x1000);
  object.add(0x10).writeU32(0x2000);
  object.add(0x14).writeU8(0x55);
  object.add(0x18).writePointer(vector.array_nonnull ? values : ptr(0));
  object.add(0x1c).writeU32(vector.previous_item);
  object.add(0x20).writeU32(vector.function === 0x004652b9 ?
                                vector.value3 : 0x99);
  if (vector.function === 0x0046305a || vector.function === 0x0046364f ||
      vector.function === 0x00463691) {
    object.add(0x08).writeU32(vector.capture_window);
  }
  if (vector.function === 0x00463691) {
    object.add(0x10).writePointer(effects);
    object.add(0x14).writeU32(vector.previous_item);
    effects.add(0x04).writeU32(vector.value2);
    effects.add(0x18).writeU32(vector.value3);
  }
  if (vector.function === 0x00463e67) {
    object.add(0x20).writeU32(vector.previous_item);
  }
  if (vector.function === 0x00463ecd) {
    object.add(0x20).writeU32(vector.previous_item);
  }
  if (vector.function === 0x00463f36 || vector.function === 0x00463f67) {
    object.add(0x24).writeU32(vector.previous_item);
  }
  if (vector.function === 0x00464239 || vector.function === 0x004649af) {
    object.add(0x4c).writeU32(vector.value2);
  }
  if (vector.function === 0x004649af) {
    object.add(0x28).writeU32(0x11112222);
    object.add(0x2c).writeU32(0x33334444);
  }
  if (vector.function === 0x00464599) {
    object.add(0x28).writeU32(0x11111111);
    object.add(0x2c).writeU32(0x22222222);
    object.add(0x30).writeU32(0x33333333);
    object.add(0x34).writeU32(0x44444444);
    object.add(0x38).writeU32(0x55555555);
  }

  const vtable = Memory.alloc(0x54);
  vtable.writeByteArray(new Array(0x54).fill(0));
  vtable.add(0x04).writePointer(virtual04);
  vtable.add(0x08).writePointer(virtual08);
  vtable.add(0x10).writePointer(virtual10);
  vtable.add(0x20).writePointer(virtual20);
  vtable.add(0x30).writePointer(virtual30);
  vtable.add(0x34).writePointer(virtual34);
  vtable.add(0x38).writePointer(virtual38);
  vtable.add(0x40).writePointer(virtual40);
  vtable.add(0x48).writePointer(virtual48);
  vtable.add(0x4c).writePointer(virtual4c);
  vtable.add(0x50).writePointer(virtual50);
  object.writePointer(vtable);
  const secondaryVtable = Memory.alloc(0x14);
  secondaryVtable.writeByteArray(new Array(0x14).fill(0));
  secondaryVtable.add(0x10).writePointer(secondary10);
  object.add(0x40).writePointer(secondaryVtable);

  let result = 0;
  try {
    if (vector.function === 0x00464fef) {
      resetState(object);
    } else if (vector.function === 0x00464e1f) {
      updateItem(object, vector.item_index | 0);
    } else if (vector.function === 0x00464f8e) {
      selectCurrent(object);
    } else if (vector.function === 0x00464535) {
      result = selectedItem(object);
    } else if (vector.function === 0x00464599) {
      drawItem(object, item);
    } else if (vector.function === 0x004643df) {
      result = resizePanel(object, vector.item_index | 0);
    } else if (vector.function === 0x0046403f) {
      notifyPanel(object);
    } else if (vector.function === 0x00463ecd) {
      const availabilityTarget = address(0x00463ecd);
      Interceptor.revert(availabilityTarget);
      try {
        result = panelAvailableAt(object);
      } finally {
        Interceptor.replace(availabilityTarget, panelAvailable);
      }
    } else if (vector.function === 0x00463636) {
      attachWindowChild(object, ptr(vector.value0));
    } else if (vector.function === 0x0046364f) {
      destroyWindowAt(object);
    } else if (vector.function === 0x00463691) {
      result = routeWindowMessage(object, vector.item_index,
                                  vector.value0, vector.value1);
    } else if (vector.function === 0x0046305a) {
      setWindowVisible(object, vector.item_index | 0);
    } else if (vector.function === 0x00463e67) {
      beginCapture(object);
    } else if (vector.function === 0x00463f36) {
      beginUpdate(object);
    } else if (vector.function === 0x00463f67) {
      endUpdate(object);
    } else if (vector.function === 0x00465225) {
      result = validateCapture(object);
    } else if (vector.function === 0x00464e90) {
      result = handlePointer(object, ptr(vector.capture_window),
                             vector.item_index, vector.previous_item & 0xffff);
    } else if (vector.function === 0x004652b9) {
      relayPointer(object, vector.item_index, ptr(vector.previous_item),
                   ptr(vector.array_nonnull));
    } else if (vector.function === 0x00465053) {
      result = dispatchInput(object, vector.item_index,
                             ptr(vector.previous_item),
                             vector.array_nonnull === 1 ? values :
                             ptr(vector.array_nonnull));
    } else if (vector.function === 0x004651f7) {
      result = paintPanel(object, ptr(vector.capture_window));
    } else if (vector.function === 0x00464994) {
      destroyFixedObjects();
    } else if (vector.function === 0x00464a44) {
      attachChildAtOrigin(object);
    } else if (vector.function === 0x0046400e) {
      result = queryItemCount(object);
    } else if (vector.function === 0x00463fda) {
      result = findByValue(object, vector.item_index);
    } else if (vector.function === 0x00464060) {
      result = redrawByValue(object, vector.item_index);
    } else if (vector.function === 0x00463dfa) {
      const target = address(0x00463dfa);
      Interceptor.revert(target);
      try {
        result = deleteByValue(object, vector.item_index);
      } finally {
        Interceptor.replace(target, endSuppressedLayout);
      }
    } else if (vector.function === 0x004644a6) {
      result = handleCursor(object);
    } else if (vector.function === 0x00464239) {
      result = layoutRectangle(object, rectangle);
      event("rect:" + hex32(rectangle.readU32()) + ":" +
            hex32(rectangle.add(4).readU32()) + ":" +
            hex32(rectangle.add(8).readU32()) + ":" +
            hex32(rectangle.add(12).readU32()) + "/");
    } else if (vector.function === 0x004649af) {
      drawRows(object, ptr(vector.capture_window));
    } else {
      throw new Error("unknown runtime function");
    }
  } catch (error) {
    throw new Error(vector.name + ": events=" + events + " stack=" +
                    error.stack);
  }

  return "name=" + vector.name + " ret=" +
      (cursorMessageSent ? "uninitialized" : hex32(result)) +
      " dialog=" + hex32(object.add(0x0c).readU32()) +
      " control=" + (effectBase !== null &&
          object.add(0x10).readPointer().equals(effectBase) ? "effects" :
          hex32(object.add(0x10).readU32())) +
      " len=" + hex32(object.add(0x14).readU8()) +
      " array=" + (object.add(0x18).readPointer().isNull() ? "0" : "array") +
      " prev=" + hex32(object.add(0x1c).readU32()) +
      " depth=" + hex32(object.add(0x20).readU32()) +
      " events=" + events +
      (vector.function === 0x00464599 ?
          ' color=' + hex32(object.add(0x3c).readU32()) :
       vector.function === 0x00463f36 || vector.function === 0x00463f67 ?
          ' update=' + hex32(object.add(0x24).readU32()) :
       vector.function === 0x004644a6 ?
          ' cache=' + hex32(object.add(0x4c).readU32()) : '');
});

send({done: true, rows: rows});
"""


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  result_rows = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        result_rows.extend(payload.get("rows", []))
      else:
        errors.append(str(payload))
      finished.set()

  iat = {
      name: find_import_iat(executable, name)
      for name in ("SendMessageA", "GetCapture", "ReleaseCapture", "SetCapture",
                   "GetWindowLongA", "GetActiveWindow", "GetParent", "SetFocus",
                   "ChildWindowFromPoint", "IsWindow", "GetClientRect",
                   'SetTextColor', 'ShowScrollBar', 'GetWindowRect',
                   'SetWindowPos', 'LockWindowUpdate', 'ShowWindow',
                   'DestroyWindow')
  }
  iat['UpdateWindow'] = find_import_iat(executable, 'UpdateWindow')
  iat['GetCursorPos'] = find_import_iat(executable, 'GetCursorPos')
  iat['WindowFromPoint'] = find_import_iat(executable, 'WindowFromPoint')
  iat['ScreenToClient'] = find_import_iat(executable, 'ScreenToClient')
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
    if not finished.wait(30):
      raise RuntimeError("action-panel runtime worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return result_rows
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
  if digest != load_reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_rows = run_native(vectors, executable, working_directory)
  completed = subprocess.run(
      [str(probe), str(vector_path)], check=True, capture_output=True,
      text=True, encoding="utf-8")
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
      "suite": "native-action-panel-runtime",
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "totalVectorCount": len(vectors),
      "comparableVectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": ["0x00464FEF", "0x00464E1F", "0x00464F8E", "0x00464535",
                    "0x00464599", "0x004643DF", "0x0046403F",
                    "0x00463ECD", "0x00463E67", "0x00463F36",
                    "0x00463F67", "0x00463636",
                    "0x0046305A",
                    "0x00465225",
                    "0x00464E90", "0x004652B9", "0x00465053",
                    "0x004651F7", "0x00464994", "0x00464A44",
                    "0x0046400E", "0x00464239", "0x004649AF"],
  }
  report['functions'].extend(['0x00463FDA', '0x00464060', '0x00463DFA'])
  report['functions'].append('0x004644A6')
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) + " action-panel runtime snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
