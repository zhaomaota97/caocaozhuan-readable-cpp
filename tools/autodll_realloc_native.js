'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let input = null;
let reallocIndex = 0;
let heapAllocIndex = 0;
let smallAllocIndex = 0;
let newHandlerIndex = 0;
let findIndex = 0;

const memoryBuffer = Memory.alloc(0x300);
const mallocBuffer = Memory.alloc(0x300);
const reallocBuffer = Memory.alloc(0x300);
const heapAllocBuffer = Memory.alloc(0x300);
const smallAllocBuffer = Memory.alloc(0x300);
input = memoryBuffer.add(0x10);

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function next(values, index) {
  if (index >= values.length) return 0;
  return values[index];
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  const value = pointer.toInt32() >>> 0;
  if (value === (input.toInt32() >>> 0)) return 'input';
  if (value === (mallocBuffer.toInt32() >>> 0)) return 'malloc';
  if (value === (reallocBuffer.toInt32() >>> 0)) return 'realloc';
  if (value === (heapAllocBuffer.toInt32() >>> 0)) return 'heap-alloc';
  if (value === (smallAllocBuffer.toInt32() >>> 0)) return 'small-alloc';
  if (value === 0x00700000) return 'region-1';
  if (value === 0x00800000) return 'region-2';
  return hex32(value);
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

function replaceCall(target, replacement) {
  Memory.protect(target, Process.pageSize, 'rwx');
  const original = target.readByteArray(6);
  const displacement = (replacement.toUInt32() - target.add(5).toUInt32()) | 0;
  target.writeByteArray([
    0xe8,
    displacement & 0xff,
    (displacement >>> 8) & 0xff,
    (displacement >>> 16) & 0xff,
    (displacement >>> 24) & 0xff,
    0x90,
  ]);
  return original;
}

const allocateMemory = new NativeCallback(size => {
  event('malloc=' + hex32(size));
  return mallocBuffer;
}, 'pointer', ['uint'], 'mscdecl');

const freeMemory = new NativeCallback(memory => {
  event('free=' + label(memory));
}, 'void', ['pointer'], 'mscdecl');

const heapAllocate = new NativeCallback((heap, flags, size) => {
  const success = next(current.heapAllocResults, heapAllocIndex++) !== 0;
  event('heap-alloc=' + hex32(heap.toInt32() >>> 0) + ':' + hex32(flags) +
        ':' + hex32(size) + ':' + (success ? 'yes' : 'no'));
  return success ? heapAllocBuffer : ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint'], 'stdcall');

const heapReallocate = new NativeCallback((heap, flags, memory, size) => {
  const success = next(current.heapReallocResults, reallocIndex++) !== 0;
  event('heap-realloc=' + hex32(heap.toInt32() >>> 0) + ':' + hex32(flags) +
        ':' + label(memory) + ':' + hex32(size) + ':' +
        (success ? 'yes' : 'no'));
  return success ? reallocBuffer : ptr(0);
}, 'pointer', ['pointer', 'uint', 'pointer', 'uint'], 'stdcall');

const lock = new NativeCallback(index => {
  event('lock=' + hex32(index));
}, 'void', ['uint32'], 'mscdecl');

const unlock = new NativeCallback(index => {
  event('unlock=' + hex32(index));
}, 'void', ['uint32'], 'mscdecl');

const findRecord = new NativeCallback(address => {
  const present = findIndex++ === 0 ? current.regionPresent :
      current.refindRegionPresent;
  const result = present ? (findIndex === 1 ? 0x00700000 : 0x00800000) : 0;
  event('find=' + label(ptr(address)) + ':' + hex32(result));
  return ptr(result);
}, 'pointer', ['uint32'], 'mscdecl');

const resizeSmall = new NativeCallback((record, memory, size) => {
  event('resize=' + label(record) + ':' + label(memory) + ':' + hex32(size) +
        ':' + (current.resizeResult !== 0 ? 'yes' : 'no'));
  return current.resizeResult | 0;
}, 'int', ['pointer', 'pointer', 'uint32'], 'mscdecl');

const allocateSmall = new NativeCallback(size => {
  const success = next(current.smallAllocResults, smallAllocIndex++) !== 0;
  event('small-alloc=' + hex32(size) + ':' + (success ? 'yes' : 'no'));
  return success ? smallAllocBuffer : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');

const releaseSmall = new NativeCallback((record, memory) => {
  event('free-small=' + label(record) + ':' + label(memory));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const moveMemory = new NativeCallback((destination, source, count) => {
  event('copy=' + label(destination) + '<-' + label(source) + ':' +
        hex32(count));
  Memory.copy(destination, source, count);
  return destination;
}, 'pointer', ['pointer', 'pointer', 'uint32'], 'mscdecl');

const callNewHandler = new NativeCallback(size => {
  const result = next(current.newHandlerResults, newHandlerIndex++);
  event('new-handler=' + hex32(size) + ':' + hex32(result));
  return result >>> 0;
}, 'uint32', ['uint32'], 'mscdecl');

keepAlive.push(allocateMemory, freeMemory, heapAllocate, heapReallocate, lock,
               unlock, findRecord, resizeSmall, allocateSmall, releaseSmall,
               moveMemory, callNewHandler);

const entryTargets = [
  base.add(0x3e52), base.add(0x1a99), base.add(0x2994), base.add(0x28df),
  base.add(0x31ad), base.add(0x36ad), base.add(0x398c), base.add(0x31d8),
  base.add(0x4000), base.add(0x3c88),
];
const entryReplacements = [
  allocateMemory, freeMemory, lock, unlock, findRecord, resizeSmall,
  allocateSmall, releaseSmall, moveMemory, callNewHandler,
];
const originalEntries = entryTargets.map(
    (target, index) => replaceEntry(target, entryReplacements[index]));
const heapCallTargets = [
  base.add(0x499c), base.add(0x49f3), base.add(0x4a44),
];
const heapCallReplacements = [heapAllocate, heapReallocate, heapReallocate];
const originalHeapCalls = heapCallTargets.map(
    (target, index) => replaceCall(target, heapCallReplacements[index]));
const reallocate = new NativeFunction(
    base.add(0x48bc), 'pointer', ['pointer', 'uint32'], 'mscdecl');
keepAlive.push(reallocate);

function run(vector) {
  current = vector;
  trace = '';
  reallocIndex = 0;
  heapAllocIndex = 0;
  smallAllocIndex = 0;
  newHandlerIndex = 0;
  findIndex = 0;
  memoryBuffer.writeByteArray(new Array(0x300).fill(0x5A));
  input.sub(4).writeU32((vector.oldSize + 1) >>> 0);
  base.add(0xa824).writeU32(vector.heapMode >>> 0);
  base.add(0xa820).writePointer(ptr(0x00a00000));
  base.add(0xa5d4).writeU32(vector.threshold >>> 0);
  base.add(0xa404).writeU32(vector.newHandlerMode >>> 0);
  const result = reallocate(vector.memoryPresent ? input : ptr(0),
                            vector.size >>> 0);
  return vector.name + '|' + trace + 'result=' + label(result) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
} finally {
  for (let index = 0; index < entryTargets.length; ++index) {
    Memory.protect(entryTargets[index], Process.pageSize, 'rwx');
    entryTargets[index].writeByteArray(originalEntries[index]);
  }
  for (let index = 0; index < heapCallTargets.length; ++index) {
    Memory.protect(heapCallTargets[index], Process.pageSize, 'rwx');
    heapCallTargets[index].writeByteArray(originalHeapCalls[index]);
  }
}
