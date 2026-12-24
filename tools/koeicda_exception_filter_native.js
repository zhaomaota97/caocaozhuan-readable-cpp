'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const base = Module.load(dllPath).base;
const keepAlive = [];
const thread = Memory.alloc(0x8c);
const records = base.add(0x8070);
const recordCountAddress = base.add(0x80f4);
const rangeFirstAddress = base.add(0x80e8);
const rangeCountAddress = base.add(0x80ec);
let current = null;
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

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

function handlerState() {
  return 'active=' + hex32(thread.add(0x58).readU32()) + ':fp=' +
      hex32(thread.add(0x5c).readU32()) + ';';
}

const oneHandler = new NativeCallback(signal => {
  trace += 'handler:' + hex32(signal) + ':' + handlerState();
  return 0;
}, 'uint', ['uint'], 'mscdecl');
const contextHandler = new NativeCallback((signal, context) => {
  trace += 'handler:' + hex32(signal) + ':' + hex32(context) + ':' +
      handlerState();
  return 0;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const unhandled = new NativeCallback(pointers => {
  trace += 'unhandled:' + hex32(pointers.toUInt32()) + ';';
  return current.unhandledResult;
}, 'int', ['pointer'], 'stdcall');
const getThread = new NativeCallback(() => thread, 'pointer', [], 'mscdecl');
keepAlive.push(oneHandler, contextHandler, unhandled, getThread);

replaceImport('KERNEL32.dll', 'UnhandledExceptionFilter', unhandled);
Interceptor.replace(base.add(0x15fe), getThread);
Interceptor.flush();

const filterException = new NativeFunction(
    base.add(0x21fd), 'int', ['uint', 'pointer'], 'mscdecl');
keepAlive.push(filterException);
const callbackOneValue = oneHandler.toUInt32();
const callbackContextValue = contextHandler.toUInt32();

function payloadState(value) {
  if (value === 0) return 'zero';
  if (value === callbackOneValue || value === callbackContextValue) {
    return 'callback';
  }
  return hex32(value);
}

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    for (let index = 0; index < 10; index += 1) {
      const record = records.add(index * 12);
      record.writeU32(0);
      record.add(4).writeU32(0);
      record.add(8).writeU32(0);
    }
    if (vector.recordPresent) {
      let payload = 0;
      if (vector.payloadMode === 'callback') {
        payload = vector.secondarySelector === 8 ? callbackContextValue
                                                 : callbackOneValue;
      } else if (vector.payloadMode === 'sentinel-five') {
        payload = 5;
      } else if (vector.payloadMode === 'sentinel-one') {
        payload = 1;
      }
      records.writeU32(vector.recordPrimary >>> 0);
      records.add(4).writeU32(vector.secondarySelector >>> 0);
      records.add(8).writeU32(payload);
      records.add(20).writeU32(0x22222222);
      records.add(32).writeU32(0x33333333);
    }
    recordCountAddress.writeU32(10);
    rangeFirstAddress.writeU32(vector.rangeFirst >>> 0);
    rangeCountAddress.writeU32(vector.rangeCount >>> 0);
    thread.add(0x54).writeU32(records.toUInt32());
    thread.add(0x58).writeU32(vector.activeInitial >>> 0);
    thread.add(0x5c).writeU32(vector.floatingInitial >>> 0);

    const result = filterException(
        vector.exceptionCode >>> 0, ptr(0x00400000));
    let payloads = '';
    for (let index = 0; index < 3; index += 1) {
      if (index !== 0) payloads += ',';
      payloads += payloadState(records.add(index * 12 + 8).readU32());
    }
    return 'name=' + vector.name + ' result=' + hex32(result) +
        ' trace=' + trace + ' active=' +
        hex32(thread.add(0x58).readU32()) + ' fp=' +
        hex32(thread.add(0x5c).readU32()) + ' range=' +
        hex32(rangeFirstAddress.readU32()) + ':' +
        hex32(rangeCountAddress.readU32()) + ' payloads=' + payloads;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
