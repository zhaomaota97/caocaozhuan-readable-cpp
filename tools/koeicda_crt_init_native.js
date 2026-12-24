'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let storedThreadRecord = ptr(0);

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

const record = Memory.alloc(0x8c);
const queryVersion = new NativeCallback(information => {
  trace += 'query:' + information.readU32() + ';';
  if (current.versionOk === 0) return 0;
  information.add(4).writeU32(current.major);
  information.add(8).writeU32(current.minor);
  information.add(12).writeU32(current.build);
  information.add(16).writeU32(current.platform);
  trace += 'query-ok;';
  return 1;
}, 'int', ['pointer'], 'stdcall');
const initializeHeap = new NativeCallback(flag => {
  trace += 'heap:' + (flag >>> 0) + ';';
  return current.heapOk;
}, 'int', ['int'], 'mscdecl');
const initializeMultithreading = new NativeCallback(() => {
  trace += 'mt;';
  return current.mtOk;
}, 'int', [], 'mscdecl');
const runtimeChecks = new NativeCallback(() => {
  trace += 'rtc;';
}, 'void', [], 'mscdecl');
const getCommandLine = new NativeCallback(() => {
  trace += 'command;';
  return ptr(0x11111111);
}, 'pointer', [], 'stdcall');
const getEnvironment = new NativeCallback(() => {
  trace += 'environment;';
  return ptr(0x22222222);
}, 'pointer', [], 'mscdecl');
const initializeIo = new NativeCallback(() => {
  trace += 'io;';
  return current.ioResult;
}, 'int', [], 'mscdecl');
const initializeArguments = new NativeCallback(() => {
  trace += 'args;';
  return current.argsResult;
}, 'int', [], 'mscdecl');
const initializeEnvironment = new NativeCallback(() => {
  trace += 'envp;';
  return current.envResult;
}, 'int', [], 'mscdecl');
const initializeC = new NativeCallback(mode => {
  trace += 'cinit:' + (mode >>> 0) + ';';
  return current.cinitResult;
}, 'int', ['int'], 'mscdecl');
const terminateIo = new NativeCallback(() => {
  trace += 'io-term;';
}, 'void', [], 'mscdecl');
const terminateMultithreading = new NativeCallback(() => {
  trace += 'mt-term;';
}, 'void', [], 'mscdecl');
const terminateHeap = new NativeCallback(() => {
  trace += 'heap-term;';
}, 'void', [], 'mscdecl');
const cleanupExit = new NativeCallback(() => {
  trace += 'cleanup;';
}, 'void', [], 'mscdecl');
const releaseCurrent = new NativeCallback(() => {
  trace += 'release-current;';
}, 'void', [], 'mscdecl');
const allocateThread = new NativeCallback((count, size) => {
  trace += 'alloc:' + (count >>> 0) + ':' + (size >>> 0) + ';';
  return current.allocateOk !== 0 ? record : ptr(0);
}, 'pointer', ['uint', 'uint'], 'mscdecl');
const freeThread = new NativeCallback(() => {
  trace += 'free-record;';
}, 'void', ['pointer'], 'mscdecl');
const initializeThread = new NativeCallback(data => {
  trace += 'init-thread;';
  data.add(8).writeU32(0x5a5a5a5a);
}, 'void', ['pointer'], 'mscdecl');
const setThreadValue = new NativeCallback((index, value) => {
  trace += 'set:' + (index >>> 0) + ';';
  if (current.setterOk === 0) return 0;
  storedThreadRecord = value;
  return 1;
}, 'int', ['uint', 'pointer'], 'stdcall');
const currentThreadId = new NativeCallback(() => {
  trace += 'thread-id;';
  return 0x12345678;
}, 'uint', [], 'stdcall');

keepAlive.push(queryVersion, initializeHeap, initializeMultithreading,
    runtimeChecks, getCommandLine, getEnvironment, initializeIo,
    initializeArguments, initializeEnvironment, initializeC, terminateIo,
    terminateMultithreading, terminateHeap, cleanupExit, releaseCurrent,
    allocateThread, freeThread, initializeThread, setThreadValue,
    currentThreadId, record);
replaceImport('KERNEL32.dll', 'GetVersionExA', queryVersion);
replaceImport('KERNEL32.dll', 'GetCommandLineA', getCommandLine);
replaceImport('KERNEL32.dll', 'GetCurrentThreadId', currentThreadId);
Interceptor.replace(base.add(0x20e3), initializeHeap);
Interceptor.replace(base.add(0x17e5), initializeMultithreading);
Interceptor.replace(base.add(0x2041), runtimeChecks);
Interceptor.replace(base.add(0x1f1f), getEnvironment);
Interceptor.replace(base.add(0x1a00), initializeIo);
Interceptor.replace(base.add(0x1e7d), initializeArguments);
Interceptor.replace(base.add(0x1c4a), initializeEnvironment);
Interceptor.replace(base.add(0x1478), initializeC);
Interceptor.replace(base.add(0x1bfe), terminateIo);
Interceptor.replace(base.add(0x15ce), terminateMultithreading);
Interceptor.replace(base.add(0x2134), terminateHeap);
Interceptor.replace(base.add(0x15b6), cleanupExit);
Interceptor.replace(base.add(0x17b6), releaseCurrent);
Interceptor.replace(base.add(0x1945), allocateThread);
Interceptor.replace(base.add(0x18d4), freeThread);
Interceptor.replace(base.add(0x15eb), initializeThread);
Interceptor.flush();

const initializeCrt = new NativeFunction(base.add(0x1186), 'int',
    ['pointer', 'uint', 'pointer'], 'stdcall');
keepAlive.push(initializeCrt);
const platformSlot = base.add(0x8920);
const majorSlot = base.add(0x892c);
const minorSlot = base.add(0x8930);
const buildSlot = base.add(0x8924);
const composedSlot = base.add(0x8928);
const commandSlot = base.add(0x9134);
const environmentSlot = base.add(0x890c);
const referenceSlot = base.add(0x8908);
const shutdownSlot = base.add(0x895c);
const tlsIndexSlot = base.add(0x8038);
const setterSlot = base.add(0x896c);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    storedThreadRecord = ptr(0);
    record.writeByteArray(new Uint8Array(0x8c));
    platformSlot.writeU32(0);
    majorSlot.writeU32(0);
    minorSlot.writeU32(0);
    buildSlot.writeU32(0);
    composedSlot.writeU32(0);
    commandSlot.writePointer(ptr(0));
    environmentSlot.writePointer(ptr(0));
    referenceSlot.writeS32(vector.referenceCount);
    shutdownSlot.writeU32(vector.shutdownStarted);
    tlsIndexSlot.writeU32(7);
    setterSlot.writePointer(setThreadValue);

    let result = 0;
    try {
      result = initializeCrt(ptr(0), vector.reason, ptr(0));
    } catch (error) {
      throw new Error('vector ' + vector.name + ' trace=' + trace + ': ' +
          (error.stack || String(error)));
    }
    const stored = storedThreadRecord.equals(record) ? 1 : 0;
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result +
        ' ref=' + referenceSlot.readS32() + ' shutdown=' +
        shutdownSlot.readU32() + ' platform=' + platformSlot.readU32() +
        ' major=' + majorSlot.readU32() + ' minor=' + minorSlot.readU32() +
        ' build=' + buildSlot.readU32() + ' composed=' +
        composedSlot.readU32() + ' command=' + commandSlot.readPointer().toUInt32() +
        ' environment=' + environmentSlot.readPointer().toUInt32() +
        ' tls=' + tlsIndexSlot.readU32() + ' record=' + record.readU32() +
        ':' + record.add(4).readU32() + ':' + record.add(8).readU32() +
        ' stored=' + stored;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
