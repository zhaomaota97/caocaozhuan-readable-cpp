'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const flsIndexSlot = base.add(0x9068);
const flsAllocSlot = base.add(0xa17c);
const flsGetSlot = base.add(0xa180);
const flsSetSlot = base.add(0xa184);
const flsFreeSlot = base.add(0xa188);
const loadLibrarySlot = base.add(0x7034);
const getProcAddressSlot = base.add(0x7030);
const currentThreadIdSlot = base.add(0x7018);
const tlsAllocSlot = base.add(0x7040);
const tlsFreeSlot = base.add(0x704c);
const tlsSetSlot = base.add(0x7050);
const tlsGetSlot = base.add(0x7054);
const recordBuffer = Memory.alloc(0x8c);
const keepAlive = [];
let current = null;
let trace = '';
let activeThreadId = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  if (Process.getCurrentThreadId() !== activeThreadId) return;
  trace += text + ';';
}

function same(pointer, other) {
  return !pointer.isNull() && pointer.equals(other);
}

function functionLabel(pointer) {
  if (same(pointer, base.add(0x1834))) return 'record-release';
  if (same(pointer, base.add(0x178a))) return 'tls-alloc';
  if (same(pointer, ptr(flsAlloc))) return 'fls-alloc';
  if (same(pointer, ptr(flsGet))) return 'fls-get';
  if (same(pointer, ptr(flsSet))) return 'fls-set';
  if (same(pointer, ptr(flsFree))) return 'fls-free';
  if (same(pointer, ptr(tlsAlloc))) return 'tls-alloc';
  if (same(pointer, ptr(tlsGet))) return 'tls-get';
  if (same(pointer, ptr(tlsSet))) return 'tls-set';
  if (same(pointer, ptr(tlsFree))) return 'tls-free';
  if (pointer.isNull()) return 'null';
  return hex32(pointer.toInt32() >>> 0);
}

const initializeLocks = new NativeCallback(() => {
  event('locks=' + hex32(current.lockResult));
  return current.lockResult >>> 0;
}, 'uint32', [], 'mscdecl');

const terminateThreadState = new NativeCallback(() => {
  event('terminate');
  flsIndexSlot.writeS32(-1);
}, 'void', [], 'mscdecl');

const loadLibrary = new NativeCallback(name => {
  const present = current.modulePresent !== 0;
  event('module=' + name.readUtf8String() + ':' +
        (present ? 'present' : 'absent'));
  return present ? ptr(0x70000000) : ptr(0);
}, 'pointer', ['pointer'], 'stdcall');

const getProcAddress = new NativeCallback((_module, name) => {
  const procedure = name.readUtf8String();
  let result = ptr(0);
  if (procedure === 'FlsAlloc') result = ptr(flsAlloc);
  if (procedure === 'FlsGetValue' && current.flsGetPresent !== 0) {
    result = ptr(flsGet);
  }
  if (procedure === 'FlsSetValue') result = ptr(flsSet);
  if (procedure === 'FlsFree') result = ptr(flsFree);
  event('resolve=' + procedure + ':' + functionLabel(result));
  return result;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const allocateRecord = new NativeCallback((count, size) => {
  event('calloc=' + hex32(count) + ':' + hex32(size));
  recordBuffer.writeByteArray(new Array(0x8c).fill(0xa5));
  if (current.recordPresent === 0) return ptr(0);
  recordBuffer.writeByteArray(new Array(0x8c).fill(0));
  return recordBuffer;
}, 'pointer', ['uint32', 'uint32'], 'mscdecl');

const getCurrentThreadId = new NativeCallback(() => {
  event('thread-id');
  return current.threadId >>> 0;
}, 'uint32', [], 'stdcall');

const flsAlloc = new NativeCallback(callback => {
  event('fls-alloc:' + functionLabel(callback));
  return current.indexResult >>> 0;
}, 'uint32', ['pointer'], 'stdcall');

const flsGet = new NativeCallback(index => {
  event('fls-get:' + hex32(index));
  return recordBuffer;
}, 'pointer', ['uint32'], 'stdcall');

const flsSet = new NativeCallback((index, value) => {
  event('fls-set:' + hex32(index) + ':' +
        (same(value, recordBuffer) ? 'record' : 'other'));
  return current.setSuccess !== 0 ? 1 : 0;
}, 'uint32', ['uint32', 'pointer'], 'stdcall');

const flsFree = new NativeCallback(index => {
  event('fls-free:' + hex32(index));
}, 'void', ['uint32'], 'stdcall');

const tlsAlloc = new NativeCallback(() => {
  event('tls-alloc');
  return current.indexResult >>> 0;
}, 'uint32', [], 'stdcall');

const tlsGet = new NativeCallback(index => {
  event('tls-get:' + hex32(index));
  return recordBuffer;
}, 'pointer', ['uint32'], 'stdcall');

const tlsSet = new NativeCallback((index, value) => {
  event('tls-set:' + hex32(index) + ':' +
        (same(value, recordBuffer) ? 'record' : 'other'));
  return current.setSuccess !== 0 ? 1 : 0;
}, 'uint32', ['uint32', 'pointer'], 'stdcall');

const tlsFree = new NativeCallback(index => {
  event('tls-free:' + hex32(index));
}, 'void', ['uint32'], 'stdcall');

keepAlive.push(initializeLocks, terminateThreadState, loadLibrary,
               getProcAddress, allocateRecord, getCurrentThreadId, flsAlloc,
               flsGet, flsSet, flsFree, tlsAlloc, tlsGet, tlsSet, tlsFree);

function replacePointer(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

function recordHex() {
  return Array.from(new Uint8Array(recordBuffer.readByteArray(0x8c)), byte =>
      byte.toString(16).padStart(2, '0')).join('');
}

const previousLoadLibrary = replacePointer(loadLibrarySlot, ptr(loadLibrary));
const previousGetProcAddress = replacePointer(
    getProcAddressSlot, ptr(getProcAddress));
const previousCurrentThreadId = replacePointer(
    currentThreadIdSlot, ptr(getCurrentThreadId));
const previousTlsAlloc = replacePointer(tlsAllocSlot, ptr(tlsAlloc));
const previousTlsFree = replacePointer(tlsFreeSlot, ptr(tlsFree));
const previousTlsSet = replacePointer(tlsSetSlot, ptr(tlsSet));
const previousTlsGet = replacePointer(tlsGetSlot, ptr(tlsGet));

function patchEntry(entryPoint, target) {
  Memory.protect(entryPoint, 5, 'rwx');
  const original = entryPoint.readByteArray(5);
  const displacement = ptr(target).toUInt32() - entryPoint.add(5).toUInt32();
  entryPoint.writeByteArray([
    0xe9,
    displacement & 0xff,
    (displacement >>> 8) & 0xff,
    (displacement >>> 16) & 0xff,
    (displacement >>> 24) & 0xff,
  ]);
  return original;
}

const patchedCalls = [
  [base.add(0x2841), initializeLocks],
  [base.add(0x1b0a), allocateRecord],
].map(entry => [entry[0], patchEntry(entry[0], entry[1])]);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    flsIndexSlot.writeS32(-1);
    recordBuffer.writeByteArray(new Array(0x8c).fill(0xa5));
    const initialFunctions = vector.preinstalledFls !== 0
        ? [ptr(flsAlloc), ptr(flsGet), ptr(flsSet), ptr(flsFree)]
        : [ptr(0), ptr(0), ptr(0), ptr(0)];
    flsAllocSlot.writePointer(initialFunctions[0]);
    flsGetSlot.writePointer(initialFunctions[1]);
    flsSetSlot.writePointer(initialFunctions[2]);
    flsFreeSlot.writePointer(initialFunctions[3]);

    activeThreadId = Process.getCurrentThreadId();
    const result = new NativeFunction(base.add(0x19aa), 'uint32', [],
                                      'mscdecl')();
    activeThreadId = 0;
    const slots = functionLabel(flsAllocSlot.readPointer()) + ':' +
        functionLabel(flsGetSlot.readPointer()) + ':' +
        functionLabel(flsSetSlot.readPointer()) + ':' +
        functionLabel(flsFreeSlot.readPointer());
    return vector.name + '|' + trace + 'result=' + hex32(result) +
        ';index=' + hex32(flsIndexSlot.readU32()) + ';slots=' + slots +
        ';record=' + recordHex() + ';';
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  for (const [callSite, original] of patchedCalls) {
    callSite.writeByteArray(original);
  }
  replacePointer(loadLibrarySlot, previousLoadLibrary);
  replacePointer(getProcAddressSlot, previousGetProcAddress);
  replacePointer(currentThreadIdSlot, previousCurrentThreadId);
  replacePointer(tlsAllocSlot, previousTlsAlloc);
  replacePointer(tlsFreeSlot, previousTlsFree);
  replacePointer(tlsSetSlot, previousTlsSet);
  replacePointer(tlsGetSlot, previousTlsGet);
}
