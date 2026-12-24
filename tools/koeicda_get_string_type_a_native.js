'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const base = Module.load(dllPath).base;
const keepAlive = [];
let current = null;
let trace = '';
let convertedPointer = null;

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

function hexBytes(pointer, size) {
  if (size === 0) return '';
  return Array.from(new Uint8Array(pointer.readByteArray(size)),
      value => value.toString(16).padStart(2, '0')).join('');
}

const getStringTypeW = new NativeCallback((informationType, source,
    sourceLength, characterTypes) => {
  trace += 'w:' + (informationType >>> 0) + ':' + sourceLength + ':' +
      hexBytes(source, sourceLength * 2) + ';';
  if (sourceLength === 1 && source.readU16() === 0) {
    if (!characterTypes.isNull()) characterTypes.writeU16(0x9999);
    return current.probeResult | 0;
  }
  if (!characterTypes.isNull()) characterTypes.writeU16(0x1234);
  return current.getWideResult | 0;
}, 'int', ['uint', 'pointer', 'int', 'pointer'], 'stdcall');

const getStringTypeA = new NativeCallback((locale, informationType, source,
    sourceLength, characterTypes) => {
  trace += 'a:' + (locale >>> 0) + ':' + (informationType >>> 0) + ':' +
      hexBytes(source, sourceLength) + ';';
  if (!characterTypes.isNull()) characterTypes.writeU16(0x2345);
  return current.getAnsiResult | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer'], 'stdcall');

const multiByte = new NativeCallback((codePage, flags, source, sourceLength,
    destination, destinationLength) => {
  const query = destination.isNull();
  let zero = 'q';
  if (!query) {
    zero = '1';
    const bytes = new Uint8Array(
        destination.readByteArray(destinationLength * 2));
    for (const value of bytes) {
      if (value !== 0) {
        zero = '0';
        break;
      }
    }
  }
  trace += 'mb:' + (codePage >>> 0) + ':' + (flags >>> 0) + ':' +
      sourceLength + ':' + destinationLength + ':' + zero + ';';
  if (query) return current.wideQuery | 0;
  const sourceCount = sourceLength < 0
      ? source.readUtf8String().length + 1 : sourceLength;
  const count = Math.min(destinationLength, sourceCount);
  for (let index = 0; index < count; index += 1) {
    destination.add(index * 2).writeU16(source.add(index).readU8());
  }
  return current.wideConvert | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const getLastError = new NativeCallback(
    () => current.lastError >>> 0, 'uint', [], 'stdcall');

const ansiCodePage = new NativeCallback(locale => {
  trace += 'ansi:' + (locale >>> 0) + ';';
  return current.ansiCodePage | 0;
}, 'int', ['uint'], 'mscdecl');

const convertCodePage = new NativeCallback((sourceCodePage,
    destinationCodePage, source, sourceLength, destination, capacity) => {
  let length = sourceLength.readU32() >>> 0;
  if (length === 0xffffffff) length = source.readUtf8String().length + 1;
  trace += 'convert:' + (sourceCodePage >>> 0) + ':' +
      (destinationCodePage >>> 0) + ':' + length + ':' +
      (destination.isNull() ? 'null;' : 'caller;');
  if (current.convertFailure) return ptr(0);
  if (!destination.isNull()) {
    for (let index = 0; index < length; index += 1) {
      destination.add(index).writeU8(
          (source.add(index).readU8() - 0x20) & 0xff);
    }
    return destination;
  }
  convertedPointer = Memory.alloc(length);
  for (let index = 0; index < length; index += 1) {
    convertedPointer.add(index).writeU8(
        (source.add(index).readU8() - 0x20) & 0xff);
  }
  sourceLength.writeU32(length);
  return convertedPointer;
}, 'pointer', ['uint', 'uint', 'pointer', 'pointer', 'pointer', 'int'],
   'mscdecl');

const freeMemory = new NativeCallback(memory => {
  trace += 'free:' +
      (!memory.isNull() && !convertedPointer.isNull() &&
       memory.equals(convertedPointer) ? 'converted;' : 'foreign;');
  if (!memory.isNull() && !convertedPointer.isNull() &&
      memory.equals(convertedPointer)) convertedPointer = null;
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(getStringTypeW, getStringTypeA, multiByte, getLastError,
    ansiCodePage, convertCodePage, freeMemory);
replaceImport('KERNEL32.dll', 'GetStringTypeW', getStringTypeW);
replaceImport('KERNEL32.dll', 'GetStringTypeA', getStringTypeA);
replaceImport('KERNEL32.dll', 'MultiByteToWideChar', multiByte);
replaceImport('KERNEL32.dll', 'GetLastError', getLastError);
Interceptor.replace(base.add(0x5a39), ansiCodePage);
Interceptor.replace(base.add(0x5a7c), convertCodePage);
Interceptor.replace(base.add(0x18d4), freeMemory);
Interceptor.flush();

const crtGetStringTypeA = new NativeFunction(base.add(0x4d88), 'int',
    ['uint', 'pointer', 'int', 'pointer', 'uint', 'uint', 'int'], 'mscdecl');
keepAlive.push(crtGetStringTypeA);
const modeAddress = base.add(0x8ca8);
const defaultLocaleAddress = base.add(0x8c90);
const defaultCodePageAddress = base.add(0x8ca0);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    convertedPointer = null;
    modeAddress.writeU32(vector.initialMode >>> 0);
    defaultLocaleAddress.writeU32(vector.defaultLocale >>> 0);
    defaultCodePageAddress.writeU32(vector.defaultCodePage >>> 0);
    const source = Memory.alloc(Math.max(vector.source.length + 1, 1));
    source.writeByteArray(new Uint8Array(vector.source));
    source.add(vector.source.length).writeU8(0);
    const callerTypes = Memory.alloc(2);
    callerTypes.writeU16(vector.initialTypes & 0xffff);
    const result = crtGetStringTypeA(vector.informationType >>> 0, source,
        vector.sourceLength | 0,
        vector.callerTypes ? callerTypes : ptr(0), vector.codePage >>> 0,
        vector.locale >>> 0, vector.invalidError);
    const types = callerTypes.readU16();
    return 'name=' + vector.name + ' result=' + result + ' mode=' +
        modeAddress.readU32() + ' types=' +
        (types >>> 0).toString(16).padStart(4, '0') + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
