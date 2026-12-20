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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'window_transition.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentObject = null;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function crc32(target, size) {
  let crc = 0xffffffff;
  for (let index = 0; index < size; index += 1) {
    crc ^= target.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function methodOffset(methodObject) {
  return methodObject.sub(currentObject).toUInt32();
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

const isWindow = new NativeCallback(window => {
  trace += 'iswindow=' + hex32(window.toUInt32()) + ';';
  return currentVector.window_valid ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const isWindowVisible = new NativeCallback(window => {
  trace += 'visible=' + hex32(window.toUInt32()) + ';';
  return currentVector.visible_valid ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const lockWindow = new NativeCallback(window => {
  trace += 'lock=' + hex32(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getDeviceContext = new NativeCallback(window => {
  trace += 'getdc=' + hex32(window.toUInt32()) + ';';
  return ptr(0x50000000);
}, 'pointer', ['pointer'], 'stdcall');
const releaseDeviceContext = new NativeCallback((window, deviceContext) => {
  trace += 'releasedc=' + hex32(window.toUInt32()) + ':' +
      hex32(deviceContext.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const invalidateRect = new NativeCallback((window, rectangle, erase) => {
  trace += 'invalidate=' + hex32(window.toUInt32()) + ':' + erase + ':' +
      (rectangle.isNull() ? '0' : '1') + ';';
  return 1;
}, 'int', ['pointer', 'pointer', 'int'], 'stdcall');
const updateWindow = new NativeCallback(window => {
  trace += 'update=' + hex32(window.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getClientRect = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(currentVector.client_left | 0);
  rectangle.add(4).writeS32(currentVector.client_top | 0);
  rectangle.add(8).writeS32(currentVector.client_right | 0);
  rectangle.add(12).writeS32(currentVector.client_bottom | 0);
  trace += 'client=' + hex32(window.toUInt32()) + ':' +
      hex32(currentVector.client_left) + ':' +
      hex32(currentVector.client_top) + ':' +
      hex32(currentVector.client_right) + ':' +
      hex32(currentVector.client_bottom) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  trace += 'send=' + hex32(window.toUInt32()) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(lparam) + ';';
  return message === 0x173 ? (currentVector.message_173_result | 0) : 0x11111111;
}, 'int', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const showWindow = new NativeCallback((window, command) => {
  trace += 'show=' + hex32(window.toUInt32()) + ':' + hex32(command) + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const setWindowPos = new NativeCallback(
    (window, insertAfter, x, y, width, height, flags) => {
      trace += 'setpos=' + hex32(window.toUInt32()) + ':' +
          hex32(insertAfter.toUInt32()) + ':' + hex32(x) + ':' + hex32(y) +
          ':' + hex32(width) + ':' + hex32(height) + ':' + hex32(flags) + ';';
      return 1;
    }, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
    'stdcall');
const swapHeapRetry = new NativeCallback(value => {
  const previous = value === 0 ? (currentVector.heap_retry_previous >>> 0) : 0;
  trace += 'retry=' + hex32(value) + ':' + hex32(previous) + ';';
  return previous;
}, 'uint', ['uint'], 'mscdecl');
const allocateHeap = new NativeCallback(size => {
  trace += 'allocate=' + hex32(size) + ';';
  return ptr(currentVector.allocation_result >>> 0);
}, 'pointer', ['uint'], 'mscdecl');
const freeHeap = new NativeCallback(block => {
  trace += 'free=' + hex32(block.toUInt32()) + ';';
}, 'void', ['pointer'], 'mscdecl');
const selectSurface = new NativeCallback(surfaceIndex => {
  trace += 'select=' + hex32(surfaceIndex) + ';';
}, 'void', ['int'], 'mscdecl');
const captureSurface = new NativeCallback((x, y, width, height, bitmap) => {
  trace += 'capture=' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
      ':' + hex32(height) + ':' + hex32(bitmap.toUInt32()) + ';';
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const initializeSurfacePayload = new NativeCallback(
    (surfaceObject, bits, width, height) => {
      trace += 'payload=' + hex32(methodOffset(surfaceObject)) + ':' +
          hex32(bits.toUInt32()) + ':' + hex32(width) + ':' + hex32(height) +
          ';';
      return currentVector.payload_result | 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');
const resizeSurface = new NativeCallback(
    (surfaceObject, bits, width, height) => {
      trace += 'resize=' + hex32(methodOffset(surfaceObject)) + ':' +
          hex32(bits.toUInt32()) + ':' + hex32(width) + ':' + hex32(height) +
          ';';
      return currentVector.payload_result | 0;
    }, 'int', ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');
const surfaceHeight = new NativeCallback(surfaceObject => {
  trace += 'height=' + hex32(methodOffset(surfaceObject)) + ';';
  return currentVector.surface_height >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const surfaceWidth = new NativeCallback(surfaceObject => {
  trace += 'width=' + hex32(methodOffset(surfaceObject)) + ';';
  return currentVector.surface_width >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const imageListHeight = new NativeCallback(holder => {
  trace += 'ilheight=' + hex32(methodOffset(holder)) + ':' +
      hex32(currentVector.image_list_height) + ';';
  return currentVector.image_list_height | 0;
}, 'int', ['pointer'], 'thiscall');
const imageListWidth = new NativeCallback(holder => {
  trace += 'ilwidth=' + hex32(methodOffset(holder)) + ':' +
      hex32(currentVector.image_list_width) + ';';
  return currentVector.image_list_width | 0;
}, 'int', ['pointer'], 'thiscall');
const imageListSize = new NativeCallback((holder, width, height) => {
  width.writeS32(currentVector.image_list_width | 0);
  height.writeS32(currentVector.image_list_height | 0);
  trace += 'ilsize=' + hex32(methodOffset(holder)) + ':' +
      hex32(currentVector.image_list_width) + ':' +
      hex32(currentVector.image_list_height) + ';';
}, 'void', ['pointer', 'pointer', 'pointer'], 'thiscall');
const imageListRender = new NativeCallback(
    (surfaceObject, deviceContext, x, y, maskFlag, drawFlags) => {
      trace += 'render=' + hex32(methodOffset(surfaceObject)) + ':' +
          hex32(deviceContext.toUInt32()) + ':' + hex32(x) + ':' + hex32(y) +
          ':' + hex32(maskFlag) + ':' + hex32(drawFlags) + ';';
      return 1;
    }, 'int', ['pointer', 'pointer', 'int', 'int', 'uint', 'uint'], 'thiscall');
const createCompatibleDc = new NativeCallback(deviceContext => {
  trace += 'compatdc=' + hex32(deviceContext.toUInt32()) + ';';
  return ptr(currentVector.compatible_dc >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const objectField472840 = new NativeCallback(object => {
  trace += 'field472840=' + hex32(methodOffset(object)) + ';';
  return currentVector.object_field_472840 >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const selectObject = new NativeCallback((deviceContext, object) => {
  trace += 'select=' + hex32(deviceContext.toUInt32()) + ':' +
      hex32(object.toUInt32()) + ';';
  return ptr(0x77777777);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const bitBlt = new NativeCallback(
    (destination, x, y, width, height, source, sourceX, sourceY, operation) => {
      trace += 'bitblt=' + hex32(destination.toUInt32()) + ':' + hex32(x) +
          ':' + hex32(y) + ':' + hex32(width) + ':' + hex32(height) + ':' +
          hex32(source.toUInt32()) + ':' + hex32(sourceX) + ':' +
          hex32(sourceY) + ':' + hex32(operation) + ';';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'pointer', 'int',
               'int', 'uint'], 'stdcall');
const deleteCompatibleDc = new NativeCallback(deviceContext => {
  trace += 'deletedc=' + hex32(deviceContext.toUInt32()) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const beginPaint = new NativeCallback((window, paint) => {
  const deviceContext = currentVector.paint_dc >>> 0;
  paint.writePointer(ptr(deviceContext));
  trace += 'beginpaint=' + hex32(window.toUInt32()) + ':' +
      hex32(deviceContext) + ';';
  return ptr(deviceContext);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const endPaint = new NativeCallback((window, paint) => {
  trace += 'endpaint=' + hex32(window.toUInt32()) + ':' +
      hex32(paint.readU32()) + ';';
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const dispatchWindowMessage = new NativeCallback((object, message, deviceContext,
                                                   parameter) => {
  trace += 'dispatch=' + hex32(methodOffset(object)) + ':' + hex32(message) +
      ':' + hex32(deviceContext.toUInt32()) + ':' + hex32(parameter) + ';';
  return currentVector.dispatch_result >>> 0;
}, 'uint', ['pointer', 'int', 'pointer', 'uint'], 'thiscall');
const createToolbar = new NativeCallback(
    (parent, style, id, bitmapCount, bitmapInstance, bitmapId, buttons,
     buttonCount, buttonWidth, buttonHeight, bitmapWidth, bitmapHeight,
     structureSize) => {
      trace += 'create=' + hex32(parent.toUInt32()) + ':' + hex32(style) +
          ':' + hex32(id) + ':' + hex32(bitmapCount) + ':' +
          hex32(bitmapInstance.toUInt32()) + ':' + hex32(bitmapId) + ':' +
          hex32(buttons.toUInt32()) + ':' + hex32(buttonCount) + ':' +
          hex32(buttonWidth) + ':' + hex32(buttonHeight) + ':' +
          hex32(bitmapWidth) + ':' + hex32(bitmapHeight) + ':' +
          hex32(structureSize) + ';';
      return ptr(currentVector.toolbar_result >>> 0);
    }, 'pointer', ['pointer', 'uint', 'uint', 'int', 'pointer', 'uint',
                    'pointer', 'int', 'int', 'int', 'int', 'int', 'uint'],
    'stdcall');
const attachToolbar = new NativeCallback((object, window) => {
  trace += 'attach=' + hex32(methodOffset(object)) + ':' +
      hex32(window.toUInt32()) + ';';
}, 'void', ['pointer', 'pointer'], 'thiscall');
const createWindowEx = new NativeCallback(
    (extendedStyle, className, windowName, style, x, y, width, height, parent,
     menu, instance, parameter) => {
      trace += 'createwindowex=' + hex32(extendedStyle) + ':' +
          hex32(className.toUInt32()) + ':' + hex32(windowName.toUInt32()) +
          ':' + hex32(style) + ':' + hex32(x) + ':' + hex32(y) + ':' +
          hex32(width) + ':' + hex32(height) + ':' + hex32(parent.toUInt32()) +
          ':' + hex32(menu.toUInt32()) + ':' + hex32(instance.toUInt32()) +
          ':' + hex32(parameter.toUInt32()) + ';';
      return ptr(currentVector.create_window_result >>> 0);
    }, 'pointer', ['uint', 'pointer', 'pointer', 'uint', 'int', 'int', 'int',
                    'int', 'pointer', 'pointer', 'pointer', 'pointer'],
    'stdcall');
const setParent = new NativeCallback((child, parent) => {
  trace += 'setparent=' + hex32(child.toUInt32()) + ':' +
      hex32(parent.toUInt32()) + ';';
  return ptr(0x61616161);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const moveWindow = new NativeCallback(
    (window, x, y, width, height, repaint) => {
      trace += 'move=' + hex32(window.toUInt32()) + ':' + hex32(x) + ':' +
          hex32(y) + ':' + hex32(width) + ':' + hex32(height) + ':' +
          hex32(repaint) + ';';
      return 1;
    }, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const loadSurfaceResource = new NativeCallback(
    (surface, instance, resourceId) => {
      trace += 'loadsurface=' + hex32(methodOffset(surface)) + ':' +
          hex32(instance.toUInt32()) + ':' + hex32(resourceId) + ';';
      return currentVector.load_surface_result >>> 0;
    }, 'uint', ['pointer', 'pointer', 'uint'], 'thiscall');
const isWindowEnabled = new NativeCallback(window => {
  trace += 'enabled=' + hex32(window.toUInt32()) + ';';
  return currentVector.window_enabled_result ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');
const imageListIcon = new NativeCallback(holder => {
  trace += 'icon=' + hex32(methodOffset(holder)) + ';';
  return ptr(currentVector.image_list_icon_result >>> 0);
}, 'pointer', ['pointer'], 'thiscall');
const imageListDraw = new NativeCallback(
    (holder, deviceContext, x, y) => {
      trace += 'ildraw=' + hex32(methodOffset(holder)) + ':' +
          hex32(deviceContext.toUInt32()) + ':' + hex32(x) + ':' + hex32(y) +
          ';';
    }, 'void', ['pointer', 'pointer', 'int', 'int'], 'thiscall');
const drawState = new NativeCallback(
    (deviceContext, brush, callback, data, parameter, x, y, width, height,
     flags) => {
      trace += 'drawstate=' + hex32(deviceContext.toUInt32()) + ':' +
          hex32(brush.toUInt32()) + ':' + hex32(callback.toUInt32()) + ':' +
          hex32(data.toUInt32()) + ':' + hex32(parameter) + ':' +
          hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
          hex32(height) + ':' + hex32(flags) + ';';
      return currentVector.draw_state_result | 0;
    }, 'int', ['pointer', 'pointer', 'pointer', 'pointer', 'uint', 'int',
                'int', 'int', 'int', 'uint'], 'stdcall');
const destroyIcon = new NativeCallback(icon => {
  trace += 'destroyicon=' + hex32(icon.toUInt32()) + ';';
  return currentVector.destroy_icon_result | 0;
}, 'int', ['pointer'], 'stdcall');
const getSysColor = new NativeCallback(index => {
  trace += 'syscolor=' + hex32(index) + ';';
  return currentVector.system_color >>> 0;
}, 'uint', ['int'], 'stdcall');
const createSolidBrush = new NativeCallback(color => {
  trace += 'brush=' + hex32(color) + ';';
  return ptr(currentVector.solid_brush_result >>> 0);
}, 'pointer', ['uint'], 'stdcall');
const fillRect = new NativeCallback((deviceContext, rectangle, brush) => {
  trace += 'fill=' + hex32(deviceContext.toUInt32()) + ':' +
      hex32(rectangle.readU32()) + ':' + hex32(rectangle.add(4).readU32()) +
      ':' + hex32(rectangle.add(8).readU32()) + ':' +
      hex32(rectangle.add(12).readU32()) + ':' + hex32(brush.toUInt32()) + ';';
  return currentVector.fill_rect_result | 0;
}, 'int', ['pointer', 'pointer', 'pointer'], 'stdcall');
const deleteObject = new NativeCallback(object => {
  trace += 'deleteobject=' + hex32(object.toUInt32()) + ';';
  return currentVector.delete_object_result | 0;
}, 'int', ['pointer'], 'stdcall');
const eraseBackground = new NativeCallback(
    (deviceContext, window, rectangle, flags, point) => {
      trace += 'erase47109e=' + hex32(deviceContext.toUInt32()) + ':' +
          hex32(window.toUInt32()) + ':' + (rectangle.isNull() ? '0' : '1') +
          ':' + hex32(flags) + ':' + (point.isNull() ? '0' : '1') + ';';
      return currentVector.erase_background_result >>> 0;
    }, 'uint', ['pointer', 'pointer', 'pointer', 'int', 'pointer'], 'mscdecl');
const dispatchVtable = Memory.alloc(8);
dispatchVtable.add(4).writePointer(dispatchWindowMessage);
const destroySurface = new NativeCallback(surfaceObject => {
  trace += 'destroy=' + hex32(methodOffset(surfaceObject)) + ';';
}, 'void', ['pointer'], 'thiscall');
const initializeSurface = new NativeCallback((surfaceObject, deviceContext) => {
  trace += 'init409b08=' + hex32(methodOffset(surfaceObject)) + ':' +
      hex32(deviceContext.toUInt32()) + ';';
  return currentVector.bitmap_result | 0;
}, 'int', ['pointer', 'pointer'], 'thiscall');
const refreshSurface = new NativeCallback(surfaceObject => {
  trace += 'refresh40a51c=' + hex32(methodOffset(surfaceObject)) + ';';
  return 0x43434343;
}, 'int', ['pointer'], 'thiscall');

keepAlive.push(isWindow, isWindowVisible, lockWindow, getDeviceContext,
               releaseDeviceContext, invalidateRect, updateWindow,
               getClientRect, sendMessage, showWindow, setWindowPos,
               swapHeapRetry, allocateHeap, freeHeap, selectSurface,
               captureSurface, initializeSurfacePayload, resizeSurface,
               surfaceHeight, surfaceWidth, imageListHeight, imageListWidth,
               imageListRender,
                createCompatibleDc, objectField472840, selectObject, bitBlt,
                deleteCompatibleDc, beginPaint, endPaint,
                dispatchWindowMessage, destroySurface, initializeSurface,
                refreshSurface, createToolbar, attachToolbar, isWindowEnabled,
                imageListSize, imageListIcon, imageListDraw, drawState,
                destroyIcon,
                getSysColor, createSolidBrush, fillRect, deleteObject,
                eraseBackground);
muteNativeAudioImports();
replaceIat('IsWindow', isWindow);
replaceIat('IsWindowVisible', isWindowVisible);
replaceIat('LockWindowUpdate', lockWindow);
replaceIat('GetDC', getDeviceContext);
replaceIat('ReleaseDC', releaseDeviceContext);
replaceIat('InvalidateRect', invalidateRect);
replaceIat('UpdateWindow', updateWindow);
replaceIat('GetClientRect', getClientRect);
replaceIat('SendMessageA', sendMessage);
replaceIat('ShowWindow', showWindow);
replaceIat('SetWindowPos', setWindowPos);
replaceIat('CreateCompatibleDC', createCompatibleDc);
replaceIat('SelectObject', selectObject);
replaceIat('BitBlt', bitBlt);
replaceIat('DeleteDC', deleteCompatibleDc);
replaceIat('BeginPaint', beginPaint);
replaceIat('EndPaint', endPaint);
replaceIat('CreateToolbarEx', createToolbar);
replaceIat('CreateWindowExA', createWindowEx);
replaceIat('SetParent', setParent);
replaceIat('MoveWindow', moveWindow);
replaceIat('IsWindowEnabled', isWindowEnabled);
replaceIat('DrawStateA', drawState);
replaceIat('DestroyIcon', destroyIcon);
replaceIat('GetSysColor', getSysColor);
replaceIat('CreateSolidBrush', createSolidBrush);
replaceIat('FillRect', fillRect);
replaceIat('DeleteObject', deleteObject);
Interceptor.replace(address(0x480ff0), swapHeapRetry);
Interceptor.replace(address(0x480fe0), allocateHeap);
Interceptor.replace(address(0x481020), freeHeap);
Interceptor.replace(address(0x47cae3), selectSurface);
Interceptor.replace(address(0x47e251), captureSurface);
Interceptor.replace(address(0x40979d), initializeSurfacePayload);
Interceptor.replace(address(0x40995f), resizeSurface);
Interceptor.replace(address(0x409b08), initializeSurface);
Interceptor.replace(address(0x40a51c), refreshSurface);
Interceptor.replace(address(0x40971d), loadSurfaceResource);
Interceptor.replace(address(0x409c11), surfaceHeight);
Interceptor.replace(address(0x409bf2), surfaceWidth);
Interceptor.replace(address(0x40b7bc), imageListHeight);
Interceptor.replace(address(0x40b78d), imageListWidth);
Interceptor.replace(address(0x40b7eb), imageListSize);
Interceptor.replace(address(0x40a1c2), imageListRender);
Interceptor.replace(address(0x472840), objectField472840);
Interceptor.replace(address(0x409caa), destroySurface);
Interceptor.replace(address(0x46280a), attachToolbar);
Interceptor.replace(address(0x40b80c), imageListIcon);
Interceptor.replace(address(0x40b75f), imageListDraw);
Interceptor.replace(address(0x47109e), eraseBackground);

const releaseObject = new NativeFunction(
    address(0x475efa), 'void', ['pointer'], 'thiscall');
const flushObject = new NativeFunction(
    address(0x475f45), 'void', ['pointer'], 'thiscall');
const retainActivation = new NativeFunction(
    address(0x462d7c), 'void', ['pointer'], 'thiscall');
const releaseActivation = new NativeFunction(
    address(0x462dc9), 'void', ['pointer'], 'thiscall');
const retainSurface = new NativeFunction(
    address(0x46308d), 'void', ['pointer'], 'thiscall');
const releaseSurface = new NativeFunction(
    address(0x463111), 'void', ['pointer'], 'thiscall');
const beginVisible = new NativeFunction(
    address(0x462bde), 'void', ['pointer'], 'thiscall');
const endVisible = new NativeFunction(
    address(0x462cf4), 'void', ['pointer'], 'thiscall');
const setImageList = new NativeFunction(
    address(0x46337d), 'void', ['pointer', 'uint'], 'thiscall');
const setImage = new NativeFunction(
    address(0x4633cf), 'void', ['pointer', 'uint'], 'thiscall');
const moveImage = new NativeFunction(
    address(0x46341d), 'void', ['pointer', 'uint', 'uint'], 'thiscall');
const createToolbarObject = new NativeFunction(
    address(0x46359e), 'pointer',
    ['pointer', 'pointer', 'uint', 'uint', 'int', 'pointer', 'uint', 'pointer',
     'int', 'int', 'int', 'int', 'int', 'uint'], 'thiscall');
const handleToolbarMessage = new NativeFunction(
    address(0x463442), 'uint', ['pointer', 'int', 'pointer', 'uint'],
    'thiscall');
const renderImage = new NativeFunction(
    address(0x463183), 'void', ['pointer', 'int'], 'thiscall');
const handleWindowMessage = new NativeFunction(
    address(0x4632b1), 'uint', ['pointer', 'int', 'pointer', 'uint'],
    'thiscall');
const drawWindowImage = new NativeFunction(
    address(0x472403), 'void',
    ['pointer', 'pointer', 'pointer', 'int', 'uint'], 'mscdecl');
const activateContent = new NativeFunction(
    address(0x462b2c), 'void', ['pointer', 'int'], 'thiscall');
const refreshContentSurface = new NativeFunction(
    address(0x462e1a), 'void', ['pointer'], 'thiscall');
const setContentVisible = new NativeFunction(
    address(0x475e67), 'void', ['pointer', 'int'], 'thiscall');
const refreshSelectedSurface = new NativeFunction(
    address(0x475fc7), 'void', ['pointer', 'int'], 'thiscall');
const createTextWindow = new NativeFunction(
    address(0x462a32), 'pointer',
    ['pointer', 'pointer', 'pointer', 'uint', 'int', 'int', 'int', 'int',
     'int'], 'thiscall');
const createActionWindow = new NativeFunction(
    address(0x462f79), 'pointer',
    ['pointer', 'pointer', 'uint', 'int', 'int', 'int'], 'thiscall');
const constructSessionWindow = new NativeFunction(
    address(0x475d21), 'pointer', ['pointer', 'pointer'], 'thiscall');
const constructTitleWindow = new NativeFunction(
    address(0x476063), 'pointer', ['pointer', 'pointer'], 'thiscall');
const childWindowMock = new NativeCallback(
    (object, parent, companion, field, x, y, width, height, selector) => {
      trace += 'child=' + hex32(methodOffset(object)) + ':' +
          hex32(parent.toUInt32()) + ':' + hex32(companion.toUInt32()) + ':' +
          hex32(field) + ':' + hex32(x) + ':' + hex32(y) + ':' +
          hex32(width) + ':' + hex32(height) + ':' + hex32(selector) + ';';
      return ptr(currentVector.child_window_result >>> 0);
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'uint', 'int', 'int',
                    'int', 'int', 'int'], 'thiscall');
const actionWindowMock = new NativeCallback(
    (object, parent, bitmapId, x, y, visible) => {
      trace += 'action=' + hex32(methodOffset(object)) + ':' +
          hex32(parent.toUInt32()) + ':' + hex32(bitmapId) + ':' + hex32(x) +
          ':' + hex32(y) + ':' + hex32(visible) + ';';
      return ptr(currentVector.action_window_result >>> 0);
    }, 'pointer', ['pointer', 'pointer', 'uint', 'int', 'int', 'int'],
    'thiscall');
keepAlive.push(releaseObject, flushObject, retainActivation, releaseActivation,
               retainSurface, releaseSurface, beginVisible, endVisible,
               setImageList, setImage, moveImage, createToolbarObject, renderImage,
               handleToolbarMessage, handleWindowMessage, drawWindowImage,
               activateContent, refreshContentSurface, setContentVisible,
               refreshSelectedSurface, createTextWindow, createActionWindow,
               constructSessionWindow, constructTitleWindow, childWindowMock,
               actionWindowMock);

function snapshot(vector) {
  currentVector = vector;
  trace = '';
  currentObject = Memory.alloc(0x110);
  address(0x4b6a60).writeU32(vector.program_instance >>> 0);
  address(0x4b5fdc).writeU32(vector.auxiliary_window >>> 0);
  address(0x4b6014).writeU32(vector.repaint_window_6014 >>> 0);
  address(0x4b6018).writeU32(vector.repaint_window_6018 >>> 0);
  for (const [target, value] of [
    [0x486828, vector.value_486828], [0x48682c, vector.value_48682c],
    [0x486900, vector.value_486900], [0x486904, vector.value_486904],
    [0x486908, vector.value_486908], [0x48690c, vector.value_48690c],
    [0x486910, vector.value_486910], [0x486914, vector.value_486914],
    [0x486918, vector.value_486918], [0x48691c, vector.value_48691c]]) {
    address(target).writeU32(value >>> 0);
  }
  for (let index = 0; index < 0x110; index += 1) {
    currentObject.add(index).writeU8(
        (vector.object_seed + index * 11 + 5) & 0xff);
  }
  currentObject.add(8).writeU32(vector.window_handle >>> 0);
  currentObject.add(0x10).writeU32(vector.renderer_index >>> 0);
  currentObject.add(0x14).writeU32(vector.activation_count >>> 0);
  if (vector.operation === 0x46308d || vector.operation === 0x463111) {
    currentObject.add(0x0c).writeU32(vector.surface_count >>> 0);
  } else {
    currentObject.add(0x0c).writeU32(vector.visible_handle >>> 0);
  }
  if (vector.operation === 0x475efa || vector.operation === 0x475f45 ||
      vector.operation === 0x475e67 || vector.operation === 0x475fc7) {
    for (const offset of [0x18, 0x4c, 0x80]) {
      currentObject.add(offset + 8).writeU32(vector.window_handle >>> 0);
      currentObject.add(offset + 0x0c).writeU32(vector.visible_handle >>> 0);
      currentObject.add(offset + 0x14).writeU32(
          vector.activation_count >>> 0);
      currentObject.add(offset + 0x10).writeU32(
          vector.renderer_index >>> 0);
    }
    for (const offset of [0xb4, 0xe0]) {
      currentObject.add(offset + 8).writeU32(vector.window_handle >>> 0);
      currentObject.add(offset + 0x0c).writeU32(vector.surface_count >>> 0);
    }
  }
  if (vector.operation === 0x475efa) {
    releaseObject(currentObject);
  } else if (vector.operation === 0x475f45) {
    flushObject(currentObject);
  } else if (vector.operation === 0x462b2c) {
    activateContent(currentObject, vector.selector | 0);
  } else if (vector.operation === 0x462e1a) {
    refreshContentSurface(currentObject);
  } else if (vector.operation === 0x475e67) {
    setContentVisible(currentObject, vector.selector | 0);
  } else if (vector.operation === 0x475fc7) {
    refreshSelectedSurface(currentObject, vector.selector | 0);
  } else if (vector.operation === 0x462d7c) {
    retainActivation(currentObject);
  } else if (vector.operation === 0x462dc9) {
    releaseActivation(currentObject);
  } else if (vector.operation === 0x46308d) {
    retainSurface(currentObject);
  } else if (vector.operation === 0x463111) {
    releaseSurface(currentObject);
  } else if (vector.operation === 0x462bde) {
    beginVisible(currentObject);
  } else if (vector.operation === 0x462cf4) {
    endVisible(currentObject);
  } else if (vector.operation === 0x46337d) {
    setImageList(currentObject, vector.visible_handle >>> 0);
  } else if (vector.operation === 0x4633cf) {
    setImage(currentObject, vector.renderer_index >>> 0);
  } else if (vector.operation === 0x46341d) {
    moveImage(currentObject, vector.visible_handle >>> 0,
              vector.renderer_index >>> 0);
  } else if (vector.operation === 0x46359e) {
    const result = createToolbarObject(
        currentObject, ptr(vector.toolbar_parent >>> 0),
        vector.toolbar_style >>> 0,
        vector.toolbar_id >>> 0, vector.toolbar_bitmap_count | 0,
        ptr(vector.toolbar_bitmap_instance >>> 0),
        vector.toolbar_bitmap_id >>> 0, ptr(vector.toolbar_buttons >>> 0),
        vector.toolbar_button_count | 0, vector.toolbar_button_width | 0,
        vector.toolbar_button_height | 0, vector.toolbar_bitmap_width | 0,
        vector.toolbar_bitmap_height | 0,
        vector.toolbar_structure_size >>> 0);
    return 'name=' + vector.case + ' trace=' + trace + ' result=' +
        hex32(result.toUInt32()) + ' object=' + hex32(crc32(currentObject, 0x110));
  } else if (vector.operation === 0x463442) {
    const previousVtable = currentObject.readU32();
    currentObject.writePointer(dispatchVtable);
    const result = handleToolbarMessage(
        currentObject, vector.window_message | 0,
        ptr(vector.renderer_index >>> 0), vector.window_message_parameter >>> 0);
    currentObject.writeU32(previousVtable);
    return 'name=' + vector.case + ' trace=' + trace + ' result=' +
        hex32(result) + ' object=' + hex32(crc32(currentObject, 0x110));
  } else if (vector.operation === 0x463183) {
    renderImage(currentObject, vector.image_mode | 0);
  } else if (vector.operation === 0x4632b1) {
    const previousVtable = currentObject.readU32();
    currentObject.writePointer(dispatchVtable);
    const result = handleWindowMessage(
        currentObject, vector.window_message | 0,
        ptr(vector.renderer_index >>> 0), vector.window_message_parameter >>> 0);
    currentObject.writeU32(previousVtable);
    return 'name=' + vector.case + ' trace=' + trace + ' result=' +
        hex32(result) + ' object=' + hex32(crc32(currentObject, 0x110));
  } else if (vector.operation === 0x472403) {
    const rectangle = Memory.alloc(16);
    rectangle.writeS32(vector.client_left | 0);
    rectangle.add(4).writeS32(vector.client_top | 0);
    rectangle.add(8).writeS32(vector.client_right | 0);
    rectangle.add(12).writeS32(vector.client_bottom | 0);
    drawWindowImage(
        ptr(vector.renderer_index >>> 0), currentObject, rectangle,
        vector.window_enabled_result | 0, vector.draw_flags >>> 0);
  } else if (vector.operation === 0x462a32) {
    createTextWindow(
        currentObject, ptr(vector.window_handle >>> 0),
        ptr(vector.visible_handle >>> 0), vector.child_field >>> 0,
        vector.child_x | 0, vector.child_y | 0, vector.child_width | 0,
        vector.child_height | 0, vector.selector | 0);
  } else if (vector.operation === 0x462f79) {
    createActionWindow(
        currentObject, ptr(vector.window_handle >>> 0),
        vector.child_field >>> 0, vector.child_x | 0, vector.child_y | 0,
        vector.selector | 0);
  } else if (vector.operation === 0x475d21 ||
             vector.operation === 0x476063) {
    Interceptor.replace(address(0x462a32), childWindowMock);
    try {
      Interceptor.replace(address(0x462f79), actionWindowMock);
      try {
        if (vector.operation === 0x475d21) {
          constructSessionWindow(
              currentObject, ptr(vector.window_handle >>> 0));
        } else {
          constructTitleWindow(currentObject, ptr(vector.window_handle >>> 0));
        }
      } finally {
        Interceptor.revert(address(0x462f79));
      }
    } finally {
      Interceptor.revert(address(0x462a32));
    }
  } else {
    throw new Error('unknown window transition operation');
  }
  return 'name=' + vector.case + ' trace=' + trace +
      ' object=' + hex32(crc32(currentObject, 0x110));
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
}
'''

FIELDS = ('operation', 'window_valid', 'visible_valid', 'window_handle',
          'visible_handle', 'activation_count', 'surface_count',
          'object_seed', 'client_left', 'client_top', 'client_right',
          'client_bottom', 'heap_retry_previous', 'allocation_result',
          'payload_result', 'bitmap_result', 'message_173_result',
          'surface_height', 'surface_width', 'renderer_index',
          'image_list_height', 'image_list_width', 'image_mode',
          'window_message', 'window_message_parameter', 'paint_dc',
          'object_field_472840', 'compatible_dc', 'dispatch_result',
          'toolbar_parent', 'toolbar_style', 'toolbar_id',
          'toolbar_bitmap_count', 'toolbar_bitmap_instance',
          'toolbar_bitmap_id', 'toolbar_buttons', 'toolbar_button_count',
          'toolbar_button_width', 'toolbar_button_height',
          'toolbar_bitmap_width', 'toolbar_bitmap_height',
          'toolbar_structure_size', 'toolbar_result',
          'window_enabled_result', 'image_list_icon_result',
          'draw_state_result', 'destroy_icon_result', 'system_color',
          'solid_brush_result', 'fill_rect_result', 'delete_object_result',
          'erase_background_result', 'draw_flags', 'selector',
          'child_field', 'child_x', 'child_y', 'child_width',
          'child_height', 'create_window_result', 'child_window_result',
          'action_window_result', 'program_instance', 'auxiliary_window',
          'repaint_window_6014', 'repaint_window_6018', 'value_486828',
          'value_48682c', 'value_486900', 'value_486904', 'value_486908',
          'value_48690c', 'value_486910', 'value_486914', 'value_486918',
          'value_48691c', 'load_surface_result')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter='\t'))
  if not rows:
    raise ValueError('differential vector file is empty')
  vectors = []
  defaults = {
      'payload_result': 1,
      'message_173_result': 1,
  }
  for row in rows:
    vector = {'case': row['case']}
    for field in FIELDS:
      value = row.get(field)
      vector[field] = (int(value, 16) if value
                       else defaults.get(field, 0))
    vectors.append(vector)
  return vectors


def load_reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  for module in data['modules']:
    if module['file'] == 'Ekd5.exe':
      return module['sha256']
  raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
  image = pefile.PE(str(executable), fast_load=True)
  image.parse_data_directories(
      directories=[pefile.DIRECTORY_ENTRY[
          'IMAGE_DIRECTORY_ENTRY_IMPORT']])
  for module in image.DIRECTORY_ENTRY_IMPORT:
    for imported in module.imports:
      if imported.name == imported_name.encode('ascii'):
        return imported.address - image.OPTIONAL_HEADER.ImageBase
  raise RuntimeError(imported_name + ' import is absent')


def run_native_batch(vectors, executable, working_directory):
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get('type') == 'error':
      errors.append(message.get('stack') or
                    message.get('description', 'native worker failed'))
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

  names = ('IsWindow', 'IsWindowVisible', 'LockWindowUpdate', 'GetDC',
           'ReleaseDC', 'InvalidateRect', 'UpdateWindow', 'GetClientRect',
           'SendMessageA', 'ShowWindow', 'SetWindowPos', 'CreateCompatibleDC',
           'SelectObject', 'BitBlt', 'DeleteDC', 'BeginPaint', 'EndPaint',
           'CreateToolbarEx', 'CreateWindowExA', 'SetParent', 'MoveWindow',
           'IsWindowEnabled', 'DrawStateA', 'DestroyIcon', 'GetSysColor',
           'CreateSolidBrush', 'FillRect', 'DeleteObject')
  iat = {name: find_import_iat(executable, name) for name in names}
  source = (FRIDA_SOURCE
            .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
            .replace('__IAT__', json.dumps(iat, separators=(',', ':'))))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(working_directory),
                     stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    device.resume(pid)
    if not finished.wait(45):
      raise RuntimeError('window transition worker produced no snapshot')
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


def run_native(vectors, executable, working_directory):
  rows = []
  batch = []
  for vector in vectors:
    if vector['operation'] in (0x475D21, 0x476063):
      if batch:
        rows.extend(run_native_batch(batch, executable, working_directory))
        batch = []
      rows.extend(run_native_batch([vector], executable, working_directory))
    else:
      batch.append(vector)
  if batch:
    rows.extend(run_native_batch(batch, executable, working_directory))
  return rows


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
        'suite': 'window-transition',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00462A32', '0x00462F79', '0x00475D21',
                      '0x00476063', '0x00462D7C', '0x00462DC9', '0x0046308D',
                      '0x00463111', '0x00475EFA', '0x00475F45',
                      '0x00462BDE', '0x00462CF4', '0x0046337D',
                      '0x004633CF', '0x0046341D', '0x00463183',
                      '0x004632B1', '0x00463442', '0x0046359E',
                      '0x00472403', '0x00462B2C', '0x00462E1A',
                      '0x00475E67', '0x00475FC7'],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} window transition snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
