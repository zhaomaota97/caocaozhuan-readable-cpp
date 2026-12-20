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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_item_layout.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let trace = '';
let itemLabelCategoryText = null;
let itemLabelOutput = null;
let itemQuantityInProgress = false;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function pointerHex(pointer) { return hex32(pointer.toUInt32()); }
function rectangleText(pointer) {
  return [0, 4, 8, 12].map(offset => hex32(pointer.add(offset).readS32()))
      .join(':');
}
function bytesText(pointer, count) {
  let result = '';
  for (let index = 0; index < count; index += 1) {
    result += hex32(pointer.add(index).readU8());
  }
  return result;
}
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function recordSelected(index) {
  switch (currentVector.mode & 0x0f) {
    case 0: return false;
    case 1: return index === 0;
    case 2: return true;
    case 3: return (index & 1) !== 0;
    case 4: return index === 0x67;
    case 5: return index !== 0x43;
    case 6: return index % 3 === 0;
    case 7: return index === 0x42 || index === 0x43;
    case 8: return index < 2 || index >= 0x66;
    case 9: return index === 0 || index === 0x43 || index === 0x67;
    default: return false;
  }
}

function rebuildVisibleResult(identifier) {
  const itemIndex = (identifier - 3) >>> 0;
  switch (currentVector.x & 0x0f) {
    case 0: return 0;
    case 1: return 1;
    case 2: return itemIndex & 1;
    case 3: return itemIndex === 0 ? 1 : 0;
    case 4: return itemIndex === 0x67 ? 1 : 0;
    case 5: return itemIndex % 10 === 0 ? 1 : 0;
    case 6: return itemIndex % 3 === 0 ? 1 : 0;
    case 7: return itemIndex < 3 || itemIndex >= 0x65 ? 1 : 0;
    case 8: return itemIndex === 0x43 ? 1 : 0;
    default: return 0;
  }
}

const isWindow = new NativeCallback(window => {
  const result = currentVector.is_window_result | 0;
  trace += 'is_window=' + pointerHex(window) + ':' + hex32(result) + ';';
  return result;
}, 'int', ['pointer'], 'stdcall');

const getWindowRect = new NativeCallback((window, rectangle) => {
  const isParent = currentVector.operation === 0x47072d &&
      window.toUInt32() === (currentVector.auxiliary >>> 0);
  const isCell = window.toUInt32() === (currentVector.cell_window >>> 0);
  const left = isParent ? currentVector.target_left | 0 :
      isCell ? 0 : currentVector.window_left | 0;
  const top = isParent ? currentVector.target_top | 0 :
      isCell ? 0 : currentVector.window_top | 0;
  const right = isParent ? currentVector.target_right | 0 :
      isCell ? currentVector.cell_width | 0 : currentVector.window_right | 0;
  const bottom = isParent ? currentVector.target_bottom | 0 :
      isCell ? currentVector.cell_height | 0 : currentVector.window_bottom | 0;
  rectangle.writeS32(left);
  rectangle.add(4).writeS32(top);
  rectangle.add(8).writeS32(right);
  rectangle.add(12).writeS32(bottom);
  trace += 'get_window_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.client_left | 0);
  rectangle.add(4).writeS32(currentVector.client_top | 0);
  rectangle.add(8).writeS32(currentVector.client_right | 0);
  rectangle.add(12).writeS32(currentVector.client_bottom | 0);
  trace += 'get_client_rect=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const setWindowPos = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
  const result = currentVector.set_position_result | 0;
  trace += 'set_window_pos=' + pointerHex(window) + ':' +
      pointerHex(insertAfter) + ':' + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(flags) + ':' +
      hex32(result) + ';';
  return result;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');

const getDlgItem = new NativeCallback((parent, identifier) => {
  trace += 'dlg_item=' + hex32(identifier) + ':' + pointerHex(parent) + ';';
  return ptr(currentVector.cell_window >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');

const queryResource = new NativeCallback(identifier => {
  const result = currentVector.operation === 0x47072d ?
      rebuildVisibleResult(identifier) : currentVector.resource_result >>> 0;
  trace += 'resource=' + hex32(identifier) + ';';
  return result;
}, 'uint', ['uint'], 'mscdecl');

const recordVisible = new NativeCallback(record => {
  const addressValue = record.toUInt32();
  const index = Math.floor((addressValue - 0x004a1140) / 0x19);
  const result = recordSelected(index) ? 1 : 0;
  trace += 'record_visible=' + hex32(addressValue) + ':' + hex32(result) + ';';
  return result;
}, 'uint32', ['pointer'], 'thiscall');

const openItem = new NativeCallback((slot, ordinal, itemIndex, parent) => {
  const window = currentVector.cell_window >>> 0;
  slot.add(4).writeU32(window);
  slot.add(0x0c).writeU32(ordinal);
  slot.add(0x10).writeU32(itemIndex);
  trace += 'open_row=' + hex32(ordinal) + ':' + hex32(itemIndex) + ':' +
      pointerHex(parent) + ';';
  return ptr(window);
}, 'pointer', ['pointer', 'uint', 'uint', 'pointer'], 'thiscall');

const setScrollPosition = new NativeCallback(
    (window, bar, position, redraw) => {
  const result = currentVector.set_position_result | 0;
  trace += 'set_scroll_pos=' + pointerHex(window) + ':' + hex32(bar) + ':' +
      hex32(position) + ':' + hex32(redraw) + ':' + hex32(result) + ';';
  return result;
}, 'int', ['pointer', 'int', 'int', 'int'], 'stdcall');

const getClientInParent = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.client_left | 0);
  rectangle.add(4).writeS32(currentVector.client_top | 0);
  rectangle.add(8).writeS32(currentVector.client_right | 0);
  rectangle.add(12).writeS32(currentVector.client_bottom | 0);
  const result = currentVector.set_position_result | 0;
  trace += 'get_client_in_parent=' + pointerHex(window) + ':' +
      rectangleText(rectangle) + ':' + hex32(result) + ';';
  return result;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const getParent = new NativeCallback(window => {
  const parent = currentVector.auxiliary >>> 0;
  trace += 'get_parent=' + pointerHex(window) + ':' + hex32(parent) + ';';
  return ptr(parent);
}, 'pointer', ['pointer'], 'stdcall');

const moveWindow = new NativeCallback(
    (window, x, y, width, height, repaint) => {
  const result = currentVector.set_position_result | 0;
  trace += 'move_window=' + pointerHex(window) + ':' + hex32(x) + ':' +
      hex32(y) + ':' + hex32(width) + ':' + hex32(height) + ':' +
      hex32(repaint) + ':' + hex32(result) + ';';
  return result;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');

keepAlive.push(isWindow, getWindowRect, getClientRect, setWindowPos,
               getDlgItem, queryResource, recordVisible, openItem,
               setScrollPosition, getClientInParent, getParent, moveWindow);
replaceIat('IsWindow', isWindow);
replaceIat('GetWindowRect', getWindowRect);
replaceIat('GetClientRect', getClientRect);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('GetDlgItem', getDlgItem);
replaceIat('SetScrollPos', setScrollPosition);
replaceIat('GetParent', getParent);
replaceIat('MoveWindow', moveWindow);
Interceptor.replace(address(0x41a284), queryResource);
Interceptor.replace(address(0x409600), recordVisible);
Interceptor.replace(address(0x4701fb), openItem);
Interceptor.replace(address(0x461b6a), getClientInParent);

const installWindowTracker = new NativeCallback((holder, window) => {
  trace += 'install_tracker=' + pointerHex(window) + ';';
}, 'void', ['pointer', 'pointer'], 'thiscall');

const readRecordByte = new NativeCallback(record => {
  const value = currentVector.is_window_result >>> 0;
  trace += 'record_byte=' + pointerHex(record) + ':' +
      hex32(value & 0xff) + ';';
  return value;
}, 'uint32', ['pointer'], 'thiscall');

const readGlobalU32 = new NativeCallback(object => {
  const value = currentVector.set_position_result >>> 0;
  trace += 'global_u32=' + pointerHex(object) + ':' + hex32(value) + ';';
  return value;
}, 'uint32', ['pointer'], 'thiscall');

const moveWindowImage = new NativeCallback(
    (object, imageList, image) => {
  trace += 'move_image=' + hex32(imageList) + ':' + hex32(image) + ';';
}, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');

const populatePanel = new NativeCallback(
    (record, parent, index, offset28, offset29) => {
  trace += 'populate=' + pointerHex(record) + ':' + pointerHex(parent) + ':' +
      hex32(index) + ':' + hex32(offset28 & 0xff) + ':' +
      hex32(offset29 & 0xff) + ';';
}, 'void',
   ['pointer', 'pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');

const drawItemState = new NativeCallback(
    (object, deviceContext, window) => {
  trace += 'draw_state=' + pointerHex(deviceContext) + ':' +
      pointerHex(window) + ';';
}, 'void', ['pointer', 'pointer', 'pointer'], 'thiscall');

const initializeRenderBlock = new NativeCallback(
    (block, first, second, third, count) => {
  trace += 'init_block=' + hex32(first) + ':' + hex32(second) + ':' +
      hex32(third) + ':' + hex32(count) + ';';
  for (let index = 0; index < 0x20; index += 1) {
    block.add(index).writeU8(0x40 + index);
  }
  return block;
}, 'pointer',
   ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'thiscall');

const renderStyledText = new NativeCallback(
    (block, deviceContext, rectangle, text, mode) => {
  trace += 'render_styled=' + bytesText(block, 0x20) + ':' +
      pointerHex(deviceContext) + ':' + rectangleText(rectangle) + ':' +
      pointerHex(text) + ':' + hex32(mode) + ';';
}, 'void',
   ['pointer', 'pointer', 'pointer', 'pointer', 'uint32'], 'thiscall');

const readState = new NativeCallback(object => {
  const value = currentVector.auxiliary >>> 0;
  trace += 'read_state=' + hex32(value) + ';';
  return value;
}, 'uint32', ['pointer'], 'thiscall');

const notify40Bef7 = new NativeCallback(
    (window, field, first, second) => {
  trace += 'notify=' + pointerHex(window) + ':' + hex32(field) + ':' +
      hex32(first & 0xff) + ':' + hex32(second & 0xff) + ';';
}, 'void', ['pointer', 'uint32', 'uint8', 'uint8'], 'mscdecl');

const dispatchBase = new NativeCallback(
    (object, message, wparam, lparam) => {
  trace += 'base_dispatch=1:' + hex32(message) + ':' + hex32(wparam) + ':' +
      hex32(lparam) + ';';
  return currentVector.is_window_result >>> 0;
}, 'uint32', ['pointer', 'uint32', 'uint32', 'uint32'], 'thiscall');

const getCapture = new NativeCallback(() => {
  trace += 'get_capture=' + hex32(currentVector.cell_window) + ';';
  return ptr(currentVector.cell_window >>> 0);
}, 'pointer', [], 'stdcall');

const setCapture = new NativeCallback(window => {
  trace += 'set_capture=' + pointerHex(window) + ';';
  return window;
}, 'pointer', ['pointer'], 'stdcall');

const releaseCapture = new NativeCallback(() => {
  trace += 'release_capture;';
  return 1;
}, 'int', [], 'stdcall');

const clientToScreen = new NativeCallback((window, point) => {
  const x = point.readS32();
  const y = point.add(4).readS32();
  trace += 'client_to_screen=' + pointerHex(window) + ':' + hex32(x) + ':' +
      hex32(y) + ';';
  point.writeS32(x + (currentVector.client_left | 0));
  point.add(4).writeS32(y + (currentVector.client_top | 0));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const pointInRectangle = new NativeCallback((rectangle, x, y) => {
  trace += 'point_in_rect=' + rectangleText(rectangle) + ':' + hex32(x) + ':' +
      hex32(y) + ';';
  return currentVector.set_position_result | 0;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');

const setDialogItemText = new NativeCallback((dialog, identifier, text) => {
  trace += 'dlg_text=' + hex32(identifier) + ':' + pointerHex(dialog) + ':' +
      text.readUtf8String() + ';';
  return 1;
}, 'int', ['pointer', 'int', 'pointer'], 'stdcall');

const enableWindow = new NativeCallback((window, enabled) => {
  trace += 'enable=' + pointerHex(window) + ':' + hex32(enabled) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');

const formatText = new NativeCallback((output, format, first, second) => {
  const formatWord = format.toUInt32() >>> 0;
  if (itemQuantityInProgress) {
    const value = first >>> 0;
    trace += 'number=' + hex32(formatWord) + ':' + hex32(value) + ';';
    output.writeUtf8String(hex32(value).slice(2));
    return 1;
  }
  const itemLabelOperation = currentVector.operation === 0x461ef3 ||
      currentVector.operation === 0x470493;
  const categoryWord = itemLabelCategoryText === null
      ? 0xffffffff : itemLabelCategoryText.toUInt32();
  if (itemLabelOperation && (formatWord === categoryWord ||
                             formatWord === 0x48e660 ||
                             formatWord === 0x48e668)) {
    const itemOutput = itemLabelOutput === null ? output : itemLabelOutput;
    if (formatWord === categoryWord) {
      const category = format.readUtf8String();
      trace += 'format1=TABLE:' + category + ';';
      itemOutput.writeUtf8String('F1:TABLE:' + category);
    } else {
      const category = ptr(first).readUtf8String();
      const quantity = ptr(second).readUtf8String();
      trace += 'format2=' + hex32(formatWord) + ':' + category + ':' +
          quantity + ';';
      itemOutput.writeUtf8String('F2:' + hex32(formatWord) + ':' + category +
          ':' + quantity);
    }
    return 1;
  }
  trace += 'format=' + hex32(formatWord) + ':' + hex32(first) + ':' +
      hex32(second) + ';';
  output.writeUtf8String('F' + hex32(formatWord) + ':' + hex32(first) + ':' +
      hex32(second));
  return 28;
}, 'int', ['pointer', 'pointer', 'uint32', 'uint32'], 'mscdecl');

const copyItemLabel = new NativeCallback((output, source) => {
  const word = hex32(source.toUInt32());
  trace += 'copy=' + word + ';';
  output.writeUtf8String(itemQuantityInProgress
      ? word.slice(2) : 'MISSING:' + word);
  return output;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const itemLabelEarly = new NativeCallback(record => {
  const value = currentVector.y >>> 0;
  trace += 'early=' + pointerHex(record) + ':' + hex32(value) + ';';
  return value;
}, 'uint32', ['pointer'], 'thiscall');

const itemLabelByte = new NativeCallback(record => {
  const value = currentVector.mode & 0xff;
  trace += 'byte=' + pointerHex(record) + ':' + hex32(value) + ';';
  return value;
}, 'uint8', ['pointer'], 'thiscall');

const itemLabelState = new NativeCallback(record => {
  const value = currentVector.target_left | 0;
  trace += 'state=' + pointerHex(record) + ':' + hex32(value) + ';';
  if (!itemQuantityInProgress) {
    trace += 'category=' + hex32(value & 0xff) + ';';
  }
  return value;
}, 'int', ['pointer'], 'thiscall');

const itemQuantityField15 = new NativeCallback(record => {
  const value = currentVector.auxiliary & 0xff;
  trace += 'field15=' + pointerHex(record) + ':' + hex32(value) + ';';
  return value;
}, 'uint8', ['pointer'], 'thiscall');

const itemQuantityField16 = new NativeCallback(record => {
  const value = currentVector.auxiliary & 0xff;
  trace += 'field16=' + pointerHex(record) + ':' + hex32(value) + ';';
  return value;
}, 'uint8', ['pointer'], 'thiscall');

keepAlive.push(installWindowTracker, readRecordByte, readGlobalU32,
               moveWindowImage, populatePanel, drawItemState,
               initializeRenderBlock, renderStyledText, readState,
               notify40Bef7, dispatchBase, getCapture, setCapture,
               releaseCapture, clientToScreen, pointInRectangle,
               setDialogItemText, enableWindow, formatText,
               copyItemLabel, itemLabelEarly, itemLabelByte,
               itemLabelState, itemQuantityField15, itemQuantityField16);
Interceptor.replace(address(0x46280a), installWindowTracker);
Interceptor.replace(address(0x472c70), readRecordByte);
Interceptor.replace(address(0x45f670), readGlobalU32);
Interceptor.replace(address(0x46341d), moveWindowImage);
Interceptor.replace(address(0x40c843), populatePanel);
Interceptor.replace(address(0x40e340), drawItemState);
Interceptor.replace(address(0x4613f3), initializeRenderBlock);
Interceptor.replace(address(0x46146f), renderStyledText);
Interceptor.replace(address(0x472840), readState);
Interceptor.replace(address(0x40bef7), notify40Bef7);
Interceptor.replace(address(0x47fc7d), copyItemLabel);
Interceptor.replace(address(0x40c76e), itemLabelEarly);
Interceptor.replace(address(0x41dd70), itemQuantityField15);
Interceptor.replace(address(0x41ddb0), itemQuantityField16);
Interceptor.replace(address(0x409540), itemLabelByte);
Interceptor.replace(address(0x40c812), itemLabelState);
replaceIat('GetCapture', getCapture);
replaceIat('SetCapture', setCapture);
replaceIat('ReleaseCapture', releaseCapture);
replaceIat('ClientToScreen', clientToScreen);
replaceIat('PtInRect', pointInRectangle);
replaceIat('SetDlgItemTextA', setDialogItemText);
replaceIat('EnableWindow', enableWindow);
replaceIat('wsprintfA', formatText);

Interceptor.attach(address(0x47024b), {
  onEnter(args) {
    if (currentVector.operation === 0x47026d) {
      const value = this.context.esp.add(4).readU32();
      trace += 'activate=' + hex32(value) + ';';
    }
  }
});

Interceptor.attach(address(0x470431), {
  onEnter() {
    if (currentVector.operation === 0x4708f1 ||
        currentVector.operation === 0x47072d) trace += 'measure;';
  }
});

Interceptor.attach(address(0x461ef3), {
  onEnter(args) {
    if (currentVector.operation === 0x461ef3 ||
        currentVector.operation === 0x470493) {
      itemLabelOutput = args[0];
    }
  }
});

Interceptor.attach(address(0x4621bb), {
  onEnter() {
    itemQuantityInProgress = true;
  },
  onLeave() {
    itemQuantityInProgress = false;
  }
});

function makeWrapper(rva, argc, calleeCleanup, returnType = 'uint32') {
  const trampoline = Memory.alloc(32);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7f) throw new Error('wrapper cleanup too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  trampoline.add(callOffset + 1).writeS32(
      address(rva).sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, returnType,
      ['pointer', 'uint32', 'uint32', 'uint32', 'uint32']);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const moveItem = makeWrapper(0x4703f5, 2, 8);
const measureItem = makeWrapper(0x470431, 1, 4, 'pointer');
const alignItem = makeWrapper(0x4708f1, 2, 8);
const setActivation = makeWrapper(0x47024b, 1, 4);
const dispatchMouseMessage = makeWrapper(0x47026d, 3, 12);
const refreshItemDetails = makeWrapper(0x470493, 0, 0);
const formatItemLabel = makeWrapper(0x461ef3, 2, 0);
const formatItemQuantity = makeWrapper(0x4621bb, 2, 0);
const populateItem = makeWrapper(0x470103, 0, 0);
const paintItem = makeWrapper(0x47018c, 2, 8);
const rebuildItem = makeWrapper(0x47072d, 0, 0);
const itemVisible = new NativeFunction(
    address(0x470664), 'uint32', ['pointer'], 'fastcall');
keepAlive.push(itemVisible);

const rows = vectors.map(vector => {
  currentVector = vector;
  trace = '';
  itemLabelCategoryText = null;
  itemLabelOutput = null;
  itemQuantityInProgress = false;
  const receiverSize = vector.operation === 0x47072d ? 0x1600 : 0x100;
  const receiver = Memory.alloc(receiverSize);
  receiver.writeByteArray(Array(receiverSize).fill(0xa5));
  const vtable = Memory.alloc(8);
  vtable.writePointer(ptr(0));
  vtable.add(4).writePointer(dispatchBase);
  receiver.writePointer(vtable);
  receiver.add(4).writeU32(vector.window >>> 0);
  receiver.add(0x20).writeU32(vector.cell_window >>> 0);
  receiver.add(0x10).writeS32(vector.auxiliary | 0);
  if (vector.operation === 0x470493) receiver.add(0x0c).writeS32(vector.x | 0);
  receiver.add(0x18).writeS32(vector.x | 0);
  receiver.add(0x1c).writeS32(vector.y | 0);
  receiver.add(0x24).writeS32(vector.auxiliary | 0);
  receiver.add(0x28).writeU8(vector.x & 0xff);
  const byte29 = vector.operation === 0x47018c ? vector.auxiliary : vector.y;
  receiver.add(0x29).writeU8(byte29 & 0xff);
  if (vector.operation === 0x47026d) {
    receiver.add(0x10).writeS32(vector.target_right | 0);
    receiver.add(0x14).writeS32(vector.auxiliary | 0);
  }
  const target = Memory.alloc(16);
  target.writeS32(vector.target_left | 0);
  target.add(4).writeS32(vector.target_top | 0);
  target.add(8).writeS32(vector.target_right | 0);
  target.add(12).writeS32(vector.target_bottom | 0);
  keepAlive.push(receiver, vtable, target);

  let result = 0;
  let state = '';
  if (vector.operation === 0x4703f5) {
    moveItem(receiver, vector.x | 0, vector.y | 0, 0, 0);
    state = ' state=' + hex32(receiver.add(0x18).readU32()) + ':' +
        hex32(receiver.add(0x1c).readU32());
  } else if (vector.operation === 0x470431) {
    const size = Memory.alloc(8);
    keepAlive.push(size);
    const returned = measureItem(receiver, size.toUInt32(), 0, 0, 0);
    result = returned.equals(size) ? 1 : 0;
    state = ' size=' + hex32(size.readU32()) + ':' +
        hex32(size.add(4).readU32());
  } else if (vector.operation === 0x470664) {
    result = itemVisible(receiver);
    state = ' state=0';
  } else if (vector.operation === 0x47024b) {
    setActivation(receiver, vector.x | 0, 0, 0, 0);
    state = ' state=' + hex32(receiver.add(0x14).readU32());
  } else if (vector.operation === 0x4708f1) {
    result = alignItem(receiver, vector.mode | 0, target.toUInt32(), 0, 0);
    state = ' rect=' + rectangleText(target);
  } else if (vector.operation === 0x470103) {
    populateItem(receiver, 0, 0, 0, 0);
  } else if (vector.operation === 0x47018c) {
    paintItem(receiver, vector.x | 0, vector.y | 0, 0, 0);
  } else if (vector.operation === 0x47026d) {
    result = dispatchMouseMessage(
        receiver, vector.mode | 0, vector.y | 0, vector.x | 0, 0);
    state = ' state=' + hex32(receiver.add(0x14).readU32());
  } else if (vector.operation === 0x470493) {
    const category = Memory.allocUtf8String(
        'CAT' + hex32(vector.target_left & 0xff).slice(6));
    const tableSlot = moduleBase.add(
        0x8bc50 + ((vector.target_left & 0xff) * 4));
    Memory.protect(tableSlot, 4, 'rw-');
    tableSlot.writePointer(category);
    keepAlive.push(category);
    itemLabelCategoryText = category;
    try {
      refreshItemDetails(receiver, 0, 0, 0, 0);
    } catch (error) {
      throw new Error('item details ' + vector.case + ' trace=' + trace +
                      ' error=' + error.message);
    }
  } else if (vector.operation === 0x47072d) {
    rebuildItem(receiver, 0, 0, 0, 0);
    state = ' state=' + hex32(receiver.add(0x0c).readU32()) + ':' +
        hex32(receiver.add(0x10).readU32()) + ':' +
        hex32(receiver.add(0x14).readU32()) + ':' +
        hex32(receiver.add(0x18).readU32());
  } else if (vector.operation === 0x461ef3) {
    const category = Memory.allocUtf8String(
        'CAT' + hex32(vector.target_left & 0xff).slice(6));
    const tableSlot = moduleBase.add(
        0x8bc50 + ((vector.target_left & 0xff) * 4));
    Memory.protect(tableSlot, 4, 'rw-');
    tableSlot.writePointer(category);
    itemLabelCategoryText = category;
    const output = Memory.alloc(0x20);
    output.writeByteArray(Array(0x20).fill(0x23));
    try {
      formatItemLabel(ptr(0), output.toUInt32(), vector.x | 0, 0, 0);
    } catch (error) {
      throw new Error('label ' + vector.case + ' trace=' + trace +
                      ' error=' + error.message);
    }
    state = ' text=' + output.readUtf8String();
    keepAlive.push(category, output);
  } else if (vector.operation === 0x4621bb) {
    const output = Memory.alloc(0x20);
    output.writeByteArray(Array(0x20).fill(0x23));
    output.add(0x1f).writeU8(0);
    const outputWord = vector.resource_result === 0 ? 0 : output.toUInt32();
    result = formatItemQuantity(
        ptr(0), vector.x | 0, outputWord, 0, 0);
    state = outputWord === 0 ? ' text=<null>'
                             : ' text=' + output.readUtf8String();
    keepAlive.push(output);
  } else {
    throw new Error('unknown item layout operation: ' + vector.operation);
  }
  return 'name=' + vector.case + ' result=' + hex32(result) + state +
      ' events=' + trace;
});

send({done: true, rows: rows});
'''


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('item layout vector file is empty')

  def word(name, row):
    return int(row[name], 16)

  return [{
      'case': row['case'],
      'operation': word('operation', row),
      'window': word('window', row),
      'cell_window': word('cell_window', row),
      'auxiliary': word('auxiliary', row),
      'x': word('x', row),
      'y': word('y', row),
      'window_left': word('window_left', row),
      'window_top': word('window_top', row),
      'window_right': word('window_right', row),
      'window_bottom': word('window_bottom', row),
      'client_left': word('client_left', row),
      'client_top': word('client_top', row),
      'client_right': word('client_right', row),
      'client_bottom': word('client_bottom', row),
      'cell_width': word('cell_width', row),
      'cell_height': word('cell_height', row),
      'mode': word('mode', row),
      'target_left': word('target_left', row),
      'target_top': word('target_top', row),
      'target_right': word('target_right', row),
      'target_bottom': word('target_bottom', row),
      'resource_result': word('resource_result', row),
      'is_window_result': word('is_window_result', row),
      'set_position_result': word('set_position_result', row),
  } for row in rows]


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
      finished.set()
    elif message.get('type') == 'send':
      payload = message.get('payload', {})
      if 'error' in payload:
        errors.append(payload['error'])
      else:
        payloads.append(payload)
      finished.set()

  import_names = ('IsWindow', 'GetWindowRect', 'GetClientRect', 'SetWindowPos',
                  'GetDlgItem', 'GetCapture', 'SetCapture', 'ReleaseCapture',
                  'ClientToScreen', 'PtInRect', 'SetDlgItemTextA',
                  'EnableWindow', 'wsprintfA', 'SetScrollPos', 'GetParent',
                  'MoveWindow')
  iat = {name: find_import_iat(executable, name) for name in import_names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('item layout worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass
    if session is not None:
      session.detach()


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--case')
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors = load_vectors(args.vectors.resolve())
  if args.case:
    vectors = [vector for vector in vectors if vector['case'] == args.case]
    if not vectors:
      raise ValueError('differential case was not found: ' + args.case)
  digest = sha256(executable)
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, working_directory)
  command = [str(probe), str(args.vectors.resolve())]
  if args.case:
    command.append(args.case)
  completed = subprocess.run(
      command, check=True, capture_output=True, text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index in range(min(len(cxx_rows), len(native_rows))):
      if cxx_rows[index] != native_rows[index]:
        cxx = cxx_rows[index]
        native = native_rows[index]
        difference = next(
            (offset for offset, (left, right) in enumerate(zip(cxx, native))
             if left != right), min(len(cxx), len(native)))
        print(f'mismatch at row {index}, character {difference}, lengths '
              f'{len(cxx)}/{len(native)}: C++={cxx!a} native={native!a}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} '
            f'native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'window-item-layout',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [
            '0x00461EF3', '0x004621BB', '0x00470103', '0x0047018C',
            '0x0047024B', '0x0047026D', '0x004703F5', '0x00470431',
            '0x00470493', '0x00470664', '0x0047072D', '0x004708F1'
        ],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window-item-layout snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
