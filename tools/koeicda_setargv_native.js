'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let parseCalls = 0;
let allocation = null;

function parseHex(text) {
  const bytes = [];
  for (let index = 0; index < text.length; index += 2) {
    bytes.push(parseInt(text.substring(index, index + 2), 16));
  }
  return bytes;
}

function hexText(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) return result;
    result += value.toString(16).padStart(2, '0');
  }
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

const isLeadByte = new NativeFunction(
    Process.getModuleByName('kernel32.dll').getExportByName('IsDBCSLeadByte'),
    'int', ['uint8'], 'stdcall');
keepAlive.push(isLeadByte);
Memory.protect(base.add(0x8000), Process.pageSize, 'rw-');
for (let value = 0; value < 256; value += 1) {
  if (isLeadByte(value) !== 0) {
    const slot = base.add(0x8de1 + value);
    slot.writeU8(slot.readU8() | 4);
  }
}

const getModuleFileName = new NativeCallback((moduleHandle, path, capacity) => {
  trace += 'module:';
  trace += moduleHandle.isNull() ? 'null:' : 'other:';
  trace += (capacity >>> 0) + ';';
  const bytes = parseHex(current.moduleHex);
  const copied = Math.min(bytes.length, Math.max((capacity >>> 0) - 1, 0));
  path.writeByteArray(bytes.slice(0, copied));
  path.add(copied).writeU8(0);
  return copied;
}, 'uint', ['pointer', 'pointer', 'uint'], 'stdcall');

const allocate = new NativeCallback(size => {
  trace += 'alloc:' + (size >>> 0) + ';';
  if (!current.allocationAvailable) return ptr(0);
  allocation = Memory.alloc(Math.max(size >>> 0, 1));
  allocation.writeByteArray(new Array(Math.max(size >>> 0, 1)).fill(0xcd));
  keepAlive.push(allocation);
  return allocation;
}, 'pointer', ['uint'], 'mscdecl');

const initializeMultibyte = new NativeCallback(() => {
  trace += 'page:-3;';
  base.add(0x912c).writeU32(1);
  return 0;
}, 'uint', [], 'mscdecl');

keepAlive.push(getModuleFileName, allocate, initializeMultibyte);
replaceImport('KERNEL32.dll', 'GetModuleFileNameA', getModuleFileName);
Interceptor.replace(base.add(0x2f87), initializeMultibyte);
Interceptor.replace(base.add(0x3c92), allocate);
Interceptor.attach(base.add(0x1d11), {
  onEnter() {
    parseCalls += 1;
    trace += parseCalls === 1 ? 'measure;' : 'materialize;';
  },
});
Interceptor.flush();

const initializeArguments = new NativeFunction(
    base.add(0x1e7d), 'int', [], 'mscdecl');
keepAlive.push(initializeArguments);

const modulePathSlot = base.add(0x8950);
const argumentCountSlot = base.add(0x8934);
const argumentVectorSlot = base.add(0x8938);
const modulePathBuffer = base.add(0x8978);
const commandLineSlot = base.add(0x9134);
const multibyteSlot = base.add(0x912c);
const compatibilitySlot = base.add(0x8a7c);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    parseCalls = 0;
    allocation = null;

    let command = ptr(0);
    if (vector.commandMode !== 0) {
      const bytes = parseHex(vector.commandHex);
      command = Memory.alloc(Math.max(bytes.length + 1, 1));
      command.writeByteArray(bytes.concat([0]));
      keepAlive.push(command);
    }
    commandLineSlot.writePointer(command);
    multibyteSlot.writeU32(vector.multibyteInitialized >>> 0);
    compatibilitySlot.writeU8(0xa5);
    modulePathSlot.writePointer(ptr(0));
    argumentVectorSlot.writePointer(ptr(0));
    argumentCountSlot.writeS32(-1);
    modulePathBuffer.writeByteArray(new Array(0x104).fill(0x7f));

    const result = initializeArguments();
    const argumentVector = argumentVectorSlot.readPointer();
    let argv = 'null';
    if (!argumentVector.isNull()) {
      const values = [];
      for (let index = 0; ; index += 1) {
        const value = argumentVector.add(index * 4).readPointer();
        if (value.isNull()) break;
        values.push(value.sub(argumentVector).toInt32() + ':' + hexText(value));
      }
      argv = values.join(',') + ',null';
    }

    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result +
        ' mb=' + multibyteSlot.readU32() + ' app=' +
        compatibilitySlot.readU8() + ' module=' +
        (modulePathSlot.readPointer().equals(modulePathBuffer) ? 'fixed' :
         'other') + ':' + hexText(modulePathBuffer) + ' argv=' + argv +
        ' argc=' + argumentCountSlot.readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
