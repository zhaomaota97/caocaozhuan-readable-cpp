'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const storage = Memory.alloc(0x10000);
const descriptors = storage.add(0x400);
const heap = storage.add(0x1000);
const heapFreeSlot = base.add(0x7058);
const heapDestroySlot = base.add(0x7088);
const heapCreateSlot = base.add(0x708c);
const virtualFreeSlot = base.add(0x7090);
const heapSizeSlot = base.add(0x70cc);
const keepAlive = [];
let active = null;
let events = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseWord(text) {
  return parseInt(text, 16) >>> 0;
}

function parseWords(text) {
  return text.length === 0 ? [] : text.split(',').map(parseWord);
}

function offset(pointer) {
  return pointer.isNull() ? 0xffffffff : pointer.sub(storage).toInt32() >>> 0;
}

function writePointer(address, pointer) {
  base.add(address).writePointer(pointer);
}

const createHeap = new NativeCallback((exclusive, reserve, commit) => {
  events += 'create:' + hex32(exclusive) + ':' + hex32(reserve) + ':' +
            hex32(commit) + ':' +
            (active.heapCreateSucceeds !== 0 ? '1;' : '0;');
  return active.heapCreateSucceeds !== 0 ? heap : ptr(0);
}, 'pointer', ['uint32', 'uint32', 'uint32'], 'stdcall');

const destroyHeap = new NativeCallback(handle => {
  events += 'destroy:' + hex32(offset(handle)) + ';';
  return 1;
}, 'int32', ['pointer'], 'stdcall');

const virtualFree = new NativeCallback((address, size, freeType) => {
  events += 'vfree:' + hex32(offset(address)) + ':' + hex32(size) + ':' +
            hex32(freeType) + ';';
  return 1;
}, 'int32', ['pointer', 'uint32', 'uint32'], 'stdcall');

const freeHeap = new NativeCallback((handle, flags, block) => {
  events += 'free:' + hex32(offset(handle)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ';';
  return 1;
}, 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');

const queryHeapSize = new NativeCallback((handle, flags, block) => {
  events += 'size:' + hex32(offset(handle)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ';';
  return active.heapSize;
}, 'uint32', ['pointer', 'uint32', 'pointer'], 'stdcall');

const selectMode = new NativeCallback(() => {
  events += 'mode;';
  return active.selectedMode;
}, 'uint32', [], 'mscdecl');

const initializeRecords = new NativeCallback(size => {
  events += 'records:' + hex32(size) + ':' +
            (active.recordInitSucceeds !== 0 ? '1;' : '0;');
  return active.recordInitSucceeds;
}, 'uint32', ['uint32'], 'mscdecl');

const enterLock = new NativeCallback(index => {
  events += 'enter:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');

const releaseLock = new NativeCallback(index => {
  events += 'leave:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');

const findRecord = new NativeCallback(address => {
  events += 'find:' + hex32(offset(ptr(address))) + ':' +
            (active.recordFound !== 0 ? '1;' : '0;');
  return active.recordFound !== 0 ? descriptors : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');

keepAlive.push(createHeap, destroyHeap, virtualFree, freeHeap, queryHeapSize,
               selectMode, initializeRecords, enterLock, releaseLock,
               findRecord);

const slots = [heapFreeSlot, heapDestroySlot, heapCreateSlot, virtualFreeSlot,
               heapSizeSlot];
for (const slot of slots) Memory.protect(slot, Process.pointerSize, 'rwx');
const originals = slots.map(slot => slot.readPointer());
heapFreeSlot.writePointer(freeHeap);
heapDestroySlot.writePointer(destroyHeap);
heapCreateSlot.writePointer(createHeap);
virtualFreeSlot.writePointer(virtualFree);
heapSizeSlot.writePointer(queryHeapSize);
Interceptor.replace(base.add(0x228e), selectMode);
Interceptor.replace(base.add(0x3165), initializeRecords);
Interceptor.replace(base.add(0x2994), enterLock);
Interceptor.replace(base.add(0x28df), releaseLock);
Interceptor.replace(base.add(0x31ad), findRecord);

const initializeHeap = new NativeFunction(base.add(0x22a8), 'uint32',
                                           ['uint32'], 'mscdecl');
const destroyRuntimeHeap = new NativeFunction(base.add(0x22f9), 'void', [],
                                               'mscdecl');
const memorySize = new NativeFunction(base.add(0x4a69), 'uint32',
                                      ['pointer'], 'mscdecl');
keepAlive.push(initializeHeap, destroyRuntimeHeap, memorySize);

function resetState() {
  storage.writeByteArray(new Uint8Array(0x10000).fill(0x5a));
  base.add(0xa820).writePointer(ptr(0));
  base.add(0xa824).writeU32(0);
  base.add(0xa5c8).writeU32(0);
  base.add(0xa5cc).writeU32(0);
  base.add(0xa5d0).writePointer(ptr(0));
  base.add(0xa5d4).writeU32(0);
}

function execute(vector) {
  resetState();
  if (vector.operation === 'init') {
    return initializeHeap(vector.heapArgument);
  }
  if (vector.operation === 'destroy') {
    base.add(0xa824).writeU32(vector.selectedMode);
    base.add(0xa820).writePointer(heap);
    base.add(0xa5cc).writeU32(vector.regionCount);
    base.add(0xa5d0).writePointer(descriptors);
    const entries = parseWords(vector.entries);
    for (let index = 0; index < vector.regionCount; index += 1) {
      const record = descriptors.add(0xc + index * 0x14);
      record.writePointer(storage.add(entries[index * 2]));
      record.add(4).writePointer(storage.add(entries[index * 2 + 1]));
    }
    destroyRuntimeHeap();
    return 0;
  }
  if (vector.operation === 'msize') {
    base.add(0xa824).writeU32(vector.memoryMode);
    base.add(0xa820).writePointer(heap);
    const block = storage.add(vector.blockOffset);
    block.sub(4).writeU32(vector.storedSize);
    return memorySize(block);
  }
  throw new Error('unknown AutoDLL heap operation ' + vector.operation);
}

try {
  const rows = vectors.map(vector => {
    active = vector;
    events = '';
    const result = execute(vector) >>> 0;
    return vector.name + ' returns=' + hex32(result) + ' events=' + events +
        ' heap=' + hex32(offset(base.add(0xa820).readPointer())) +
        ' mode=' + hex32(base.add(0xa824).readU32()) +
        ' count=' + hex32(base.add(0xa5cc).readU32());
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  slots.forEach((slot, index) => slot.writePointer(originals[index]));
  Interceptor.revert(base.add(0x228e));
  Interceptor.revert(base.add(0x3165));
  Interceptor.revert(base.add(0x2994));
  Interceptor.revert(base.add(0x28df));
  Interceptor.revert(base.add(0x31ad));
}
