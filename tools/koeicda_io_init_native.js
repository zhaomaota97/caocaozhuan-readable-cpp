'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let allocationCalls = 0;
let criticalCalls = 0;
let reservedBlob = ptr(0);
const allocations = [];

function findImport(dllName, procedureName) {
  const nt = base.add(base.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = base.add(importRva); ;
       descriptor = descriptor.add(20)) {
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

const mallocHook = new NativeCallback(size => {
  allocationCalls += 1;
  trace += 'alloc:' + (size >>> 0) + ';';
  if (size !== 0x480 || (current.allocationFailureAfter !== 0 &&
      allocationCalls >= current.allocationFailureAfter)) return ptr(0);
  const memory = Memory.alloc(0x480);
  memory.writeByteArray(new Uint8Array(0x480));
  allocations.push(memory);
  return memory;
}, 'pointer', ['uint'], 'mscdecl');

const criticalHook = new NativeCallback((_section, spinCount) => {
  criticalCalls += 1;
  trace += 'crit:' + criticalCalls + ':' + (spinCount >>> 0) + ';';
  return current.criticalFailureAt !== 0 &&
      criticalCalls === current.criticalFailureAt ? 0 : 1;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const startupInfoHook = new NativeCallback(information => {
  const bytes = new Uint8Array(0x44);
  information.writeByteArray(bytes);
  if (current.reservedPresent) {
    information.add(0x32).writeU16(current.reservedBlobSize);
    information.add(0x34).writePointer(reservedBlob);
  }
  trace += 'startup;';
}, 'void', ['pointer'], 'stdcall');

const fileTypeHook = new NativeCallback(handle => {
  const value = handle >>> 0;
  trace += 'type:' + value + ';';
  for (let index = 0; index < current.handles.length; index += 1) {
    if (current.handles[index] === value) return 1;
  }
  for (let index = 0; index < 3; index += 1) {
    if (current.standardHandles[index] === value) {
      return current.standardTypes[index];
    }
  }
  return 0;
}, 'uint', ['uint'], 'stdcall');

const standardHandleHook = new NativeCallback(selector => {
  const value = selector >>> 0;
  trace += 'std:' + value + ';';
  if (value === 0xfffffff6) return current.standardHandles[0];
  if (value === 0xfffffff5) return current.standardHandles[1];
  if (value === 0xfffffff4) return current.standardHandles[2];
  return 0xffffffff;
}, 'uint', ['uint'], 'stdcall');

const setHandleCountHook = new NativeCallback(count => {
  trace += 'set-count:' + (count >>> 0) + ';';
  return 0;
}, 'int', ['uint'], 'stdcall');

keepAlive.push(mallocHook, criticalHook, startupInfoHook, fileTypeHook,
    standardHandleHook, setHandleCountHook);
replaceImport('KERNEL32.dll', 'GetStartupInfoA', startupInfoHook);
replaceImport('KERNEL32.dll', 'GetFileType', fileTypeHook);
replaceImport('KERNEL32.dll', 'GetStdHandle', standardHandleHook);
replaceImport('KERNEL32.dll', 'SetHandleCount', setHandleCountHook);
Interceptor.replace(base.add(0x3c92), mallocHook);
Interceptor.replace(base.add(0x3b60), criticalHook);
Interceptor.flush();

const initializeIo = new NativeFunction(base.add(0x1a00), 'int', [],
    'mscdecl');
keepAlive.push(initializeIo);
const capacitySlot = base.add(0x9008);
const blocksSlot = base.add(0x9020);

function recordText(index) {
  const capacity = capacitySlot.readU32();
  if (index >= capacity) throw new Error('record index outside capacity');
  const block = blocksSlot.add((index >>> 5) * 4).readPointer();
  const record = block.add((index & 31) * 0x24);
  return (record.readU32() >>> 0).toString(16).padStart(8, '0') + ':' +
      record.add(4).readU8().toString(16).padStart(2, '0') + ':' +
      record.add(5).readU8().toString(16).padStart(2, '0') + ':' +
      record.add(8).readU32();
}

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    allocationCalls = 0;
    criticalCalls = 0;
    allocations.length = 0;
    reservedBlob = ptr(0);
    vector.reservedBlobSize = 0;
    if (vector.reservedPresent) {
      vector.reservedBlobSize = 4 + vector.reservedCount +
          vector.reservedCount * 4;
      reservedBlob = Memory.alloc(vector.reservedBlobSize);
      reservedBlob.writeByteArray(new Uint8Array(vector.reservedBlobSize));
      reservedBlob.writeS32(vector.reservedCount);
      if (vector.flags.length !== 0) {
        reservedBlob.add(4).writeByteArray(new Uint8Array(vector.flags));
      }
      const handles = reservedBlob.add(4 + vector.reservedCount);
      for (let index = 0; index < vector.reservedCount; index += 1) {
        handles.add(index * 4).writeU32(0xffffffff);
      }
      for (let index = 0; index < vector.handles.length; index += 1) {
        handles.add(index * 4).writeU32(vector.handles[index]);
      }
    }
    capacitySlot.writeU32(0);
    blocksSlot.writeByteArray(new Uint8Array(64 * 4));
    const result = initializeIo();
    const capacity = capacitySlot.readU32();
    const entries = [];
    if (capacity <= 40) {
      for (let index = 0; index < capacity; index += 1) {
        entries.push(index + '=' + recordText(index));
      }
    } else {
      for (let index = 0; index < 35; index += 1) {
        entries.push(index + '=' + recordText(index));
      }
      for (let index = capacity - 4; index < capacity; index += 1) {
        entries.push(index + '=' + recordText(index));
      }
    }
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result +
        ' capacity=' + capacity + ' entries=' + entries.join(',');
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}


