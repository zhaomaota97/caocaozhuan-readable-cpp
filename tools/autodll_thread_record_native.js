'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const tlsIndexSlot = base.add(0x9068);
const lastErrorGetSlot = base.add(0x7048);
const lastErrorSetSlot = base.add(0x7044);
const tlsGetSlot = base.add(0xa180);
const tlsSetSlot = base.add(0xa184);
const threadIdSlot = base.add(0x7018);
const existingStorage = Memory.alloc(0x8c);
const allocatedStorage = Memory.alloc(0x8c);
let events = '';
let existingHit = false;
let allocationSucceeds = false;
let installationSucceeds = false;
let savedError = 0;
let currentThreadId = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function pointerTag(pointer) {
  if (pointer.equals(existingStorage)) return 'existing';
  if (pointer.equals(allocatedStorage)) return 'allocated';
  if (pointer.isNull()) return 'null';
  return 'other';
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

const getLastError = new NativeCallback(() => {
  events += 'last-error-get:' + hex32(savedError) + ';';
  return savedError;
}, 'uint32', [], 'stdcall');
const getTlsValue = new NativeCallback(index => {
  events += 'tls-get:' + hex32(index) + ':' +
            (existingHit ? 'hit' : 'miss') + ';';
  return existingHit ? existingStorage : ptr(0);
}, 'pointer', ['uint32'], 'stdcall');
const callocRecord = new NativeCallback((count, size) => {
  events += 'calloc:' + hex32(count) + ':' + hex32(size) + ':';
  if (!allocationSucceeds) {
    events += 'null;';
    return ptr(0);
  }
  events += 'allocated;';
  return allocatedStorage;
}, 'pointer', ['uint32', 'uint32'], 'mscdecl');
const runtimeError = new NativeCallback(message => {
  events += 'runtime-error:' + hex32(message) + ';';
}, 'void', ['uint32'], 'mscdecl');
const setTlsValue = new NativeCallback((index, value) => {
  const result = installationSucceeds ? 1 : 0;
  events += 'tls-set:' + hex32(index) + ':' + pointerTag(value) + ':' +
            hex32(result) + ';';
  return result;
}, 'uint32', ['uint32', 'pointer'], 'stdcall');
const getCurrentThreadId = new NativeCallback(() => {
  events += 'thread-id:' + hex32(currentThreadId) + ';';
  return currentThreadId;
}, 'uint32', [], 'stdcall');
const setLastError = new NativeCallback(error => {
  events += 'last-error-set:' + hex32(error) + ';';
}, 'void', ['uint32'], 'stdcall');

const keepAlive = [getLastError, getTlsValue, callocRecord, runtimeError,
                   setTlsValue, getCurrentThreadId, setLastError];
const previousLastErrorGet = replaceSlot(lastErrorGetSlot, getLastError);
const previousLastErrorSet = replaceSlot(lastErrorSetSlot, setLastError);
const previousTlsGet = replaceSlot(tlsGetSlot, getTlsValue);
const previousTlsSet = replaceSlot(tlsSetSlot, setTlsValue);
const previousThreadId = replaceSlot(threadIdSlot, getCurrentThreadId);

const callocTarget = base.add(0x1b0a);
const runtimeErrorTarget = base.add(0x15b0);
const originalCalloc = replaceEntry(callocTarget, callocRecord);
const originalRuntimeError = replaceEntry(runtimeErrorTarget, runtimeError);
const getRecord = new NativeFunction(
    base.add(0x17c3), 'pointer', [], 'mscdecl');

function fill(pointer, value) {
  const bytes = new Uint8Array(0x8c);
  bytes.fill(value);
  pointer.writeByteArray(bytes);
}

try {
  const rows = vectors.map(vector => {
    events = '';
    existingHit = vector.existing === 'hit';
    allocationSucceeds = vector.allocation === 'success';
    installationSucceeds = vector.installation === 'success';
    savedError = parseHex(vector.saved_error);
    currentThreadId = parseHex(vector.thread_id);
    const prefill = parseInt(vector.prefill, 16);
    fill(existingStorage, prefill);
    fill(allocatedStorage, prefill);
    tlsIndexSlot.writeU32(parseHex(vector.tls_index));

    const result = getRecord();
    let row = vector.name + ' return=' + pointerTag(result) +
              ' events=' + events;
    if (!result.isNull()) {
      row += ' record=' + hex32(result.readU32()) + ':' +
             hex32(result.add(4).readU32()) + ':' +
             hex32(result.add(0x14).readU32()) + ':' +
             hex32(result.add(0x54).readPointer().toUInt32()) + ':' +
             hex32(result.add(8).readU8()) + ':' +
             hex32(result.add(0x58).readU8());
    }
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Memory.protect(callocTarget, Process.pageSize, 'rwx');
  callocTarget.writeByteArray(originalCalloc);
  Memory.protect(runtimeErrorTarget, Process.pageSize, 'rwx');
  runtimeErrorTarget.writeByteArray(originalRuntimeError);
  replaceSlot(lastErrorGetSlot, previousLastErrorGet);
  replaceSlot(lastErrorSetSlot, previousLastErrorSet);
  replaceSlot(tlsGetSlot, previousTlsGet);
  replaceSlot(tlsSetSlot, previousTlsSet);
  replaceSlot(threadIdSlot, previousThreadId);
}
