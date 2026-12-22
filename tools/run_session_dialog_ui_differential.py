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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'session_dialog_ui.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const object = Memory.alloc(0x120);
const point = Memory.alloc(8);
const rectangleBase = moduleBase.add(__RECTANGLE_RVA__);
const hoverWindowGlobal = moduleBase.add(__HOVER_WINDOW_GLOBAL__);
const activeWindowGlobal = moduleBase.add(__ACTIVE_WINDOW_GLOBAL__);
const unitRecord = Memory.alloc(0x60);
const unitRecords = Memory.alloc(8 * 4);
const fakeItem = ptr('0x11110000');
let events = '';
let hoverWindow = 0;
let capturedWindow = 0;
let capturedLocalBitmap = 0;
let currentOperation = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function pointer32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function bytesHex(pointer) {
  const address = ptr(pointer);
  let result = '';
  for (let index = 0; index < 0x18; index += 1) {
    const value = address.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

function append(event) {
  if (events.length !== 0) events += ',';
  events += event;
}

function fnv1a(block, size, skippedOffset, skippedSize) {
  let hash = 2166136261;
  for (let index = 0; index < size; index += 1) {
    if (index >= skippedOffset && index < skippedOffset + skippedSize) {
      continue;
    }
    hash = Math.imul((hash ^ block.add(index).readU8()) >>> 0, 16777619);
  }
  return hash >>> 0;
}

function getDialogItem(window, item) {
  append('g' + hex32(pointer32(window)) + ':' + item);
  return fakeItem;
}

function enableWindow(window, enable) {
  append('e' + hex32(pointer32(window)) + ':' + enable);
  return 1;
}

function sendMessage(window, message, wparam, lparam) {
  append('s' + hex32(pointer32(window)) + ':' + hex32(message) +
         ':' + hex32(wparam) + ':' + hex32(lparam));
  return 0;
}

function formatStatusText(buffer, format, first, second) {
  append('w' + hex32(first) + ':' + hex32(second));
  const prefix = [
    0xB3, 0xF6, 0xD5, 0xF3, 0xCE, 0xE4, 0xBD, 0xAB,
    0x20, 0x20, 0x2D, 0x20,
  ];
  const values = (first | 0).toString().padStart(2, ' ') + '/' +
      (second | 0).toString().padStart(2, ' ');
  const text = values.split('').map(character => character.charCodeAt(0));
  const bytes = prefix.concat(text);
  buffer.writeByteArray(bytes);
  buffer.add(bytes.length).writeU8(0);
  return bytes.length;
}

function sendDialogItemMessage(window, item, message, wparam, lparam) {
  append('m' + hex32(pointer32(window)) + ':' + hex32(item) + ':' +
         hex32(message) + ':' + hex32(wparam) + ':' + bytesHex(lparam));
  return 0;
}

function setCapture(window) {
  append('c' + hex32(pointer32(window)));
  return window;
}

function getCapture() {
  append('q');
  return ptr(capturedWindow);
}

function notifyHoverOwner(owner, argument) {
  append('n' + hex32(pointer32(owner)) + ':' + hex32(argument));
}

function refreshHover(object) {
  append('r');
}

function activateUnit(value) {
  append('a' + hex32(value));
}

function setActiveWindow(window) {
  append('w' + hex32(pointer32(window)));
  return window;
}

function beginRender() { append('b'); }
function endRender() { append('z'); }
function selectSurface(surface) { append('t' + hex32(surface)); }
function renderSessionItem(object, index) {
  append('i' + hex32(index));
}
function refreshSessionUnit(object, index) {
  append('u' + hex32(index));
}

function configureSurface(state, color, tailColor) {
  append('h' + hex32(state) + ':' + hex32(color) + ':' + hex32(tailColor));
}

function drawBitmap(x, y, width, height, bitmap) {
  const address = pointer32(bitmap);
  const label = address === capturedLocalBitmap ? 'L' :
      (address === statusAllocations[0] ? 'S0' :
       (address === statusAllocations[1] ? 'S1' : hex32(address)));
  append('d' + x + ':' + y + ':' + hex32(width) + ':' + height +
         ':' + label);
}

function captureBitmap(x, y, width, height, bitmap) {
  capturedLocalBitmap = pointer32(bitmap);
  append('K' + x + ':' + y + ':' + hex32(width) + ':' + height);
}

function shadePalette(width, height, bitmap, source, mask,
                      value0b, value00, optional, value06) {
  capturedLocalBitmap = pointer32(mask);
  append('P' + hex32(width) + ':' + height + ':' +
         hex32(pointer32(bitmap)) + ':' +
         hex32(value0b) + ':' + hex32(value00) + ':' + hex32(value06) +
         ':' + (pointer32(source) === pointer32(mask) ? '1' : '0') + ':' +
         (pointer32(optional) === 0 ? '1' : '0'));
}

function shadeBitmap(pixels, width, height, blue, green, red, transparent,
                     mode) {
  capturedLocalBitmap = pointer32(pixels);
  append('B' + width + ':' + height + ':' + blue + ':' + green + ':' + red +
         ':' + transparent + ':' + mode);
}

function moveText(x, y) {
  append('X' + hex32(x) + ':' + hex32(y));
}

function setTextSurfaceState(value) { append('S' + hex32(value)); }
function setTextShadowEnabled(value) { append('E' + hex32(value)); }
function setTextShadowIndex(value) { append('I' + hex32(value)); }
function setTextColor(value) { append('C' + hex32(value)); }
function setTextTailColor(value) { append('L' + hex32(value)); }

let statusAllocationIndex = 0;
const statusAllocations = [];
const statusBuffers = [];
function resolveStatusBitmap(holder, offset, first, count) {
  if (currentOperation === 'paint-status-panel') {
    append('R' + hex32(offset) + ':' + hex32(first) + ':' + hex32(count));
  }
  return ptr('0x50000000');
}
function allocateStatusBuffer(size) {
  const index = statusAllocationIndex++ & 1;
  const block = Memory.alloc(size);
  statusBuffers[index] = block;
  keepAlive.push(block);
  statusAllocations[index] = pointer32(block);
  if (currentOperation === 'paint-status-panel') {
    append('A' + index + ':' + hex32(size));
  }
  return pointer32(block);
}
function freeStatusBuffer(block) {
  const value = pointer32(block);
  if (currentOperation === 'paint-status-panel') {
    append('F' + (value === statusAllocations[0] ? 0 : 1));
  }
}
function swapStatusHeapRetry(value) {
  if (currentOperation === 'paint-status-panel') {
    append('H' + hex32(value));
  }
  return 0x17;
}

const levelFormat = moduleBase.add(0x8e458);
function drawFormattedText(ignored, first, value) {
  if (pointer32(first) === pointer32(levelFormat)) {
    append('N' + bytesHex(first) + ':' + hex32(value));
  } else {
    append('Q' + bytesHex(first));
  }
}

const originalPointInRectangle = new NativeFunction(
    moduleBase.add(__POINT_RECT_IAT__).readPointer(), 'int',
    ['pointer', 'int32', 'int32'], 'stdcall');
keepAlive.push(originalPointInRectangle);

function pointInRectangle(rectangle, x, y) {
  const offset = rectangle.sub(rectangleBase).toUInt32();
  append('p' + hex32(offset) + ':' + x + ':' + y);
  return originalPointInRectangle(rectangle, x, y);
}

function replaceImport(rva, replacement) {
  const iat = moduleBase.add(rva);
  Memory.protect(iat, Process.pointerSize, 'rw-');
  iat.writePointer(replacement);
}

const getDialogItemReplacement = new NativeCallback(
    getDialogItem, 'pointer', ['pointer', 'int32'], 'stdcall');
const enableWindowReplacement = new NativeCallback(
    enableWindow, 'int', ['pointer', 'int'], 'stdcall');
const sendMessageReplacement = new NativeCallback(
    sendMessage, 'int', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const pointInRectangleReplacement = new NativeCallback(
    pointInRectangle, 'int', ['pointer', 'int32', 'int32'], 'stdcall');
const formatStatusTextReplacement = new NativeCallback(
    formatStatusText, 'int', ['pointer', 'pointer', 'uint32', 'uint32']);
const sendDialogItemMessageReplacement = new NativeCallback(
    sendDialogItemMessage, 'int',
    ['pointer', 'int', 'uint', 'uint', 'uint'], 'stdcall');
const setCaptureReplacement = new NativeCallback(
    setCapture, 'pointer', ['pointer'], 'stdcall');
const getCaptureReplacement = new NativeCallback(
    getCapture, 'pointer', [], 'stdcall');
const setActiveWindowReplacement = new NativeCallback(
    setActiveWindow, 'pointer', ['pointer'], 'stdcall');
keepAlive.push(getDialogItemReplacement, enableWindowReplacement,
               sendMessageReplacement, pointInRectangleReplacement,
               formatStatusTextReplacement,
               sendDialogItemMessageReplacement, setCaptureReplacement,
               getCaptureReplacement, setActiveWindowReplacement);
replaceImport(__GET_ITEM_IAT__, getDialogItemReplacement);
replaceImport(__ENABLE_WINDOW_IAT__, enableWindowReplacement);
replaceImport(__SEND_MESSAGE_IAT__, sendMessageReplacement);
replaceImport(__POINT_RECT_IAT__, pointInRectangleReplacement);
replaceImport(__FORMAT_STATUS_IAT__, formatStatusTextReplacement);
replaceImport(__DIALOG_ITEM_MESSAGE_IAT__,
              sendDialogItemMessageReplacement);
replaceImport(__SET_CAPTURE_IAT__, setCaptureReplacement);
replaceImport(__GET_CAPTURE_IAT__, getCaptureReplacement);
replaceImport(__SET_ACTIVE_WINDOW_IAT__, setActiveWindowReplacement);

const refreshHoverReplacement = new NativeCallback(
    refreshHover, 'void', ['pointer'], 'thiscall');
const notifyHoverOwnerReplacement = new NativeCallback(
    notifyHoverOwner, 'void', ['pointer', 'uint'], 'thiscall');
const activateUnitReplacement = new NativeCallback(
    activateUnit, 'void', ['uint'], 'mscdecl');
const beginRenderReplacement = new NativeCallback(
    beginRender, 'void', [], 'mscdecl');
const endRenderReplacement = new NativeCallback(
    endRender, 'void', [], 'mscdecl');
const selectSurfaceReplacement = new NativeCallback(
    selectSurface, 'void', ['uint'], 'mscdecl');
const renderSessionItemReplacement = new NativeCallback(
    renderSessionItem, 'void', ['pointer', 'uint'], 'thiscall');
const refreshSessionUnitReplacement = new NativeCallback(
    refreshSessionUnit, 'void', ['pointer', 'uint'], 'thiscall');
const configureSurfaceReplacement = new NativeCallback(
    configureSurface, 'void', ['uint', 'uint', 'uint'], 'mscdecl');
const drawBitmapReplacement = new NativeCallback(
    drawBitmap, 'void',
    ['int32', 'int32', 'uint', 'int32', 'pointer'], 'mscdecl');
const captureBitmapReplacement = new NativeCallback(
    captureBitmap, 'void',
    ['int32', 'int32', 'uint', 'int32', 'pointer'], 'mscdecl');
const shadePaletteReplacement = new NativeCallback(
    shadePalette, 'void',
    ['uint', 'int32', 'pointer', 'pointer', 'pointer', 'uint', 'int32',
     'pointer', 'uint'], 'mscdecl');
const shadeBitmapReplacement = new NativeCallback(
    shadeBitmap, 'void',
    ['pointer', 'int32', 'int32', 'uint8', 'uint8', 'uint8', 'uint8',
     'int32'], 'mscdecl');
const moveTextReplacement = new NativeCallback(
    moveText, 'void', ['uint', 'uint'], 'mscdecl');
const setTextSurfaceStateReplacement = new NativeCallback(
    setTextSurfaceState, 'void', ['uint'], 'mscdecl');
const setTextShadowEnabledReplacement = new NativeCallback(
    setTextShadowEnabled, 'void', ['uint'], 'mscdecl');
const setTextShadowIndexReplacement = new NativeCallback(
    setTextShadowIndex, 'void', ['uint'], 'mscdecl');
const setTextColorReplacement = new NativeCallback(
    setTextColor, 'void', ['uint'], 'mscdecl');
const setTextTailColorReplacement = new NativeCallback(
    setTextTailColor, 'void', ['uint'], 'mscdecl');
const drawFormattedTextReplacement = new NativeCallback(
    drawFormattedText, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const resolveStatusBitmapReplacement = new NativeCallback(
    resolveStatusBitmap, 'pointer', ['pointer', 'uint', 'uint', 'uint'],
    'thiscall');
const allocateStatusBufferReplacement = new NativeCallback(
    allocateStatusBuffer, 'uint', ['uint'], 'mscdecl');
const freeStatusBufferReplacement = new NativeCallback(
    freeStatusBuffer, 'void', ['uint'], 'mscdecl');
const swapStatusHeapRetryReplacement = new NativeCallback(
    swapStatusHeapRetry, 'uint', ['uint'], 'mscdecl');
keepAlive.push(refreshHoverReplacement, notifyHoverOwnerReplacement,
               activateUnitReplacement, beginRenderReplacement,
               endRenderReplacement, selectSurfaceReplacement,
               renderSessionItemReplacement,
               refreshSessionUnitReplacement, configureSurfaceReplacement,
               drawBitmapReplacement, captureBitmapReplacement,
               shadePaletteReplacement, shadeBitmapReplacement,
               moveTextReplacement,
               setTextSurfaceStateReplacement, setTextShadowEnabledReplacement,
               setTextShadowIndexReplacement, setTextColorReplacement,
               setTextTailColorReplacement, drawFormattedTextReplacement,
               resolveStatusBitmapReplacement,
               allocateStatusBufferReplacement, freeStatusBufferReplacement,
               swapStatusHeapRetryReplacement);
const statusPanelTarget = moduleBase.add(0x5E3F9);
Interceptor.replace(statusPanelTarget, refreshHoverReplacement);
Interceptor.replace(moduleBase.add(0x746AD), notifyHoverOwnerReplacement);
Interceptor.replace(moduleBase.add(0x79795), activateUnitReplacement);
Interceptor.replace(moduleBase.add(0x1E5DB), beginRenderReplacement);
Interceptor.replace(moduleBase.add(0x1E5F6), endRenderReplacement);
Interceptor.replace(moduleBase.add(0x7CAE3), selectSurfaceReplacement);
const renderSessionItemTarget = moduleBase.add(0x5CE6D);
Interceptor.replace(renderSessionItemTarget, renderSessionItemReplacement);
const refreshSessionUnitTarget = moduleBase.add(0x5CD34);
Interceptor.replace(refreshSessionUnitTarget, refreshSessionUnitReplacement);
Interceptor.replace(moduleBase.add(0x7D1F1), configureSurfaceReplacement);
Interceptor.replace(moduleBase.add(0x7E09B), drawBitmapReplacement);
Interceptor.replace(moduleBase.add(0x7E251), captureBitmapReplacement);
Interceptor.replace(moduleBase.add(0x2FD5A), shadePaletteReplacement);
Interceptor.replace(moduleBase.add(0x306AA), shadeBitmapReplacement);
Interceptor.replace(moduleBase.add(0xEBD7), moveTextReplacement);
Interceptor.replace(moduleBase.add(0xED36), setTextSurfaceStateReplacement);
Interceptor.replace(moduleBase.add(0xED0A), setTextShadowEnabledReplacement);
Interceptor.replace(moduleBase.add(0xECF4), setTextShadowIndexReplacement);
Interceptor.replace(moduleBase.add(0xEC84), setTextColorReplacement);
Interceptor.replace(moduleBase.add(0xECBC), setTextTailColorReplacement);
Interceptor.replace(moduleBase.add(0xFAA0), drawFormattedTextReplacement);
const resolveStatusBitmapTarget = moduleBase.add(0x7FA40);
const allocateStatusBufferTarget = moduleBase.add(0x80FE0);
const freeStatusBufferTarget = moduleBase.add(0x81020);
const swapStatusHeapRetryTarget = moduleBase.add(0x80FF0);

function makeThiscallWrapper(address, argc, calleeCleanup) {
  const trampoline = Memory.alloc(64);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index -= 1) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const cleanup = argc * 4 - calleeCleanup;
  if (cleanup !== 0) code.push(0x83, 0xC4, cleanup);
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(nextOffset)).toInt32());
  const argumentTypes = ['pointer'];
  for (let index = 0; index < argc; index += 1) argumentTypes.push('uint32');
  const wrapper = new NativeFunction(
      trampoline, 'uint32', argumentTypes);
  keepAlive.push(trampoline, wrapper);
  return wrapper;
}

const setSelection = makeThiscallWrapper(0x45C085, 1, 4);
const attachWindow = makeThiscallWrapper(0x45C528, 1, 4);
const sendPrevious = makeThiscallWrapper(0x45D275, 0, 0);
const sendNext = makeThiscallWrapper(0x45D299, 0, 0);
const hoverRegion = makeThiscallWrapper(0x45DF3C, 1, 4);
const updateStatusText = makeThiscallWrapper(0x45DAA5, 0, 0);
const enterHover = makeThiscallWrapper(0x45DFA6, 1, 4);
const trackHover = makeThiscallWrapper(0x45E002, 1, 4);
const finalizeSelection = makeThiscallWrapper(0x45D7AF, 0, 0);
const initializeGraphics = makeThiscallWrapper(0x45DAF5, 0, 0);
const renderItems = makeThiscallWrapper(0x45D217, 0, 0);
const refreshUnits = makeThiscallWrapper(0x45CE20, 0, 0);
const drawUnit = makeThiscallWrapper(0x45CCA0, 1, 4);
const drawUnitOverlay = makeThiscallWrapper(0x45CD34, 1, 4);
const renderSessionItemCall = makeThiscallWrapper(0x45CE6D, 1, 4);
const paintStatusPanel = makeThiscallWrapper(0x45E3F9, 0, 0);

function runVector(vector) {
  currentOperation = vector.operation;
  object.writeByteArray(Array(0x120).fill(0xA5));
  object.add(0x88).writeU32(vector.window);
  object.add(0x108).writeU32(vector.field_108);
  object.add(0x10C).writeU32(vector.field_10C);
  if (vector.operation.startsWith('hover-')) {
    object.add(0x104).writeU32(vector.field_108);
  }
  hoverWindow = vector.window;
  capturedWindow = vector.field_10C;
  hoverWindowGlobal.writeU32(vector.window);
  activeWindowGlobal.writeU32(vector.window);
  if (vector.operation === 'finalize-selection') {
    unitRecord.writeU16(vector.field_108);
    for (let index = 0; index < 8; index += 1) {
      unitRecords.add(index * 4).writePointer(unitRecord);
    }
    object.writePointer(unitRecords);
    object.add(8).writeU8(vector.argument);
  }
  if (vector.operation === 'render-items') {
    object.add(4).writeU32(vector.argument);
  }
  const rendersSessionItem = vector.operation === 'render-session-item';
  if (rendersSessionItem) {
    unitRecord.writeByteArray(Array(0x60).fill(0));
    const recordBytes = [0x4C, 0x75, 0x20, 0x42, 0x75, 0x20, 0x31, 0x32,
                         0x33, 0];
    unitRecord.add(8).writeByteArray(recordBytes);
    unitRecord.add(0x2c).writeU8(7);
    for (let index = 0; index < 8; index += 1) {
      unitRecords.add(index * 4).writePointer(unitRecord);
    }
    object.writePointer(unitRecords);
    object.add(4).writeU32(1);
    object.add(0x0a).writeU8(vector.argument);
    object.add(0x58).writeU32(0x20000000);
    object.add(0x5c).writeU8(4);
    object.add(0x44).writeU32(0x30000000);
    object.add(0x48).writeU8(4);
    object.add(0x110).writeU32(vector.field_10C);
    if (vector.argument < 0x25) {
      object.add(vector.argument * 4 + 0x8c).writeU32(vector.field_108);
    }
  }
  if (vector.operation === 'initialize-graphics') {
    object.add(4).writeU32(vector.argument);
    for (let index = 0; index < vector.argument; index += 1) {
      object.add(0x0a + index).writeU8((vector.field_108 + index) & 0xff);
    }
    object.add(0x50).writeU32(0x100000);
    object.add(0x58).writeU32(0x20000000);
    object.add(0x5c).writeU8(1);
    object.add(0x64).writeU32(0x100000);
    object.add(0x6c).writeU32(0x30000000);
    object.add(0x70).writeU8(1);
    object.add(0x78).writeU32(0x100000);
    object.add(0x80).writeU32(0x40000000);
    object.add(0x84).writeU8(1);
  }
  if (vector.operation.startsWith('draw-unit')) {
    object.add(0x6C).writeU32(0x20000000);
    object.add(0x70).writeU32(1);
    object.add(0x44).writeU32(0x30000000);
    object.add(0x48).writeU32(1);
    object.add(vector.argument + 0x28).writeU8(vector.field_108);
  }
  if (vector.operation === 'paint-status-panel') {
    object.add(0x74).writeU32(0x60000000);
    object.add(0x104).writeU8(vector.field_108);
    statusAllocationIndex = 0;
  }
  rectangleBase.writeS32(vector.rect0_left);
  rectangleBase.add(4).writeS32(vector.rect0_top);
  rectangleBase.add(8).writeS32(vector.rect0_right);
  rectangleBase.add(12).writeS32(vector.rect0_bottom);
  rectangleBase.add(16).writeS32(vector.rect1_left);
  rectangleBase.add(20).writeS32(vector.rect1_top);
  rectangleBase.add(24).writeS32(vector.rect1_right);
  rectangleBase.add(28).writeS32(vector.rect1_bottom);
  point.writeS32(vector.point_x);
  point.add(4).writeS32(vector.point_y);
  events = '';
  capturedLocalBitmap = 0;

  let result = 0;
  if (vector.operation === 'selection') {
    setSelection(object, vector.argument);
  } else if (vector.operation === 'attach') {
    attachWindow(object, vector.argument);
  } else if (vector.operation === 'previous') {
    sendPrevious(object);
  } else if (vector.operation === 'next') {
    sendNext(object);
  } else if (vector.operation === 'hover') {
    result = hoverRegion(point, pointer32(point));
  } else if (vector.operation === 'status-text') {
    updateStatusText(object);
  } else if (vector.operation === 'hover-enter') {
    result = enterHover(object, pointer32(point));
  } else if (vector.operation === 'hover-track') {
    result = trackHover(object, pointer32(point));
  } else if (vector.operation === 'finalize-selection') {
    finalizeSelection(object);
  } else if (vector.operation === 'initialize-graphics') {
    initializeGraphics(object);
  } else if (vector.operation === 'render-items') {
    renderItems(object);
  } else if (vector.operation === 'refresh-units') {
    refreshUnits(object);
  } else if (vector.operation === 'draw-unit') {
    drawUnit(object, vector.argument);
  } else if (vector.operation === 'draw-unit-overlay') {
    Interceptor.revert(refreshSessionUnitTarget);
    try {
      drawUnitOverlay(object, vector.argument);
    } finally {
      Interceptor.replace(refreshSessionUnitTarget,
                          refreshSessionUnitReplacement);
    }
  } else if (vector.operation === 'render-session-item') {
    Interceptor.revert(renderSessionItemTarget);
    try {
      renderSessionItemCall(object, vector.argument);
    } finally {
      Interceptor.replace(renderSessionItemTarget,
                          renderSessionItemReplacement);
    }
  } else if (vector.operation === 'paint-status-panel') {
    Interceptor.revert(statusPanelTarget);
    Interceptor.flush();
    Interceptor.replace(resolveStatusBitmapTarget,
                        resolveStatusBitmapReplacement);
    Interceptor.replace(allocateStatusBufferTarget,
                        allocateStatusBufferReplacement);
    Interceptor.replace(freeStatusBufferTarget, freeStatusBufferReplacement);
    Interceptor.replace(swapStatusHeapRetryTarget,
                        swapStatusHeapRetryReplacement);
    Interceptor.flush();
    try {
      paintStatusPanel(object);
    } finally {
      Interceptor.replace(statusPanelTarget, refreshHoverReplacement);
      Interceptor.revert(resolveStatusBitmapTarget);
      Interceptor.revert(allocateStatusBufferTarget);
      Interceptor.revert(freeStatusBufferTarget);
      Interceptor.revert(swapStatusHeapRetryTarget);
      Interceptor.flush();
    }
  } else {
    throw new Error('unknown operation: ' + vector.operation);
  }

  const skippedSize = vector.operation === 'finalize-selection' ||
      rendersSessionItem ? 4 : 0;
  return vector.case + '|' + vector.operation + '|' + hex32(result & 0xff) +
      '|' + hex32(fnv1a(object, 0x120, 0, skippedSize)) + '|' + events;
}

try {
  const rows = [];
  for (const vector of vectors) {
    try {
      rows.push(runVector(vector));
    } catch (error) {
      throw new Error(vector.case + ': ' + error.message + '\n' + error.stack);
    }
  }
  send({done: true, rows: rows});
} catch (error) {
  send({error: error.message + '\n' + error.stack});
}
'''


def load_vectors(path):
  rows = []
  with path.open(newline='', encoding='utf-8') as stream:
    for row in csv.DictReader(stream, delimiter='\t'):
      rows.append({
          'case': row['case'],
          'operation': row['operation'],
          'argument': int(row['argument'], 0),
          'window': int(row['window'], 0),
          'field_108': int(row['field_108'], 0),
          'field_10C': int(row['field_10c'], 0),
          'point_x': int(row['point_x'], 0),
          'point_y': int(row['point_y'], 0),
          'rect0_left': int(row['rect0_left'], 0),
          'rect0_top': int(row['rect0_top'], 0),
          'rect0_right': int(row['rect0_right'], 0),
          'rect0_bottom': int(row['rect0_bottom'], 0),
          'rect1_left': int(row['rect1_left'], 0),
          'rect1_top': int(row['rect1_top'], 0),
          'rect1_right': int(row['rect1_right'], 0),
          'rect1_bottom': int(row['rect1_bottom'], 0),
      })
  if not rows:
    raise ValueError('differential vector file is empty')
  return rows


def load_reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in modules['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, import_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == import_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(f'{import_name} import is absent')


def run_native(vectors, executable, cwd):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('description', 'native worker failed') + '\n' +
                    message.get('stack', ''))
      finished.set()
      return
    if message.get('type') != 'send':
      return
    payload = message.get('payload', {})
    if 'error' in payload:
      errors.append(payload['error'])
      finished.set()
    elif payload.get('done'):
      payloads.append(payload)
      finished.set()

  source = FRIDA_SOURCE
  replacements = {
      '__VECTORS__': json.dumps(vectors, separators=(',', ':')),
      '__RECTANGLE_RVA__': hex(0x00486798 - 0x00400000),
      '__HOVER_WINDOW_GLOBAL__': hex(0x004B5FE8 - 0x00400000),
      '__ACTIVE_WINDOW_GLOBAL__': hex(0x004B7508 - 0x00400000),
      '__GET_ITEM_IAT__': hex(find_import_iat(executable, 'GetDlgItem')),
      '__ENABLE_WINDOW_IAT__': hex(find_import_iat(executable, 'EnableWindow')),
      '__SEND_MESSAGE_IAT__': hex(find_import_iat(executable, 'SendMessageA')),
      '__POINT_RECT_IAT__': hex(find_import_iat(executable, 'PtInRect')),
      '__FORMAT_STATUS_IAT__': hex(find_import_iat(executable, 'wsprintfA')),
      '__DIALOG_ITEM_MESSAGE_IAT__': hex(find_import_iat(
          executable, 'SendDlgItemMessageA')),
      '__SET_CAPTURE_IAT__': hex(find_import_iat(executable, 'SetCapture')),
      '__GET_CAPTURE_IAT__': hex(find_import_iat(executable, 'GetCapture')),
      '__SET_ACTIVE_WINDOW_IAT__': hex(find_import_iat(
          executable, 'SetActiveWindow')),
  }
  for marker, value in replacements.items():
    source = source.replace(marker, value)

  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(30):
      raise RuntimeError('session dialog UI worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]['rows']
  finally:
    if session is not None:
      session.detach()
    try:
      device.kill(pid)
    except frida.ProcessNotFoundError:
      pass


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--exe', type=Path, required=True)
  parser.add_argument('--working-directory', type=Path)
  parser.add_argument('--cxx-probe', type=Path, required=True)
  parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
  parser.add_argument('--output', type=Path)
  args = parser.parse_args()

  executable = args.exe.resolve()
  cwd = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  vectors_path = args.vectors.resolve()
  vectors = load_vectors(vectors_path)
  digest = hashlib.sha256(executable.read_bytes()).hexdigest()
  if digest != load_reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True, capture_output=True,
      text=True, encoding='utf-8')
  cxx_rows = completed.stdout.splitlines()
  if cxx_rows != native_rows:
    for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
      if expected != actual:
        print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
        break
    if len(cxx_rows) != len(native_rows):
      print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
    return 1

  output_digest = hashlib.sha256(
      ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'session-dialog-ui',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
        'vectorCount': len(cxx_rows),
        'outputSha256': output_digest,
        'functions': [
            '0x0045C085', '0x0045C528', '0x0045D275',
            '0x0045D299', '0x0045DAA5', '0x0045DF3C',
            '0x0045DFA6', '0x0045E002', '0x0045D7AF',
            '0x0045D217', '0x0045CE20', '0x0045CCA0',
            '0x0045CD34', '0x0045CE6D', '0x0045DAF5', '0x0043030E',
            '0x0045E158', '0x0045E3F9',
        ],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(cxx_rows)} session dialog UI snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
