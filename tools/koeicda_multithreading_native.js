'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
const recordBuffer = Memory.alloc(0x8C);
let current = null;
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function same(pointer, other) {
  return !pointer.isNull() && pointer.equals(other);
}

function functionLabel(pointer) {
  if (same(pointer, base.add(0x166F))) return 'release-thread-record';
  if (pointer.isNull()) return 'null';
  return hex32(pointer.toInt32() >>> 0);
}

const initializeLocks = new NativeCallback(() => {
  event('locks=' + hex32(current.lockInitResult));
  return current.lockInitResult | 0;
}, 'int', [], 'mscdecl');

const terminateThreadState = new NativeCallback(() => {
  const index = base.add(0x8038).readU32() >>> 0;
  event('terminate=' + hex32(index));
  base.add(0x8038).writeU32(0xFFFFFFFF);
}, 'void', [], 'mscdecl');

const loadModule = new NativeCallback(name => {
  const present = current.modulePresent !== 0;
  event('module=' + name.readUtf8String() + ':' +
        (present ? 'present' : 'absent'));
  return present ? ptr(0x70000000) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');

const flsAlloc = new NativeCallback(destructor => {
  event('fls-alloc:' + functionLabel(destructor));
  return current.indexResult >>> 0;
}, 'uint', ['pointer'], 'stdcall');

const flsGet = new NativeCallback(index => {
  event('fls-get:' + hex32(index));
  return recordBuffer;
}, 'pointer', ['uint'], 'stdcall');

const flsSet = new NativeCallback((index, value) => {
  event('fls-set:' + hex32(index) + ':' +
        (same(value, recordBuffer) ? 'record' : 'other'));
  return current.setResult | 0;
}, 'int', ['uint', 'pointer'], 'stdcall');

const flsFree = new NativeCallback(index => {
  event('fls-free:' + hex32(index));
}, 'void', ['uint'], 'stdcall');

const tlsAlloc = new NativeCallback(() => {
  event('fls-alloc-fallback');
  return current.indexResult >>> 0;
}, 'uint', [], 'stdcall');

const tlsGet = new NativeCallback(index => {
  event('fls-get-fallback:' + hex32(index));
  return recordBuffer;
}, 'pointer', ['uint'], 'stdcall');

const tlsSet = new NativeCallback((index, value) => {
  event('fls-set-fallback:' + hex32(index) + ':' +
        (same(value, recordBuffer) ? 'record' : 'other'));
  return current.setResult | 0;
}, 'int', ['uint', 'pointer'], 'stdcall');

const tlsFree = new NativeCallback(index => {
  event('fls-free-fallback:' + hex32(index));
}, 'void', ['uint'], 'stdcall');

const getProcAddress = new NativeCallback((_module, name) => {
  const procedure = name.readUtf8String();
  let result = ptr(0);
  if (procedure === 'FlsAlloc') result = ptr(flsAlloc);
  if (procedure === 'FlsGetValue' && current.getValuePresent !== 0) {
    result = ptr(flsGet);
  }
  if (procedure === 'FlsSetValue') result = ptr(flsSet);
  if (procedure === 'FlsFree') result = ptr(flsFree);
  event('resolve=' + procedure + ':' + flsLabel(result));
  return result;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

function flsLabel(pointer) {
  if (same(pointer, ptr(flsAlloc))) return 'fls-alloc';
  if (same(pointer, ptr(flsGet))) return 'fls-get';
  if (same(pointer, ptr(flsSet))) return 'fls-set';
  if (same(pointer, ptr(flsFree))) return 'fls-free';
  if (same(pointer, ptr(tlsAlloc))) return 'fls-alloc-fallback';
  if (same(pointer, ptr(tlsGet))) return 'fls-get-fallback';
  if (same(pointer, ptr(tlsSet))) return 'fls-set-fallback';
  if (same(pointer, ptr(tlsFree))) return 'fls-free-fallback';
  if (same(pointer, base.add(0x15C5))) return 'fls-alloc-fallback';
  if (pointer.isNull()) return 'null';
  return hex32(pointer.toInt32() >>> 0);
}

const allocateRecord = new NativeCallback((count, size) => {
  event('calloc=' + hex32(count) + ':' + hex32(size));
  recordBuffer.writeByteArray(new Array(0x8C).fill(0xA5));
  if (current.recordPresent === 0) return ptr(0);
  recordBuffer.writeByteArray(new Array(0x8C).fill(0));
  return recordBuffer;
}, 'pointer', ['uint', 'uint'], 'mscdecl');

const getCurrentThreadId = new NativeCallback(() => {
  event('thread-id');
  return 0x12345678;
}, 'uint', [], 'stdcall');

keepAlive.push(initializeLocks, terminateThreadState, loadModule, flsAlloc,
               flsGet, flsSet, flsFree, tlsAlloc, tlsGet, tlsSet, tlsFree,
               getProcAddress, allocateRecord, getCurrentThreadId);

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

replaceImport('KERNEL32.dll', 'GetModuleHandleA', loadModule);
replaceImport('KERNEL32.dll', 'GetProcAddress', getProcAddress);
replaceImport('KERNEL32.dll', 'GetCurrentThreadId', getCurrentThreadId);
replaceImport('KERNEL32.dll', 'TlsAlloc', tlsAlloc);
replaceImport('KERNEL32.dll', 'TlsGetValue', tlsGet);
replaceImport('KERNEL32.dll', 'TlsSetValue', tlsSet);
replaceImport('KERNEL32.dll', 'TlsFree', tlsFree);

Interceptor.replace(base.add(0x2681), initializeLocks);
Interceptor.replace(base.add(0x15CE), terminateThreadState);
Interceptor.replace(base.add(0x1945), allocateRecord);
Interceptor.flush();

const initializeMultithreading = new NativeFunction(
    base.add(0x17E5), 'int', [], 'mscdecl');
keepAlive.push(initializeMultithreading);

function recordHex() {
  const bytes = new Uint8Array(recordBuffer.readByteArray(0x8C));
  let result = '';
  for (const byte of bytes) result += byte.toString(16).padStart(2, '0');
  return result;
}

function slotsLabel() {
  return flsLabel(base.add(0x8964).readPointer()) + ':' +
      flsLabel(base.add(0x8968).readPointer()) + ':' +
      flsLabel(base.add(0x896C).readPointer()) + ':' +
      flsLabel(base.add(0x8970).readPointer());
}

function run(vector) {
  current = vector;
  trace = '';
  recordBuffer.writeByteArray(new Array(0x8C).fill(0xA5));
  base.add(0x8038).writeU32(0x11111111);
  base.add(0x8964).writePointer(flsAlloc);
  base.add(0x8968).writePointer(flsGet);
  base.add(0x896C).writePointer(flsSet);
  base.add(0x8970).writePointer(flsFree);

  const result = initializeMultithreading() | 0;
  let output = vector.name + '|' + trace;
  output += 'result=' + hex32(result) + ';';
  output += 'index=' + hex32(base.add(0x8038).readU32()) + ';';
  output += 'slots=' + slotsLabel() + ';';
  output += 'record=' + recordHex() + ';';
  return output;
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
