#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'mouse_input.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let events = '';
let backupBuffer = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}
function appendEvent(text) {
  if (events.length !== 0) events += '/';
  events += text;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = headers.add(20).add(0x60 + 8);
  for (let descriptor = moduleBase.add(importDirectory.readU32()); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dll = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dll !== 'winmm.dll' && dll !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      if (lookup.add(index * 4).readU32() === 0) break;
      iat.add(index * 4).writePointer(
          dll === 'winmm.dll' ? noSound : noMci);
    }
  }
}

muteNativeAudioImports();

const showCursor = new NativeCallback(show => {
  appendEvent('show:' + hex32(show));
  return show + 7;
}, 'int', ['int'], 'stdcall');

const getCursorPosition = new NativeCallback(point => {
  const x = (currentVector.variant === 9 ? 0x2000 :
             0x1200 + currentVector.variant * 7) | 0;
  const y = (0x2300 + currentVector.variant * 11) | 0;
  point.writeS32(x);
  point.add(4).writeS32(y);
  appendEvent('cursor:' + hex32(x) + ':' + hex32(y));
  return 1;
}, 'int', ['pointer'], 'stdcall');

const clientToScreen = new NativeCallback((window, point) => {
  const x = point.readS32();
  const y = point.add(4).readS32();
  appendEvent('client:' + hex32(window.toUInt32()) + ':' +
              hex32(x) + ':' + hex32(y));
  point.writeS32(x + 0x20 + currentVector.variant);
  point.add(4).writeS32(y - 0x10 - currentVector.variant);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const screenToClient = new NativeCallback((window, point) => {
  const x = point.readS32();
  const y = point.add(4).readS32();
  appendEvent('screen:' + hex32(window.toUInt32()) + ':' +
              hex32(x) + ':' + hex32(y));
  point.writeS32(x + 0x20 + currentVector.variant);
  point.add(4).writeS32(y - 0x10 - currentVector.variant);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getClientRectangle = new NativeCallback((window, rectangle) => {
  appendEvent('rect:' + hex32(window.toUInt32()));
  rectangle.writeU32(0);
  rectangle.add(4).writeU32(0);
  const extent = currentVector.function === 0x0042b81b ? 0x4000 : 0x100;
  rectangle.add(8).writeU32(extent);
  rectangle.add(12).writeU32(extent);
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const getWindowRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeU32(0);
  rectangle.add(4).writeU32(0);
  rectangle.add(8).writeU32(0x4000);
  rectangle.add(12).writeU32(0x4000);
  appendEvent('windowrect:' + hex32(window.toUInt32()));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

const isWindowVisible = new NativeCallback(window => {
  const handle = window.toUInt32() >>> 0;
  const visible = currentVector.function === 0x0042b81b &&
                  currentVector.variant === 9 && handle === 0x61000000;
  appendEvent('visible:' + hex32(handle) + ':' +
              hex32(visible ? 1 : 0));
  return visible ? 1 : 0;
}, 'int', ['pointer'], 'stdcall');

const setCursorPosition = new NativeCallback((x, y) => {
  appendEvent('setpos:' + hex32(x) + ':' + hex32(y));
  return 1;
}, 'int', ['int', 'int'], 'stdcall');

const setCursor = new NativeCallback(cursor => {
  appendEvent('setcursor:' + hex32(cursor.toUInt32()));
  return cursor;
}, 'pointer', ['pointer'], 'stdcall');

const activeWindow = new NativeCallback(() => {
  const handle = (0x60001000 + currentVector.variant * 4) >>> 0;
  appendEvent('active:' + hex32(handle));
  return ptr(handle);
}, 'pointer', [], 'stdcall');

const sendMessage = new NativeCallback((window, message, wParam, lParam) => {
  appendEvent('send:' + hex32(window.toUInt32()) + ':' + hex32(message) +
              ':' + hex32(wParam) + ':' + hex32(lParam));
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');

keepAlive.push(showCursor, getCursorPosition, clientToScreen, screenToClient,
               getClientRectangle, getWindowRectangle, isWindowVisible,
               setCursorPosition, setCursor, activeWindow, sendMessage);

function replaceSlot(rva, callback) {
  const slot = address(rva);
  Memory.protect(slot, 4, 'rw-');
  slot.writePointer(callback);
}

replaceSlot(0x486260, activeWindow);
replaceSlot(0x486268, getCursorPosition);
replaceSlot(0x48626c, showCursor);
replaceSlot(0x486270, setCursorPosition);
replaceSlot(0x486294, setCursor);
replaceSlot(0x4862ec, getClientRectangle);
replaceSlot(0x486264, screenToClient);
replaceSlot(0x486320, clientToScreen);
replaceSlot(0x486398, getWindowRectangle);
replaceSlot(0x4862c8, isWindowVisible);
replaceSlot(0x4862f4, sendMessage);

const pumpWindowMessage = new NativeCallback(() => {
  appendEvent('pump');
}, 'void', [], 'stdcall');
keepAlive.push(pumpWindowMessage);
Interceptor.replace(address(0x47eac4), pumpWindowMessage);

const processRendererInput = new NativeCallback(operation => {
  appendEvent('process:' + hex32(operation));
}, 'void', ['int'], 'mscdecl');
keepAlive.push(processRendererInput);
Interceptor.replace(address(0x47eaf5), processRendererInput);

let timingTickCalls = 0;
const timingTick = new NativeCallback(() => {
  let value = (0x1000 + currentVector.variant * 7) >>> 0;
  if (currentVector.function === 0x0042c733) {
    const ticks = [0x100, 0x100, 0x106, 0x200, 0x206, 0x300];
    value = ticks[Math.min(timingTickCalls, 5)];
  }
  ++timingTickCalls;
  appendEvent('tick:' + hex32(value));
  return value;
}, 'uint', [], 'mscdecl');
keepAlive.push(timingTick);
Interceptor.replace(address(0x47eb97), timingTick);

let cursorWindowStateCalls = 0;
let timingReadyCalls = 0;
const originalCursorWindowState = new NativeFunction(
    address(0x4263c5), 'uint', ['pointer', 'pointer'], 'thiscall');
const cursorWindowState = new NativeCallback((object, window) => {
  const functionAddress = currentVector.function;
  if (functionAddress !== 0x0042c56b &&
      functionAddress !== 0x0042c600 &&
      functionAddress !== 0x0042c646 &&
      functionAddress !== 0x0042c733 &&
      functionAddress !== 0x0042c4fa &&
      functionAddress !== 0x0042c5c6 &&
      functionAddress !== 0x0042c615) {
    return originalCursorWindowState(object, window);
  }
  let sequences = {
    0: [0, 0, 0, 0],
    1: [1, 0, 0, 0],
    2: [2, 0, 0, 0],
    3: [5, 0, 0, 0],
    4: [6, 0, 0, 0],
    5: [3, 1, 0, 0],
    6: [4, 2, 6, 0],
  };
  if (functionAddress === 0x0042c646) {
    sequences = {
      0: [0, 0, 0, 0],
      1: [1, 0, 0, 0],
      2: [0, 1, 0, 0],
      3: [0, 1, 0, 0],
      4: [0, 1, 0, 0],
      5: [0, 0, 1, 0],
      6: [0, 1, 0, 0],
    };
  }
  if (functionAddress === 0x0042c733) {
    sequences = {0: [0, 0, 1, 0]};
  }
  if (functionAddress === 0x0042c4fa) {
    sequences = {
      0: [0, 0, 0, 0],
      1: [1, 0, 0, 0],
      2: [0, 0, 0, 0],
    };
  }
  if (functionAddress === 0x0042c5c6) {
    sequences = {
      0: [0, 0, 0, 0],
      1: [1, 0, 0, 0],
      2: [0, 0, 0, 0],
      3: [1, 0, 0, 0],
    };
  }
  if (functionAddress === 0x0042c615) {
    sequences = {
      0: [0, 1, 0, 0],
      1: [0, 0, 2, 0],
    };
  }
  const sequence = sequences[currentVector.variant] || sequences[0];
  const index = Math.min(cursorWindowStateCalls, 3);
  ++cursorWindowStateCalls;
  appendEvent('state:' + hex32(sequence[index]));
  return sequence[index];
}, 'uint', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(originalCursorWindowState, cursorWindowState);
Interceptor.replace(address(0x4263c5), cursorWindowState);

const originalWaitForTiming = new NativeFunction(
    address(0x42c4e0), 'void', [], 'mscdecl');
const waitForTiming = new NativeCallback(() => {
  if (currentVector.function === 0x0042c646 ||
      currentVector.function === 0x0042c522 ||
      currentVector.function === 0x0042c5c6) {
    appendEvent('wait');
    return;
  }
  originalWaitForTiming();
}, 'void', [], 'mscdecl');
keepAlive.push(originalWaitForTiming, waitForTiming);
Interceptor.replace(address(0x42c4e0), waitForTiming);

const originalWaitForTimingReady = new NativeFunction(
    address(0x42f7f0), 'uchar', ['pointer'], 'thiscall');
const waitForTimingReady = new NativeCallback(deadline => {
  if (currentVector.function !== 0x0042c4fa) {
    return originalWaitForTimingReady(deadline);
  }
  const ready = currentVector.variant === 0 ||
      (currentVector.variant === 2 && timingReadyCalls !== 0);
  ++timingReadyCalls;
  appendEvent('ready:' + (ready ? '1' : '0'));
  return ready ? 1 : 0;
}, 'uchar', ['pointer'], 'thiscall');
keepAlive.push(originalWaitForTimingReady, waitForTimingReady);
Interceptor.replace(address(0x42f7f0), waitForTimingReady);

const originalRunCursorHold = new NativeFunction(
    address(0x42c646), 'void', ['int'], 'mscdecl');
const runCursorHold = new NativeCallback(iterations => {
  if (currentVector.function === 0x0042c540) {
    appendEvent('hold:' + hex32(iterations));
    return;
  }
  originalRunCursorHold(iterations);
}, 'void', ['int'], 'mscdecl');
keepAlive.push(originalRunCursorHold, runCursorHold);
Interceptor.replace(address(0x42c646), runCursorHold);

const tileBuffers = [];
let lastTileBuffer = null;
Interceptor.attach(address(0x47fa40), {
  onEnter(args) {
    const container = this.context.ecx;
    const offset = args[0].toUInt32();
    const firstIndex = args[1].toUInt32();
    const count = args[2].toUInt32();
    appendEvent('tile:' + hex32(container.toUInt32()) + ':' + hex32(offset) +
                ':' + hex32(firstIndex) + ':' + hex32(count));
    this.tile = Memory.alloc(0x960);
    for (let index = 0; index < 0x960; index += 1) {
      this.tile.add(index).writeU8(
          (index * 13 + 5 + currentVector.variant * 17) & 0xff);
    }
    this.tile.writeU8(((offset ^ 0xa5) + currentVector.variant) & 0xff);
    tileBuffers.push(this.tile);
    lastTileBuffer = this.tile;
  },
  onLeave(retval) {
    retval.replace(this.tile);
  }
});

Interceptor.attach(address(0x47fd13), {
  onEnter(args) {
    this.output = args[0];
    this.count = args[1].toUInt32();
    this.value = args[2].toUInt32();
  },
  onLeave() {
    const filledValue = this.count === 0 ? 0 : this.output.readU8();
    appendEvent('fill:' + hex32(this.count) + ':' + hex32(filledValue) +
                ':' + hex32(fnv1a(this.output, this.count)));
  }
});

Interceptor.attach(address(0x47fcfd), {
  onEnter(args) {
    this.source = args[0];
    this.destination = args[1];
    this.count = args[2].toUInt32();
  },
  onLeave() {
    const sourceName = this.source.equals(lastTileBuffer) ? 'overlay' :
        this.source.equals(backupBuffer) ? 'backup' : 'other';
    const destinationName = this.destination.equals(lastTileBuffer) ? 'overlay' :
        this.destination.equals(backupBuffer) ? 'backup' : 'other';
    appendEvent('copy:' + sourceName + ':' + destinationName + ':' +
                hex32(this.count) + ':' +
                hex32(fnv1a(this.destination, this.count)));
  }
});

const functions = {};
for (const vector of vectors) {
  if (functions[vector.function] !== undefined) continue;
  if (vector.function === 0x00426066 || vector.function === 0x0042608c ||
      vector.function === 0x004262e3) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['pointer'], 'thiscall');
  } else if (vector.function === 0x004260b2) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void',
        ['pointer', 'uint', 'int', 'uint'], 'thiscall');
  } else if (vector.function === 0x004262a2) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void',
        ['pointer', 'pointer', 'int'], 'thiscall');
  } else if (vector.function === 0x004264c1) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'pointer', ['pointer', 'pointer'],
        'thiscall');
  } else if (vector.function === 0x004263c5) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'uint', ['pointer', 'pointer'], 'thiscall');
  } else if (vector.function === 0x0042666a) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'uchar', ['pointer'], 'thiscall');
  } else if (vector.function === 0x004265ae) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['pointer', 'uchar'], 'thiscall');
  } else if (vector.function === 0x004265e0) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void',
        ['pointer', 'uint', 'uint', 'uint', 'uint', 'uchar'], 'thiscall');
  } else if (vector.function === 0x004266ed ||
             vector.function === 0x00426728) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['pointer'], 'thiscall');
  } else if (vector.function === 0x0042b81b) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['int'], 'mscdecl');
  } else if (vector.function === 0x0042c4cb) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['int'], 'mscdecl');
  } else if (vector.function === 0x0042c522 ||
             vector.function === 0x0042c540) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['int'], 'mscdecl');
  } else if (vector.function === 0x0042c615) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'int', [], 'mscdecl');
  } else if (vector.function === 0x0042c5c6) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'int', ['int'], 'mscdecl');
  } else if (vector.function === 0x0042c646) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', ['int'], 'mscdecl');
  } else if (vector.function === 0x0042c56b) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'uint', [], 'mscdecl');
  } else if (vector.function === 0x0042c557 ||
             vector.function === 0x0042c600 ||
             vector.function === 0x0042c4fa ||
             vector.function === 0x0042c733 ||
             vector.function === 0x0042c89c) {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void', [], 'mscdecl');
  } else {
    functions[vector.function] = new NativeFunction(
        address(vector.function), 'void',
        ['pointer', 'pointer', 'pointer'], 'thiscall');
  }
}
keepAlive.push(...Object.values(functions));

const cursorTable = address(0x497ff0);

function fnv1a(pointer, size) {
  let hash = 2166136261 >>> 0;
  for (let index = 0; index < size; index += 1) {
    hash = Math.imul(hash ^ pointer.add(index).readU8(), 16777619) >>> 0;
  }
  return hash;
}

function seedObject(pointer, variant) {
  for (let index = 0; index < 0x40; index += 1) {
    pointer.add(index).writeU8((index * 19 + 5 + variant * 31) & 0xff);
  }
}

function run(vector) {
  currentVector = vector;
  events = '';
  cursorWindowStateCalls = 0;
  timingTickCalls = 0;
  timingReadyCalls = 0;
  const object = Memory.alloc(0x40);
  const point = Memory.alloc(8);
  seedObject(object, vector.variant);
  backupBuffer = address(0x4ac748);
  for (let index = 0; index < 0x960; index += 1) {
    backupBuffer.add(index).writeU8(
        (index * 23 + 0x31 + vector.variant * 29) & 0xff);
  }
  for (let index = 0; index < 24; index += 1) {
    cursorTable.add(index * 4).writeU32(
        (0x70000000 + index * 0x100 + vector.variant) >>> 0);
  }

  if (vector.function === 0x00426066 || vector.function === 0x0042608c) {
    object.add(8).writeU32(vector.variant === 0 ? 0 : 0x12345678);
  } else if (vector.function === 0x004260b2) {
    object.add(0x28).writeU32((0x11110000 + vector.variant) >>> 0);
    object.add(0x2c).writeU32((0x22220000 + vector.variant) >>> 0);
    object.add(0x30).writeU32((0x33330000 + vector.variant) >>> 0);
    object.add(0x34).writeU32((0x44440000 + vector.variant) >>> 0);
  } else if (vector.function === 0x004262e3) {
    const active = (0x60001000 + vector.variant * 4) >>> 0;
    object.writeU32(vector.variant === 2 ? (active + 4) >>> 0 : active);
    object.add(0x0c).writeU32(vector.variant === 1 ? 17 : 0);
  } else if (vector.function === 0x004263c5 ||
             vector.function === 0x004264c1) {
    const active = (0x60001000 + vector.variant * 4) >>> 0;
    object.add(4).writeU32(
        vector.variant === 8 ? (active + 4) >>> 0 : active);
    if (vector.variant === 0) object.add(0x28).writeU32(1);
    if (vector.variant === 1) object.add(0x30).writeU32(2);
    if (vector.variant === 2) object.add(0x28).writeU32(5);
    if (vector.variant === 3) object.add(0x30).writeU32(6);
    if (vector.variant === 4) object.add(0x28).writeU32(3);
    if (vector.variant === 5) object.add(0x30).writeU32(4);
    if (vector.variant >= 7) object.add(0x28).writeU32(1);
  } else if (vector.function === 0x0042666a) {
    const baseX = 0x1220 + vector.variant * 8;
    const baseY = 0x22f0 + vector.variant * 10;
    let row = 2;
    let column = 0;
    if (vector.variant === 1) { column = 79; row = 27; }
    if (vector.variant === 2) { column = 10; row = 1; }
    if (vector.variant === 3) { column = 10; row = 28; }
    if (vector.variant === 4) { column = 80; row = 2; }
    if (vector.variant === 6) { column = -1; row = 0; }
    object.add(0x38).writeU32((baseX - column * 8) >>> 0);
    object.add(0x3c).writeU32((baseY - row * 16) >>> 0);
    address(0x4b6a68).writeU32(0x60001000);
  } else if (vector.function === 0x0042b81b) {
    const active = (0x60001000 + vector.variant * 4) >>> 0;
    address(0x4b6a68).writeU32(
        vector.variant === 8 ? 0x60002000 : active);
    address(0x4b5fd8).writeU32(0x61000000);
    address(0x4b7508).writeU32(0x62000000);
    address(0x4ac63c).writeU8(
        vector.variant === 3 || vector.variant === 4 ? 3 : 0);

    const tracker = address(0x497fb0);
    for (let index = 0; index < 0x28; index += 1) {
      tracker.add(index).writeU8(
          (index * 7 + 0x21 + vector.variant * 13) & 0xff);
    }
    let x = 0x100;
    let y = 0x100;
    if (vector.variant === 1 || vector.variant === 14) y = 0x27;
    if (vector.variant === 2) y = 0x28;
    if (vector.variant === 3) y = 0x37;
    if (vector.variant === 4) y = 0x38;
    if (vector.variant === 5 || vector.variant === 15) x = 0x4000;
    if (vector.variant === 6 || vector.variant === 11) x = 0;
    if (vector.variant === 7) y = 0x4000;
    if (vector.variant === 12 || vector.variant === 15) y = 0x3fff;
    if (vector.variant === 13) { x = 0x3fff; y = 0x3fff; }
    if (vector.variant === 11) y = 0x27;
    tracker.add(0x18).writeU32(x);
    tracker.add(0x1c).writeU32(y);
  } else if (vector.function === 0x0042c4cb ||
             vector.function === 0x0042c56b ||
             vector.function === 0x0042c600 ||
             vector.function === 0x0042c646 ||
             vector.function === 0x0042c733 ||
             vector.function === 0x0042c4fa ||
             vector.function === 0x0042c522 ||
             vector.function === 0x0042c540 ||
             vector.function === 0x0042c5c6 ||
             vector.function === 0x0042c615) {
    address(0x4b1b18).writeU32(0xabcdef01);
    const active = (0x60001000 + vector.variant * 4) >>> 0;
    address(0x4b6a68).writeU32(active);
    address(0x4b5fd8).writeU32(0x61000000);
    address(0x4b7508).writeU32(0x62000000);
    address(0x4ac63c).writeU8(
        vector.function === 0x0042c646 && vector.variant === 4 ? 3 : 0);
    const tracker = address(0x497fb0);
    let x = 0x40;
    let y = 0x20;
    if (vector.function === 0x0042c646 && vector.variant === 2) y = 0x40;
    if (vector.function === 0x0042c646 && vector.variant === 4) y = 0x30;
    if (vector.function === 0x0042c646 && vector.variant === 6) x = 0x100;
    if (vector.function === 0x0042c733 && vector.variant === 1) y = 0x40;
    if (vector.function === 0x0042c733 && vector.variant === 2) x = 0x100;
    tracker.add(0x18).writeU32(x);
    tracker.add(0x1c).writeU32(y);
  } else if (vector.function === 0x004265ae ||
             vector.function === 0x004265e0) {
    lastTileBuffer = null;
  } else if (vector.function === 0x004266ed ||
             vector.function === 0x00426728) {
    lastTileBuffer = null;
  }

  let result = 0;
  if (vector.function === 0x00426066 ||
      vector.function === 0x0042608c ||
      vector.function === 0x004262e3) {
    functions[vector.function](object);
  } else if (vector.function === 0x004260b2) {
    functions[vector.function](
        object, (0x11223344 + vector.variant * 3) >>> 0,
        0x200 + vector.variant, (0x55667788 + vector.variant * 5) >>> 0);
  } else if (vector.function === 0x00426241) {
    point.writeU32((0x0456 + vector.variant * 13) >>> 0);
    point.add(4).writeU32((0x0789 + vector.variant * 17) >>> 0);
    functions[vector.function](
        object, ptr((0x50002000 + vector.variant * 4) >>> 0), point);
  } else if (vector.function === 0x004263c5 ||
             vector.function === 0x004264c1) {
    const active = (0x60001000 + vector.variant * 4) >>> 0;
    const window = ptr((vector.variant === 7 ? active + 4 : active) >>> 0);
    if (vector.function === 0x004263c5) {
      result = functions[vector.function](object, window) >>> 0;
    } else {
      const position = functions[vector.function](object, window);
      result = position.sub(object).toUInt32();
    }
  } else if (vector.function === 0x0042666a) {
    result = functions[vector.function](object) >>> 0;
  } else if (vector.function === 0x004265ae) {
    functions[vector.function](
        object, vector.variant === 0 ? 0 : 0xa5);
  } else if (vector.function === 0x004265e0) {
    let x = 0;
    let y = 0;
    let width = 1;
    let height = 1;
    if (vector.variant === 1) { x = 10; y = 3; width = 17; height = 5; }
    if (vector.variant === 2) width = 0;
    if (vector.variant === 3) height = 0;
    functions[vector.function](
        object, x, y, width, height, (0x80 + vector.variant * 9) & 0xff);
  } else if (vector.function === 0x004266ed ||
             vector.function === 0x00426728) {
    functions[vector.function](object);
  } else if (vector.function === 0x0042b81b) {
    let cursorIndex = 3;
    if (vector.variant === 0) cursorIndex = 0;
    if (vector.variant === 2) cursorIndex = 2;
    if (vector.variant === 4) cursorIndex = 4;
    if (vector.variant === 10) cursorIndex = 24;
    if (vector.variant === 12) cursorIndex = 12;
    if (vector.variant === 13) cursorIndex = 13;
    if (vector.variant === 14) cursorIndex = -1;
    functions[vector.function](cursorIndex);
  } else if (vector.function === 0x0042c557 ||
             vector.function === 0x0042c89c ||
             vector.function === 0x0042c600) {
    functions[vector.function]();
  } else if (vector.function === 0x0042c4cb) {
    const amounts = [0, 1, 17, -1, 0x40000001 | 0];
    functions[vector.function](amounts[vector.variant]);
  } else if (vector.function === 0x0042c56b) {
    result = functions[vector.function]() >>> 0;
  } else if (vector.function === 0x0042c646) {
    const iterations = [0, 1, 1, 1, 1, 2, 1];
    functions[vector.function](iterations[vector.variant]);
  } else if (vector.function === 0x0042c733) {
    functions[vector.function]();
  } else if (vector.function === 0x0042c4fa) {
    functions[vector.function]();
  } else if (vector.function === 0x0042c522) {
    const amounts = [0, 1, -1, 17];
    functions[vector.function](amounts[vector.variant]);
  } else if (vector.function === 0x0042c540) {
    const amounts = [0, 1, 2, -1];
    functions[vector.function](amounts[vector.variant]);
  } else if (vector.function === 0x0042c5c6) {
    const retries = [0, 1, 1, 2];
    result = functions[vector.function](retries[vector.variant]) >>> 0;
  } else if (vector.function === 0x0042c615) {
    result = functions[vector.function]() >>> 0;
  }

  if (vector.function === 0x004265ae ||
      vector.function === 0x004265e0) {
    appendEvent('buffer:' + hex32(fnv1a(lastTileBuffer, 0x960)));
  } else if (vector.function === 0x004266ed ||
             vector.function === 0x00426728) {
    appendEvent('overlay:' + hex32(fnv1a(lastTileBuffer, 0x960)) +
                ':backup:' + hex32(fnv1a(backupBuffer, 0x960)));
  } else if (vector.function === 0x0042b81b) {
    appendEvent('tracker:' + hex32(fnv1a(address(0x497fb0), 0x28)));
  } else if (vector.function === 0x0042c4cb) {
    appendEvent('deadline:' + hex32(address(0x4b1b18).readU32()));
  } else if (vector.function === 0x0042c646 ||
             vector.function === 0x0042c733 ||
             vector.function === 0x0042c522 ||
             vector.function === 0x0042c5c6) {
    appendEvent('tracker:' + hex32(fnv1a(address(0x497fb0), 0x28)) +
                ':deadline:' + hex32(address(0x4b1b18).readU32()));
  }

  return 'case=' + vector.name +
      ' result=' + hex32(result) +
      ' hash=' + hex32(fnv1a(object, 0x40)) +
      ' events=' + events;
}

setImmediate(() => {
  try {
    send({rows: vectors.map(run), done: true});
  } catch (error) {
    send({error: String(error && error.stack || error)});
  }
});
'''

def load_vectors(path):
  with path.open(newline='', encoding='utf-8') as stream:
    rows = list(csv.DictReader(stream, delimiter=chr(9)))
  return [{
      'name': row['name'],
      'function': int(row['function'], 0),
      'variant': int(row['variant'], 0),
  } for row in rows]


def reference_digest():
  modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
  return next(module['sha256'] for module in modules['modules']
              if module['file'] == 'Ekd5.exe')


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open('rb') as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b''):
      digest.update(block)
  return digest.hexdigest()


def run_native(vectors, executable, cwd):
  finished = threading.Event()
  result = []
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
        finished.set()
      elif payload.get('done'):
        result.extend(payload.get('rows', []))
        finished.set()

  source = FRIDA_SOURCE.replace(
      '__VECTORS__', json.dumps(vectors, separators=(',', ':')))
  device = frida.get_local_device()
  pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
  session = None
  try:
    session = device.attach(pid)
    script = session.create_script(source)
    script.on('message', on_message)
    script.load()
    if not finished.wait(45):
      raise RuntimeError('mouse input worker produced no snapshot')
    if errors:
      raise RuntimeError(errors[0])
    return result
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
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError('Ekd5.exe digest does not match the reference manifest')

  native_rows = run_native(vectors, executable, cwd)
  completed = subprocess.run(
      [str(probe), str(vectors_path)], check=True,
      capture_output=True, text=True, encoding='utf-8')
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
      (chr(10).join(cxx_rows) + chr(10)).encode('utf-8')).hexdigest()
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps({
        'schemaVersion': 1,
        'suite': 'mouse-input',
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': ['0x00426066', '0x0042608C', '0x004260B2',
                      '0x00426241', '0x004262E3', '0x004263C5',
                      '0x004264C1', '0x004265AE', '0x004265E0',
                      '0x0042666A', '0x004266ED', '0x00426728',
                      '0x0042B81B', '0x0042C4CB', '0x0042C4FA',
                      '0x0042C522', '0x0042C540', '0x0042C557',
                      '0x0042C56B', '0x0042C5C6', '0x0042C600',
                      '0x0042C615', '0x0042C646', '0x0042C733',
                      '0x0042C89C'],
    }, indent=2) + chr(10), encoding='utf-8')
  print(f'PASS: {len(vectors)} mouse input traces match')
  print('output sha256: ' + output_digest)
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
