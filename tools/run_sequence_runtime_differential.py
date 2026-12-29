#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import os
import subprocess
import tempfile
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'sequence_runtime.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'
DEFAULT_NATIVE_CACHE = (
    ROOT / 'build-win32' / '.native-differential-cache' / 'sequence-runtime'
)
NATIVE_CACHE_SCHEMA = 1

FRIDA_SOURCE = r'''
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vector = __VECTOR__;
const keepAlive = [];

const cmodule = new CModule(`
#include <stdint.h>
uint32_t invoke_fastcall(void* self, void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "movl %[self], %%ecx\n\t"
      "call *%[target]\n\t"
      : "=a"(result)
      : [self] "r"(self), [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}

uint32_t invoke_thiscall1(void* self, uint32_t argument, void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "pushl %[argument]\n\t"
      "movl %[self], %%ecx\n\t"
      "call *%[target]\n\t"
      : "=a"(result)
      : [self] "r"(self), [argument] "r"(argument), [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}

uint32_t invoke_thiscall2(void* self, uint32_t first, uint32_t second,
                          void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "pushl %[second]\n\t"
      "pushl %[first]\n\t"
      "movl %[self], %%ecx\n\t"
      "call *%[target]\n\t"
      : "=a"(result)
      : [self] "r"(self), [first] "r"(first), [second] "r"(second),
        [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}

uint32_t invoke_cdecl1(uint32_t argument, void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "pushl %[argument]\n\t"
      "call *%[target]\n\t"
      "addl $4, %%esp\n\t"
      : "=a"(result)
      : [argument] "r"(argument), [target] "r"(target)
      : "ecx", "edx", "memory");
  return result;
}

uint32_t invoke_thiscall6(void* self, uint32_t a, uint32_t b, uint32_t c,
                          uint32_t d, uint32_t e, uint32_t f, void* target) {
  uint32_t result;
  __asm__ __volatile__(
      "pushl %[f]\n\t"
      "pushl %[e]\n\t"
      "pushl %[d]\n\t"
      "pushl %[c]\n\t"
      "pushl %[b]\n\t"
      "pushl %[a]\n\t"
      "movl %[self], %%ecx\n\t"
      "call *%[target]\n\t"
      : "=a"(result)
      : [self] "m"(self), [a] "m"(a), [b] "m"(b), [c] "m"(c),
        [d] "m"(d), [e] "m"(e), [f] "m"(f), [target] "m"(target)
      : "ecx", "edx", "memory");
  return result;
}
`);
keepAlive.push(cmodule);
const invokeFastcall = new NativeFunction(
    cmodule.invoke_fastcall, 'uint32', ['pointer', 'pointer']);
const invokeThiscall1 = new NativeFunction(
    cmodule.invoke_thiscall1, 'uint32',
    ['pointer', 'uint32', 'pointer']);
const invokeThiscall2 = new NativeFunction(
    cmodule.invoke_thiscall2, 'uint32',
    ['pointer', 'uint32', 'uint32', 'pointer']);
const invokeCdecl1 = new NativeFunction(
    cmodule.invoke_cdecl1, 'uint32', ['uint32', 'pointer']);
const invokeThiscall6 = new NativeFunction(
    cmodule.invoke_thiscall6, 'uint32',
    ['pointer', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
     'uint32', 'pointer']);
keepAlive.push(invokeFastcall, invokeThiscall1, invokeThiscall2,
               invokeCdecl1, invokeThiscall6);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function readHexBytes(pointer) {
  let result = '';
  for (let index = 0; index < 64; index++) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

function writeRecord(record, offset, type, payload, length) {
  record.add(offset).writeU16(type);
  record.add(offset + 2).writeU16(length);
  if (length !== 0) record.add(offset + 4).writeAnsiString(payload);
}

function writeMagic(record) {
  record.writeByteArray([0x45, 0x45, 0x58, 0x00, vector.version & 0xFF,
                         vector.mode & 0xFF]);
}

function seedSelectUnits(scenario) {
  const unitBase = moduleBase.add(0xB2C50);
  unitBase.writeByteArray(new Uint8Array(0x73 * 0x24));
  for (let index = 0; index < 0x73; index++) {
    const unit = unitBase.add(index * 0x24);
    unit.add(6).writeU8((0x80 + index) & 0xFF);
    unit.add(7).writeU8((index * 3) & 0xFF);
  }
  const setClass = (index, value) => {
    unitBase.add(index * 0x24 + 0x0C).writeU8(value);
  };
  if (scenario === 1) setClass(0, 1);
  else if (scenario === 2) setClass(0, 2);
  else if (scenario === 3) setClass(14, 2);
  else if (scenario === 4) setClass(15, 2);
  else if (scenario === 5) setClass(34, 2);
  else if (scenario === 6) setClass(35, 2);
  else if (scenario === 7) setClass(114, 2);
  else if (scenario === 8) {
    setClass(0, 2);
    setClass(15, 2);
  } else if (scenario === 9) {
    setClass(0, 2);
    setClass(114, 2);
  } else if (scenario >= 10 && scenario <= 13) {
    for (let index = 0; index < 15; index++) setClass(index, 1);
    if (scenario === 10) {
      setClass(15, 2);
      setClass(35, 2);
    } else if (scenario === 11) {
      setClass(34, 2);
      setClass(114, 2);
    } else if (scenario === 12) setClass(15, 2);
    else setClass(34, 2);
  } else if (scenario === 14) setClass(7, 2);
  else if (scenario !== 0 && scenario !== 15)
    throw new Error('unsupported unit scenario');
}

function runVector() {
  const object = Memory.alloc(0x2100);
  object.writeByteArray(new Uint8Array(0x2100));
  const record = Memory.alloc(0x400);
  record.writeByteArray(new Uint8Array(0x400));
  const recordBase = record.toUInt32();
  const recordEnd = recordBase + 0x400;
  const state = {
    freed: [],
    dde: [],
    virtualIndex: 0,
    virtualResults: [vector.firstResult, vector.secondResult,
                     vector.ddePresent],
    virtual10Result: vector.mode,
    virtualCResult: vector.setup === 1 ? 1 : 0,
    areaCalls: [],
    searches: [],
    targets: [],
    statuses: [],
    resets: 0,
    runtimeCalls: [],
    displayCalls: [],
    noticeCalls: [],
    dialogCalls: [],
    rectangleCalls: [],
    stateCalls: [0, 0, 0, 0, 0],
    scenarioModes: [],
    indexedReleases: [],
    fixedReleases: [],
    fixedApply: [],
    fixedCopy: [],
    extraCalls: [0, 0, 0],
    fixedPairs: [],
    windowPairs: [],
    runtimeModes: [],
    soundPairs: [],
    commandPairs: [],
    pausePairs: [],
    actionBytes: [],
  };

  const freeCallback = new NativeCallback(block => {
    const value = block >>> 0;
    state.freed.push(value >= recordBase && value < recordEnd ?
        value - recordBase : 0xFFFFFFFF);
  }, 'void', ['uint32'], 'mscdecl');
  const virtual8Callback = new NativeCallback(() => {
    if (state.virtualIndex >= state.virtualResults.length) {
      throw new Error('unexpected virtual call');
    }
    return state.virtualResults[state.virtualIndex++];
  }, 'uint32', [], 'mscdecl');
  const virtualCCallback = new NativeCallback(
      () => state.virtualCResult, 'uint32', [], 'mscdecl');
  const virtual10Callback = new NativeCallback(
      () => state.virtual10Result, 'uint32', [], 'mscdecl');
  const ddeCallback = new NativeCallback(
      (payload, length, conversation, item, format, type, timeout, result) => {
        state.dde.push(payload.readAnsiString());
        return NULL;
      }, 'pointer',
      ['pointer', 'uint32', 'pointer', 'pointer', 'uint32', 'uint32',
       'uint32', 'pointer'], 'mscdecl');
  const areaCounterCallback = new NativeCallback(
      (selector, filter, xBegin, yBegin, xEnd, yEnd) => {
        state.areaCalls.push([selector & 0xFF, filter & 0xFF,
                              xBegin & 0xFF, yBegin & 0xFF,
                              xEnd & 0xFF, yEnd & 0xFF]);
        return vector.ddePresent;
      }, 'uint8', ['uint32', 'uint32', 'uint32', 'uint32', 'uint32',
                   'uint32'], 'mscdecl');
  const searchCallback = new NativeCallback((first, second, direct) => {
    state.searches.push([first >>> 0, second >>> 0, direct >>> 0]);
    return vector.secondResult >>> 0;
  }, 'uint32', ['uint32', 'uint32', 'int32'], 'mscdecl');
  const targetCallback = new NativeCallback((selector, x, y) => {
    state.targets.push([selector >>> 0, x & 0xFF, y & 0xFF]);
    return vector.secondResult & 0xFF;
  }, 'uint8', ['uint32', 'uint8', 'uint8'], 'mscdecl');
  const statusConfigureCallback = new NativeCallback(
      (identifier, first, second) => {
        state.statuses.push([identifier & 0xFFFF, first & 0xFFFF,
                             second & 0xFFFF]);
        return 0;
      }, 'uint32', ['uint16', 'uint16', 'uint16'], 'mscdecl');
  const resetStatusCallback = new NativeCallback(() => {
    state.resets += 1;
  }, 'void', [], 'mscdecl');
  const runtimeTextCallback = new NativeCallback((level, text) => {
    state.runtimeCalls.push(
        [level >>> 0, level === 1 ? '3c66697865643e' : readHexBytes(text)]);
    return vector.firstResult >>> 0;
  }, 'uint32', ['uint32', 'pointer'], 'mscdecl');
  const displayTextCallback = new NativeCallback((text, first, second) => {
    state.displayCalls.push(
        [readHexBytes(text), first >>> 0, second >>> 0]);
    return 0;
  }, 'uint32', ['pointer', 'uint32', 'uint32'], 'mscdecl');
  const noticeTextCallback = new NativeCallback(text => {
    state.noticeCalls.push(readHexBytes(text));
  }, 'void', ['pointer'], 'mscdecl');
  const dialogTextCallback = new NativeCallback(text => {
    state.dialogCalls.push(readHexBytes(text));
  }, 'void', ['pointer'], 'mscdecl');
  const rectangleCallback = new NativeCallback(
      (selector, firstX, firstY, secondX, secondY) => {
        state.rectangleCalls.push(
            [selector >>> 0, firstX & 0xFF, firstY & 0xFF,
             secondX & 0xFF, secondY & 0xFF]);
        return (vector.secondResult >>> 8) & 0xFF;
      }, 'uint32', ['uint32', 'uint8', 'uint8', 'uint8', 'uint8'],
      'mscdecl');
  const stateCall44C658 = new NativeCallback(self => {
    state.stateCalls[0] += 1;
  }, 'void', ['pointer'], 'thiscall');
  const stateCall44C74D = new NativeCallback(self => {
    state.stateCalls[1] += 1;
  }, 'void', ['pointer'], 'thiscall');
  const stateCall44BAC2 = new NativeCallback(self => {
    state.stateCalls[2] += 1;
  }, 'void', ['pointer'], 'thiscall');
  const finalize4498E0 = new NativeCallback(self => {
    state.stateCalls[3] += 1;
  }, 'void', ['pointer'], 'thiscall');
  const restore448FF5 = new NativeCallback(self => {
    state.stateCalls[4] += 1;
  }, 'void', ['pointer'], 'thiscall');
  const scenarioModeCallback = new NativeCallback(value => {
    state.scenarioModes.push(value >>> 0);
  }, 'void', ['uint32'], 'mscdecl');
  const indexedReleaseCallback = new NativeCallback((self, value) => {
    state.indexedReleases.push(value >>> 0);
  }, 'void', ['pointer', 'uint32'], 'thiscall');
  const fixedReleaseCallback = new NativeCallback((self, value) => {
    state.fixedReleases.push(value >>> 0);
  }, 'void', ['pointer', 'uint32'], 'thiscall');
  const fixedApplyCallback = new NativeCallback((self, text) => {
    state.fixedApply.push(readHexBytes(text));
  }, 'void', ['pointer', 'pointer'], 'thiscall');
  const fixedCopyCallback = new NativeCallback((self, output, source) => {
    state.fixedCopy.push(readHexBytes(source));
    return output;
  }, 'pointer', ['pointer', 'pointer', 'pointer'], 'thiscall');
  const cleanup44CC03 = new NativeCallback(() => {
    state.extraCalls[0] += 1;
  }, 'void', [], 'mscdecl');
  const render428B11 = new NativeCallback(() => {
    state.extraCalls[1] += 1;
  }, 'void', [], 'mscdecl');
  const fade41E405 = new NativeCallback(() => {
    state.extraCalls[2] += 1;
  }, 'void', [], 'mscdecl');
  const fixed45503FCallback = new NativeCallback((self, first, second) => {
    state.fixedPairs.push([first & 0xFF, second & 0xFF]);
  }, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
  const window41A1B0Callback = new NativeCallback((first, second) => {
    // The native call moves only DL before pushing EDX. The callee consumes the
    // low byte, so the inherited high bytes are not part of the observable ABI.
    state.windowPairs.push([first & 0xFF, second >>> 0]);
  }, 'void', ['uint32', 'uint32'], 'mscdecl');
  const runtime42B7C6Callback = new NativeCallback(value => {
    state.runtimeModes.push(value >>> 0);
  }, 'void', ['uint32'], 'mscdecl');
  const sound474A07Callback = new NativeCallback((self, first, second) => {
    state.soundPairs.push([first >>> 0, second >>> 0]);
  }, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
  const command448524Callback = new NativeCallback((self, first, second) => {
    state.commandPairs.push([first & 0xFFFF, second & 0xFF]);
  }, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
  const pausePair44999FCallback = new NativeCallback((self, first, second) => {
    state.pausePairs.push([first & 0xFFFF, second & 0xFFFF]);
  }, 'void', ['pointer', 'uint32', 'uint32'], 'thiscall');
  const action418C50Callback = new NativeCallback((self, value) => {
    const recordOffset = self.sub(moduleBase).toUInt32() - 0xA1B68;
    state.actionBytes.push([recordOffset / 0x48, value & 0xFF]);
  }, 'void', ['pointer', 'uint32'], 'thiscall');
  const occupantCallback = new NativeCallback(coordinates => {
    const x = coordinates.readU8();
    const y = coordinates.add(1).readU8();
    if (y >= 3 || x >= 4) return 0xFF;
    const table = [
      0xFF, 0xFF, 0xFF, 0xFF,
      0xFF, 0x01, 0x02, 0xFF,
      0xFF, 0x03, 0x06, 0xFF,
    ];
    return table[x + y * 4];
  }, 'uint8', ['pointer'], 'mscdecl');
  keepAlive.push(freeCallback, virtual8Callback, virtualCCallback,
                 virtual10Callback, ddeCallback, areaCounterCallback,
                 occupantCallback, searchCallback, targetCallback,
                 statusConfigureCallback, resetStatusCallback,
                 runtimeTextCallback, displayTextCallback,
                 noticeTextCallback, dialogTextCallback, rectangleCallback,
                 stateCall44C658, stateCall44C74D, stateCall44BAC2,
                 finalize4498E0, restore448FF5, scenarioModeCallback,
                 indexedReleaseCallback, fixedReleaseCallback,
                 fixedApplyCallback, fixedCopyCallback, cleanup44CC03,
                 render428B11, fade41E405, fixed45503FCallback,
                 window41A1B0Callback, runtime42B7C6Callback,
                 sound474A07Callback, command448524Callback,
                 pausePair44999FCallback, action418C50Callback);

  Interceptor.replace(moduleBase.add(0x81020), freeCallback);
  Interceptor.replace(moduleBase.add(0x7C74E), ddeCallback);
  if (vector.address === 0x41149D) {
    Interceptor.replace(moduleBase.add(0x4C8E6), areaCounterCallback);
  }
  if (vector.address === 0x44C8E6) {
    Interceptor.replace(moduleBase.add(0x35884), occupantCallback);
  }
  if (vector.address === 0x411A54) {
    Interceptor.replace(moduleBase.add(0x5AFCA), searchCallback);
  }
  if (vector.address === 0x411B50) {
    Interceptor.replace(moduleBase.add(0x5B371), targetCallback);
  }
  if (vector.address === 0x4134C9 || vector.address === 0x413567) {
    Interceptor.replace(moduleBase.add(0x28B87), statusConfigureCallback);
  }
  if (vector.address === 0x413652) {
    Interceptor.replace(moduleBase.add(0x26BD5), resetStatusCallback);
  }
  if (vector.address === 0x411748 || vector.address === 0x413A05) {
    Interceptor.replace(moduleBase.add(0x2F699), runtimeTextCallback);
  }
  if (vector.address === 0x413A5A) {
    Interceptor.replace(moduleBase.add(0x2D5F1), displayTextCallback);
  }
  if (vector.address === 0x413AB4) {
    Interceptor.replace(moduleBase.add(0xBB78), noticeTextCallback);
  }
  if (vector.address === 0x413B07) {
    Interceptor.replace(moduleBase.add(0xBB48), dialogTextCallback);
  }
  if (vector.address === 0x411C36) {
    Interceptor.replace(moduleBase.add(0x5B4A5), rectangleCallback);
  }
  if (vector.address === 0x411D63) {
    Interceptor.replace(moduleBase.add(0x4C658), stateCall44C658);
  }
  if (vector.address === 0x411D8E) {
    Interceptor.replace(moduleBase.add(0x4C74D), stateCall44C74D);
  }
  if (vector.address === 0x413BD1) {
    Interceptor.replace(moduleBase.add(0x179A5), fixedCopyCallback);
  }
  if (vector.address === 0x413C0E) {
    Interceptor.replace(moduleBase.add(0x4BD27), fixedApplyCallback);
  }
  if (vector.address === 0x4121ED) {
    Interceptor.replace(moduleBase.add(0x2F754), scenarioModeCallback);
  }
  if (vector.address === 0x4172BB) {
    Interceptor.replace(moduleBase.add(0x33070), indexedReleaseCallback);
  }
  if (vector.address === 0x4176BC) {
    Interceptor.replace(moduleBase.add(0x490DA), fixedReleaseCallback);
  }
  if (vector.address === 0x4175E8) {
    Interceptor.replace(moduleBase.add(0x498E0), finalize4498E0);
  }
  if (vector.address === 0x4176A8) {
    Interceptor.replace(moduleBase.add(0x48FF5), restore448FF5);
  }
  if (vector.address === 0x415771) {
    Interceptor.replace(moduleBase.add(0x4CC03), cleanup44CC03);
  }
  if (vector.address === 0x416C97) {
    Interceptor.replace(moduleBase.add(0x4BAC2), stateCall44BAC2);
  }
  if (vector.address === 0x413EBD) {
    Interceptor.replace(moduleBase.add(0x28B11), render428B11);
    Interceptor.replace(moduleBase.add(0x1E405), fade41E405);
  }
  if (vector.address === 0x414257) {
    Interceptor.replace(moduleBase.add(0x5503F), fixed45503FCallback);
  }
  if (vector.address === 0x4158AF) {
    Interceptor.replace(moduleBase.add(0x1A1B0), window41A1B0Callback);
    Interceptor.replace(moduleBase.add(0x2B7C6), runtime42B7C6Callback);
  }
  if (vector.address === 0x4157B4) {
    Interceptor.replace(moduleBase.add(0x74A07), sound474A07Callback);
  }
  if (vector.address === 0x4177B6) {
    Interceptor.replace(moduleBase.add(0x48524), command448524Callback);
  }
  if (vector.address === 0x417535) {
    Interceptor.replace(moduleBase.add(0x4999F), pausePair44999FCallback);
  }
  if (vector.address === 0x4135DE) {
    Interceptor.replace(moduleBase.add(0x18C50), action418C50Callback);
  }
  moduleBase.add(0x92F88).writePointer(
      vector.ddePresent ? ptr('0x12345678') : ptr(0));

  let returned = 0;
  if (vector.address === 0x410273) {
    object.add(0x20).writeU32(recordBase + 0x300);
    if (vector.setup === 1) {
      writeMagic(record);
      record.add(0x10).writeU32(17);
      object.add(0x08).writeU32(3);
    } else if (vector.setup === 2 || vector.setup === 3) {
      writeMagic(record);
      writeRecord(record, 0x06, 1, 'RUN', 4);
      writeRecord(record, 0x0E, 0, '', 0);
      record.add(0x12).writeU32(9);
    } else if (vector.setup === 4) {
      writeMagic(record);
    } else if (vector.setup === 5) {
      writeMagic(record);
    } else if (vector.setup === 6) {
      writeMagic(record);
      writeRecord(record, 0x06, 7, 'XYZ', 3);
      writeRecord(record, 0x0D, 1, 'FIRE', 5);
      writeRecord(record, 0x16, 0, '', 0);
      record.add(0x1A).writeU32(4);
    }
    returned = invokeThiscall1(
        object, record.toUInt32(),
        moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x4100A1) {
    const table = Memory.alloc(0x10);
    table.writeByteArray(new Uint8Array(0x10));
    table.add(0x08).writePointer(virtual8Callback);
    table.add(0x0C).writePointer(virtualCCallback);
    object.writePointer(table);
    let storage = record;
    if (vector.setup <= 1) {
      object.add(0x10).writeU32(0x12345678);
    } else {
      object.add(0x10).writeU16(0xFFFF);
    }
    if (vector.setup === 2) {
      object.add(0x28).writeU32(0);
    } else if (vector.setup === 3) {
      object.add(0x28).writeU32(1);
      object.add(0x2C).writeU32(1);
    } else if (vector.setup >= 4) {
      object.add(0x20).writeU32(recordBase);
      object.add(0x28).writeU32(1);
      record.add(0x00).writeU32(0x20);
      record.add(0x20).writeU16(vector.setup === 7 ? 0 : 1);
      record.add(0x40).writeU16(0);
      record.add(0x42).writeU16(7);
    }
    returned = invokeFastcall(
        object, moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x411652) {
    moduleBase.add(0xB3D0A).writeU8(vector.firstResult & 0xFF);
    object.add(0x0C).writeU32(recordBase + 0x40);
    record.add(0x40).writeU16(vector.setup === 1 ? 5 : 4);
    record.add(0x42).writeU32(vector.version);
    record.add(0x46).writeU16(vector.setup === 2 ? 0x25 : 0x24);
    record.add(0x48).writeU16(vector.mode & 0xFFFF);
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x4112E9) {
    moduleBase.add(0xA1B68).writeByteArray(new Uint8Array(0x203 * 0x48));
    moduleBase.add(0xB2C50).writeByteArray(new Uint8Array(0x73 * 0x24));
    moduleBase.add(0xB5DF0).writeByteArray(new Uint8Array(8));
    moduleBase.add(0xAC63C).writeU8(vector.ddePresent & 0xFF);

    let attributeIndex = vector.setup === 3 ? 0xFFFF : 0;
    if (vector.setup === 1 || vector.setup === 2) attributeIndex = 4;
    if (vector.setup === 8 || vector.setup === 9) attributeIndex = 0x400;
    record.add(0x40).writeU16(vector.setup === 4 ? 3 : 2);
    record.add(0x42).writeU16(attributeIndex);
    record.add(0x44).writeU16(vector.setup === 5 ? 0x22 : 0x23);
    record.add(0x46).writeU16(vector.firstResult);
    record.add(0x48).writeU16(vector.setup === 6 ? 5 : 4);
    record.add(0x4A).writeU32(vector.version);
    record.add(0x4E).writeU16(vector.setup === 7 ? 0x25 : 0x24);
    record.add(0x50).writeU16(vector.mode & 0xFFFF);

    if (vector.setup <= 1) {
      const action = moduleBase.add(0xA1B68 + attributeIndex * 0x48);
      const actual = vector.firstResult === 6 ? 7 :
          vector.firstResult === 5 ? 10 : 5;
      if (vector.firstResult <= 4)
        action.add(0x15 + vector.firstResult).writeU8(actual);
      else if (vector.firstResult === 5) action.add(0x1C).writeU32(actual);
      else if (vector.firstResult === 6) action.add(0x20).writeU8(actual);
      else action.add(0).writeU32(vector.secondResult);
    }
    if (vector.setup === 1) {
      const unit = moduleBase.add(0xB2C50);
      unit.add(0x0C).writeU8(2);
      unit.add(0x00).writeU32(vector.secondResult);
      unit.add(0x10).writeU32(20);
    }
    if (vector.setup === 8 || vector.setup === 9) {
      moduleBase.add(0xB5DF0).writeU32(vector.setup === 8 ? 5 : 6);
      moduleBase.add(0xA1B68 + 5 * 0x48).add(0x1C).writeU32(10);
      const unit = moduleBase.add(0xB2C50 + 5 * 0x24);
      unit.add(0x0C).writeU8(2);
      unit.add(0x00).writeU32(5);
      unit.add(0x10).writeU32(1);
    }
    object.add(0x0C).writeU32(recordBase + 0x40);
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x41149D) {
    record.add(0x40).writeU16(3);
    record.add(0x42).writeU16(
        vector.setup === 1 ? 2 : vector.firstResult);
    record.add(0x44).writeU16(vector.setup === 2 ? 5 : 4);
    record.add(0x46).writeU32(vector.version);
    record.add(0x4A).writeU16(vector.setup === 3 ? 0x25 : 0x24);
    record.add(0x4C).writeU16(vector.mode & 0xFFFF);
    record.add(0x4E).writeU16(vector.setup === 4 ? 0x3E : 0x3F);
    record.add(0x50).writeU16(vector.secondResult);
    record.add(0x52).writeU16(vector.setup === 5 ? 5 : 4);
    record.add(0x54).writeU32(1);
    record.add(0x58).writeU16(vector.setup === 6 ? 5 : 4);
    record.add(0x5A).writeU32(2);
    record.add(0x5E).writeU16(vector.setup === 7 ? 5 : 4);
    record.add(0x60).writeU32(3);
    record.add(0x64).writeU16(vector.setup === 8 ? 5 : 4);
    record.add(0x66).writeU32(4);
    object.add(0x0C).writeU32(recordBase + 0x40);
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x4116EE ||
             vector.address === 0x4117A1 ||
             vector.address === 0x4118D4 ||
             vector.address === 0x4119E7 ||
             vector.address === 0x411FA5 ||
             vector.address === 0x411FDC ||
             vector.address === 0x4142B2 ||
             vector.address === 0x41431E ||
             vector.address === 0x414361) {
    if (vector.address === 0x4118D4 || vector.address === 0x4119E7) {
      record.add(0x40).writeU16(vector.setup);
      record.add(0x42).writeU16(vector.ddePresent & 0xFFFF);
      record.add(0x44).writeU16(4);
      record.add(0x46).writeU32(vector.version);
      record.add(0x4A).writeU16(0x24);
      record.add(0x4C).writeU16(vector.mode & 0xFFFF);
      moduleBase.add(0xB0770).writeByteArray(new Uint8Array(0x30));
      moduleBase.add(0xB077C).writeU32(vector.firstResult);
      moduleBase.add(0xB0777).writeU8(vector.firstResult & 0xFF);
      moduleBase.add(0xB0782).writeU8(vector.firstResult & 0xFF);
      if (vector.address === 0x4119E7) {
        record.add(0x40).writeU16(vector.setup);
        record.add(0x42).writeU16(vector.version & 0xFFFF);
        moduleBase.add(0xB0770).writeU16(vector.ddePresent);
        record.add(0x00).writeU32(0);
        record.add(0x04).writeU32(recordBase + 0x100);
        record.add(0x100).writeU32(vector.firstResult);
        object.add(0x1C).writeU32(recordBase);
      } else {
        object.add(0x1C).writeU32(0);
      }
    } else {
      record.add(0x40).writeU16(vector.setup);
      record.add(0x42).writeU16(vector.version & 0xFFFF);
      record.add(0x44).writeU16((vector.version >>> 16) & 0xFFFF);
      record.add(0x46).writeU16(vector.mode & 0xFFFF);
      record.add(0x48).writeU16((vector.mode >>> 16) & 0xFFFF);
      record.add(0x4A).writeU16(vector.ddePresent & 0xFFFF);
      record.add(0x4C).writeU16((vector.ddePresent >>> 16) & 0xFFFF);
      record.add(0x4E).writeU16(vector.firstResult & 0xFFFF);
      record.add(0x50).writeU16((vector.firstResult >>> 16) & 0xFFFF);
      record.add(0x52).writeU16(vector.secondResult & 0xFFFF);
      record.add(0x54).writeU16((vector.secondResult >>> 16) & 0xFFFF);
    }
    object.add(0x0C).writeU32(recordBase + 0x40);
    moduleBase.add(0xAC63C).writeU8(vector.ddePresent & 0xFF);
    moduleBase.add(0xB3D18).writeU8((vector.ddePresent >>> 8) & 0xFF);
    moduleBase.add(0xB0772).writeU16(0);
    object.add(0x2038).writeU32(vector.secondResult);
    object.add(0x38).writeU32(vector.secondResult);
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x411A54 ||
             vector.address === 0x411B50 ||
             vector.address === 0x411C36 ||
             vector.address === 0x411D63 ||
             vector.address === 0x411D8E ||
             vector.address === 0x4121ED ||
             vector.address === 0x4135DE ||
             vector.address === 0x414257 ||
             vector.address === 0x4157B4 ||
             vector.address === 0x4158AF ||
             vector.address === 0x4172BB ||
             vector.address === 0x417535 ||
             vector.address === 0x4176BC ||
             vector.address === 0x4177B6 ||
             vector.address === 0x413BD1 ||
             vector.address === 0x413C0E ||
             vector.address === 0x411748 ||
             vector.address === 0x4134C9 ||
             vector.address === 0x413567 ||
             vector.address === 0x415CBF ||
             vector.address === 0x413A05 ||
             vector.address === 0x413A5A ||
             vector.address === 0x413AB4 ||
             vector.address === 0x413B07) {
    record.add(0x40).writeU16(vector.setup === 0 ? 2 : vector.setup);
    record.add(0x42).writeU16(vector.version & 0xFFFF);
    if (vector.address === 0x411A54) {
      record.add(0x44).writeU16(2);
      record.add(0x46).writeU16(vector.mode & 0xFFFF);
      record.add(0x48).writeU16(0x26);
      record.add(0x4A).writeU16(vector.ddePresent & 0xFFFF);
    } else if (vector.address === 0x411B50) {
      record.add(0x44).writeU16(4);
      record.add(0x46).writeU32(vector.mode);
      record.add(0x4A).writeU16(4);
      record.add(0x4C).writeU32(vector.ddePresent);
    } else if (vector.address === 0x411C36) {
      record.add(0x40).writeU16(2);
      record.add(0x42).writeU16(vector.setup);
      record.add(0x44).writeU16(4);
      record.add(0x46).writeU32(vector.version);
      record.add(0x4A).writeU16(4);
      record.add(0x4C).writeU32(vector.mode);
      record.add(0x50).writeU16(4);
      record.add(0x52).writeU32(vector.ddePresent);
      record.add(0x56).writeU16(4);
      record.add(0x58).writeU32(vector.firstResult);
    } else if (vector.address === 0x4135DE) {
      record.add(0x40).writeU16(2);
      record.add(0x42).writeU16(vector.setup & 0xFFFF);
      record.add(0x44).writeU16(0x13);
      record.add(0x46).writeU16(vector.version & 0xFFFF);
    } else if (vector.address === 0x414257) {
      record.add(0x40).writeU16(4);
      record.add(0x42).writeU32(vector.setup);
      record.add(0x46).writeU16(4);
      record.add(0x48).writeU32(vector.version);
    } else if (vector.address === 0x4157B4) {
      record.add(0x40).writeU16(0x1E);
      record.add(0x42).writeU16(vector.setup & 0xFFFF);
      record.add(0x44).writeU16(4);
      record.add(0x46).writeU32(vector.version);
    } else if (vector.address === 0x4158AF) {
      record.add(0x40).writeU16(0x12);
      record.add(0x42).writeU16(vector.setup & 0xFFFF);
    } else if (vector.address === 0x411748) {
      record.add(0x40).writeU16(0x26);
      record.add(0x42).writeU16(vector.version);
    } else if (vector.address === 0x4134C9) {
      record.add(0x44).writeU16(0x0D);
      record.add(0x46).writeU16(vector.mode & 0xFFFF);
      record.add(0x48).writeU16(0x2B);
      record.add(0x4A).writeU16(vector.ddePresent & 0xFFFF);
    } else if (vector.address === 0x413567) {
      record.add(0x44).writeU16(0x0D);
      record.add(0x46).writeU16(vector.mode & 0xFFFF);
    } else if (vector.address === 0x415CBF) {
      record.add(0x40).writeU16(2);
      record.add(0x42).writeU16(vector.setup);
      record.add(0x44).writeU16(0x0E);
      record.add(0x46).writeU16(vector.version);
      record.add(0x48).writeU16(0x3A);
      record.add(0x4A).writeU16(vector.mode);
      const actionUnit = vector.setup & 0xFFFF;
      if (actionUnit !== 0x8000) {
        moduleBase.add(0xA1B68 + actionUnit * 0x48 + 0x2A)
            .writeU8(vector.ddePresent & 0xFF);
      }
    } else if (vector.address === 0x4177B6) {
      record.add(0x40).writeU16(0x26);
      record.add(0x42).writeU16(vector.setup & 0xFFFF);
      record.add(0x44).writeU16(0x4C);
      record.add(0x46).writeU16(vector.version & 0xFFFF);
    } else if (vector.address === 0x417535) {
      record.add(0x40).writeU16(2);
      record.add(0x42).writeU16(vector.version & 0xFFFF);
      record.add(0x44).writeU16(2);
      record.add(0x46).writeU16(vector.mode & 0xFFFF);
    } else if (vector.address === 0x411D63 ||
               vector.address === 0x411D8E ||
               vector.address === 0x4121ED ||
               vector.address === 0x4172BB ||
               vector.address === 0x4176BC ||
               vector.address === 0x413BD1 ||
               vector.address === 0x413C0E) {
      record.add(0x42).writeU16(vector.version & 0xFFFF);
    } else {
      record.add(0x40).writeU16(vector.setup);
      record.add(0x42).writeU8(vector.version & 0xFF);
      record.add(0x43).writeU8(vector.mode & 0xFF);
      record.add(0x44).writeU8(vector.ddePresent & 0xFF);
      record.add(0x45).writeU8(vector.firstResult & 0xFF);
      record.add(0x46).writeU8(vector.secondResult & 0xFF);
    }
    moduleBase.add(0xAC63C).writeU8(
        vector.address === 0x411C36 ?
            (vector.secondResult & 0xFF) : (vector.firstResult & 0xFF));
    object.add(0x0C).writeU32(recordBase + 0x40);
    if (vector.address === 0x411D63 || vector.address === 0x411D8E) {
      const lookup = Memory.alloc(0x20);
      lookup.writeByteArray(new Uint8Array(0x20));
      const lookupValue = Memory.alloc(4);
      lookupValue.writeU32(vector.secondResult);
      lookup.add((vector.setup === 0 ? 2 : vector.setup) * 4)
          .writePointer(lookupValue);
      object.add(0x1C).writePointer(lookup);
    }
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x413652 ||
             vector.address === 0x413EBD ||
             vector.address === 0x415771 ||
             vector.address === 0x416C97) {
    moduleBase.add(0xAC63C).writeU8(vector.firstResult & 0xFF);
    returned = invokeCdecl1(
        object.toUInt32(), moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x4175E8 ||
             vector.address === 0x4176A8) {
    returned = invokeFastcall(
        object, moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x44C38B) {
    seedSelectUnits(vector.version);
    const output = object.add(0x38);
    output.writeU16(vector.ddePresent & 0xFFFF);
    const result = invokeThiscall2(
        object, output.toUInt32(), vector.setup,
        moduleBase.add(vector.address - 0x400000)) >>> 0;
    returned = result === output.toUInt32() ? 0 : 1;
  } else if (vector.address === 0x44C8E6) {
    moduleBase.add(0xB2C50).writeByteArray(new Uint8Array(0x73 * 0x24));
    for (let index = 0; index < 7; index++) {
      const unit = moduleBase.add(0xB2C50 + index * 0x24);
      unit.add(0x05).writeU8(index === 4 ? 4 : index);
      unit.add(0x0C).writeU8(index === 5 ? 1 : 2);
    }
    returned = invokeThiscall6(
        ptr('0x4B3D08'), vector.ddePresent, vector.firstResult,
        vector.version & 0xFFFF, (vector.version >>> 16) & 0xFFFF,
        vector.mode & 0xFFFF, (vector.mode >>> 16) & 0xFFFF,
        moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else if (vector.address === 0x4109EF) {
    const commandTable = moduleBase.add(0x1112F);
    const selectedStub = Memory.alloc(7);
    const fallbackStub = Memory.alloc(7);
    Memory.patchCode(selectedStub, 7, code => {
      code.writeU8(0xB8);
      code.add(1).writeU32(vector.firstResult);
      code.add(5).writeU8(0xC9);
      code.add(6).writeU8(0xC3);
    });
    Memory.patchCode(fallbackStub, 7, code => {
      code.writeU8(0xB8);
      code.add(1).writeU32(vector.secondResult);
      code.add(5).writeU8(0xC9);
      code.add(6).writeU8(0xC3);
    });
    Memory.protect(commandTable, 108 * 4, 'rwx');
    for (let index = 2; index <= 0x6B; index++) {
      commandTable.add(index * 4).writePointer(
          index === vector.setup ? selectedStub : fallbackStub);
    }
    record.add(0x40).writeU16(vector.setup);
    object.add(0x0C).writeU32(recordBase + 0x40);

    returned = invokeFastcall(
        object, moduleBase.add(vector.address - 0x400000)) >>> 0;
  } else {
    const table = Memory.alloc(0x14);
    table.writeByteArray(new Uint8Array(0x14));
    table.add(0x08).writePointer(virtual8Callback);
    table.add(0x10).writePointer(virtual10Callback);
    object.writePointer(table);
    record.add(0x40).writeU16(7);
    object.add(0x20).writeU32(recordBase);
    object.add(0x0C).writeU32(recordBase + 0x40);
    if (vector.address === 0x41084E) {
      object.add(0x14).writeU32(vector.setup === 0 ? 0 : 0xFFFFFFFF);
      object.add(0x28).writeU32(vector.setup === 0 ? 0 : 1);
      returned = invokeThiscall2(
          object, vector.mode, vector.version,
          moduleBase.add(vector.address - 0x400000)) >>> 0;
    } else {
      object.add(0x28).writeU32(1);
      if (vector.setup === 1) {
        object.add(0x14).writeU32(vector.version + 1);
        object.add(0x28).writeU32(0);
      } else {
        object.add(0x14).writeU32(
            vector.setup === 3 ? 0 : 0xFFFFFFFF);
        object.add(0x30).writeU32(0);
        record.add(0x00).writeU32(8);
        if (vector.setup >= 2) {
          object.add(0x24).writeU32(1);
          if (vector.setup === 4) object.add(0x04).writeU32(1);
        }
      }
      returned = invokeThiscall1(
          object, vector.version,
          moduleBase.add(vector.address - 0x400000)) >>> 0;
    }
  }

  const offsetText = value => {
    const address = value >>> 0;
    if (address === 0) return 'null';
    if (address >= recordBase && address < recordEnd)
      return hex8(address - recordBase);
    return 'other';
  };
  let freedText = '';
  for (let index = 0; index < state.freed.length; index++) {
    if (index !== 0) freedText += ',';
    freedText += state.freed[index] === 0xFFFFFFFF ? 'other' :
        hex8(state.freed[index]);
  }
  let ddeText = '';
  for (let index = 0; index < state.dde.length; index++) {
    if (index !== 0) ddeText += ',';
    ddeText += '"' + state.dde[index] + '"';
  }
  let areaText = '';
  for (let index = 0; index < state.areaCalls.length; index++) {
    if (index !== 0) areaText += ',';
    areaText += state.areaCalls[index].map(hex8).join(':');
  }
  let handlerText = ';handlers=[S';
  for (const call of state.searches) handlerText += ':' + call.map(hex8).join(':');
  handlerText += ';T';
  for (const call of state.targets) handlerText += ':' + call.map(hex8).join(':');
  handlerText += ';C';
  for (const call of state.statuses) handlerText += ':' + call.map(hex8).join(':');
  handlerText += '];runtime=[';
  for (let index = 0; index < state.runtimeCalls.length; index++) {
    if (index !== 0) handlerText += ',';
    handlerText += hex8(state.runtimeCalls[index][0]) + ':' +
        state.runtimeCalls[index][1];
  }
  handlerText += '];display=[';
  for (let index = 0; index < state.displayCalls.length; index++) {
    if (index !== 0) handlerText += ',';
    handlerText += state.displayCalls[index][0] + ':' +
        hex8(state.displayCalls[index][1]) + ':' +
        hex8(state.displayCalls[index][2]);
  }
  handlerText += '];notice=[' + state.noticeCalls.join(',') + ']';
  handlerText += ';dialog=[' + state.dialogCalls.join(',') + ']';
  handlerText += ';rect=[';
  for (let index = 0; index < state.rectangleCalls.length; index++) {
    if (index !== 0) handlerText += ',';
    handlerText += state.rectangleCalls[index].map(hex8).join(':');
  }
  handlerText += ']R=' + state.resets;
  handlerText += ';stateCalls=' + state.stateCalls.join(':');
  handlerText += ';modes=[' + state.scenarioModes.map(hex8).join(',') + ']';
  handlerText += ';indexedReleases=[' +
      state.indexedReleases.map(hex8).join(',') + ']';
  handlerText += ';fixedReleases=[' +
      state.fixedReleases.map(hex8).join(',') + ']';
  handlerText += ';fixedApply=[' + state.fixedApply.join(',') + ']';
  handlerText += ';fixedCopy=[' + state.fixedCopy.join(',') + ']';
  handlerText += ';extraCalls=' + state.extraCalls.join(':');
  handlerText += ';fixedPair=[' + state.fixedPairs.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  handlerText += ';windowPair=[' + state.windowPairs.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  handlerText += ';runtimeModes=[' +
      state.runtimeModes.map(hex8).join(',') + ']';
  handlerText += ';soundPair=[' + state.soundPairs.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  handlerText += ';commandPair=[' + state.commandPairs.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  handlerText += ';actionByte=[' + state.actionBytes.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  handlerText += ';pausePair=[' + state.pausePairs.map(
      pair => hex8(pair[0]) + ':' + hex8(pair[1])).join(',') + ']';
  return vector.caseName + '\t' + hex8(vector.address) + '\t' +
      hex8(returned) + '\treturn=' + hex8(returned) +
      ';flag=' + hex8(object.add(0x34).readU32()) +
      ';store=' + offsetText(object.add(0x20).readU32()) +
      ';span=' + hex8(object.add(0x30).readU32()) +
      ';ready=' + hex8(object.add(0x28).readU32()) +
      ';count=' + hex8(object.add(0x24).readU32()) +
      ';cursor=' + offsetText(object.add(0x0C).readU32()) +
      ';word10=' + hex8(object.add(0x10).readU32()) +
      ';entry14=' + hex8(object.add(0x14).readU32()) +
      ';index04=' + hex8(object.add(0x04).readU32()) +
      ';offset08=' + hex8(object.add(0x08).readU32()) +
      ';clear2c=' + hex8(object.add(0x2C).readU32()) +
      ';slot0038=' + hex8(object.add(0x38).readU32()) +
      ';slot003c=' + hex8(object.add(0x3C).readU32()) +
      ';field2038=' + hex8(object.add(0x2038).readU32()) +
      ';field203c=' + hex8(object.add(0x203C).readU32()) +
      ';global772=' + hex8(moduleBase.add(0xB0772).readU16()) +
      ';freed=[' + freedText + '];dde=[' + ddeText + ']' +
      ';virtual_calls=' + state.virtualIndex + ';area=[' + areaText + ']' +
      handlerText;
}

setImmediate(() => {
  try {
    send({row: runVector()});
  } catch (error) {
    send({error: error.stack || error.toString()});
  }
});
'''


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def native_snapshot_key(vectors, executable_digest, working_directory):
    payload = {
        'schema': NATIVE_CACHE_SCHEMA,
        'nativeImageSha256': executable_digest,
        'runnerSha256': sha256(Path(__file__)),
        'workingDirectory': str(working_directory.resolve()).lower(),
        'vectors': vectors,
    }
    return hashlib.sha256(json.dumps(
        payload, sort_keys=True, separators=(',', ':')).encode('utf-8')
    ).hexdigest()


def load_native_snapshot(path, key):
    try:
        document = json.loads(path.read_text(encoding='utf-8'))
    except (OSError, json.JSONDecodeError):
        return None
    if (document.get('schemaVersion') != NATIVE_CACHE_SCHEMA or
            document.get('key') != key):
        return None
    rows = document.get('rows')
    if not isinstance(rows, list) or not all(
            isinstance(row, str) for row in rows):
        return None
    return rows


def store_native_snapshot(path, key, executable_digest, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    document = {
        'schemaVersion': NATIVE_CACHE_SCHEMA,
        'key': key,
        'nativeImageSha256': executable_digest,
        'rowCount': len(rows),
        'rows': rows,
    }
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(
                mode='w', encoding='utf-8', newline='\n',
                prefix=path.stem + '-', suffix='.tmp', dir=path.parent,
                delete=False) as stream:
            temporary = Path(stream.name)
            json.dump(document, stream, indent=2)
            stream.write('\n')
        os.replace(temporary, path)
    finally:
        if temporary is not None and temporary.exists():
            temporary.unlink()


def reference_digest():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    return next(module['sha256'] for module in data['modules']
                if module['file'] == 'Ekd5.exe')


def normalize_address(value):
    number = value if isinstance(value, int) else int(value, 0)
    return f'0x{number:08X}'


def load_vectors(path, addresses=None):
    selected = {normalize_address(value) for value in addresses or []}
    vectors = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            address = int(row['address'], 0)
            if selected and normalize_address(address) not in selected:
                continue
            vectors.append({
                'caseName': row['case'],
                'address': address,
                'setup': int(row['setup'], 0),
                'version': int(row['version'], 0),
                'mode': int(row['mode'], 0),
                'ddePresent': int(row['dde_present'], 0),
                'firstResult': int(row['first_result'], 0),
                'secondResult': int(row['second_result'], 0),
            })
    return vectors


def write_vector_selection(path, vectors):
    with path.open('w', newline='', encoding='utf-8') as stream:
        writer = csv.writer(stream, delimiter='\t')
        writer.writerow([
            'case', 'address', 'setup', 'version', 'mode', 'dde_present',
            'first_result', 'second_result',
        ])
        for vector in vectors:
            writer.writerow([
                vector['caseName'], normalize_address(vector['address']),
                vector['setup'], vector['version'], vector['mode'],
                vector['ddePresent'], vector['firstResult'],
                vector['secondResult'],
            ])


def run_cxx(probe, vectors_path, vectors=None):
    if vectors is None:
        selected_path = vectors_path
        temporary = None
    else:
        temporary = tempfile.TemporaryDirectory(prefix='sequence-runtime-')
        selected_path = Path(temporary.name) / 'selected-vectors.tsv'
        write_vector_selection(selected_path, vectors)
    try:
        completed = subprocess.run(
            [str(probe), str(selected_path)], check=True, capture_output=True,
            text=True, encoding='utf-8')
        return completed.stdout.splitlines()
    finally:
        if temporary is not None:
            temporary.cleanup()


def run_native(vector, executable, working_directory):
    import frida

    rows = []
    errors = []
    finished = threading.Event()

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('stack') or message.get('description'))
            finished.set()
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif 'row' in payload:
            rows.append(payload['row'])
            finished.set()

    source = FRIDA_SOURCE.replace(
        '__VECTOR__', json.dumps(vector, separators=(',', ':')))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory),
                       stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if not finished.wait(120):
            raise RuntimeError('native differential worker timed out')
        if errors:
            raise RuntimeError(errors[0])
        return rows
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument(
        '--address', action='append', default=[],
        help='run only vectors for this exact native entry address')
    parser.add_argument(
        '--native-cache-dir', type=Path, default=DEFAULT_NATIVE_CACHE)
    parser.add_argument('--no-native-cache', action='store_true')
    parser.add_argument('--suite', default='sequence-runtime')
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors_path = args.vectors.resolve()
    vectors = load_vectors(vectors_path, args.address)
    if not vectors:
        raise ValueError('no vectors matched the requested address selector')
    actual_digest = sha256(executable)
    if actual_digest != reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    cxx_rows = run_cxx(
        probe, vectors_path, vectors if args.address else None)
    native_cache_key = native_snapshot_key(
        vectors, actual_digest, working_directory)
    native_cache_path = args.native_cache_dir.resolve() / (
        native_cache_key + '.json')
    native_rows = None
    if not args.no_native_cache:
        native_rows = load_native_snapshot(native_cache_path, native_cache_key)
    native_cache_hit = native_rows is not None
    if native_rows is None:
        native_rows = []
        for vector in vectors:
            try:
                native_rows.extend(
                    run_native(vector, executable, working_directory))
            except RuntimeError as error:
                raise RuntimeError(
                    vector['caseName'] + ': ' + str(error)) from error
        if not args.no_native_cache:
            store_native_snapshot(
                native_cache_path, native_cache_key, actual_digest, native_rows)
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print('mismatch at vector ' + str(index))
                print('C++:    ' + expected)
                print('native: ' + actual)
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=' + str(len(cxx_rows)) +
                  ' native=' + str(len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    address_selectors = sorted(
        normalize_address(value) for value in args.address)
    report = {
        'schemaVersion': 1,
        'suite': args.suite,
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': actual_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'addressSelectors': address_selectors,
        'nativeCacheHit': native_cache_hit,
        'nativeCacheKey': native_cache_key if not args.no_native_cache else None,
        'nativeRowsSha256': hashlib.sha256(
            ('\n'.join(native_rows) + '\n').encode('utf-8')).hexdigest(),
        'outputSha256': output_digest,
        'functions': address_selectors or [
            '0x004100A1', '0x00410273', '0x004105A8', '0x0041084E',
            '0x004109EF', '0x004112E9', '0x0041149D', '0x00411652',
            '0x004116EE', '0x00411748', '0x004117A1', '0x004118D4', '0x004119E7',
            '0x00411A54', '0x00411B50', '0x00411FA5', '0x00411FDC',
            '0x00411C36', '0x00411D63', '0x00411D8E', '0x004121ED',
            '0x004134C9', '0x00413567', '0x004135DE', '0x00413652',
            '0x00413BD1', '0x00413C0E', '0x00413EBD', '0x00414257',
            '0x00415771', '0x004157B4', '0x004158AF', '0x00416C97',
            '0x004172BB', '0x00417535', '0x004175E8', '0x004176A8',
            '0x004176BC',
            '0x004177B6',
            '0x00413A05', '0x00413A5A', '0x00413AB4', '0x00413B07',
            '0x00415CBF',
            '0x004142B2', '0x0041431E', '0x00414361', '0x0044C38B',
            '0x0044C8E6'
        ],
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' native/C++ snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
