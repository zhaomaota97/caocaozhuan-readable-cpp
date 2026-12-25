'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const memorySize = 0x10000;
const registrationOffset = 0x280;
let current = null;
let trace = '';
let block = null;
let functionAddress = null;
let registrationAddress = null;
let stateCount = null;
let statePages = null;
let stateLock = null;

function findImport(dllName, procedureName) {
  const nt = base.add(base.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = base.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    if (base.add(nameRva).readUtf8String().toLowerCase() !==
        dllName.toLowerCase()) continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = base.add(lookupRva || firstThunkRva);
    const iat = base.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = base.add((thunk & 0x7fffffff) + 2).readUtf8String();
      if (name === procedureName) return iat.add(index * 4);
    }
  }
  throw new Error('missing import ' + dllName + '!' + procedureName);
}

function replaceImport(dllName, procedureName, replacement) {
  const slot = findImport(dllName, procedureName);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(replacement);
}

function storeU16(pointer, value) {
  pointer.writeU16(value & 0xffff);
}

function storeU32(pointer, value) {
  pointer.writeU32(value >>> 0);
}

function buildImage() {
  storeU16(block, 0x5a4d);
  storeU32(block.add(0x3c), 0x80);
  storeU32(block.add(0x80), 0x4550);
  storeU16(block.add(0x86), 1);
  storeU16(block.add(0x94), 0xe0);
  storeU16(block.add(0x98), 0x10b);
  const section = 0x178;
  storeU32(block.add(section + 8), 0x1000);
  storeU32(block.add(section + 0xc), 0x300);
  block.add(section + 0x27).writeU8(0x80);
}

function applyImageMode(mode) {
  if (mode === 'bad-mz') block.writeU8(0);
  if (mode === 'bad-pe') storeU32(block.add(0x80), 0);
  if (mode === 'bad-32') storeU16(block.add(0x98), 0);
  if (mode === 'bad-sections') storeU16(block.add(0x94), 0xffff);
  if (mode === 'bad-size') storeU32(block.add(0x180), 0);
  if (mode === 'bad-code') block.add(0x19f).writeU8(0);
}

const validationVirtualQuery = new NativeCallback(
    (address, information, length) => {
  trace += 'query;';
  if (current.queryResult === 0) return 0;
  information.writeByteArray(new Array(Number(length)).fill(0));
  information.add(4).writePointer(block);
  information.add(0x14).writeU32(current.protect >>> 0);
  information.add(0x18).writeU32(current.type >>> 0);
  return length >>> 0;
}, 'uint', ['pointer', 'pointer', 'uint'], 'stdcall');

const validationInterlockedExchange = new NativeCallback((target, value) => {
  trace += 'exchange;';
  const previous = target.readS32();
  target.writeS32(value);
  return previous;
}, 'int', ['pointer', 'int'], 'stdcall');

keepAlive.push(validationVirtualQuery, validationInterlockedExchange);
replaceImport('KERNEL32.dll', 'VirtualQuery', validationVirtualQuery);
replaceImport('KERNEL32.dll', 'InterlockedExchange',
              validationInterlockedExchange);
Interceptor.flush();

const rawMemory = Memory.alloc(memorySize + 0x10000);
const alignment = (0x10000 - (rawMemory.toUInt32() & 0xffff)) & 0xffff;
block = rawMemory.add(alignment);
keepAlive.push(rawMemory);
stateCount = base.add(0xa410);
statePages = base.add(0xa418);
stateLock = base.add(0xa458);
const threadRecord = Memory.alloc(0x100);
keepAlive.push(threadRecord);
const threadLoad = base.add(0x4441);
const originalThreadLoad = threadLoad.readByteArray(6);
const replacementThreadLoad = new Uint8Array(6);
replacementThreadLoad[0] = 0xb8;
new DataView(replacementThreadLoad.buffer).setUint32(
    1, threadRecord.toUInt32(), true);
replacementThreadLoad[5] = 0x90;
Memory.protect(threadLoad, 6, 'rwx');
threadLoad.writeByteArray(replacementThreadLoad);

try {
  const validate = new NativeFunction(
      base.add(0x442e), 'int32', ['pointer'], 'mscdecl');
  keepAlive.push(validate);
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    for (let index = 0; index < memorySize; index += 1) {
      block.add(index).writeU8(0);
    }
    buildImage();
    applyImageMode(vector.imageMode);
    registrationAddress = block.add(registrationOffset);
    functionAddress = block.add(vector.functionOffset);
    registrationAddress.add(8).writePointer(functionAddress);
    registrationAddress.add(0xc).writeU32(vector.count >>> 0);
    if (vector.scopes.length !== 0) {
      const entries = vector.scopes.split(',');
      entries.forEach((entry, index) => {
        const fields = entry.split(':');
        functionAddress.add(index * 12).writeU32(
            parseInt(fields[0], 16) >>> 0);
        functionAddress.add(index * 12 + 4).writeU32(
            parseInt(fields[1], 16) >>> 0);
      });
    }
    let baseEntry = ptr(0);
    if (vector.baseEntryMode === 'valid') {
      baseEntry = registrationAddress.sub(8);
    } else if (vector.baseEntryMode === 'below') {
      baseEntry = block.sub(8);
    } else if (vector.baseEntryMode === 'at-registration') {
      baseEntry = registrationAddress;
    }
    registrationAddress.sub(8).writePointer(baseEntry);
    stateCount.writeU32(vector.cachedOffsets.length);
    statePages.writeByteArray(new Uint8Array(16 * 4));
    vector.cachedOffsets.forEach((offset, index) => {
      statePages.add(index * 4).writeU32((block.toUInt32() + offset) >>> 0);
    });
    stateLock.writeS32(vector.lockValue);

    threadRecord.add(4).writePointer(functionAddress);
    threadRecord.add(8).writePointer(ptr(0));
    if (vector.stackFunction) {
      threadRecord.add(8).writePointer(functionAddress);
      threadRecord.add(4).writePointer(functionAddress.add(1));
    }
    if (vector.baseEntryMode === 'below') {
      threadRecord.add(8).writePointer(registrationAddress);
    }
    if ((functionAddress.toUInt32() & 3) === 0) trace += 'ctx;';
    const result = validate(registrationAddress);
    let cache = '';
    const count = stateCount.readU32();
    for (let index = 0; index < count; index += 1) {
      if (cache.length !== 0) cache += ',';
      cache += (statePages.add(index * 4).readU32() - block.toUInt32())
          .toString(16);
    }
    return 'name=' + vector.name + ' trace=' + trace + ' result=' +
        result + ' cache=' + cache + ' count=' + count + ' lock=' +
        stateLock.readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  threadLoad.writeByteArray(originalThreadLoad);
  Memory.protect(threadLoad, 6, 'r-x');
}
