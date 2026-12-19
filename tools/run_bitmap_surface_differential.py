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
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'bitmap_surface.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let currentSurface = null;
let currentHeader = null;
let currentBits = null;
let currentSource = null;
let currentOutput = null;
let currentScratch = null;
let currentRetryFlag = 0;
let trace = '';

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function raw(pointer) {
  return pointer.toUInt32();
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

const createDisplayDc = new NativeCallback(
    (_driver, _device, _output, _initialization) => {
      trace += 'createdc;';
      return ptr(currentVector.display_dc >>> 0);
    }, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
const deleteDisplayDc = new NativeCallback(dc => {
  trace += 'deletedc=' + hex32(raw(dc)) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const getDeviceCaps = new NativeCallback((dc, index) => {
  trace += currentVector.operation === 0x40a51c
      ? 'depth4096a0=' + hex32(raw(dc)) + ';'
      : 'caps=' + hex32(raw(dc)) + ':' + index + ';';
  return currentVector.depth | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const deleteObject = new NativeCallback(object => {
  trace += 'delete=' + hex32(raw(object)) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const createDibBitmap = new NativeCallback(
    (dc, header, init, bits, info, usage) => {
      trace += 'createdib=' + hex32(raw(dc)) + ':' + init + ':' +
          (header.equals(currentHeader) ? 1 : 0) + ':' +
          (bits.isNull() ? 0 : 1) + ':' +
          (info.equals(currentHeader) ? 1 : 0) + ':' + usage + ';';
      return ptr(currentVector.create_result >>> 0);
    }, 'pointer',
    ['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall');
const createBitmap = new NativeCallback((width, height, planes, bpp, bits) => {
  trace += 'createbitmap=' + width + ':' + height + ':' + planes + ':' +
      bpp + ':' + (bits.isNull() ? 0 : 1);
  if (currentVector.operation === 0x40a58a) {
    trace += ':' + hex32(crc32Pointer(bits, maskOutputSize(currentVector)));
  }
  trace += ';';
  return ptr(currentVector.create_result >>> 0);
}, 'pointer', ['int', 'int', 'uint', 'uint', 'pointer'], 'stdcall');
const createImageList = new NativeCallback((width, height, flags, initial, grow) => {
  trace += 'imagelistcreate=' + width + ':' + height + ':' + flags + ':' +
      initial + ':' + grow + ';';
  return ptr(currentVector.display_dc >>> 0);
}, 'pointer', ['int', 'int', 'uint', 'int', 'int'], 'stdcall');
const addImageList = new NativeCallback((list, bitmap, mask) => {
  trace += 'imagelistadd=' + hex32(raw(list)) + ':' +
      (bitmap.equals(currentSurface.add(0x10).readPointer())
           ? 'bitmap' : 'other') + ':' +
      (mask.equals(currentSurface.add(0x14).readPointer())
           ? 'mask' : 'other') + ';';
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer'], 'stdcall');
const drawImageList = new NativeCallback((list, index, dc, x, y, flags) => {
  trace += 'imagelistdraw=' + hex32(raw(list)) + ':' + index + ':' +
      hex32(raw(dc)) + ':' + x + ':' + y + ':' + flags + ';';
  return 1;
}, 'int', ['pointer', 'int', 'pointer', 'int', 'int', 'uint'], 'stdcall');
const drawImageListEx = new NativeCallback(
    (list, index, dc, x, y, width, height, backgroundColor,
     foregroundColor, flags) => {
  trace += 'imagelistdrawex=' + hex32(raw(list)) + ':' + index + ':' +
      hex32(raw(dc)) + ':' + x + ':' + y + ':' + width + ':' + height + ':' +
      hex32(backgroundColor) + ':' + hex32(foregroundColor) + ':' + flags +
      ';';
  return 1;
}, 'int',
['pointer', 'int', 'pointer', 'int', 'int', 'int', 'int', 'uint', 'uint',
 'uint'], 'stdcall');
const destroyImageList = new NativeCallback(list => {
  trace += 'imagelistdestroy=' + hex32(raw(list)) + ';';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const findResource = new NativeCallback((module, name, type) => {
  trace += 'find=' + hex32(raw(module)) + ':' + hex32(raw(name)) + ':' +
      hex32(raw(type)) + ';';
  return ptr(currentVector.display_dc >>> 0);
}, 'pointer', ['pointer', 'pointer', 'pointer'], 'stdcall');
const loadResource = new NativeCallback((module, resourceInfo) => {
  trace += 'load=' + hex32(raw(module)) + ':' +
      hex32(raw(resourceInfo)) + ';';
  return ptr(currentVector.create_result >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const lockResource = new NativeCallback(resourceData => {
  trace += 'lock=' + hex32(raw(resourceData)) + ';';
  return currentHeader || ptr(0);
}, 'pointer', ['pointer'], 'stdcall');
const createHalftonePalette = new NativeCallback(deviceContext => {
  trace += 'halftone=' + hex32(raw(deviceContext)) + ';';
  return ptr(currentVector.display_dc >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const createPalette = new NativeCallback(palette => {
  trace += 'palette=' + palette.add(0).readU16() + ':' +
      palette.add(2).readU16() + ';';
  return ptr(currentVector.create_result >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const selectPalette = new NativeCallback((deviceContext, palette, background) => {
  trace += 'select=' + hex32(raw(deviceContext)) + ':' +
      hex32(raw(palette)) + ':' + background + ';';
  return ptr(currentVector.display_dc >>> 0);
}, 'pointer', ['pointer', 'pointer', 'int'], 'stdcall');
const realizePalette = new NativeCallback(deviceContext => {
  trace += 'realize=' + hex32(raw(deviceContext)) + ';';
  return currentVector.selector >>> 0;
}, 'uint', ['pointer'], 'stdcall');
const setStretchBltMode = new NativeCallback((deviceContext, mode) => {
  trace += 'stretchmode=' + hex32(raw(deviceContext)) + ':' + mode + ';';
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const stretchDibBits = new NativeCallback(
    (deviceContext, destinationX, destinationY, destinationWidth,
     destinationHeight, sourceX, sourceY, sourceWidth, sourceHeight,
     bits, bitmapInfo, usage, rasterOperation) => {
  trace += 'stretch=' + hex32(raw(deviceContext)) + ':' +
      destinationX + ':' + destinationY + ':' + destinationWidth + ':' +
      destinationHeight + ':' + sourceX + ':' + sourceY + ':' +
      sourceWidth + ':' + sourceHeight + ':' +
      (currentBits !== null && bits.equals(currentBits) ? 'bits' : 'other') +
      ':' + (currentHeader !== null && bitmapInfo.equals(currentHeader)
          ? 'header' : 'other') + ':' + usage + ':' +
      hex32(rasterOperation) + ';';
  return 1;
}, 'int',
['pointer', 'int', 'int', 'int', 'int', 'int', 'int', 'int', 'int',
 'pointer', 'pointer', 'uint', 'uint'], 'stdcall');
const createCompatibleDc = new NativeCallback(deviceContext => {
  trace += 'compatdc=' + hex32(raw(deviceContext)) + ';';
  return ptr(currentVector.display_dc >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const selectObject = new NativeCallback((deviceContext, object) => {
  trace += 'selectobject=' + hex32(raw(deviceContext)) + ':' +
      hex32(raw(object)) + ';';
  return ptr(currentVector.old_scratch >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const stretchBlt = new NativeCallback(
    (destinationDc, destinationX, destinationY, destinationWidth,
     destinationHeight, sourceDc, sourceX, sourceY, sourceWidth,
     sourceHeight, rasterOperation) => {
  trace += 'stretchblt=' + hex32(raw(destinationDc)) + ':' +
      destinationX + ':' + destinationY + ':' + destinationWidth + ':' +
      destinationHeight + ':' + hex32(raw(sourceDc)) + ':' + sourceX + ':' +
      sourceY + ':' + sourceWidth + ':' + sourceHeight + ':' +
      hex32(rasterOperation) + ';';
  return 1;
}, 'int',
['pointer', 'int', 'int', 'int', 'int', 'pointer', 'int', 'int', 'int',
 'int', 'uint'], 'stdcall');

keepAlive.push(createDisplayDc, deleteDisplayDc, getDeviceCaps, deleteObject,
               createDibBitmap, createBitmap, createImageList, addImageList,
               drawImageList, drawImageListEx, destroyImageList, findResource, loadResource,
               lockResource, createHalftonePalette, createPalette,
               selectPalette, realizePalette, setStretchBltMode,
               stretchDibBits, createCompatibleDc, selectObject, stretchBlt);
muteNativeAudioImports();
replaceIat('CreateDCA', createDisplayDc);
replaceIat('DeleteDC', deleteDisplayDc);
replaceIat('GetDeviceCaps', getDeviceCaps);
replaceIat('DeleteObject', deleteObject);
replaceIat('CreateDIBitmap', createDibBitmap);
replaceIat('CreateBitmap', createBitmap);
replaceIat('ImageList_Create', createImageList);
replaceIat('ImageList_Add', addImageList);
replaceIat('ImageList_Draw', drawImageList);
replaceIat('ImageList_DrawEx', drawImageListEx);
replaceIat('ImageList_Destroy', destroyImageList);
replaceIat('FindResourceA', findResource);
replaceIat('LoadResource', loadResource);
replaceIat('LockResource', lockResource);
replaceIat('CreateHalftonePalette', createHalftonePalette);
replaceIat('CreatePalette', createPalette);
replaceIat('SelectPalette', selectPalette);
replaceIat('RealizePalette', realizePalette);
replaceIat('SetStretchBltMode', setStretchBltMode);
replaceIat('StretchDIBits', stretchDibBits);
replaceIat('CreateCompatibleDC', createCompatibleDc);
replaceIat('SelectObject', selectObject);
replaceIat('StretchBlt', stretchBlt);

const displayDepth = new NativeFunction(
    address(0x4096a0), 'int', ['pointer']);
const initializeBitmap = new NativeFunction(
    address(0x409b08), 'int', ['pointer', 'pointer'], 'thiscall');
const refreshBitmap = new NativeFunction(
    address(0x40a51c), 'int', ['pointer'], 'thiscall');
const rebuildBitmap = new NativeFunction(
    address(0x409b6d), 'int', ['pointer'], 'thiscall');
const prepareBits = new NativeFunction(
    address(0x40a4a2), 'int', ['pointer', 'uint'], 'thiscall');
const releaseScratch = new NativeFunction(
    address(0x40a4f0), 'void', ['pointer'], 'thiscall');
const materializeBits = new NativeFunction(
    address(0x40a363), 'int', ['pointer'], 'thiscall');
const initializeMask = new NativeFunction(
    address(0x40a58a), 'int', ['pointer', 'uint'], 'thiscall');
const initializeRawSurface = new NativeFunction(
    address(0x40979d), 'int',
    ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');
const resizeRawSurface = new NativeFunction(
    address(0x40995f), 'int',
    ['pointer', 'pointer', 'uint', 'uint'], 'thiscall');
const surfaceBitsPerPixel = new NativeFunction(
    address(0x409eec), 'uint', ['pointer'], 'thiscall');
const loadBitmapResource = new NativeFunction(
    address(0x40971d), 'int',
    ['pointer', 'pointer', 'uint'], 'thiscall');
const createSurfacePalette = new NativeFunction(
    address(0x409d6e), 'int', ['pointer', 'pointer'], 'thiscall');
const selectSurfacePalette = new NativeFunction(
    address(0x409f80), 'uint', ['pointer', 'pointer'], 'thiscall');
const stretchSurfaceDibBits = new NativeFunction(
    address(0x409fe8), 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int'], 'thiscall');
const stretchSurfaceBitmap = new NativeFunction(
    address(0x40a095), 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int'], 'thiscall');
const renderSurface = new NativeFunction(
    address(0x40a154), 'int',
    ['pointer', 'pointer', 'int', 'int', 'int', 'int'], 'thiscall');
const renderImageListEx = new NativeFunction(
    address(0x40a28b), 'int',
    ['pointer', 'pointer', 'int', 'int', 'uint', 'uint', 'uint', 'uint'],
    'thiscall');
const renderImageList = new NativeFunction(
    address(0x40a1c2), 'int',
    ['pointer', 'pointer', 'int', 'int', 'uint', 'uint'], 'thiscall');
const resourceTripletsDiffer = new NativeFunction(
    address(0x40a79d), 'int', ['pointer'], 'thiscall');
const shadePaletteBitmap = new NativeFunction(
    address(0x4306aa), 'void',
    ['pointer', 'int', 'int', 'uint', 'uint', 'uint', 'uint', 'int'],
    'mscdecl');
const grayscalePaletteBitmap = new NativeFunction(
    address(0x43087a), 'void', ['pointer', 'int', 'int'], 'mscdecl');
const checkerboardFillBitmap = new NativeFunction(
    address(0x430948), 'void', ['pointer', 'uint', 'uint', 'int', 'uint'],
    'mscdecl');
const magnifyBlendPaletteBitmap = new NativeFunction(
    address(0x430a76), 'void', ['pointer', 'pointer', 'uint', 'uint'],
    'mscdecl');
const addTintPaletteBitmap = new NativeFunction(
    address(0x4303c0), 'void', ['pointer', 'int', 'int', 'uint'],
    'mscdecl');
const adjustPaletteBitmap = new NativeFunction(
    address(0x43053e), 'void', ['pointer', 'int', 'int', 'uint', 'uint', 'uint'],
    'mscdecl');
const shadeSurfaceColor = new NativeFunction(
    address(0x40aa39), 'int', ['pointer', 'uint', 'int'], 'thiscall');
const rebuildReversePalette = new NativeFunction(
    address(0x42fcc6), 'void', ['pointer'], 'mscdecl');
keepAlive.push(displayDepth, initializeBitmap, refreshBitmap, rebuildBitmap,
               prepareBits, releaseScratch, materializeBits, renderImageList,
               initializeMask, initializeRawSurface, resizeRawSurface,
               surfaceBitsPerPixel, loadBitmapResource, createSurfacePalette,
               selectSurfacePalette, stretchSurfaceDibBits,
               stretchSurfaceBitmap, renderSurface, renderImageListEx,
               resourceTripletsDiffer, shadePaletteBitmap,
               grayscalePaletteBitmap, checkerboardFillBitmap,
               magnifyBlendPaletteBitmap,
               addTintPaletteBitmap, adjustPaletteBitmap,
               shadeSurfaceColor, rebuildReversePalette);

function initializeState(vector) {
  currentVector = vector;
  trace = '';
  currentHeader = null;
  currentBits = null;
  const rawInitialization = vector.operation === 0x40979d;
  const rawSurface = rawInitialization || vector.operation === 0x40995f;
  const paletteShading = vector.operation === 0x4306aa ||
      vector.operation === 0x43087a || vector.operation === 0x4303c0 ||
      vector.operation === 0x43053e || vector.operation === 0x430a76;
  const surfaceShading = vector.operation === 0x40aa39;
  const paletteOperation = vector.operation === 0x409d6e ||
      vector.operation === 0x409f80 || vector.operation === 0x409fe8 ||
      vector.operation === 0x40a154 || surfaceShading;
  const sourceSize = paletteShading || surfaceShading
      ? 0x900 : (rawSurface ? 0x200 : 0x40);
  const outputSize = vector.operation === 0x430a76
      ? 0x4000 : (rawInitialization || paletteOperation ? 0x428 : 0x40);
  const scratchSize = rawSurface ? 0x800 : 1;
  currentSource = Memory.alloc(sourceSize);
  currentOutput = Memory.alloc(outputSize);
  currentScratch = Memory.alloc(scratchSize);
  currentRetryFlag = vector.retry_previous >>> 0;
  if (rawInitialization || paletteShading || surfaceShading) {
    const palette = address(0x497770);
    for (let index = 0; index < 0x300; index += 1) {
      palette.add(index).writeU8(
          ((rawInitialization ? vector.source_seed : vector.output_seed) +
           index * 29 + 13) & 0xff);
    }
    if ((vector.operation === 0x43087a || vector.operation === 0x4303c0 ||
         vector.operation === 0x43053e || vector.operation === 0x430a76) &&
        vector.selector === 3) {
      for (let index = 0; index < 0x300; index += 1) {
        palette.add(index).writeU8((index * 5 + 3) & 0x0f);
      }
    }
    rebuildReversePalette(palette);
  }
  for (let index = 0; index < sourceSize; index += 1) {
    currentSource.add(index).writeU8(
        (vector.source_seed + index * 17 + 9) & 0xff);
  }
  if (vector.operation === 0x430a76) {
    for (let y = 0; y < (vector.height | 0); y += 1) {
      for (let x = 0; x < (vector.width | 0); x += 1) {
        const index = y * (vector.width | 0) + x;
        let value = currentSource.add(index).readU8();
        if (vector.source_pattern === 1) {
          value = 0;
        } else if (vector.source_pattern === 2) {
          value = (x + y) % 3 === 0 ? 0 :
              1 + ((x * 5 + y * 7 + vector.source_seed) & 0x7f);
        } else if (vector.source_pattern === 3) {
          value = x === 0 || y === 0 ||
                  x + 1 === (vector.width | 0) ||
                  y + 1 === (vector.height | 0)
              ? 1 + ((x * 11 + y * 17 + vector.source_seed) & 0x7f) : 0;
        } else if (vector.source_pattern === 4) {
          value = (x * 3 + y * 5 + vector.source_seed) % 7 < 3
              ? 1 + ((x * 13 + y * 19 + vector.source_seed) & 0x7f) : 0;
        } else if (vector.source_pattern === 5) {
          value = (x + y * 2) % 5 === 0
              ? 1 + ((x * 23 + y * 29 + vector.source_seed) & 0x7f) : 0;
        }
        currentSource.add(index).writeU8(value & 0xff);
      }
    }
  }
  for (let index = 0; index < outputSize; index += 1) {
    currentOutput.add(index).writeU8(
        (vector.output_seed + index * 19 + 5) & 0xff);
  }
  for (let index = 0; index < scratchSize; index += 1) {
    currentScratch.add(index).writeU8(
        (vector.output_seed + index * 23 + 11) & 0xff);
  }
  if (vector.header_present !== 0) {
    const headerSize = paletteOperation ? 0x428 : 0x40;
    currentHeader = Memory.alloc(headerSize);
    for (let index = 0; index < headerSize; index += 1) {
      currentHeader.add(index).writeU8(
          (vector.object_seed + index * 7 + 3) & 0xff);
    }
    currentHeader.add(4).writeU32(vector.width >>> 0);
    currentHeader.add(8).writeU32(vector.height >>> 0);
    currentHeader.add(0x0c).writeU16(vector.planes & 0xffff);
    currentHeader.add(0x0e).writeU16(
        (vector.operation === 0x40a363
             ? vector.bits_per_pixel
             : vector.header_depth) & 0xffff);
    currentHeader.add(0x20).writeU32(vector.positive >>> 0);
    if (surfaceShading) {
      for (let index = 0; index < 0x100; index += 1) {
        const offset = 0x28 + index * 4;
        currentHeader.add(offset).writeU8(
            (vector.source_seed + index * 11 + 1) & 0xff);
        currentHeader.add(offset + 1).writeU8(
            (vector.source_seed + index * 13 + 2) & 0xff);
        currentHeader.add(offset + 2).writeU8(
            (vector.source_seed + index * 17 + 3) & 0xff);
      }
      if (vector.selector === 1) {
        currentHeader.add(0x28).writeU8(0);
        currentHeader.add(0x29).writeU8(0);
        currentHeader.add(0x2a).writeU8(0);
      }
    }
  }
  if (vector.bits_present !== 0) currentBits = currentSource;
  const surfaceSize = vector.operation === 0x40a79d ? 0x110 : 0x20;
  currentSurface = Memory.alloc(surfaceSize);
  for (let index = 0; index < surfaceSize; index += 1) {
    currentSurface.add(index).writeU8(
        (vector.object_seed + index * 13 + 7) & 0xff);
  }
  if (vector.operation === 0x40a79d) {
    for (let index = 0; index <= 0x47; index += 1) {
      const offset = 0x34 + index * 3;
      currentSurface.add(offset).writeU8(
          (vector.source_seed + index * 11 + 1) & 0xff);
      currentSurface.add(offset + 1).writeU8(
          (vector.source_seed + index * 13 + 2) & 0xff);
      currentSurface.add(offset + 2).writeU8(
          (vector.source_seed + index * 17 + 3) & 0xff);
    }
  }
  currentSurface.add(0).writePointer(currentHeader || ptr(0));
  currentSurface.add(4).writePointer(currentBits || ptr(0));
  currentSurface.add(8).writePointer(ptr(vector.old_scratch >>> 0));
  currentSurface.add(0x10).writePointer(ptr(vector.old_bitmap >>> 0));
  if (surfaceShading) {
    currentSurface.add(0x18).writePointer(ptr(vector.positive >>> 0));
  }
  if (vector.operation === 0x409caa) {
    currentSurface.add(0x0c).writePointer(ptr(vector.input_dc >>> 0));
    currentSurface.add(0x14).writePointer(ptr(vector.create_result >>> 0));
    currentSurface.add(0x18).writePointer(ptr(vector.positive >>> 0));
  } else if (vector.operation === 0x40a28b) {
    currentSurface.add(0x14).writePointer(ptr(vector.positive >>> 0));
  } else if (vector.operation === 0x40a1c2 ||
             vector.operation === 0x40a58a) {
    currentSurface.add(0x14).writePointer(ptr(vector.create_result >>> 0));
  } else if (vector.operation === 0x40979d) {
    currentSurface.add(0x0c).writePointer(ptr(0));
    currentSurface.add(0x14).writePointer(ptr(0));
    currentSurface.add(0x18).writePointer(ptr(0));
  } else if (vector.operation === 0x40995f) {
    currentSurface.add(0x18).writePointer(ptr(vector.positive >>> 0));
  } else if (vector.operation === 0x40971d) {
    currentSurface.add(0x18).writePointer(ptr(0));
  } else if (vector.operation === 0x409d6e) {
    currentSurface.add(0x0c).writePointer(ptr(vector.old_bitmap >>> 0));
  } else if (vector.operation === 0x409f80 ||
             vector.operation === 0x409fe8 ||
             vector.operation === 0x40a095 ||
             vector.operation === 0x40a154) {
    currentSurface.add(0x0c).writePointer(ptr(vector.old_bitmap >>> 0));
  }
}

function surfaceCrc() {
  let crc = 0xffffffff;
  const normalizeScratch =
      currentVector.operation === 0x409b6d ||
      currentVector.operation === 0x40a4a2 ||
      currentVector.operation === 0x40a4f0 ||
      currentVector.operation === 0x409caa ||
      currentVector.operation === 0x40a363;
  const surfaceSize = currentVector.operation === 0x40a79d ? 0x110 : 0x20;
  for (let index = 0; index < surfaceSize; index += 1) {
    let byte = currentSurface.add(index).readU8();
    if (index === 0) byte = currentSurface.add(0).readPointer().isNull() ? 0 : 1;
    if (index === 4) byte = currentSurface.add(4).readPointer().isNull() ? 0 : 1;
    if (index > 0 && index < 4) byte = 0;
    if (index > 4 && index < 8) byte = 0;
    if (normalizeScratch && index === 8) {
      byte = currentSurface.add(8).readPointer().isNull() ? 0 : 1;
    }
    if (normalizeScratch && index > 8 && index < 12) byte = 0;
    crc ^= byte;
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function outputCrc() {
  let crc = 0xffffffff;
  const size = currentVector.operation === 0x430a76 ? 0x4000 :
               currentVector.operation === 0x40979d ||
               currentVector.operation === 0x409d6e ||
               currentVector.operation === 0x409f80 ||
               currentVector.operation === 0x409fe8 ||
               currentVector.operation === 0x40a154 ? 0x428 : 0x40;
  for (let index = 0; index < size; index += 1) {
    crc ^= currentOutput.add(index).readU8();
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function maskOutputSize(vector) {
  const adjusted = (vector.width | 0) + 15;
  const stride = Math.imul(Math.trunc(adjusted / 16), 2);
  return Math.imul(stride, vector.height | 0) >>> 0;
}

function crc32Pointer(pointer, size) {
  if (size === 0) return 0;
  const data = new Uint8Array(pointer.readByteArray(size));
  let crc = 0xffffffff;
  for (const byte of data) {
    crc ^= byte;
    for (let bit = 0; bit < 8; bit += 1) {
      crc = ((crc >>> 1) ^ (0xedb88320 & (0 - (crc & 1)))) >>> 0;
    }
  }
  return (~crc) >>> 0;
}

function rowText(vector, result) {
  const comparedResult = vector.operation === 0x409eec
      ? (result >>> 0) & 0xffff
      : result;
  let text = 'name=' + vector.case + ' trace=' + trace +
      ' result=' + hex32(comparedResult) + ' object=' + hex32(surfaceCrc()) +
      ' output=' + hex32(outputCrc());
  if (vector.operation === 0x40979d || vector.operation === 0x40995f) {
    text += ' scratch=' + hex32(crc32Pointer(currentScratch, 0x800));
  }
  if (vector.operation === 0x40971d) {
    text += ' bits=' + hex32(
        (currentSurface.add(4).readU32() -
         currentSurface.add(0).readU32()) >>> 0);
  }
  if (vector.operation === 0x4306aa || vector.operation === 0x43087a ||
      vector.operation === 0x430948 || vector.operation === 0x4303c0 ||
      vector.operation === 0x43053e || vector.operation === 0x430a76 ||
      vector.operation === 0x40aa39) {
    const sourceSize = vector.operation === 0x430948 ? 0x40 : 0x900;
    text += ' source=' + hex32(crc32Pointer(currentSource, sourceSize));
  }
  return text;
}

function snapshot(vector) {
  initializeState(vector);
  let result = 0;
  if (vector.operation === 0x4096a0) {
    result = displayDepth(ptr(vector.input_dc >>> 0)) >>> 0;
  } else if (vector.operation === 0x409b08) {
    result = initializeBitmap(
        currentSurface, ptr(vector.input_dc >>> 0)) >>> 0;
  } else {
    throw new Error('direct bitmap snapshot received unsupported operation');
  }
  return rowText(vector, result);
}

const rows = {};
for (const vector of vectors) {
  if (vector.operation === 0x4096a0 || vector.operation === 0x409b08) {
    rows[vector.case] = snapshot(vector);
  }
}

const freeBoundary = new NativeCallback(block => {
  if ((currentVector.operation === 0x409d6e ||
       currentVector.operation === 0x409f80 ||
       currentVector.operation === 0x409fe8 ||
       currentVector.operation === 0x40a154) &&
      (block >>> 0) === raw(currentOutput)) {
    trace += 'free=palette;';
    return;
  }
  if (currentVector.operation === 0x40979d ||
      currentVector.operation === 0x40995f) {
    if (currentBits !== null && (block >>> 0) === raw(currentBits)) {
      trace += 'free=bits;';
      return;
    }
    if (currentOutput !== null && (block >>> 0) === raw(currentOutput)) {
      trace += 'free=header;';
      return;
    }
    if (currentScratch !== null && (block >>> 0) === raw(currentScratch)) {
      trace += 'free=scratch;';
      return;
    }
  }
  if (currentVector.operation === 0x409caa) {
    if (currentBits !== null && (block >>> 0) === raw(currentBits)) {
      trace += 'free=bits;';
      return;
    }
    if (currentHeader !== null && (block >>> 0) === raw(currentHeader)) {
      trace += 'free=header;';
      return;
    }
  }
  if (currentVector.operation === 0x40a58a &&
      (block >>> 0) === raw(currentOutput)) {
    trace += 'free=output;';
    return;
  }
  trace += 'free=' + hex32(block) + ';';
}, 'void', ['uint']);
Interceptor.replace(address(0x481020), freeBoundary);
keepAlive.push(freeBoundary);
const destroySurface = new NativeFunction(
    address(0x409caa), 'void', ['pointer'], 'thiscall');
keepAlive.push(destroySurface);
for (const vector of vectors) {
  if (vector.operation !== 0x40a4f0) continue;
  initializeState(vector);
  releaseScratch(currentSurface);
  rows[vector.case] = rowText(vector, 0);
}

const releaseMethodBoundary = new NativeCallback(surface => {
  trace += 'release=' + hex32(surface.add(8).readU32()) + ';';
  surface.add(8).writePointer(ptr(0));
}, 'void', ['pointer'], 'thiscall');
const allocationSizeBoundary = new NativeCallback(() => {
  trace += 'allocsize;';
  return currentVector.allocation_size >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const swapBoundary = new NativeCallback(value => {
  trace += 'swap=' + value + ';';
  const previous = currentRetryFlag;
  currentRetryFlag = value >>> 0;
  return previous;
}, 'uint', ['uint']);
const allocateBoundary = new NativeCallback(size => {
  trace += 'allocate=' + size + ';';
  const succeeds = currentVector.allocation_succeeds;
  if (currentVector.operation === 0x40979d) {
    if (succeeds === 0 || (succeeds === 2 && size !== 0x428)) return ptr(0);
    return size === 0x428 ? currentOutput : currentScratch;
  }
  if (currentVector.operation === 0x40995f) {
    return succeeds !== 0 ? currentScratch : ptr(0);
  }
  return succeeds !== 0
      ? currentOutput
      : ptr(0);
}, 'pointer', ['uint']);
const errorBoundary = new NativeCallback(() => {
  trace += 'allocerror;';
}, 'void', ['pointer']);
keepAlive.push(releaseMethodBoundary, allocationSizeBoundary, swapBoundary,
               allocateBoundary,
               errorBoundary);
Interceptor.replace(address(0x40a4f0), releaseMethodBoundary);
Interceptor.attach(address(0x409c11), {onEnter() { trace += 'height;'; }});
Interceptor.attach(address(0x409bf2), {onEnter() { trace += 'width;'; }});
Interceptor.replace(address(0x409c47), allocationSizeBoundary);
Interceptor.replace(address(0x480ff0), swapBoundary);
Interceptor.replace(address(0x480fe0), allocateBoundary);
Interceptor.replace(address(0x474bd7), errorBoundary);

for (const vector of vectors) {
  if (vector.operation !== 0x40979d) continue;
  initializeState(vector);
  const result = initializeRawSurface(
      currentSurface, currentSource, vector.width >>> 0,
      vector.height >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40995f) continue;
  initializeState(vector);
  const result = resizeRawSurface(
      currentSurface, currentSource, vector.width >>> 0,
      vector.height >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x409caa) continue;
  initializeState(vector);
  destroySurface(currentSurface);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40a363) continue;
  initializeState(vector);
  const result = (materializeBits(currentSurface) >>> 0) === 0 ? 0 : 1;
  rows[vector.case] = rowText(vector, result);
}

const positiveBoundary = new NativeCallback(() => {
  trace += 'positive;';
  return currentVector.positive >>> 0;
}, 'uint', ['pointer'], 'thiscall');
const materializeBoundary = new NativeCallback(() => {
  trace += 'materialize;';
  return currentVector.rebuild_result | 0;
}, 'int', ['pointer'], 'thiscall');
Interceptor.replace(address(0x40a778), positiveBoundary);
Interceptor.replace(address(0x40a363), materializeBoundary);
keepAlive.push(positiveBoundary, materializeBoundary);
for (const vector of vectors) {
  if (vector.operation !== 0x40a4a2) continue;
  initializeState(vector);
  let result = prepareBits(currentSurface, vector.selector) >>> 0;
  if (currentBits !== null && result === raw(currentBits)) result = 1;
  rows[vector.case] = rowText(vector, result);
}

const prepareBoundary = new NativeCallback((surface, selector) => {
  trace += 'prepare=' + selector + ';';
  if (currentVector.operation === 0x40a58a &&
      currentVector.rebuild_result !== 0) {
    return raw(currentSource);
  }
  return currentVector.rebuild_result | 0;
}, 'int', ['pointer', 'uint'], 'thiscall');
Interceptor.replace(address(0x40a4a2), prepareBoundary);
keepAlive.push(prepareBoundary);
for (const vector of vectors) {
  if (vector.operation !== 0x409b6d) continue;
  initializeState(vector);
  const result = rebuildBitmap(currentSurface) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

const rebuildBoundary = new NativeCallback(surface => {
  trace += 'rebuild=' + hex32(surface.add(0x10).readU32()) + ';';
  surface.add(0x10).writePointer(ptr(currentVector.rebuild_result >>> 0));
  return currentVector.rebuild_result | 0;
}, 'int', ['pointer'], 'thiscall');
const initializeBoundary = new NativeCallback(surface => {
  trace += 'init=' + hex32(surface.add(0x10).readU32()) + ';';
  surface.add(0x10).writePointer(ptr(currentVector.create_result >>> 0));
  return currentVector.create_result | 0;
}, 'int', ['pointer'], 'thiscall');
Interceptor.replace(address(0x409b6d), rebuildBoundary);
Interceptor.replace(address(0x409b08), initializeBoundary);
keepAlive.push(rebuildBoundary, initializeBoundary);

for (const vector of vectors) {
  if (vector.operation !== 0x40a51c) continue;
  initializeState(vector);
  const result = refreshBitmap(currentSurface) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

const refreshBoundaryForRender = new NativeCallback(surface => {
  trace += 'rebuild=' + hex32(surface.add(0x10).readU32()) + ';';
  surface.add(0x10).writePointer(ptr(currentVector.rebuild_result >>> 0));
  return currentVector.rebuild_result | 0;
}, 'int', ['pointer'], 'thiscall');
const maskBoundary = new NativeCallback((surface, flag) => {
  trace += 'mask=' + hex32(surface.add(0x14).readU32()) + ':' +
      (flag & 0xff) + ';';
  const result = currentVector.operation === 0x40a28b
      ? currentVector.selector : currentVector.create_result;
  surface.add(0x14).writePointer(ptr(result >>> 0));
  return result | 0;
}, 'int', ['pointer', 'uint'], 'thiscall');
Interceptor.replace(address(0x40a51c), refreshBoundaryForRender);
for (const vector of vectors) {
  if (vector.operation !== 0x40a58a) continue;
  initializeState(vector);
  const result = initializeMask(currentSurface, vector.selector >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}
Interceptor.replace(address(0x40a58a), maskBoundary);
keepAlive.push(refreshBoundaryForRender, maskBoundary);
for (const vector of vectors) {
  if (vector.operation !== 0x40a1c2) continue;
  initializeState(vector);
  const result = renderImageList(
      currentSurface, ptr(vector.input_dc >>> 0), vector.depth | 0,
      vector.header_depth | 0, vector.selector >>> 0,
      vector.positive >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40a28b) continue;
  initializeState(vector);
  const result = renderImageListEx(
      currentSurface, ptr(vector.input_dc >>> 0), vector.destination_x | 0,
      vector.destination_y | 0, vector.foreground_color >>> 0,
      vector.background_color >>> 0, vector.draw_flags >>> 0,
      vector.mask_flag >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x409eec) continue;
  initializeState(vector);
  const result = surfaceBitsPerPixel(currentSurface) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40971d) continue;
  initializeState(vector);
  const result = loadBitmapResource(
      currentSurface, ptr(vector.input_dc >>> 0),
      vector.selector >>> 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x409d6e) continue;
  initializeState(vector);
  const result = createSurfacePalette(
      currentSurface, currentVector.input_dc === 0
          ? ptr(0) : ptr(currentVector.input_dc >>> 0)) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x409f80) continue;
  initializeState(vector);
  const result = selectSurfacePalette(
      currentSurface, vector.input_dc === 0
          ? ptr(0) : ptr(vector.input_dc >>> 0)) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x409fe8) continue;
  initializeState(vector);
  const result = stretchSurfaceDibBits(
      currentSurface, ptr(vector.input_dc >>> 0),
      vector.destination_x | 0, vector.destination_y | 0,
      vector.destination_width | 0, vector.destination_height | 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40a095) continue;
  initializeState(vector);
  const result = stretchSurfaceBitmap(
      currentSurface, ptr(vector.input_dc >>> 0),
      vector.destination_x | 0, vector.destination_y | 0,
      vector.destination_width | 0, vector.destination_height | 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40a154) continue;
  initializeState(vector);
  const result = renderSurface(
      currentSurface, ptr(vector.input_dc >>> 0),
      vector.destination_x | 0, vector.destination_y | 0,
      vector.destination_width | 0, vector.destination_height | 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

const shadePaletteTripletBoundary = new NativeCallback((first, count, output) => {
  trace += 'palette=' + hex32(first >>> 0) + ':' + count + ';';
  if (currentVector.operation === 0x40a79d) {
    const index = (first >>> 0) - 0xae;
    for (let item = 0; item < count; item += 1) {
      const entry = index + item;
      output.add(item * 3).writeU8(
          (currentVector.source_seed + entry * 11 + 1) & 0xff);
      output.add(item * 3 + 1).writeU8(
          (currentVector.source_seed + entry * 13 + 2) & 0xff);
      let blue = (currentVector.source_seed + entry * 17 + 3) & 0xff;
      if (entry === (currentVector.selector >>> 0)) blue ^= 0x80;
      output.add(item * 3 + 2).writeU8(blue);
    }
    return;
  }
  const palette = address(0x497770);
  for (let index = 0; index < count; index += 1) {
    const source = ((first >>> 0) + index) * 3;
    output.add(index * 3).writeU8(palette.add(source).readU8());
    output.add(index * 3 + 1).writeU8(palette.add(source + 1).readU8());
    output.add(index * 3 + 2).writeU8(palette.add(source + 2).readU8());
  }
}, 'void', ['int', 'int', 'pointer'], 'mscdecl');
keepAlive.push(shadePaletteTripletBoundary);
Interceptor.replace(address(0x47e9f1), shadePaletteTripletBoundary);

for (const vector of vectors) {
  if (vector.operation !== 0x4306aa) continue;
  initializeState(vector);
  shadePaletteBitmap(
      currentSource, vector.width | 0, vector.height | 0,
      vector.foreground_color & 0xff,
      (vector.foreground_color >>> 8) & 0xff,
      (vector.foreground_color >>> 16) & 0xff,
      vector.mask_flag & 0xff, vector.draw_flags | 0);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x43087a) continue;
  initializeState(vector);
  grayscalePaletteBitmap(
      currentSource, vector.width | 0, vector.height | 0);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x430948) continue;
  initializeState(vector);
  checkerboardFillBitmap(
      currentSource, vector.width >>> 0, vector.height >>> 0,
      vector.draw_flags | 0, vector.mask_flag & 0xff);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x430a76) continue;
  initializeState(vector);
  magnifyBlendPaletteBitmap(
      currentSource, currentOutput, vector.width >>> 0,
      vector.height >>> 0);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x4303c0) continue;
  initializeState(vector);
  addTintPaletteBitmap(
      currentSource, vector.width | 0, vector.height | 0,
      vector.mask_flag & 0xff);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x43053e) continue;
  initializeState(vector);
  adjustPaletteBitmap(
      currentSource, vector.width | 0, vector.height | 0,
      vector.foreground_color & 0xff,
      (vector.foreground_color >>> 8) & 0xff,
      (vector.foreground_color >>> 16) & 0xff);
  rows[vector.case] = rowText(vector, 0);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40aa39) continue;
  initializeState(vector);
  const result = shadeSurfaceColor(
      currentSurface, vector.foreground_color >>> 0,
      vector.mask_flag | 0) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

for (const vector of vectors) {
  if (vector.operation !== 0x40a79d) continue;
  initializeState(vector);
  const result = resourceTripletsDiffer(currentSurface) >>> 0;
  rows[vector.case] = rowText(vector, result);
}

send({rows: vectors.map(vector => rows[vector.case]), done: true});
'''

FIELDS = ('operation', 'input_dc', 'header_present', 'bits_present',
          'old_bitmap', 'display_dc', 'depth', 'header_depth',
          'create_result', 'rebuild_result', 'object_seed', 'height',
          'width', 'planes', 'bits_per_pixel', 'allocation_size',
          'allocation_succeeds', 'retry_previous', 'selector', 'positive',
          'old_scratch', 'source_seed', 'output_seed', 'destination_x',
          'destination_y', 'destination_width', 'destination_height',
          'foreground_color', 'background_color', 'draw_flags', 'mask_flag',
          'source_pattern')


def sha256(path):
  return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load_vectors(path):
  with Path(path).open(newline='', encoding='utf-8') as stream:
    source = list(csv.DictReader(stream, delimiter='\t'))
  if not source:
    raise ValueError('differential vector file is empty')
  vectors = []
  for row in source:
    vector = {'case': row['case']}
    for field in FIELDS:
      vector[field] = int(row.get(field) or '0', 16)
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


def run_native(vectors, executable, working_directory):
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

  names = ('CreateDCA', 'DeleteDC', 'GetDeviceCaps', 'DeleteObject',
           'CreateDIBitmap', 'CreateBitmap', 'ImageList_Create',
           'ImageList_Add', 'ImageList_Draw', 'ImageList_DrawEx',
           'ImageList_Destroy',
           'FindResourceA', 'LoadResource', 'LockResource',
           'CreateHalftonePalette', 'CreatePalette', 'SelectPalette',
           'RealizePalette', 'SetStretchBltMode', 'StretchDIBits',
           'CreateCompatibleDC', 'SelectObject', 'StretchBlt')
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
      raise RuntimeError('bitmap surface worker produced no snapshot')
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
        'suite': 'bitmap-surface',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': [
            '0x004096A0', '0x0040971D', '0x0040979D', '0x0040995F', '0x004099F5',
            '0x00409B08', '0x0040A51C', '0x00409B6D', '0x0040A363',
            '0x0040A4A2', '0x0040A4F0', '0x00409CAA', '0x00409D6E',
            '0x00409EEC', '0x00409F80', '0x00409FE8', '0x0040A095',
            '0x0040A154', '0x0040A1C2', '0x0040A28B', '0x0040A58A',
            '0x0040A79D', '0x0040AA39', '0x004306AA', '0x0043087A',
            '0x00430948', '0x00430A76', '0x004303C0', '0x0043053E',
        ],
    }, indent=2) + '\n', encoding='utf-8')
  print(f'PASS: {len(vectors)} bitmap surface snapshots match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
