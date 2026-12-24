'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const callbackStorage = Memory.alloc(3 * Process.pointerSize);
let events = '';
let exceptionResult = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

const notifyThread = new NativeCallback((payload, first, second) => {
  const value = payload.toUInt32();
  events += 'thread:' + hex32(value) + ':' + hex32(first) + ':' +
            hex32(second) + ';';
  return (0xABC00000 | (value & 0xffff)) >>> 0;
}, 'uint32', ['pointer', 'uint32', 'uint32'], 'mscdecl');

const handleException = new NativeCallback((code, record) => {
  events += 'exception:' + hex32(code) + ':' +
            hex32(record.toUInt32()) + ';';
  return exceptionResult >>> 0;
}, 'uint32', ['uint32', 'pointer'], 'mscdecl');

const callbackA = new NativeCallback(() => {
  events += 'callback-a;';
  return 0x11110001;
}, 'uint32', [], 'mscdecl');

const callbackB = new NativeCallback(() => {
  events += 'callback-b;';
  return 0x22220002;
}, 'uint32', [], 'mscdecl');

const keepAlive = [notifyThread, handleException, callbackA, callbackB];
Interceptor.replace(base.add(0x16a7), notifyThread);
Interceptor.replace(base.add(0x23bd), handleException);

const trampolines = new CModule(`
#include <stdint.h>

extern void callback_range_target(void);
extern void exception_code_target(void);

uint32_t invoke_callback_range(uint32_t begin, uint32_t end) {
  uint32_t result;
  __asm__ __volatile__(
    "movl %1, %%eax\\n"
    "movl %2, %%ecx\\n"
    "movl %%ecx, (%%esp)\\n"
    "call callback_range_target\\n"
    "movl %%eax, %0\\n"
    : "=m"(result) : "m"(begin), "m"(end)
    : "eax", "ecx", "edx", "memory");
  return result;
}

uint32_t translate_exception_code(uint32_t code) {
  uint32_t result;
  __asm__ __volatile__(
    "movl %1, %%eax\\n"
    "call exception_code_target\\n"
    "movl %%eax, %0\\n"
    : "=m"(result) : "m"(code)
    : "eax", "ecx", "edx", "memory");
  return result;
}
`, {
  callback_range_target: base.add(0x1625),
  exception_code_target: base.add(0x2c83)
});

const invokeCallbackRange = new NativeFunction(
    trampolines.invoke_callback_range, 'uint32', ['uint32', 'uint32'],
    'mscdecl');
const translateExceptionCode = new NativeFunction(
    trampolines.translate_exception_code, 'uint32', ['uint32'], 'mscdecl');

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'dispatchPayload') {
    return new NativeFunction(base.add(0x176a), 'uint32', ['pointer'],
                              'mscdecl')(ptr(parseHex(parts[1])));
  } else if (parts[0] === 'dispatchEmpty') {
    return new NativeFunction(base.add(0x177b), 'uint32', [],
                              'mscdecl')();
  } else if (parts[0] === 'callbackRange') {
    const count = parseHex(parts[1]);
    for (let index = 0; index < 3; ++index) {
      const kind = index < parts[2].length ? parts[2][index] : 'n';
      callbackStorage.add(index * Process.pointerSize).writePointer(
          kind === 'a' ? callbackA : kind === 'b' ? callbackB : NULL);
    }
    if (count > 0 && callbackStorage.readPointer().isNull()) {
      throw new Error('callback storage was not populated');
    }
    return invokeCallbackRange(
        callbackStorage.toUInt32(),
        callbackStorage.add(count * Process.pointerSize).toUInt32());
  } else if (parts[0] === 'classifyException') {
    exceptionResult = parseHex(parts[1]);
    return new NativeFunction(base.add(0x2521), 'uint32',
                              ['uint32', 'pointer'], 'mscdecl')(
        parseHex(parts[2]), ptr(parseHex(parts[3])));
  } else if (parts[0] === 'translateException') {
    return translateExceptionCode(parseHex(parts[1]));
  }
  throw new Error('unknown AutoDLL dispatch operation ' + operation);
}

try {
  const rows = vectors.map(vector => {
    try {
      events = '';
      exceptionResult = 0;
      callbackStorage.writeByteArray(new Uint8Array(3 * Process.pointerSize));
      let result = 0xffffffff;
      for (const operation of vector.operations.split(';')) {
        if (operation.length) result = execute(operation);
      }
      return vector.name + ' ' + hex32(result) + ' events=' + events;
    } catch (error) {
      throw new Error(vector.name + ': ' + (error.stack || String(error)));
    }
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Interceptor.revert(base.add(0x16a7));
  Interceptor.revert(base.add(0x23bd));
}
