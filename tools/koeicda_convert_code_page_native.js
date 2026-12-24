'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const base = Module.load(dllPath).base;
const keepAlive = [];
let current = null;
let trace = '';
let allocatedPointer = null;
let allocatedSize = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(pointer, size) {
  if (size === 0) return '';
  const bytes = new Uint8Array(pointer.readByteArray(size));
  return Array.from(bytes, value => value.toString(16).padStart(2, '0'))
      .join('');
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

const getCpInfoSlot = findImport('KERNEL32.dll', 'GetCPInfo');
const multiByteSlot = findImport('KERNEL32.dll', 'MultiByteToWideChar');
const wideByteSlot = findImport('KERNEL32.dll', 'WideCharToMultiByte');
const getCpInfoOriginal = new NativeFunction(getCpInfoSlot.readPointer(),
    'int', ['uint', 'pointer'], 'stdcall');
const multiByteOriginal = new NativeFunction(multiByteSlot.readPointer(),
    'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');
const wideByteOriginal = new NativeFunction(wideByteSlot.readPointer(),
    'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer',
            'pointer'], 'stdcall');
keepAlive.push(getCpInfoOriginal, multiByteOriginal, wideByteOriginal);

const getCpInfoHook = new NativeCallback((codePage, information) => {
  const source = (codePage >>> 0) === current.sourceCodePage &&
      current.sourceCodePage !== current.destinationCodePage;
  const destination = (codePage >>> 0) === current.destinationCodePage &&
      current.sourceCodePage !== current.destinationCodePage;
  const result = getCpInfoOriginal(codePage, information);
  const forced = source ? current.cpSource : current.cpDest;
  trace += 'cp:' + hex32(codePage) + ':' + (result !== 0 && forced ? '1;' : '0;');
  return result !== 0 && forced ? 1 : 0;
}, 'int', ['uint', 'pointer'], 'stdcall');

const multiByteHook = new NativeCallback((codePage, flags, source, sourceLength,
    destination, destinationLength) => {
  const query = destination.isNull();
  const enabled = query ? current.mbQuery : current.mbConvert;
  let zero = 'q';
  if (!query && destinationLength > 0) {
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
  trace += 'mb:' + hex32(codePage) + ':' + hex32(flags) + ':' +
      sourceLength + ':' + destinationLength + ':' + zero + ';';
  return enabled ? multiByteOriginal(codePage, flags, source, sourceLength,
      destination, destinationLength) : 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int'], 'stdcall');

const wideByteHook = new NativeCallback((codePage, flags, source, sourceLength,
    destination, destinationLength, defaultCharacter, usedDefaultCharacter) => {
  const query = destination.isNull();
  const enabled = query ? current.wcQuery : current.wcOutput;
  trace += 'wc:' + hex32(codePage) + ':' + hex32(flags) + ':' +
      sourceLength + ':' + destinationLength + ':' + (query ? 'q;' : 'o;');
  return enabled ? wideByteOriginal(codePage, flags, source, sourceLength,
      destination, destinationLength, defaultCharacter,
      usedDefaultCharacter) : 0;
}, 'int', ['uint', 'uint', 'pointer', 'int', 'pointer', 'int', 'pointer',
           'pointer'], 'stdcall');

const callocHook = new NativeCallback((count, size) => {
  if (!current.calloc) {
    trace += 'calloc:' + (count >>> 0) + ':' + (size >>> 0) + ':0;';
    return ptr(0);
  }
  allocatedSize = (count >>> 0) * (size >>> 0);
  allocatedPointer = Memory.alloc(allocatedSize);
  allocatedPointer.writeByteArray(new Uint8Array(allocatedSize));
  trace += 'calloc:' + (count >>> 0) + ':' + (size >>> 0) + ':1;';
  return allocatedPointer;
}, 'pointer', ['uint', 'uint'], 'mscdecl');

const freeHook = new NativeCallback(memory => {
  trace += 'free:' +
      (!memory.isNull() && !allocatedPointer.isNull() &&
       memory.equals(allocatedPointer) ? 'owned;' : 'foreign;');
  if (!memory.isNull() && !allocatedPointer.isNull() &&
      memory.equals(allocatedPointer)) {
    allocatedPointer = null;
  }
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(getCpInfoHook, multiByteHook, wideByteHook, callocHook,
    freeHook);
replaceImport('KERNEL32.dll', 'GetCPInfo', getCpInfoHook);
replaceImport('KERNEL32.dll', 'MultiByteToWideChar', multiByteHook);
replaceImport('KERNEL32.dll', 'WideCharToMultiByte', wideByteHook);
Interceptor.replace(base.add(0x1945), callocHook);
Interceptor.replace(base.add(0x18d4), freeHook);
Interceptor.flush();

const convertCodePage = new NativeFunction(base.add(0x5a7c), 'pointer',
    ['uint', 'uint', 'pointer', 'pointer', 'pointer', 'int'], 'mscdecl');
keepAlive.push(convertCodePage);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    allocatedPointer = null;
    allocatedSize = 0;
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
    const length = Memory.alloc(4);
    length.writeU32(vector.length >>> 0);
    const result = convertCodePage(vector.sourceCodePage >>> 0,
        vector.destinationCodePage >>> 0, source, length,
        callerBuffer ? destination : ptr(0), vector.destinationCapacity | 0);
    let state = 'null';
    if (!result.isNull()) {
      state = callerBuffer && result.equals(destination) ? 'caller' : 'owned';
    }
    let row = 'name=' + vector.name + ' result=' + state + ' length=' +
        hex32(length.readU32()) + ' output=';
    if (state === 'owned' && allocatedSize !== 0) {
      row += hexBytes(result, allocatedSize);
    }
    row += ' destination=' + (callerBuffer
        ? hexBytes(destination, destinationSize) : '') + ' trace=' + trace;
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
