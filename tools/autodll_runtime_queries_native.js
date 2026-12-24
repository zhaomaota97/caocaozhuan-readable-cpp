'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const objectBuffer = Memory.alloc(0x60);
const recordBuffer = Memory.alloc(0x100);
let events = '';
let exceptionStatus = 0;
let recordOffset = 0xffffffff;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function writeDword(address, value) {
  base.add(address).writeU32(value >>> 0);
}

function readWord(memory, offset) {
  return memory.add(offset).readU32() >>> 0;
}

function writeWord(memory, offset, value) {
  memory.add(offset).writeU32(value >>> 0);
}

function offsetOfRecord(pointer) {
  return pointer.isNull() ? 0xffffffff
                          : pointer.sub(recordBuffer).toInt32() >>> 0;
}

function hashBytes(memory, size) {
  const bytes = new Uint8Array(memory.readByteArray(size));
  let hash = 2166136261;
  for (const byte of bytes) hash = Math.imul(hash ^ byte, 16777619) >>> 0;
  return hash;
}

function normalizedObjectHash() {
  const bytes = new Uint8Array(objectBuffer.readByteArray(0x60));
  const vtable = normalizedVtable();
  bytes[0x54] = vtable & 0xff;
  bytes[0x55] = (vtable >>> 8) & 0xff;
  bytes[0x56] = (vtable >>> 16) & 0xff;
  bytes[0x57] = (vtable >>> 24) & 0xff;
  let hash = 2166136261;
  for (const byte of bytes) hash = Math.imul(hash ^ byte, 16777619) >>> 0;
  return hash;
}

function normalizedVtable() {
  const value = readWord(objectBuffer, 0x54);
  return value === base.add(0x90a0).toUInt32()
             ? 0x000090a0
             : value;
}

const queryStatus = new NativeCallback(exceptionCode => {
  events += 'status-' + hex32(exceptionCode) + ';';
  return exceptionStatus;
}, 'uint32', ['uint32'], 'mscdecl');
const reportCookieFailure = new NativeCallback(() => {
  events += 'cookie-failure;';
}, 'void', [], 'mscdecl');
const acquireLock = new NativeCallback(index => {
  events += 'acquire-' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const leaveLock = new NativeCallback(index => {
  events += 'leave-' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const keepAlive = [queryStatus, reportCookieFailure, acquireLock, leaveLock];

const trampolines = new CModule(`
#include <stdint.h>

extern uint32_t query_status_target(uint32_t exception_code);

uint32_t invoke_query_status(void) {
  uint32_t exception_code;
  __asm__ __volatile__("movl %%edi, %0" : "=m"(exception_code));
  return query_status_target(exception_code);
}
`, { query_status_target: queryStatus });
const invokeQueryStatus = new NativeFunction(
    trampolines.invoke_query_status, 'uint32', [], 'mscdecl');

Interceptor.replace(base.add(0x2994), acquireLock);
Interceptor.replace(base.add(0x28df), leaveLock);
Interceptor.replace(base.add(0x29c5), invokeQueryStatus);
Interceptor.replace(base.add(0x4874), reportCookieFailure);

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'initializeObject') {
    new NativeFunction(base.add(0x17b0), 'void', ['pointer'], 'mscdecl')(
        objectBuffer);
    return 0xffffffff;
  } else if (parts[0] === 'setMode') {
    writeDword(0xa138, parseHex(parts[1]));
    writeDword(0xa144, parseHex(parts[2]));
    return 0xffffffff;
  } else if (parts[0] === 'selectMode') {
    return new NativeFunction(base.add(0x228e), 'uint32', [], 'mscdecl')();
  } else if (parts[0] === 'prepareRecords') {
    recordOffset = parseHex(parts[1]);
    writeDword(0xa5cc, parseHex(parts[2]));
    writeDword(0xa5d0,
               recordBuffer.add(recordOffset).toInt32() >>> 0);
    return 0xffffffff;
  } else if (parts[0] === 'setRecord') {
    const index = parseHex(parts[1]);
    writeWord(recordBuffer, recordOffset + index * 0x14 + 0x0c,
              parseHex(parts[2]));
    return 0xffffffff;
  } else if (parts[0] === 'findRecord') {
    recordOffset = offsetOfRecord(new NativeFunction(
        base.add(0x31ad), 'pointer', ['uint32'], 'mscdecl')(
        parseHex(parts[1])));
    return 0xffffffff;
  } else if (parts[0] === 'setExpectedCookie') {
    writeDword(0x9580, parseHex(parts[1]));
    return 0xffffffff;
  } else if (parts[0] === 'verifyCookie') {
    const cookie = ptr(parseHex(parts[1]));
    new NativeFunction(base.add(0x48a5), 'void', ['pointer'],
                       'thiscall')(cookie);
    return 0xffffffff;
  } else if (parts[0] === 'setExceptionStatus') {
    exceptionStatus = parseHex(parts[1]);
    return 0xffffffff;
  } else if (parts[0] === 'convertExceptionStatus') {
    return new NativeFunction(base.add(0x2aa5), 'uint32', ['uint32'],
                              'mscdecl')(parseHex(parts[1]));
  } else if (parts[0] === 'protectedExceptionStatus') {
    return new NativeFunction(base.add(0x2a6d), 'uint32', ['uint32'],
                              'mscdecl')(parseHex(parts[1]));
  }
  throw new Error('unknown AutoDLL query operation ' + operation);
}

try {
  const rows = vectors.map(vector => {
    objectBuffer.writeByteArray(new Uint8Array(0x60).fill(0x5a));
    recordBuffer.writeByteArray(new Uint8Array(0x100).fill(0x5a));
    events = '';
    exceptionStatus = 0;
    recordOffset = 0xffffffff;
    writeDword(0xa138, 0);
    writeDword(0xa144, 0);
    writeDword(0xa5cc, 0);
    writeDword(0xa5d0, 0);
    writeDword(0x9580, 0);
    let result = 0xffffffff;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) result = execute(operation);
    }
    const row = vector.name + ' ' + hex32(result) + ' events=' + events +
        ' object=' + hex32(normalizedObjectHash()) + ':' +
        hex32(readWord(objectBuffer, 0x14)) + ':' +
        hex32(normalizedVtable()) + ':' +
        hex32(readWord(objectBuffer, 0x5c)) +
        ' records=' + hex32(base.add(0xa5cc).readU32()) + ':' +
        hex32(recordOffset);
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Interceptor.revert(base.add(0x2994));
  Interceptor.revert(base.add(0x28df));
  Interceptor.revert(base.add(0x29c5));
  Interceptor.revert(base.add(0x4874));
}
