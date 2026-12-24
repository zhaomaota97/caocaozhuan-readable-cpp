'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const setHandleCountSlot = base.add(0x7060);
const getStandardHandleSlot = base.add(0x7064);
const getFileTypeSlot = base.add(0x7068);
const getStartupInformationSlot = base.add(0x706c);
const capacitySlot = base.add(0xa828);
const chunksBase = base.add(0xa840);
const keepAlive = [];
let currentBuffer = null;
let currentVector = null;
let reservedBlob = null;
let trace = '';
let allocationCalls = 0;
let allocationCursor = 0x400;
let initializationIndex = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function pointerOffset(pointer) {
  if (pointer.isNull()) return 0xffffffff;
  return pointer.sub(currentBuffer).toInt32() >>> 0;
}

function hashChunk(pointer) {
  const bytes = new Uint8Array(pointer.readByteArray(0x480));
  let hash = 0x811c9dc5;
  for (let index = 0; index < bytes.length; index += 1) {
    hash = Math.imul((hash ^ bytes[index]) >>> 0, 0x01000193) >>> 0;
  }
  return hash;
}

function parseWords(text) {
  return text.length === 0 ? [] :
      text.split(',').map(value => parseInt(value, 16) >>> 0);
}

const provideStartupInformation = new NativeCallback(information => {
  trace += 'startup;';
  information.writeByteArray(new Uint8Array(0x44));
  if (currentVector.reservedPresent) {
    information.add(0x32).writeU16(1);
    if (currentVector.reservedPointerPresent) {
      information.add(0x34).writePointer(reservedBlob);
    }
  }
}, 'void', ['pointer'], 'stdcall');

const provideFileType = new NativeCallback(handle => {
  const value = handle >>> 0;
  trace += 'type:' + hex32(value) + ';';
  if (currentVector.handles.indexOf(value) !== -1) return 1;
  const index = currentVector.standardHandles.indexOf(value);
  return index === -1 ? 0 : currentVector.standardTypes[index];
}, 'uint32', ['uint32'], 'stdcall');

const provideStandardHandle = new NativeCallback(selector => {
  const value = selector >>> 0;
  trace += 'std:' + hex32(value) + ';';
  if (value === 0xfffffff6) return currentVector.standardHandles[0];
  if (value === 0xfffffff5) return currentVector.standardHandles[1];
  return currentVector.standardHandles[2];
}, 'uint32', ['uint32'], 'stdcall');

const recordHandleCount = new NativeCallback(count => {
  trace += 'set-count:' + hex32(count) + ';';
  return 0;
}, 'int32', ['uint32'], 'stdcall');

const allocateChunk = new NativeCallback(size => {
  allocationCalls += 1;
  if (currentVector.allocationFailureAfter !== 0 &&
      allocationCalls >= currentVector.allocationFailureAfter) {
    trace += 'alloc:' + hex32(size) + ':fail;';
    return ptr(0);
  }
  const allocation = currentBuffer.add(allocationCursor);
  trace += 'alloc:' + hex32(size) + ':' + hex32(allocationCursor) + ';';
  allocationCursor += size >>> 0;
  return allocation;
}, 'pointer', ['uint32'], 'mscdecl');

const initializeCriticalSection = new NativeCallback((section, spinCount) => {
  const succeeds = initializationIndex >=
      currentVector.initializationPattern.length ||
      currentVector.initializationPattern[initializationIndex] === '1';
  initializationIndex += 1;
  trace += 'init:' + hex32(pointerOffset(section)) + ':' +
      hex32(spinCount) + ':' + (succeeds ? '1;' : '0;');
  section.writeByteArray(new Uint8Array(0x18).fill(0x90 + initializationIndex));
  return succeeds ? 1 : 0;
}, 'uint32', ['pointer', 'uint32'], 'mscdecl');

keepAlive.push(provideStartupInformation, provideFileType, provideStandardHandle,
               recordHandleCount, allocateChunk, initializeCriticalSection);

const originalSetHandleCount = setHandleCountSlot.readPointer();
const originalGetStandardHandle = getStandardHandleSlot.readPointer();
const originalGetFileType = getFileTypeSlot.readPointer();
const originalGetStartupInformation = getStartupInformationSlot.readPointer();
for (const slot of [setHandleCountSlot, getStandardHandleSlot, getFileTypeSlot,
                    getStartupInformationSlot]) {
  Memory.protect(slot, Process.pointerSize, 'rwx');
}
setHandleCountSlot.writePointer(recordHandleCount);
getStandardHandleSlot.writePointer(provideStandardHandle);
getFileTypeSlot.writePointer(provideFileType);
getStartupInformationSlot.writePointer(provideStartupInformation);
Interceptor.replace(base.add(0x3e52), allocateChunk);
Interceptor.replace(base.add(0x3d20), initializeCriticalSection);
const initializeIoHandles = new NativeFunction(
    base.add(0x1bc5), 'int32', [], 'mscdecl');
keepAlive.push(initializeIoHandles);

function entryText(entry, index) {
  return index.toString() + ':' + hex32(entry.readU32()) + ':' +
      hex32(entry.add(4).readU8()) + ':' + hex32(entry.add(5).readU8()) +
      ':' + hex32(entry.add(8).readU32());
}

try {
  const rows = vectors.map(vector => {
    currentVector = vector;
    currentVector.handles = parseWords(vector.handlesText);
    currentVector.standardHandles = parseWords(vector.standardHandlesText);
    currentVector.standardTypes = parseWords(vector.standardTypesText);
    trace = '';
    allocationCalls = 0;
    allocationCursor = 0x400;
    initializationIndex = 0;
    currentBuffer = Memory.alloc(0x20000);
    currentBuffer.writeByteArray(new Uint8Array(0x20000).fill(0x5a));
    capacitySlot.writeU32(0);
    for (let index = 0; index < 64; index += 1) {
      chunksBase.add(index * 4).writePointer(ptr(0));
    }

    reservedBlob = null;
    if (vector.reservedPresent && vector.reservedPointerPresent) {
      const count = vector.reservedCount > 0 ? vector.reservedCount : 0;
      reservedBlob = Memory.alloc(4 + count * 5);
      const bytes = new Uint8Array(4 + count * 5);
      new DataView(bytes.buffer).setUint32(0, vector.reservedCount >>> 0, true);
      for (let index = 0; index < count; index += 1) {
        new DataView(bytes.buffer).setUint32(
            4 + count + index * 4, 0xffffffff, true);
      }
      const flags = new Uint8Array(vector.flags);
      bytes.set(flags.subarray(0, count), 4);
      for (let index = 0; index < currentVector.handles.length && index < count;
           index += 1) {
        new DataView(bytes.buffer).setUint32(
            4 + count + index * 4, currentVector.handles[index], true);
      }
      reservedBlob.writeByteArray(bytes);
      keepAlive.push(reservedBlob);
    }

    const result = initializeIoHandles() >>> 0;
    const capacity = capacitySlot.readU32();
    let text = vector.name + ' returns=' + hex32(result) + ' trace=' + trace +
        ' capacity=' + hex32(capacity) + ' chunks=';
    if (capacity === 0) {
      text += 'none';
    } else {
      const chunkTexts = [];
      for (let index = 0; index < capacity / 32; index += 1) {
        const chunk = chunksBase.add(index * 4).readPointer();
        chunkTexts.push(hex32(pointerOffset(chunk)) + ':' +
                        hex32(hashChunk(chunk)));
      }
      text += chunkTexts.join(',');
    }

    const entries = [];
    for (let index = 0; index < capacity; index += 1) {
      const chunk = chunksBase.add(Math.floor(index / 32) * 4).readPointer();
      const entry = chunk.add((index % 32) * 0x24);
      if (entry.readU32() === 0xffffffff && entry.add(4).readU8() === 0 &&
          entry.add(8).readU32() === 0 && entry.add(5).readU8() === 0x0a) {
        continue;
      }
      entries.push(entryText(entry, index));
    }
    text += ' entries=' + (entries.length === 0 ? 'none' : entries.join(','));
    return text;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  setHandleCountSlot.writePointer(originalSetHandleCount);
  getStandardHandleSlot.writePointer(originalGetStandardHandle);
  getFileTypeSlot.writePointer(originalGetFileType);
  getStartupInformationSlot.writePointer(originalGetStartupInformation);
  Interceptor.revert(base.add(0x3e52));
  Interceptor.revert(base.add(0x3d20));
}
