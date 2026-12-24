'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';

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

function hexString(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result;
}

const standardHandleHook = new NativeCallback(selector => {
  trace += 'std:' + (selector >>> 0) + ';';
  return 0x70000002;
}, 'uint', ['uint'], 'stdcall');

const writeFileHook = new NativeCallback((handle, bytes, count, written,
    overlapped) => {
  const part = bytes.readByteArray(count >>> 0);
  const hex = Array.from(new Uint8Array(part), value =>
    value.toString(16).padStart(2, '0')).join('');
  trace += 'write:' + (handle >>> 0) + ':' + hex + ';';
  if (!written.isNull()) written.writeU32(count >>> 0);
  trace += 'overlapped:' + (overlapped.isNull() ? '0;' : '1;');
  return current.writeResult;
}, 'int', ['uint', 'pointer', 'uint', 'pointer', 'pointer'], 'stdcall');

const moduleNameHook = new NativeCallback((moduleHandle, path, capacity) => {
  trace += 'module:' + (moduleHandle >>> 0) + ':' + (capacity >>> 0) + ';';
  if (current.path.length === 0) return 0;
  const count = Math.min(current.path.length, (capacity >>> 0) - 1);
  path.writeByteArray(new Uint8Array(current.path.slice(0, count)));
  path.add(count).writeU8(0);
  return count;
}, 'uint', ['uint', 'pointer', 'uint'], 'stdcall');

const messageBoxHook = new NativeCallback((text, caption, type) => {
  trace += 'box:' + hexString(text) + ':' + hexString(caption) + ':' +
      (type >>> 0) + ';';
  return current.messageBoxResult;
}, 'int', ['pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(standardHandleHook, writeFileHook, moduleNameHook,
    messageBoxHook);
replaceImport('KERNEL32.dll', 'GetStdHandle', standardHandleHook);
replaceImport('KERNEL32.dll', 'WriteFile', writeFileHook);
replaceImport('KERNEL32.dll', 'GetModuleFileNameA', moduleNameHook);
Interceptor.replace(base.add(0x4497), messageBoxHook);
Interceptor.flush();

const writeMessage = new NativeFunction(base.add(0x24d1), 'void', ['uint'],
    'mscdecl');
keepAlive.push(writeMessage);
const shutdownModeSlot = base.add(0x8914);
const diagnosticModeSlot = base.add(0x8918);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    shutdownModeSlot.writeU32(vector.shutdownMode);
    diagnosticModeSlot.writeU32(vector.diagnosticMode);
    writeMessage(vector.identifier);
    return 'name=' + vector.name + ' trace=' + trace + ' shutdown=' +
        shutdownModeSlot.readU32() + ' diagnostic=' +
        diagnosticModeSlot.readU32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
