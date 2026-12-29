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
DEFAULT_VECTORS = ROOT / "tests" / "vectors" / "small_forwarder_variants.tsv"
REFERENCE_MODULES = ROOT / "reference" / "manifests" / "reference-modules.json"
DEFAULT_NATIVE_CACHE = (
    ROOT / 'build-win32' / '.native-differential-cache' /
    'small-forwarder-variants'
)
NATIVE_CACHE_SCHEMA = 1
PROCEDURES = (
    0x0040E2F0, 0x00472E70, 0x00419167, 0x0041921F,
    0x0041927D, 0x0045B910, 0x0040BED8, 0x0045418F,
    0x00442AE4, 0x00472E50, 0x004730D0, 0x00418174,
    0x00418194, 0x004181DD, 0x00418238, 0x004180C1, 0x004182A4,
    0x00417A54, 0x00417C84, 0x00417ED2, 0x004190BB, 0x00419330,
    0x00419529, 0x00418A30, 0x00418B40,
    0x0041856A, 0x0041885A,
    0x00418545, 0x00419301, 0x004193A5, 0x00419102,
    0x004191AF, 0x0041923C, 0x0041929A,
)

FRIDA_SOURCE = r"""
const vectors = __VECTORS__;
const directOperations = new Set(vectors.map(vector => vector.operation >>> 0));
const testsSequenceTransition = directOperations.has(0x417ed2);
const testsFileOpenCreate = directOperations.has(0x4190bb);
const testsFileSizeQuery = directOperations.has(0x419330);
const testsNativeError = directOperations.has(0x419529);
const testsScenePersistence = directOperations.has(0x417a54) ||
    directOperations.has(0x417c84);
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let eventParts = [];
let readAttempt = 0;
let currentObjectBase = null;
let currentPackedInputBase = null;
let currentPointerArray = 0;
let currentField20 = 0;
let currentSequenceRead = 0;
let transitionAllocation = 0;
let scenePersistenceBase = null;
let scenePersistenceHash = 2166136261;
let scenePersistenceReads = 0;
let scenePersistenceWrites = 0;
let scanMarkerCalls = 0;
let scanStateCalls = 0;
let scanStateCounts = [0, 0, 0, 0];

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function scenePersistenceMix(hash, value) {
  for (let shift = 0; shift < 32; shift += 8) {
    hash = Math.imul(hash ^ ((value >>> shift) & 0xff), 16777619) >>> 0;
  }
  return hash;
}

function scenePersistenceOffset(addressValue) {
  if (scenePersistenceBase === null) return 0x4000;
  const offset = u32(addressValue) - u32(scenePersistenceBase);
  return offset >= 0 && offset < 0x4000 ? offset >>> 0 : 0x4000;
}

function bytesHex(value) {
  let result = "";
  for (let index = 0; ; index += 1) {
    const byte = value.add(index).readU8();
    if (byte === 0) return result;
    result += byte.toString(16).padStart(2, "0");
  }
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeThiscallReplacement(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, stackArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function appendMethod(method, object, suffix = ";") {
  const raw = u32(object);
  const base = currentObjectBase === null ? 0 : u32(currentObjectBase);
  const normalized = currentObjectBase !== null && raw >= base
      ? (current.receiver + (raw - base)) >>> 0 : raw;
  eventParts.push("method=" + method + ":object=" + hex32(normalized) + suffix);
}

function normalizePackedRegister(value, base) {
  const packed = u32(value);
  const source = u32(base);
  return (packed & 0xffffff00) === (source & 0xffffff00)
      ? ((u32(current.receiver) & 0xffffff00) | (packed & 0xff)) >>> 0
      : packed;
}

muteNativeAudioImports();

const endDialogEntry = new NativeCallback((window, result) => {
  eventParts.push("end-dialog:window=" + hex32(u32(window)) +
      ":result=" + hex32(u32(result)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "stdcall");
Interceptor.replace(address(0x4862d4).readPointer(), endDialogEntry);
keepAlive.push(endDialogEntry);

const method419102 = new NativeCallback((object, first, second) => {
  appendMethod("00419102", object, ":first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
if (!directOperations.has(0x419102)) {
  Interceptor.replace(address(0x419102), method419102);
}

const method4191af = new NativeCallback((object, first, second) => {
  appendMethod("004191af", object, ":first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
if (!directOperations.has(0x4191af)) {
  Interceptor.replace(address(0x4191af), method4191af);
}

const method41923c = new NativeCallback((object, first, second) => {
  appendMethod("0041923c", object, ":first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
if (!directOperations.has(0x41923c)) {
  Interceptor.replace(address(0x41923c), method41923c);
}

const method410077 = new NativeCallback((object, mode, argumentBuffer, byteCount) => {
  const bytes = u32(byteCount);
  const argument0 = bytes >= 4 ? argumentBuffer.readU32() : 0;
  const argument1 = bytes >= 8 ? argumentBuffer.add(4).readU32() : 0;
  const argument2 = bytes >= 12 ? argumentBuffer.add(8).readU32() : 0;
  eventParts.push("method=00410077:object=" + hex32(u32(object)) +
      ":mode=" + hex32(u32(mode)) +
      ":arguments=" + hex32(argument0) + "/" + hex32(argument1) + "/" +
      hex32(argument2) + ":bytes=" + hex32(bytes) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "pointer", "uint"], "thiscall");
Interceptor.replace(address(0x410077), method410077);

const method4100a1 = new NativeCallback(object => {
  const operation = current.operation >>> 0;
  if (operation === 0x4180c1 || operation === 0x4182a4) {
    eventParts.push("control=reload;");
    return current.argument0 & 0xff;
  }
  appendMethod("004100a1", object);
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4100a1), method4100a1);

const method4180c1 = new NativeCallback((object, argument) => {
  eventParts.push("call=004180c1:object=" + hex32(u32(object)) +
      ":argument=" + hex32(u32(argument)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "thiscall");
if (!directOperations.has(0x4180c1)) {
  Interceptor.replace(address(0x4180c1), method4180c1);
}

const controlRead41084e = new NativeCallback(
    (object, terminalScan, entryIndex) => {
  eventParts.push("control=read:terminal=" + hex32(u32(terminalScan)) +
      ":entry=" + hex32(u32(entryIndex)) + ";");
  const shift = (currentSequenceRead++ & 3) * 8;
  return (current.argument1 >>> shift) & 0xff;
}, "uint", ["pointer", "uint", "int"], "thiscall");
Interceptor.replace(address(0x41084e), controlRead41084e);

const controlState410950 = new NativeCallback(object => {
  eventParts.push("control=state;");
  return object.add(0x28).readU32();
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x410950), controlState410950);

const controlMarker418e50 = new NativeCallback(object => {
  scanMarkerCalls += 1;
  return object.add(0x28).readU16();
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x418e50), controlMarker418e50);

const controlRecordState418e70 = new NativeCallback(object => {
  scanStateCalls += 1;
  const value = object.add(0x30).readU16();
  if (value < 4) scanStateCounts[value] += 1;
  return value;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x418e70), controlRecordState418e70);

const controlRefresh417ed2 = new NativeCallback(() => {
  eventParts.push("control=refresh;");
  return 0;
}, "uint", [], "mscdecl");
if (!directOperations.has(0x417ed2)) {
  Interceptor.replace(address(0x417ed2), controlRefresh417ed2);
}

const controlIncrement418e30 = new NativeCallback(object => {
  eventParts.push("control=increment;");
  const byte = object.add(7).readU8();
  object.add(7).writeU8((byte + 1) & 0xff);
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x418e30), controlIncrement418e30);

const controlVirtual0 = new NativeCallback(() => {
  eventParts.push("control=virtual;");
}, "void", ["pointer"], "thiscall");
const controlBegin417966 = new NativeCallback(() => {
  eventParts.push("control=begin;");
}, "void", ["pointer"], "thiscall");
const controlCommit417980 = new NativeCallback(() => {
  eventParts.push("control=commit;");
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x417966), controlBegin417966);
Interceptor.replace(address(0x417980), controlCommit417980);

if (directOperations.has(0x41856a)) {
  const sequenceOrder = new NativeCallback(
      (records, activeCount, limit) => records,
      "pointer", ["pointer", "uint", "int"], "mscdecl");
  Interceptor.replace(address(0x45e6b3), sequenceOrder);
  keepAlive.push(sequenceOrder);
}

const method4192c5 = new NativeCallback(object => {
  const operation = current.operation >>> 0;
  if (operation === 0x417ed2) {
    eventParts.push("transition=close;");
  } else if (operation === 0x417a54 || operation === 0x417c84) {
    eventParts.push("scene-persist:close;");
    return 1;
  } else {
    appendMethod("004192c5", object);
  }
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4192c5), method4192c5);

const transitionOpen418f5c = new NativeCallback((object, path, mode) => {
  const operation = current.operation >>> 0;
  if (operation === 0x417a54 || operation === 0x417c84) {
    const success = ((current.receiver >>> 0) & 0x100) !== 0;
    object.writeU32(success ? 0x1234 : 0);
    eventParts.push("scene-persist:open:path=" + path.readUtf8String() +
        ":mode=" + hex32(u32(mode)) + ":result=" +
        hex32(success ? 1 : 0) + ";");
    return success ? 1 : 0;
  }
  const success = ((current.receiver >>> 0) & 0x100) === 0;
  object.writeU32(success ? 0x1234 : 0);
  eventParts.push("transition=open:path=" + path.readUtf8String() +
      ":mode=" + hex32(u32(mode)) + ";");
  return success ? 1 : 0;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");
if (testsSequenceTransition || testsScenePersistence) {
  Interceptor.replace(address(0x418f5c), transitionOpen418f5c);
}

const transitionFileSize4193a5 = new NativeCallback(object => {
  eventParts.push("transition=size:value=" +
      hex32(current.argument0 >>> 0) + ";");
  return current.argument0 >>> 0;
}, "uint", ["pointer"], "thiscall");
if (testsSequenceTransition && !directOperations.has(0x4193a5)) {
  Interceptor.replace(address(0x4193a5), transitionFileSize4193a5);
}

const transitionSwap480ff0 = new NativeCallback(value => {
  const returned = (value >>> 0) === 0
      ? current.argument2 >>> 0 : 0;
  eventParts.push("transition=swap:input=" + hex32(u32(value)) +
      ":return=" + hex32(returned) + ";");
  return returned;
}, "uint", ["uint"], "mscdecl");
if (testsSequenceTransition) {
  Interceptor.replace(address(0x480ff0), transitionSwap480ff0);
}

const transitionAllocate480fe0 = new NativeCallback(size => {
  const succeeds = ((current.receiver >>> 0) & 0x200) === 0;
  transitionAllocation = succeeds
      ? u32(Memory.alloc(Math.max(1, size >>> 0))) : 0;
  eventParts.push("transition=allocate:size=" + hex32(u32(size)) +
      ":result=" + (succeeds ? "ok" : "fail") + ";");
  return transitionAllocation;
}, "uint", ["uint"], "mscdecl");
if (testsSequenceTransition) {
  Interceptor.replace(address(0x480fe0), transitionAllocate480fe0);
}

const transitionRead419184 = new NativeCallback(
    (object, offset, buffer, size) => {
  const readResult = current.argument1 >>> 0;
  eventParts.push("transition=read:offset=" + hex32(u32(offset)) +
      ":size=" + hex32(u32(size)) + ":result=" +
      hex32(readResult) + ";");
  return readResult;
}, "uint", ["pointer", "uint", "pointer", "uint"], "thiscall");
if (testsSequenceTransition) {
  Interceptor.replace(address(0x419184), transitionRead419184);
}

const transitionLoad410273 = new NativeCallback((object, record) => {
  const succeeds = ((current.receiver >>> 0) & 0x400) === 0;
  eventParts.push("transition=load:result=" +
      hex32(succeeds ? 1 : 0) + ";");
  return succeeds ? 1 : 0;
}, "uint", ["pointer", "pointer"], "thiscall");
if (testsSequenceTransition) {
  Interceptor.replace(address(0x410273), transitionLoad410273);
}

const transitionRelease418f49 = new NativeCallback(object => {
  if (testsScenePersistence) {
    eventParts.push("scene-persist:release;");
    return 1;
  }
  eventParts.push("transition=release;");
  return 1;
}, "uint", ["pointer"], "thiscall");
if (testsSequenceTransition || testsScenePersistence) {
  Interceptor.replace(address(0x418f49), transitionRelease418f49);
}

const transitionError474bd7 = new NativeCallback((text, filename) => {
  const allocationError = text.readU8() === 0xc4;
  eventParts.push("transition=" +
      (allocationError
          ? "error=allocation"
          : "error=read:path=" + filename.readUtf8String()) + ";");
}, "void", ["pointer", "pointer"], "mscdecl");
if (testsSequenceTransition) {
  Interceptor.replace(address(0x474bd7), transitionError474bd7);
}

const scenePersistCreate4190bb = new NativeCallback((object, path) => {
  object.writeU32(0x5678);
  eventParts.push("scene-persist:create:path=" +
      path.readUtf8String() + ";");
  return 1;
}, "uint", ["pointer", "pointer"], "thiscall");

const scenePersistPath418ed4 = new NativeCallback(path => {
  const value = path.readUtf8String();
  eventParts.push("scene-persist:path=" + value + ";");
  const result = Memory.allocUtf8String("CUR/" + value);
  keepAlive.push(result);
  return result;
}, "pointer", ["pointer"], "mscdecl");

const scenePersistRead419167 = new NativeCallback((handle, destination, size) => {
  const value = size >>> 0;
  scenePersistenceHash = scenePersistenceMix(
      scenePersistenceHash, scenePersistenceOffset(destination));
  scenePersistenceHash = scenePersistenceMix(
      scenePersistenceHash, value);
  scenePersistenceReads += 1;
  return current.argument1 >>> 0;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");

const scenePersistWrite41927d = new NativeCallback((handle, source, size) => {
  const value = size >>> 0;
  scenePersistenceHash = scenePersistenceMix(
      scenePersistenceHash, scenePersistenceOffset(source));
  scenePersistenceHash = scenePersistenceMix(
      scenePersistenceHash, value);
  for (let index = 0; index < value; index += 1) {
    scenePersistenceHash = scenePersistenceMix(
        scenePersistenceHash, source.add(index).readU8());
  }
  scenePersistenceWrites += 1;
  return current.argument1 >>> 0;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");

const scenePersistImport410506 = new NativeCallback((object, fields) => {
  eventParts.push("scene-persist:import;");
  return current.argument2 >>> 0;
}, "uint", ["pointer", "pointer"], "thiscall");

const scenePersistExport410470 = new NativeCallback((object, fields) => {
  fields.writeByteArray(new Array(16).fill(0));
  eventParts.push("scene-persist:export;");
  return current.argument2 >>> 0;
}, "uint", ["pointer", "pointer"], "thiscall");

if (testsScenePersistence) {
  Interceptor.replace(address(0x4190bb), scenePersistCreate4190bb);
  Interceptor.replace(address(0x418ed4), scenePersistPath418ed4);
  Interceptor.replace(address(0x419167), scenePersistRead419167);
  Interceptor.replace(address(0x41927d), scenePersistWrite41927d);
  Interceptor.replace(address(0x410506), scenePersistImport410506);
  Interceptor.replace(address(0x410470), scenePersistExport410470);
}

const fileOpenCreateFile = new NativeCallback(
    (path, access, share, security, disposition, flags, template) => {
  eventParts.push("file-open-create:create:path=" + path.readUtf8String() +
      ":access=" + hex32(u32(access)) + ":share=" + hex32(u32(share)) +
      ":disposition=" + hex32(u32(disposition)) +
      ":flags=" + hex32(u32(flags)) + ";");
  return ptr(current.argument1 >>> 0);
}, "pointer", ["pointer", "uint", "uint", "pointer", "uint", "uint",
               "pointer"], "stdcall");
if (testsFileOpenCreate) {
  address(0x486118).writePointer(fileOpenCreateFile);
}

const fileSizeFindFirst = new NativeCallback((path, data) => {
  const scenario = current.receiver >>> 0;
  const kind = scenario & 0xff;
  const handle = kind === 1 ? 0xffffffff : kind === 2 ? 0 : current.argument1;
  const high = current.argument2 >>> 0;
  const low = current.calleeResult >>> 0;
  data.add(0x1c).writeU32(high);
  data.add(0x20).writeU32(low);
  eventParts.push("find-size:first:path=" + path.readUtf8String() +
      ":high=" + hex32(high) + ":low=" + hex32(low) +
      ":result=" + hex32(handle) + ";");
  return ptr(handle);
}, "pointer", ["pointer", "pointer"], "stdcall");

const fileSizeFindClose = new NativeCallback(handle => {
  eventParts.push("find-size:close:handle=" + hex32(u32(handle)) + ";");
  return 1;
}, "int", ["pointer"], "stdcall");

if (testsFileSizeQuery) {
  address(0x4860fc).writePointer(fileSizeFindFirst);
  address(0x486100).writePointer(fileSizeFindClose);
}

const nativeErrorFormat = new NativeCallback((destination, pattern, message) => {
  const patternText = pattern.readUtf8String();
  const messageText = message.readUtf8String();
  destination.writeUtf8String(messageText);
  eventParts.push("native-error:format:pattern=" + patternText +
      ":message=" + messageText + ":result=" + hex32(messageText.length) + ";");
  return messageText.length;
}, "int", ["pointer", "pointer", "pointer"], "mscdecl");

const nativeErrorMessageBox = new NativeCallback(
    (parent, text, caption, flags) => {
  eventParts.push("native-error:message:parent=" + hex32(u32(parent)) +
      ":caption=" + bytesHex(caption) + ":text=" + text.readUtf8String() +
      ":flags=" + hex32(u32(flags)) + ";");
  return 1;
}, "int", ["pointer", "pointer", "pointer", "uint"], "stdcall");

const nativeErrorAfter = new NativeCallback(() => {
  eventParts.push("native-error:after;");
}, "void", [], "mscdecl");

if (testsNativeError) {
  address(0x4862c0).writePointer(nativeErrorFormat);
  address(0x4862c4).writePointer(nativeErrorMessageBox);
  Interceptor.replace(address(0x474ba7), nativeErrorAfter);
}

const deleteFile = new NativeCallback(path => {
  eventParts.push("delete-file:path=" + path.readUtf8String() + ";");
  return current.calleeResult;
}, "uint", ["pointer"], "stdcall");
address(0x4860f8).writePointer(deleteFile);

const getFileSize = new NativeCallback(handle => {
  eventParts.push("get-file-size:handle=" + hex32(u32(handle)) + ";");
  return current.calleeResult;
}, "uint", ["uint"], "stdcall");
address(0x4860ec).writePointer(getFileSize);

const readFile = new NativeCallback((handle, buffer, bytes, bytesRead) => {
  const attempt = readAttempt++;
  eventParts.push("read-file:handle=" + hex32(u32(handle)) +
      ":bytes=" + hex32(u32(bytes)) + ":attempt=" + hex32(attempt) + ";");
  const success = attempt >= current.argument0;
  if (success) bytesRead.writeU32(current.argument2 >>> 0);
  return success ? 1 : 0;
}, "uint", ["uint", "pointer", "uint", "pointer"], "stdcall");
address(0x486114).writePointer(readFile);

const setFilePointer = new NativeCallback((handle, distance, high, method) => {
  eventParts.push("set-file-pointer:handle=" + hex32(u32(handle)) +
      ":distance=" + hex32(u32(distance)) +
      ":method=" + hex32(u32(method)) + ";");
  return current.calleeResult;
}, "uint", ["uint", "int", "pointer", "uint"], "stdcall");
address(0x486104).writePointer(setFilePointer);

const writeFile = new NativeCallback((handle, buffer, bytes, bytesWritten) => {
  bytesWritten.writeU32(current.argument1 >>> 0);
  eventParts.push("write-file:handle=" + hex32(u32(handle)) +
      ":bytes=" + hex32(u32(bytes)) + ":written=" +
      hex32(current.argument1 >>> 0) + ";");
  return current.calleeResult;
}, "uint", ["uint", "pointer", "uint", "pointer"], "stdcall");
address(0x48610c).writePointer(writeFile);

const call40bef7 = new NativeCallback((object, first, second, third) => {
  eventParts.push("call=0040bef7:object=" + hex32(u32(object)) +
      ":first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second) & 0xff) +
      ":third=" + hex32(u32(third) & 0xff) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const call40bef7Replacement = makeCdeclReplacement(call40bef7, 4);
Interceptor.replace(address(0x40bef7), call40bef7Replacement);

const method4541a9 = new NativeCallback((object, first, second) => {
  appendMethod("004541a9", object, ":first=" + hex32(u32(first)) +
      ":second=" + hex32(u32(second)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x4541a9), method4541a9);

const call435900 = new NativeCallback((object, second) => {
  const raw = u32(object);
  const base = currentObjectBase === null ? 0 : u32(currentObjectBase);
  const normalized = currentObjectBase !== null && raw >= base
      ? (current.receiver + (raw - base)) >>> 0 : raw;
  eventParts.push("call=00435900:object=" + hex32(normalized) +
      ":second=" + hex32(currentObjectBase === null
          ? u32(second) : normalizePackedRegister(second, currentObjectBase)) +
      ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint"], "mscdecl");
const call435900Replacement = makeCdeclReplacement(call435900, 2);
Interceptor.replace(address(0x435900), call435900Replacement);

const sequenceStorageFree = new NativeCallback(block => {
  if ((current.operation >>> 0) === 0x417ed2) {
    eventParts.push("transition=free;");
    return;
  }
  const value = u32(block);
  let label = hex32(value);
  if (value === currentPointerArray) label = "array";
  if (value === currentField20) label = "field20";
  eventParts.push("free-heap:value=" + label + ";");
}, "void", ["uint"], "mscdecl");
const sequenceStorageFreeReplacement =
    makeCdeclReplacement(sequenceStorageFree, 1);
Interceptor.replace(address(0x481020), sequenceStorageFreeReplacement);

const sequenceStorageTail = new NativeCallback(object => {
  const offset = u32(object) - u32(currentObjectBase);
  eventParts.push("tail-42b510:offset=" + hex32(offset) + ";");
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x42b510), sequenceStorageTail);

const method472e90 = new NativeCallback(object => {
  eventParts.push("method=00472e90;");
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x472e90), method472e90);

const method472f50 = new NativeCallback(object => {
  eventParts.push("method=00472f50;");
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x472f50), method472f50);

const method45bc05 = new NativeCallback(object => {
  appendMethod("0045bc05", object);
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x45bc05), method45bc05);

const method41c2b0 = new NativeCallback(object => {
  appendMethod("0041c2b0", object);
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x41c2b0), method41c2b0);

const method44268c = new NativeCallback((object, first, second) => {
  appendMethod("0044268c", object,
      ":first=" + hex32(normalizePackedRegister(first, currentPackedInputBase)) +
      ":second=" + hex32(normalizePackedRegister(second, object)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");
const method44268cReplacement = makeThiscallReplacement(method44268c, 2);
Interceptor.replace(address(0x44268c), method44268cReplacement);

const call47631d = new NativeCallback((first, second) => {
  const normalizedSecond = normalizePackedRegister(second, currentObjectBase);
  eventParts.push("call=0047631d:first=" + hex32(u32(first)) +
      ":second=" + hex32(normalizedSecond) + ";");
  return current.calleeResult;
}, "uint", ["uint", "uint"], "mscdecl");
const call47631dReplacement = makeCdeclReplacement(call47631d, 2);
Interceptor.replace(address(0x47631d), call47631dReplacement);

const method43fcc9 = new NativeCallback(object => {
  appendMethod("0043fcc9", object);
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x43fcc9), method43fcc9);

const method43327a = new NativeCallback(object => {
  appendMethod("0043327a", object);
  return current.calleeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x43327a), method43327a);

const refresh40bc37 = new NativeCallback(() => {
  eventParts.push("call=0040bc37;");
  return current.calleeResult;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x40bc37), refresh40bc37);

const wait40bba8 = new NativeCallback(() => {
  eventParts.push("call=0040bba8;");
  return current.calleeResult;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x40bba8), wait40bba8);

const method45965d = new NativeCallback((object, argument, mode) => {
  appendMethod("0045965d", object, ":argument=" + hex32(u32(argument)) +
      ":mode=" + hex32(u32(mode)) + ";");
  return current.calleeResult;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");
const method45965dReplacement = makeThiscallReplacement(method45965d, 2);
Interceptor.replace(address(0x45965d), method45965dReplacement);
keepAlive.push(method419102, method4191af, method41923c, method410077,
    method4100a1, method4180c1, controlRead41084e, controlState410950,
    controlMarker418e50, controlRecordState418e70, controlRefresh417ed2,
    controlIncrement418e30, controlVirtual0, controlBegin417966,
    controlCommit417980, method4192c5, deleteFile, getFileSize, readFile,
    setFilePointer, writeFile,
    transitionOpen418f5c, transitionFileSize4193a5, transitionSwap480ff0,
    transitionAllocate480fe0, transitionRead419184, transitionLoad410273,
    transitionRelease418f49, transitionError474bd7, fileOpenCreateFile,
    fileSizeFindFirst, fileSizeFindClose,
    nativeErrorFormat, nativeErrorMessageBox, nativeErrorAfter,
    scenePersistCreate4190bb, scenePersistPath418ed4,
    scenePersistRead419167, scenePersistWrite41927d,
    scenePersistImport410506, scenePersistExport410470,
    call40bef7, call40bef7Replacement, method4541a9, call435900,
    call435900Replacement, sequenceStorageFree,
    sequenceStorageFreeReplacement, sequenceStorageTail,
    method472e90, method472f50, method45bc05, method41c2b0,
    method44268c, method44268cReplacement, call47631d,
    call47631dReplacement, method43fcc9,
    method43327a, refresh40bc37, wait40bba8, method45965d,
    method45965dReplacement);
Interceptor.flush();

const endDialogFunctions = new Set([0x40e2f0, 0x472e70]);
const vtableFunctions = new Set([0x472e50, 0x4730d0]);
const fileHandleFunctions = new Set([
  0x4193a5, 0x419102, 0x4191af, 0x41923c, 0x41929a,
]);
const methodFunctions = new Set([
  0x40e2f0, 0x472e70, 0x419167, 0x41921f, 0x41927d,
  0x45b910, 0x45418f, 0x442ae4, 0x472e50, 0x4730d0,
  0x45b6d0, 0x449eca, 0x442abb, 0x433310,
  0x418174, 0x418194, 0x4181dd, 0x418238, 0x418545, 0x4190bb,
  0x417a54, 0x417c84,
  0x418a30, 0x418b40, 0x41856a, 0x41885a, 0x4180c1, 0x4182a4,
  0x419301, 0x4193a5, 0x419102,
  0x4191af, 0x41923c, 0x41929a,
]);
const functions = {};
for (const operation of [
  0x40e2f0, 0x472e70, 0x419167, 0x41921f, 0x41927d, 0x45b910,
  0x40bed8, 0x45418f, 0x442ae4, 0x472e50, 0x4730d0,
  0x45e69a, 0x45b6d0, 0x449eca, 0x442abb, 0x433310, 0x433512,
  0x418174, 0x418194, 0x4181dd, 0x418238, 0x418545, 0x417ed2,
  0x4190bb, 0x419330, 0x419529, 0x417a54, 0x417c84,
  0x418a30, 0x418b40, 0x41856a, 0x41885a, 0x4180c1, 0x4182a4,
  0x419301, 0x4193a5, 0x419102,
  0x4191af, 0x41923c, 0x41929a,
]) {
  let types = methodFunctions.has(operation)
      ? ["pointer"] : ["uint", "uint", "uint"];
  let convention = methodFunctions.has(operation) ? "thiscall" : "mscdecl";
  let returns = "uint";
  if ([0x419167, 0x41921f, 0x41927d].includes(operation)) {
    types = ["pointer", "uint", "uint"];
  } else if (operation === 0x45b910) {
    types = ["pointer", "uint", "uint", "uint"];
  } else if (operation === 0x417ed2) {
    types = [];
  } else if (operation === 0x4190bb) {
    types = ["pointer", "pointer"];
  } else if (operation === 0x417a54 || operation === 0x417c84) {
    types = ["pointer", "pointer"];
  } else if (operation === 0x419330 || operation === 0x419529) {
    types = ["pointer"];
  } else if (operation === 0x418545) {
    types = ["pointer", "uint"];
  } else if (operation === 0x418194) {
    types = ["pointer"];
  } else if (operation === 0x4181dd) {
    types = ["pointer", "uint"];
  } else if (operation === 0x418238) {
    types = ["pointer", "uint", "uint"];
  } else if (operation === 0x419301) {
    types = ["pointer", "pointer"];
  } else if (operation === 0x419102 || operation === 0x41923c) {
    types = ["pointer", "pointer", "uint"];
  } else if (operation === 0x4191af) {
    types = ["pointer", "int", "uint"];
  } else if (operation === 0x41929a) {
    types = ["pointer", "int", "pointer", "uint"];
  } else if (operation === 0x45e69a || operation === 0x433512) {
    types = [];
  } else if (operation === 0x45b6d0) {
    types = ["pointer", "pointer"];
  }
  if (vtableFunctions.has(operation)) returns = "pointer";
  if (operation === 0x418a30) returns = "pointer";
  if (operation === 0x4191af) returns = "void";
  functions[operation] = new NativeFunction(
      address(operation), returns, types, convention);
}
keepAlive.push(...Object.values(functions));

function snapshot(vector) {
  current = vector;
  eventParts = [];
  readAttempt = 0;
  address(0x4b6a68).writeU32(vector.memoryValue >>> 0);
  const hasStatusState = [0x418194, 0x4181dd, 0x418238].includes(
      vector.operation);
  if (hasStatusState) {
    address(0x4b0770).writeU16(vector.memoryValue & 0xffff);
  }
  let result = 0;
  let extra = "";
  let receiver = ptr(vector.receiver >>> 0);
  currentObjectBase = null;
  currentPackedInputBase = null;
  currentPointerArray = 0;
  currentField20 = 0;
  currentSequenceRead = 0;
  transitionAllocation = 0;
  scenePersistenceBase = null;
  scenePersistenceHash = 2166136261;
  scenePersistenceReads = 0;
  scenePersistenceWrites = 0;
  scanMarkerCalls = 0;
  scanStateCalls = 0;
  scanStateCounts = [0, 0, 0, 0];
  if (endDialogFunctions.has(vector.operation)) {
    receiver = Memory.alloc(8);
    receiver.writeU32(0);
    receiver.add(4).writeU32(vector.argument0 >>> 0);
  } else if (vtableFunctions.has(vector.operation)) {
    receiver = Memory.alloc(4);
    receiver.writeU32(vector.memoryValue >>> 0);
  } else if (fileHandleFunctions.has(vector.operation)) {
    receiver = Memory.alloc(4);
    receiver.writeU32(vector.memoryValue >>> 0);
  }

  if (vector.operation === 0x40e2f0 || vector.operation === 0x472e70) {
    result = functions[vector.operation](receiver) >>> 0;
  } else if ([0x419167, 0x41921f, 0x41927d].includes(vector.operation)) {
    result = functions[vector.operation](
        receiver, vector.argument0 >>> 0, vector.argument1 >>> 0) >>> 0;
  } else if (vector.operation === 0x45b910) {
    result = functions[vector.operation](
        receiver, vector.argument0 >>> 0, vector.argument1 >>> 0,
        vector.argument2 >>> 0) >>> 0;
  } else if (vector.operation === 0x418174) {
    result = functions[vector.operation](receiver) >>> 0;
  } else if (vector.operation === 0x418194) {
    result = functions[vector.operation](receiver) >>> 0;
  } else if (vector.operation === 0x4181dd) {
    result = functions[vector.operation](
        receiver, vector.argument0 >>> 0) >>> 0;
  } else if (vector.operation === 0x418238) {
    result = functions[vector.operation](
        receiver, vector.argument0 >>> 0,
        vector.argument1 >>> 0) >>> 0;
  } else if (vector.operation === 0x418a30) {
    const object = Memory.alloc(0x3d04);
    object.writeByteArray(new Array(0x3d04).fill(vector.memoryValue & 0xff));
    const returned = functions[vector.operation](object);
    result = returned.equals(object) ? 1 : 0;
    const offsets = [0x04, 0x08, 0x0c, 0x10, 0x14,
                     0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c];
    extra = " vtable=" + hex32(object.readU32()) + " fields=" +
        offsets.map(offset => hex32(object.add(offset).readU32())).join("/");
  } else if (vector.operation === 0x4180c1) {
    const object = Memory.alloc(0x30);
    object.writeByteArray(new Array(0x30).fill(0));
    object.add(0x28).writeU32((vector.argument0 >>> 8) & 0xff);
    const table = Memory.alloc(4);
    table.writePointer(controlVirtual0);
    object.writePointer(table);
    address(0x4b0770).writeU16(0);
    address(0x4b0770).add(7).writeU8((vector.argument0 >>> 16) & 0xff);
    result = functions[vector.operation](object) >>> 0;
    extra = " state=" + hex32(address(0x4b0770).readU16());
    address(0x4b0770).writeU16(0);
  } else if (vector.operation === 0x4182a4) {
    const statusBase = address(0x49cf68);
    statusBase.writeByteArray(new Array(0x2000).fill(0));
    const scenario = vector.receiver & 0xff;
    const marker = (vector.receiver & 0x100) !== 0 ? 0x7fff : 0x8000;
    if (scenario === 1) {
      for (const entry of [vector.argument2, vector.calleeResult,
                           vector.memoryValue]) {
        const indexValue = entry & 0xffff;
        if (indexValue === 0xffff || indexValue >= 0x80) continue;
        const record = statusBase.add(indexValue * 0x40);
        record.add(0x28).writeU16(marker);
        record.add(0x30).writeU16(entry >>> 16);
      }
    } else if (scenario === 2) {
      for (let index = 0; index < 0x80; index += 1) {
        const record = statusBase.add(index * 0x40);
        record.add(0x28).writeU16(marker);
        record.add(0x30).writeU16(vector.receiver >>> 16);
      }
    }
    const object = Memory.alloc(0x30);
    object.writeByteArray(new Array(0x30).fill(0));
    object.add(0x28).writeU32((vector.argument0 >>> 8) & 0xff);
    const table = Memory.alloc(4);
    table.writePointer(controlVirtual0);
    object.writePointer(table);
    address(0x4b0770).writeU16(0);
    address(0x4b0770).add(7).writeU8((vector.argument0 >>> 16) & 0xff);
    result = functions[vector.operation](object) >>> 0;
    extra = " state=" + hex32(address(0x4b0770).readU16()) +
        " scan=" + hex32(scanMarkerCalls) + "/" + hex32(scanStateCalls) +
        "/" + hex32(scanStateCounts[0]) + "/" + hex32(scanStateCounts[1]) +
        "/" + hex32(scanStateCounts[2]) + "/" + hex32(scanStateCounts[3]);
    address(0x4b0770).writeU16(0);
  } else if (vector.operation === 0x418b40) {
    const object = Memory.alloc(0x30);
    const pointers = Memory.alloc(8);
    pointers.writeU32(vector.argument1 >>> 0);
    pointers.add(4).writeU32(vector.argument2 >>> 0);
    object.writeU32(vector.argument0 >>> 0);
    object.add(0x18).writeU32(vector.argument0 >>> 0);
    object.add(0x1c).writeU32(u32(pointers));
    object.add(0x20).writeU32(vector.memoryValue >>> 0);
    currentObjectBase = object;
    currentPointerArray = u32(pointers);
    currentField20 = vector.memoryValue >>> 0;
    functions[vector.operation](object);
    result = 0;
    extra = " vtable=" + hex32(object.readU32());
  } else if (vector.operation === 0x41856a) {
    const excluded = address(0x4b0a04);
    const preferred = address(0x4b09f0);
    const selected = address(0x4b5ee0);
    const records = address(0x4a1b68);
    const candidates = address(0x48b350);
    const packedExcluded = [vector.receiver,
                            vector.argument1 & 0xff];
    excluded.writeU32(packedExcluded[0] & 0xff);
    excluded.add(4).writeU32((packedExcluded[0] >>> 8) & 0xff);
    excluded.add(8).writeU32((packedExcluded[0] >>> 16) & 0xff);
    excluded.add(12).writeU32((packedExcluded[0] >>> 24) & 0xff);
    excluded.add(16).writeU32(packedExcluded[1]);
    preferred.writeU32(vector.argument2 & 0xff);
    preferred.add(4).writeU32((vector.argument2 >>> 8) & 0xff);
    preferred.add(8).writeU32((vector.argument2 >>> 16) & 0xff);
    preferred.add(12).writeU32((vector.argument2 >>> 24) & 0xff);
    preferred.add(16).writeU32(vector.calleeResult & 0xff);
    selected.writeByteArray(new Array(0x202 * 4).fill(0));
    address(0x4b09ec).writeU8(vector.argument0 & 0xff);
    records.writeByteArray(new Array(0x9000).fill(0));
    const period = (vector.argument0 >>> 8) & 0xff;
    const span = (vector.argument0 >>> 16) & 0xff;
    const modifier = (vector.argument0 >>> 24) & 0xff;
    const multiplier = vector.memoryValue & 0xffff;
    const bias = (vector.memoryValue >>> 16) & 0xffff;
    for (let index = 0; index < 0x200; index += 1) {
      const record = records.add(index * 0x48);
      const eligible = period !== 0 && index < period &&
          (((index + modifier) & 0xff) % period) < span;
      record.add(0x2a).writeU8(eligible ? 0 : 1);
      record.writeU16((index * multiplier + bias) & 0xffff);
    }
    for (let index = 0; index < 0x100; index += 1) {
      candidates.add(index * 4).writeU32(0xffff);
    }
    result = functions[vector.operation](ptr(0)) >>> 0;
    const candidateValues = [];
    for (let index = 0; index < 16; index += 1) {
      const value = candidates.add(index * 4).readU32();
      if (value === 0xffff) break;
      candidateValues.push(hex32(value));
    }
    const recordValues = [];
    for (let index = 0; index < 16; index += 1) {
      const record = selected.add(index * 4).readPointer();
      if (record.isNull()) break;
      recordValues.push(hex32(record.readU16() & 0xfff));
    }
    extra = " capacity=" + hex32(address(0x4b09ec).readU8()) +
        " candidates=" + candidateValues.join("/") +
        " records=" + recordValues.join("/");
  } else if (vector.operation === 0x41885a) {
    const candidates = address(0x48b350);
    const records = address(0x4a1b68);
    for (let index = 0; index < 0x100; index += 1) {
      candidates.add(index * 4).writeU32(0xffff);
    }
    records.writeByteArray(new Array(0x9000).fill(0));
    const packed = [vector.receiver, vector.argument1,
                    vector.argument2, vector.memoryValue];
    const count = vector.argument0 & 0xff;
    for (let index = 0; index < count; index += 1) {
      const id = (packed[Math.floor(index / 4)] >>>
                  ((index % 4) * 8)) & 0xff;
      candidates.add(index * 4).writeU32(id);
      records.add(id * 0x48 + 0x2c).writeU8(
          (vector.calleeResult + index * 0x31) & 0xff);
    }
    result = functions[vector.operation](receiver) >>> 0;
  } else if (vector.operation === 0x418545) {
    functions[vector.operation](receiver, vector.argument0 >>> 0);
    result = 0;
  } else if (vector.operation === 0x417ed2) {
    address(0x4b0770).writeU16(0);
    address(0x4b0770).add(7).writeU8(vector.receiver & 0xff);
    address(0x48b390).writeByteArray([
      0x52, 0x5f, 0x78, 0x78, 0x2e, 0x45, 0x45, 0x58, 0,
      0, 0, 0, 0, 0, 0, 0,
    ]);
    address(0x48b3a0).writeByteArray([
      0x53, 0x5f, 0x78, 0x78, 0x2e, 0x45, 0x45, 0x58, 0,
      0, 0, 0, 0, 0, 0, 0,
    ]);
    result = functions[vector.operation]() >>> 0;
    extra = " names=" + address(0x48b390).readUtf8String() + "/" +
        address(0x48b3a0).readUtf8String();
  } else if (vector.operation === 0x417a54 ||
             vector.operation === 0x417c84) {
    const object = Memory.alloc(0x4000);
    object.writeByteArray(
        new Array(0x4000).fill(vector.memoryValue & 0xff));
    scenePersistenceBase = object;
    const path = Memory.allocUtf8String(
        "SCENE-" + hex32(vector.argument0 >>> 0) + ".DAT");
    result = functions[vector.operation](object, path) >>> 0;
    extra = " reads=" + hex32(scenePersistenceReads) +
        " writes=" + hex32(scenePersistenceWrites) +
        " hash=" + hex32(scenePersistenceHash);
    scenePersistenceBase = null;
  } else if (vector.operation === 0x419330) {
    const path = Memory.allocUtf8String(
        "SIZE-" + hex32(vector.argument0 >>> 0) + ".BIN");
    result = functions[vector.operation](path) >>> 0;
  } else if (vector.operation === 0x419529) {
    const message = Memory.allocUtf8String(
        "ERROR-" + hex32(vector.argument0 >>> 0) + ".MSG");
    functions[vector.operation](message);
    result = 0;
  } else if (vector.operation === 0x4190bb) {
    const object = Memory.alloc(4);
    object.writeU32(vector.receiver >>> 0);
    const path = Memory.allocUtf8String(
        "PERSIST-" + hex32(vector.argument0 >>> 0) + ".SAV");
    result = functions[vector.operation](object, path) >>> 0;
    extra = " final=" + hex32(object.readU32());
  } else if (vector.operation === 0x419301) {
    const path = Memory.allocUtf8String(
        "delete-" + hex32(vector.argument0 >>> 0) + ".tmp");
    result = functions[vector.operation](receiver, path) >>> 0;
  } else if (vector.operation === 0x4193a5) {
    result = functions[vector.operation](receiver) >>> 0;
  } else if (vector.operation === 0x419102) {
    const buffer = Memory.alloc(Math.max(1, vector.argument1 >>> 0));
    result = functions[vector.operation](
        receiver, buffer, vector.argument1 >>> 0) >>> 0;
  } else if (vector.operation === 0x4191af) {
    functions[vector.operation](
        receiver, vector.argument0, vector.argument1 >>> 0);
    result = 0;
  } else if (vector.operation === 0x41923c) {
    const buffer = Memory.alloc(Math.max(1, vector.argument0 >>> 0));
    result = functions[vector.operation](
        receiver, buffer, vector.argument0 >>> 0) >>> 0;
  } else if (vector.operation === 0x41929a) {
    const buffer = Memory.alloc(Math.max(1, vector.argument1 >>> 0));
    result = functions[vector.operation](
        receiver, vector.argument0, buffer,
        vector.argument1 >>> 0) >>> 0;
  } else if (vector.operation === 0x45e69a) {
    result = functions[vector.operation]() >>> 0;
  } else if (vector.operation === 0x45b6d0) {
    const input = Memory.alloc(2);
    input.writeU8(vector.argument0 & 0xff);
    input.add(1).writeU8(vector.argument1 & 0xff);
    currentPackedInputBase = input;
    result = functions[vector.operation](receiver, input) >>> 0;
  } else if (vector.operation === 0x449eca) {
    const object = Memory.alloc(8);
    object.writeByteArray(new Array(8).fill(vector.memoryValue & 0xff));
    object.add(2).writeU8(vector.argument0 & 0xff);
    object.add(3).writeU8(vector.argument1 & 0xff);
    currentObjectBase = object;
    result = functions[vector.operation](object) >>> 0;
  } else if (vector.operation === 0x442abb) {
    const object = Memory.alloc(16);
    object.writeByteArray(new Array(16).fill(vector.memoryValue & 0xff));
    object.add(4).writeU8(vector.argument0 & 0xff);
    object.add(6).writeU8(vector.argument1 & 0xff);
    object.add(7).writeU8(vector.argument2 & 0xff);
    currentObjectBase = object;
    result = functions[vector.operation](object) >>> 0;
  } else if (vector.operation === 0x433310) {
    const object = Memory.alloc(16);
    object.writeByteArray(new Array(16).fill(vector.memoryValue & 0xff));
    currentObjectBase = object;
    address(0x4abf9c).writeU32(vector.calleeResult >>> 0);
    result = functions[vector.operation](object) >>> 0;
    extra = " state=" + hex32(address(0x4abf9c).readU32());
    address(0x4abf9c).writeU32(0);
  } else if (vector.operation === 0x433512) {
    result = functions[vector.operation]() >>> 0;
  } else if (vector.operation === 0x40bed8) {
    result = functions[vector.operation](
        vector.argument0 >>> 0, vector.argument1 >>> 0,
        vector.argument2 >>> 0) >>> 0;
  } else if (vector.operation === 0x45418f || vector.operation === 0x442ae4) {
    result = functions[vector.operation](receiver) >>> 0;
  } else if (vector.operation === 0x472e50 || vector.operation === 0x4730d0) {
    const returned = functions[vector.operation](receiver);
    result = returned.equals(receiver) ? 1 : 0;
    const store = vector.operation === 0x472e50 ? "004871f0" : "00487400";
    extra = " store=" + store + " memory=" + hex32(receiver.readU32());
  }

  if (hasStatusState) {
    extra += " state=" + hex32(address(0x4b0770).readU16());
    address(0x4b0770).writeU16(0);
  }

  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + eventParts.join("");
}

send({rows: vectors.map(snapshot), done: true});
"""


def sha256(path):
  digest = hashlib.sha256()
  with Path(path).open("rb") as stream:
    for block in iter(lambda: stream.read(1024 * 1024), b""):
      digest.update(block)
  return digest.hexdigest()


def reference_digest():
  data = json.loads(REFERENCE_MODULES.read_text(encoding="utf-8"))
  for module in data["modules"]:
    if module["file"] == "Ekd5.exe":
      return module["sha256"]
  raise ValueError("Ekd5.exe is absent from the reference manifest")


def load_vectors(path):
  vectors = []
  with Path(path).open(newline="", encoding="utf-8") as stream:
    for row in csv.DictReader(stream, delimiter="\t"):
      vectors.append({
          "name": row["case"],
          "operation": int(row["operation"], 16),
          "receiver": int(row["receiver"], 16),
          "argument0": int(row["argument0"], 16),
          "argument1": int(row["argument1"], 16),
          "argument2": int(row["argument2"], 16),
          "calleeResult": int(row["callee_result"], 16),
          "memoryValue": int(row["memory_value"], 16),
      })
  return vectors


def normalize_address(value):
  number = value if isinstance(value, int) else int(value, 0)
  return f'0x{number:08x}'


def select_vectors(vectors, addresses):
  selected = {normalize_address(value) for value in addresses or []}
  if not selected:
    return vectors
  return [
      vector for vector in vectors
      if normalize_address(vector['operation']) in selected
  ]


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


def run_native(vectors, executable, working_directory):
  try:
    import frida
  except ImportError as error:
    raise RuntimeError("Frida is required for native differential tests") from error
  finished = threading.Event()
  payloads = []
  errors = []

  def on_message(message, _data):
    if message.get("type") == "error":
      errors.append(message.get("stack") or
                    message.get("description", "native worker failed"))
      finished.set()
    elif message.get("type") == "send":
      payload = message.get("payload", {})
      if payload.get("done"):
        payloads.append(payload)
      else:
        errors.append(str(payload))
      finished.set()

  source = FRIDA_SOURCE.replace(
      "__VECTORS__", json.dumps(vectors, separators=(",", ":")))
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
      raise RuntimeError("small forwarder worker produced no snapshot")
    if errors:
      raise RuntimeError(errors[0])
    return payloads[0]["rows"]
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
  parser.add_argument("--suite", default="small-forwarder-variants")
  parser.add_argument("--output", type=Path)
  parser.add_argument(
      '--native-cache-dir', type=Path, default=DEFAULT_NATIVE_CACHE)
  parser.add_argument('--no-native-cache', action='store_true')
  parser.add_argument(
      '--address', action='append', default=[],
      help='run only vectors for this exact native entry address')
  args = parser.parse_args()

  executable = args.exe.resolve()
  working_directory = (args.working_directory or executable.parent).resolve()
  probe = args.cxx_probe.resolve()
  all_vectors = load_vectors(args.vectors.resolve())
  vectors = select_vectors(all_vectors, args.address)
  if not vectors:
    raise ValueError('no vectors matched the requested address selector')
  digest = sha256(executable)
  if digest != reference_digest():
    raise ValueError("Ekd5.exe digest does not match the reference manifest")

  native_cache_key = native_snapshot_key(
      vectors, digest, working_directory)
  native_cache_path = args.native_cache_dir.resolve() / (
      native_cache_key + '.json')
  native_rows = None
  if not args.no_native_cache:
    native_rows = load_native_snapshot(native_cache_path, native_cache_key)
  native_cache_hit = native_rows is not None
  if native_rows is None:
    native_rows = run_native(vectors, executable, working_directory)
    if not args.no_native_cache:
      store_native_snapshot(
          native_cache_path, native_cache_key, digest, native_rows)
  completed = subprocess.run(
      [str(probe), str(args.vectors.resolve())], check=True,
      capture_output=True, text=True, encoding="utf-8")
  cxx_rows = completed.stdout.splitlines()
  if len(cxx_rows) != len(all_vectors):
    raise RuntimeError(
        f'C++ row count mismatch: probe={len(cxx_rows)} '
        f'vectors={len(all_vectors)}')
  if args.address:
    selected = {normalize_address(value) for value in args.address}
    cxx_rows = [
        row for vector, row in zip(all_vectors, cxx_rows)
        if normalize_address(vector['operation']) in selected
    ]
  if cxx_rows != native_rows:
    for index, (actual, expected) in enumerate(zip(cxx_rows, native_rows)):
      if actual != expected:
        print("mismatch at row " + str(index))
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
      'nativeCacheHit': native_cache_hit,
      'nativeCacheKey': (
          native_cache_key if not args.no_native_cache else None),
      'addressSelectors': [
          normalize_address(value) for value in args.address],
      "schemaVersion": 1,
      "suite": args.suite,
      "nativeImage": "Ekd5.exe",
      "nativeImageSha256": digest,
      "cxxProbeSha256": sha256(probe),
      "vectorCount": len(vectors),
      "outputSha256": output_digest,
      "functions": [
          f"0x{operation:08X}" for operation in
          sorted({vector["operation"] for vector in vectors})
      ],
  }
  if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n",
                           encoding="utf-8")
  print("PASS: " + str(len(vectors)) +
        " small forwarder variant snapshots match")
  print("output sha256: " + output_digest)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
