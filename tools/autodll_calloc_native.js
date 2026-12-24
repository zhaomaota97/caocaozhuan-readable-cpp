'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const heapAllocationSlot = base.add(0x705c);
const specialStorage = Memory.alloc(0x100);
const heapStorage = Memory.alloc(0x100);
let events = '';
let specialResults = [];
let heapResults = [];
let handlerResults = '';
let specialIndex = 0;
let heapIndex = 0;
let handlerIndex = 0;
let recording = false;
let activeHeap = 0;
let previousHeapAllocate = ptr(0);

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function pointerTag(pointer) {
  if (pointer.equals(specialStorage)) return 'special';
  if (pointer.equals(heapStorage)) return 'heap';
  if (pointer.isNull()) return 'null';
  return 'other';
}

function takeResult(results, index) {
  return results[index] === 'success';
}

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

function replaceEntry(target, replacement) {
  Memory.protect(target, Process.pageSize, 'rwx');
  const original = target.readByteArray(6);
  const address = replacement.toUInt32();
  target.writeByteArray([
    0x68,
    address & 0xff,
    (address >>> 8) & 0xff,
    (address >>> 16) & 0xff,
    (address >>> 24) & 0xff,
    0xc3,
  ]);
  return original;
}

const enterLock = new NativeCallback(index => {
  if (!recording) return;
  events += 'enter:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const releaseLock = new NativeCallback(index => {
  if (!recording) return;
  events += 'release:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const specialAllocate = new NativeCallback(size => {
  if (!recording) return ptr(0);
  const success = takeResult(specialResults, specialIndex++);
  events += 'special:' + hex32(size) + ':' +
            (success ? 'special' : 'null') + ';';
  return success ? specialStorage : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');
const heapAllocate = new NativeCallback((heap, flags, size) => {
  if (!recording || heap.toUInt32() !== activeHeap) {
    return new NativeFunction(previousHeapAllocate, 'pointer',
        ['pointer', 'uint32', 'uint32'], 'stdcall')(heap, flags, size);
  }
  const success = takeResult(heapResults, heapIndex++);
  events += 'heap:' + hex32(heap.toUInt32()) + ':' + hex32(flags) + ':' +
            hex32(size) + ':' + (success ? 'heap' : 'null') + ';';
  if (!success) return ptr(0);
  if ((flags & 8) !== 0) {
    heapStorage.writeByteArray(new Uint8Array(Math.min(size, 0x100)));
  }
  return heapStorage;
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const fillMemory = new NativeCallback((destination, value, count) => {
  if (!recording) return destination;
  events += 'fill:' + pointerTag(destination) + ':' + hex32(value) + ':' +
            hex32(count) + ';';
  destination.writeByteArray(new Uint8Array(Math.min(count, 0x100)).fill(value));
  return destination;
}, 'pointer', ['pointer', 'int32', 'uint32'], 'mscdecl');
const callNewHandler = new NativeCallback(size => {
  if (!recording) return 0;
  const success = handlerIndex < handlerResults.length &&
                  handlerResults[handlerIndex] === '1';
  ++handlerIndex;
  events += 'handler:' + hex32(size) + ':' + (success ? '1' : '0') + ';';
  return success ? 1 : 0;
}, 'uint32', ['uint32'], 'mscdecl');

const keepAlive = [enterLock, releaseLock, specialAllocate, heapAllocate,
                   fillMemory, callNewHandler];
previousHeapAllocate = replaceSlot(heapAllocationSlot, heapAllocate);
const entryTargets = [
  base.add(0x2994), base.add(0x28df), base.add(0x398c),
  base.add(0x3cb0), base.add(0x3c88),
];
const entryReplacements = [enterLock, releaseLock, specialAllocate,
                           fillMemory, callNewHandler];
const originalEntries = entryTargets.map(
    (target, index) => replaceEntry(target, entryReplacements[index]));
const calloc = new NativeFunction(
    base.add(0x1b0a), 'pointer', ['uint32', 'uint32'], 'mscdecl');

function fill(pointer, value) {
  pointer.writeByteArray(new Uint8Array(0x100).fill(value));
}

try {
  const rows = vectors.map(vector => {
    events = '';
    specialResults = vector.special.split(':');
    heapResults = vector.heap_return.split(':');
    handlerResults = vector.handler;
    specialIndex = 0;
    heapIndex = 0;
    handlerIndex = 0;
    const prefill = parseInt(vector.prefill, 16);
    fill(specialStorage, prefill);
    fill(heapStorage, prefill);
    base.add(0xa824).writeU32(parseHex(vector.startup_mode));
    base.add(0xa820).writeU32(parseHex(vector.heap));
    base.add(0xa5d4).writeU32(parseHex(vector.limit));
    base.add(0xa404).writeU32(handlerResults === 'none' ? 0 : 1);
    activeHeap = parseHex(vector.heap);

    recording = true;
    const result = calloc(parseHex(vector.count), parseHex(vector.size));
    recording = false;
    return vector.name + ' return=' + pointerTag(result) +
           ' events=' + events + ' bytes=' +
           hex32(specialStorage.readU8()) + ':' +
           hex32(specialStorage.add(1).readU8()) + ':' +
           hex32(heapStorage.readU8()) + ':' +
           hex32(heapStorage.add(1).readU8());
  });
  send({done: true, rows});
} catch (error) {
  recording = false;
  send({error: error.stack || String(error)});
} finally {
  for (let index = 0; index < entryTargets.length; ++index) {
    Memory.protect(entryTargets[index], Process.pageSize, 'rwx');
    entryTargets[index].writeByteArray(originalEntries[index]);
  }
  replaceSlot(heapAllocationSlot, previousHeapAllocate);
}
