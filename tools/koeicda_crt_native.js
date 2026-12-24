'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let events = '';
let returns = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function addEvent(value) {
  events += value + ';';
}

function addReturn(value) {
  if (returns.length) returns += ',';
  returns += value;
}

const threadData = Memory.alloc(0x58);
const lock = new NativeCallback(number => {
  addEvent('lock:' + hex32(number));
}, 'void', ['int'], 'mscdecl');
const unlock = new NativeCallback(number => {
  addEvent('unlock:' + hex32(number));
}, 'void', ['int'], 'mscdecl');
const exit = new NativeCallback((code, terminateQuickly, retainCaller) => {
  addEvent('exit:' + hex32(code) + ':' + hex32(terminateQuickly) + ':' +
           hex32(retainCaller));
}, 'void', ['int', 'int', 'int'], 'mscdecl');
const getThreadData = new NativeCallback(() => {
  addEvent('getptd');
  return threadData;
}, 'pointer', [], 'mscdecl');
keepAlive.push(lock, unlock, exit, getThreadData);

Interceptor.replace(base.add(0x27d4), lock);
Interceptor.replace(base.add(0x271f), unlock);
Interceptor.replace(base.add(0x14e2), exit);
Interceptor.replace(base.add(0x15fe), getThreadData);

const acquireFileIoLock = new NativeFunction(
    base.add(0x144e), 'void', [], 'mscdecl');
const releaseFileIoLock = new NativeFunction(
    base.add(0x1457), 'void', [], 'mscdecl');
const exitWithCode = new NativeFunction(
    base.add(0x15a5), 'void', ['int'], 'mscdecl');
const closeRuntimeAndExit = new NativeFunction(
    base.add(0x15b6), 'void', [], 'mscdecl');
const initializeThreadData = new NativeFunction(
    base.add(0x15eb), 'void', ['pointer'], 'mscdecl');
const releaseLock13 = new NativeFunction(
    base.add(0x17a1), 'void', [], 'mscdecl');
const releaseLock12 = new NativeFunction(
    base.add(0x17ad), 'void', [], 'mscdecl');
const releaseHeapAfterFree = new NativeFunction(
    base.add(0x1927), 'void', [], 'mscdecl');
const releaseHeapAfterCalloc = new NativeFunction(
    base.add(0x19ef), 'void', [], 'mscdecl');
const releaseHeapAfterMalloc = new NativeFunction(
    base.add(0x3c5d), 'void', [], 'mscdecl');
const releaseHeapAfterReallocation = new NativeFunction(
    base.add(0x4864), 'void', [], 'mscdecl');
const releaseHeapAfterReallocationCommit = new NativeFunction(
    base.add(0x4916), 'void', [], 'mscdecl');
const threadErrorNumber = new NativeFunction(
    base.add(0x46f3), 'pointer', [], 'mscdecl');
keepAlive.push(acquireFileIoLock, releaseFileIoLock, exitWithCode,
               closeRuntimeAndExit, initializeThreadData, releaseLock13,
               releaseLock12, releaseHeapAfterFree, releaseHeapAfterCalloc,
               releaseHeapAfterMalloc, releaseHeapAfterReallocation,
               releaseHeapAfterReallocationCommit, threadErrorNumber);

try {
  const rows = vectors.map(vector => {
    events = '';
    returns = '';
    for (let offset = 0; offset < 0x58; offset += 1) {
      threadData.add(offset).writeU8(0);
    }
    threadData.add(8).writeU32(vector.initialError >>> 0);

    for (const operation of vector.operations.split(';')) {
      if (!operation.length) continue;
      if (operation === 'lock8') {
        acquireFileIoLock();
      } else if (operation === 'unlock8') {
        releaseFileIoLock();
      } else if (operation.startsWith('exit:')) {
        exitWithCode(parseInt(operation.slice(5), 10));
      } else if (operation === 'cexit') {
        closeRuntimeAndExit();
      } else if (operation === 'initptd') {
        initializeThreadData(threadData);
      } else if (operation === 'unlock13') {
        releaseLock13();
      } else if (operation === 'unlock12') {
        releaseLock12();
      } else if (operation === 'unlockHeapFree') {
        releaseHeapAfterFree();
      } else if (operation === 'unlockHeapCalloc') {
        releaseHeapAfterCalloc();
      } else if (operation === 'unlockHeapMalloc') {
        releaseHeapAfterMalloc();
      } else if (operation === 'unlockHeapReallocation') {
        releaseHeapAfterReallocation();
      } else if (operation === 'unlockHeapReallocationCommit') {
        releaseHeapAfterReallocationCommit();
      } else if (operation === 'errno') {
        addReturn(threadErrorNumber().equals(threadData.add(8)) ?
                  'ptr+8' : 'ptr-mismatch');
      } else {
        throw new Error('unknown operation: ' + operation);
      }
    }

    return vector.name + ' returns=' +
        (returns.length ? returns : '-') + ' events=' + events +
        ' state=error:' + hex32(threadData.add(8).readU32()) +
        ',seed:' + hex32(threadData.add(0x14).readU32()) +
        ',init:' + hex32(threadData.add(0x54).readU32());
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
