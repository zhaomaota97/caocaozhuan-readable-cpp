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

const mapWide = new NativeCallback((locale, flags, source, sourceLength,
    destination, destinationLength) => {
  trace += 'mw:' + (locale >>> 0) + ':' + (flags >>> 0) + ':' +
      sourceLength + ':' + destinationLength + ':' +
      (destination.isNull() ? 'q;' : 'o;');
  if (sourceLength === 1 && source.readU16() === 0) {
    return current.probeResult | 0;
  }
  if (destination.isNull()) return current.mapWideQuery | 0;
  const count = Math.min(destinationLength, sourceLength);
  for (let index = 0; index < count; index += 1) {
    let value = source.add(index * 2).readU16();
    if (value >= 0x61 && value <= 0x7a) value -= 0x20;
    destination.add(index * 2).writeU16(value);
  }
  return current.mapWideOutput | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const mapAnsi = new NativeCallback((locale, flags, source, sourceLength,
    destination, destinationLength) => {
  trace += 'ma:' + (locale >>> 0) + ':' + (flags >>> 0) + ':' +
      sourceLength + ':' + destinationLength + ':' +
      (destination.isNull() ? 'q;' : 'o;');
  if (destination.isNull()) return current.mapAnsiQuery | 0;
  const count = Math.min(destinationLength, sourceLength);
  for (let index = 0; index < count; index += 1) {
    let value = source.add(index).readU8();
    if (value >= 0x61 && value <= 0x7a) value -= 0x20;
    destination.add(index).writeU8(value);
  }
  return current.mapAnsiOutput | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const multiByte = new NativeCallback((codePage, flags, source, sourceLength,
    destination, destinationLength) => {
  const query = destination.isNull();
  trace += 'mb:' + (codePage >>> 0) + ':' + (flags >>> 0) + ':' +
      sourceLength + ':' + destinationLength + ':' +
      (query ? 'q;' : 'o;');
  if (query) return current.wideQuery | 0;
  const count = Math.min(destinationLength, sourceLength);
  for (let index = 0; index < count; index += 1) {
    destination.add(index * 2).writeU16(source.add(index).readU8());
  }
  return current.wideConvert | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const wideByte = new NativeCallback((codePage, flags, source, sourceLength,
    destination, destinationLength) => {
  const query = destination.isNull();
  trace += 'wc:' + (codePage >>> 0) + ':' + (flags >>> 0) + ':' +
      sourceLength + ':' + destinationLength + ':' +
      (query ? 'q;' : 'o;');
  if (query) return current.wideByteOutput | 0;
  const count = Math.min(destinationLength, sourceLength);
  for (let index = 0; index < count; index += 1) {
    destination.add(index).writeU8(source.add(index * 2).readU16());
  }
  return current.wideByteOutput | 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer',
           'pointer'], 'stdcall');

const getLastError = new NativeCallback(
    () => current.lastError >>> 0, 'uint', [], 'stdcall');

const ansiCodePage = new NativeCallback(locale => {
  trace += 'ansi:' + (locale >>> 0) + ';';
  return current.ansiCodePage | 0;
}, 'int', ['uint'], 'mscdecl');

const convertCodePage = new NativeCallback((sourceCodePage,
    destinationCodePage, source, sourceLength, destination) => {
  const length = sourceLength.readU32() >>> 0;
  trace += 'cv:' + (sourceCodePage >>> 0) + ':' +
      (destinationCodePage >>> 0) + ':' + length + ':' +
      (destination.isNull() ? 'null;' : 'caller;');
  if (destination.isNull()) {
    if (current.convertedAllocationFailure) return ptr(0);
    convertedPointer = Memory.alloc(length);
    for (let index = 0; index < length; index += 1) {
      convertedPointer.add(index).writeU8(
          (source.add(index).readU8() - 0x20) & 0xff);
    }
    sourceLength.writeU32(length);
    return convertedPointer;
  }
  if (current.convertedOutputFailure) return ptr(0);
  for (let index = 0; index < length; index += 1) {
    destination.add(index).writeU8(
        (source.add(index).readU8() - 0x20) & 0xff);
  }
  return destination;
}, 'pointer', ['uint', 'uint', 'pointer', 'pointer', 'pointer', 'int'],
   'mscdecl');

const freeMemory = new NativeCallback(memory => {
  trace += 'free:' +
      (!memory.isNull() && !convertedPointer.isNull() &&
       memory.equals(convertedPointer) ? 'converted;' : 'foreign;');
  if (!memory.isNull() && !convertedPointer.isNull() &&
      memory.equals(convertedPointer)) convertedPointer = null;
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(mapWide, mapAnsi, multiByte, wideByte, getLastError,
    ansiCodePage, convertCodePage, freeMemory);
replaceImport('KERNEL32.dll', 'LCMapStringW', mapWide);
replaceImport('KERNEL32.dll', 'LCMapStringA', mapAnsi);
replaceImport('KERNEL32.dll', 'MultiByteToWideChar', multiByte);
replaceImport('KERNEL32.dll', 'WideCharToMultiByte', wideByte);
replaceImport('KERNEL32.dll', 'GetLastError', getLastError);
Interceptor.replace(base.add(0x5a39), ansiCodePage);
Interceptor.replace(base.add(0x5a7c), convertCodePage);
Interceptor.replace(base.add(0x18d4), freeMemory);
Interceptor.flush();

const crtMapString = new NativeFunction(base.add(0x4fd0), 'int',
    ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'uint', 'int'],
    'mscdecl');
keepAlive.push(crtMapString);
const modeAddress = base.add(0x8cd0);
const defaultLocaleAddress = base.add(0x8c90);
const defaultCodePageAddress = base.add(0x8ca0);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    convertedPointer = null;
    modeAddress.writeU32(vector.mode >>> 0);
    defaultLocaleAddress.writeU32(vector.defaultLocale >>> 0);
    defaultCodePageAddress.writeU32(vector.defaultCodePage >>> 0);
    const source = Memory.alloc(Math.max(vector.source.length + 1, 1));
    source.writeByteArray(new Uint8Array(vector.source));
    source.add(vector.source.length).writeU8(0);
    const callerBuffer = vector.destinationCapacity >= 0;
    const destinationSize = callerBuffer
        ? Math.max(vector.destinationCapacity + 16, 64) : 0;
    const destination = callerBuffer ? Memory.alloc(destinationSize)
                                    : ptr(0);
    if (callerBuffer) {
      destination.writeByteArray(new Uint8Array(destinationSize).fill(0xcc));
    }
    const sourceLength = Memory.alloc(4);
    sourceLength.writeU32(vector.sourceLength >>> 0);
    const result = crtMapString(vector.locale >>> 0, vector.flags >>> 0,
        source, vector.sourceLength | 0, callerBuffer ? destination : ptr(0),
        vector.destinationCapacity | 0, vector.codePage >>> 0,
        vector.invalidError | 0);
    return 'name=' + vector.name + ' result=' + result + ' mode=' +
        modeAddress.readU32() + ' length=' +
        (sourceLength.readU32() >>> 0).toString(16).padStart(8, '0') +
        ' destination=' +
        (callerBuffer ? hexBytes(destination, destinationSize) : '') +
        ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
