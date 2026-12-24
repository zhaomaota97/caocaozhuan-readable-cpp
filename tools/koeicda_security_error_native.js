'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let message = '';
let exitCode = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function hexBytes(value) {
  let result = '';
  for (let index = 0; index < value.length; index += 1) {
    result += (value.charCodeAt(index) & 0xFF).toString(16).padStart(2, '0');
  }
  return result;
}

function event(text) {
  trace += text + ';';
}

function selectedPath(mode) {
  if (mode === 'short') return 'C:\\game\\Ekd5.exe';
  if (mode === 'boundary') return 'b'.repeat(49);
  if (mode === 'long') {
    return 'C:\\a-very-long-directory-name\\another-long-directory\\Ekd5.exe';
  }
  return '';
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

const customHandler = new NativeCallback((code, argument) => {
  event('handler=' + hex32(code) + ':' + hex32(argument));
}, 'void', ['uint', 'uint'], 'mscdecl');

const getModuleFileName = new NativeCallback((moduleHandle, path, capacity) => {
  event('module=' + hex32(moduleHandle.toInt32() >>> 0) + ':' +
        hex32(capacity));
  path.writeUtf8String('');
  if (current.pathCase === 'missing') return 0;
  const value = selectedPath(current.pathCase);
  path.writeUtf8String(value);
  return value.length;
}, 'uint', ['pointer', 'pointer', 'uint'], 'stdcall');

const messageBox = new NativeCallback((text, caption, type) => {
  message = text.readUtf8String();
  event('box=' + caption.readUtf8String() + ':' + hex32(type));
  return 1;
}, 'int', ['pointer', 'pointer', 'uint'], 'mscdecl');

const exitProcess = new NativeCallback(code => {
  exitCode = code >>> 0;
  event('exit=' + hex32(exitCode));
  send({done: true, rows: [formatOutput()]});
}, 'void', ['int'], 'mscdecl');

keepAlive.push(customHandler, getModuleFileName, messageBox, exitProcess);
replaceImport('KERNEL32.dll', 'GetModuleFileNameA', getModuleFileName);
Interceptor.replace(base.add(0x4497), messageBox);
Interceptor.replace(base.add(0x15A5), exitProcess);
Interceptor.flush();

function formatOutput() {
  let output = current.name + '|' + trace;
  output += 'message=' + hexBytes(message) + ';';
  output += 'exit-code=' + hex32(exitCode) + ';';
  return output;
}

function run(vector) {
  current = vector;
  trace = '';
  message = '';
  exitCode = 0;
  base.add(0x8CD4).writePointer(
      vector.handlerPresent !== 0 ? ptr(customHandler) : ptr(0));
}

try {
  run(vectors[0]);
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
