'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const allocationStorage = Memory.alloc(0x180);
const heapAllocationSlot = base.add(0x705c);
let events = '';
let specialPattern = '';
let heapPattern = '';
let handlerPattern = '';
let specialIndex = 0;
let heapIndex = 0;
let handlerIndex = 0;
let heapReturnOffset = 0x80;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function writeDword(address, value) {
  base.add(address).writeU32(value >>> 0);
}

function nextResult(pattern, indexName) {
  let index;
  if (indexName === 'special') index = specialIndex++;
  else if (indexName === 'heap') index = heapIndex++;
  else index = handlerIndex++;
  return index < pattern.length && pattern[index] === '1';
}

function storageOffset(pointer) {
  return pointer.isNull() ? 0xffffffff
                          : pointer.sub(allocationStorage).toInt32() >>> 0;
}

const enterLock = new NativeCallback(index => {
  events += 'enter:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const leaveLock = new NativeCallback(index => {
  events += 'leave:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const specialAllocate = new NativeCallback(size => {
  const succeeds = nextResult(specialPattern, 'special');
  events += 'special:' + hex32(size) + ':' + (succeeds ? '1;' : '0;');
  return succeeds ? allocationStorage : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');
const heapAllocate = new NativeCallback((heap, flags, bytes) => {
  const succeeds = nextResult(heapPattern, 'heap');
  events += 'heap:' + hex32(heap.toUInt32()) + ':' + hex32(flags) + ':' +
            hex32(bytes) + ':' + (succeeds ? '1;' : '0;');
  return succeeds ? allocationStorage.add(heapReturnOffset) : ptr(0);
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const newHandler = new NativeCallback(size => {
  const succeeds = nextResult(handlerPattern, 'handler');
  events += 'handler:' + hex32(size) + ':' + (succeeds ? '1;' : '0;');
  return succeeds ? 1 : 0;
}, 'uint32', ['uint32'], 'mscdecl');
const keepAlive = [enterLock, leaveLock, specialAllocate, heapAllocate,
                   newHandler];

Interceptor.replace(base.add(0x2994), enterLock);
Interceptor.replace(base.add(0x28df), leaveLock);
Interceptor.replace(base.add(0x398c), specialAllocate);
Memory.protect(heapAllocationSlot, Process.pointerSize, 'rwx');
const originalHeapAllocation = heapAllocationSlot.readPointer();
heapAllocationSlot.writePointer(heapAllocate);

function configurePatterns(special, heap, handler) {
  specialPattern = special;
  heapPattern = heap;
  handlerPattern = handler;
  specialIndex = 0;
  heapIndex = 0;
  handlerIndex = 0;
}

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'recordArena') {
    writeDword(0xa5c8, 0x11111111);
    writeDword(0xa5cc, 0x22222222);
    base.add(0xa5d0).writePointer(ptr(0));
    writeDword(0xa5d4, 0x33333333);
    base.add(0xa5d8).writePointer(ptr(0));
    writeDword(0xa5dc, 0x44444444);
    writeDword(0xa5e0, 0x55555555);
    writeDword(0xa820, 0x2000);
    configurePatterns('', parts[2] === '1' ? '1' : '0', '');
    heapReturnOffset = 0;
    return new NativeFunction(base.add(0x3165), 'uint32', ['uint32'],
                              'mscdecl')(parseHex(parts[1]));
  } else if (parts[0] === 'allocRuntime') {
    writeDword(0xa824, parseHex(parts[1]));
    writeDword(0xa820, parseHex(parts[2]));
    writeDword(0xa5d4, parseHex(parts[3]));
    configurePatterns(parts[5], parts[6], '');
    heapReturnOffset = 0x80;
    return storageOffset(new NativeFunction(
        base.add(0x3dab), 'pointer', ['uint32'], 'mscdecl')(
            parseHex(parts[4])));
  } else if (parts[0] === 'allocRetry') {
    writeDword(0xa824, 1);
    writeDword(0xa820, 0x3000);
    writeDword(0xa5d4, 0);
    configurePatterns('', parts[3], parts[4]);
    heapReturnOffset = 0x80;
    return storageOffset(new NativeFunction(
        base.add(0x3e26), 'pointer', ['uint32', 'uint32'], 'mscdecl')(
            parseHex(parts[1]), parseHex(parts[2])));
  }
  throw new Error('unknown AutoDLL foundation operation ' + operation);
}

try {
  const rows = vectors.map(vector => {
    allocationStorage.writeByteArray(new Uint8Array(0x180).fill(0x5a));
    events = '';
    configurePatterns('', '', '');
    heapReturnOffset = 0x80;
    writeDword(0xa5c8, 0);
    writeDword(0xa5cc, 0);
    base.add(0xa5d0).writePointer(ptr(0));
    writeDword(0xa5d4, 0);
    base.add(0xa5d8).writePointer(ptr(0));
    writeDword(0xa5dc, 0);
    writeDword(0xa820, 0);
    writeDword(0xa824, 0);
    base.add(0xa400).writePointer(newHandler);
    writeDword(0xa404, 0);

    let result = 0xffffffff;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) result = execute(operation);
    }
    let state;
    if (vector.operations.startsWith('recordArena:')) {
      state = 'record=' + [
        base.add(0xa5c8).readU32(),
        base.add(0xa5cc).readU32(),
        storageOffset(base.add(0xa5d0).readPointer()),
        base.add(0xa5d4).readU32(),
        storageOffset(base.add(0xa5d8).readPointer()),
        base.add(0xa5dc).readU32(),
        base.add(0xa5e0).readU32(),
      ].map(hex32).join(':');
    } else {
      state = 'allocator=' + [
        base.add(0xa824).readU32(),
        base.add(0xa820).readU32(),
        base.add(0xa5d4).readU32(),
      ].map(hex32).join(':');
    }
    return vector.name + ' ' + hex32(result) + ' events=' + events + ' ' +
           state;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  heapAllocationSlot.writePointer(originalHeapAllocation);
  Interceptor.revert(base.add(0x2994));
  Interceptor.revert(base.add(0x28df));
  Interceptor.revert(base.add(0x398c));
}
