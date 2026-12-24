'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let queryCount = 0;
let stackAddress = 0;
let allocationBase = 0;
let reservedLimit = 0;
let targetPage = 0;
let queriedBase = 0;
let pageSize = 0x1000;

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

const virtualQuery = new NativeCallback((address, information, length) => {
  queryCount += 1;
  trace += queryCount === 1 ? 'query1;' : 'query2;';
  if (queryCount === 1 && current.query1Result === 0) return 0;
  if (queryCount !== 1 && current.query2Result === 0) return 0;
  const queryAddress = address.toUInt32() >>> 0;
  if (queryCount === 1) {
    stackAddress = queryAddress;
    allocationBase = (queryAddress - current.allocationOffsetPages * pageSize)
        >>> 0;
    targetPage = (((~(pageSize - 1)) & stackAddress) >>> 0) - pageSize;
    targetPage >>>= 0;
    const reservedPages = current.mode === 1 ? 17 : 2;
    reservedLimit = (allocationBase + reservedPages * pageSize) >>> 0;
  }
  queriedBase = (queryAddress - current.baseOffsetPages * pageSize) >>> 0;
  information.writePointer(ptr(queriedBase));
  information.add(4).writePointer(ptr(allocationBase));
  information.add(8).writeU32(0);
  information.add(12).writeU32((current.regionPages * pageSize) >>> 0);
  information.add(16).writeU32(current.state >>> 0);
  information.add(20).writeU32(current.protect >>> 0);
  information.add(24).writeU32(0x20000);
  return length >>> 0;
}, 'uint', ['pointer', 'pointer', 'uint'], 'stdcall');

const getSystemInfo = new NativeCallback(information => {
  trace += 'system;';
  information.writeByteArray(new Array(0x24).fill(0));
  information.add(4).writeU32(pageSize >>> 0);
}, 'void', ['pointer'], 'stdcall');

const virtualAllocate = new NativeCallback((address, size, type, protection) => {
  trace += 'alloc:';
  const value = address.toUInt32() >>> 0;
  trace += value === allocationBase ? 'base;' :
      value === queriedBase ? 'base;' :
      value === reservedLimit ? 'reserved;' : 'other;';
  trace += (size >>> 0) + ':' + (type >>> 0) + ':' +
      (protection >>> 0) + ';';
  return address;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');

const virtualProtect = new NativeCallback(
    (address, size, protection, oldProtection) => {
  trace += 'protect:';
  const value = address.toUInt32() >>> 0;
  trace += value === targetPage ? 'target;' :
      value === queriedBase ? 'base;' :
      value === reservedLimit ? 'reserved;' : 'other;';
  trace += (size >>> 0) + ':' + (protection >>> 0) + ';';
  oldProtection.writeU32(0xfeedface);
  return current.protectResult;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');

keepAlive.push(virtualQuery, getSystemInfo, virtualAllocate, virtualProtect);
replaceImport('KERNEL32.dll', 'VirtualQuery', virtualQuery);
replaceImport('KERNEL32.dll', 'GetSystemInfo', getSystemInfo);
replaceImport('KERNEL32.dll', 'VirtualAlloc', virtualAllocate);
replaceImport('KERNEL32.dll', 'VirtualProtect', virtualProtect);
Interceptor.flush();

const resetGuard = new NativeFunction(base.add(0x58ce), 'int', [], 'mscdecl');
keepAlive.push(resetGuard);
const heapType = base.add(0x8920);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    queryCount = 0;
    stackAddress = 0;
    allocationBase = 0;
    reservedLimit = 0;
    targetPage = 0;
    queriedBase = 0;
    heapType.writeU32(vector.mode >>> 0);
    const result = resetGuard();
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
