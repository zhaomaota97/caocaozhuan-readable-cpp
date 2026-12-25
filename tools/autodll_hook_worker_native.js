'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const enabledSlot = base.add(0x9039);
const moduleSlot = base.add(0x9940);
const hookSlot = base.add(0x9944);
const activeSlot = base.add(0x9948);
const shutdownSlot = base.add(0x9949);
const delaySlot = base.add(0x9034);
const threadIdSlot = base.add(0x7018);
const hookSlotImport = base.add(0x70fc);
const createThreadSlot = base.add(0x7014);
const closeHandleSlot = base.add(0x7010);
const exitThreadSlot = base.add(0x7008);
const sleepSlot = base.add(0x700c);
const findWindowSlot = base.add(0x7100);
const postMessageSlot = base.add(0x7104);
const callNextHookSlot = base.add(0x7108);
const workerExitReturn = base.add(0x11f1);
// DllMain starts the real worker as soon as Module.load returns. Stop that
// process-wide instance before replacing imports for deterministic probes.
shutdownSlot.writeU8(1);
Thread.sleep(0.05);
let trace = '';
let recording = false;
let hookResult = 0;
let threadResult = 0;
let expectThreadId = false;
let expectHook = false;
let expectThread = false;
let expectClose = false;
let recoveredTrace = '';
let recoveredSleepLimit = 0;
let recoveredSleepCount = 0;
let recoveredWindow = 0;

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const getThreadId = new NativeCallback(() => {
  if (recording && expectThreadId) {
    trace += 'thread-id;';
    expectThreadId = false;
  }
  return 0x1234;
}, 'uint32', [], 'stdcall');
const setHook = new NativeCallback((type, callback, moduleHandle, threadId) => {
  if (recording && expectHook) {
    const callbackName = callback.sub(base).equals(ptr(0x1130)) ?
                         'cbt' : 'other';
    trace += 'hook:' + type + ':' + callbackName + ':' +
             moduleHandle.toUInt32() + ':' + (threadId >>> 0) + ';';
    expectHook = false;
    expectThread = hookResult !== 0;
  }
  return ptr(hookResult);
}, 'pointer', ['int', 'pointer', 'pointer', 'uint32'], 'stdcall');
const createThread = new NativeCallback((
    attributes, stackSize, start, parameter, flags, threadId) => {
  if (recording && expectThread) {
    const startName = start.sub(base).equals(ptr(0x1180)) ?
                      'worker' : 'other';
    trace += 'thread:' + (attributes.isNull() ? 'null:' : 'nonnull:') +
             stackSize.toUInt32() + ':' + startName + ':' +
             (parameter.isNull() ? 'null:' : 'nonnull:') + (flags >>> 0) +
             ':' + (threadId.isNull() ? 'null;' : 'nonnull;');
    expectThread = false;
    expectClose = threadResult !== 0;
  }
  return ptr(threadResult);
}, 'pointer', ['pointer', 'pointer', 'pointer', 'pointer', 'uint32',
               'pointer'], 'stdcall');
const closeHandle = new NativeCallback(handle => {
  if (recording && expectClose) {
    trace += 'close:' + handle.toUInt32() + ';';
    expectClose = false;
  }
  return 1;
}, 'uint32', ['pointer'], 'stdcall');

const recoveredCallNext = new NativeCallback((
    hook, code, wParam, lParam) => {
  recoveredTrace += 'next:' + hook.toUInt32() + ':' + code + ':' +
                    wParam.toUInt32() + ':' + lParam.toInt32() + ';';
  return ptr(100 + code);
}, 'pointer', ['pointer', 'int', 'pointer', 'pointer'], 'stdcall');
const recoveredSleep = new NativeCallback(milliseconds => {
  recoveredTrace += 'sleep:' + (milliseconds >>> 0) + ';';
  ++recoveredSleepCount;
  if (recoveredSleepCount === recoveredSleepLimit) {
    shutdownSlot.writeU8(1);
  }
}, 'void', ['uint32'], 'stdcall');
const recoveredFindWindow = new NativeCallback((className, title) => {
  const expected = [0xc8, 0xfd, 0xb9, 0xfa, 0xd6, 0xbe,
                    0xb2, 0xdc, 0xb2, 0xd9, 0xb4, 0xab];
  const bytes = new Uint8Array(className.readByteArray(expected.length));
  let matches = !className.isNull() && title.isNull();
  for (let index = 0; matches && index < expected.length; ++index) {
    matches = bytes[index] === expected[index];
  }
  recoveredTrace += matches ? 'find; ' : 'find-bad; ';
  return ptr(recoveredWindow);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const recoveredPostMessage = new NativeCallback((
    window, message, wParam, lParam) => {
  recoveredTrace += 'post:' + window.toUInt32() + ':' + (message >>> 0) +
                    ':' + wParam.toUInt32() + ':' + lParam.toInt32() + ';';
  return 1;
}, 'uint32', ['pointer', 'uint32', 'pointer', 'pointer'], 'stdcall');
const recoveredExitThread = new NativeCallback(code => {
  recoveredTrace += 'exit:' + (code >>> 0) + ';';
}, 'void', ['uint32'], 'stdcall');

const keepAlive = [getThreadId, setHook, createThread, closeHandle,
                   recoveredCallNext, recoveredSleep, recoveredFindWindow,
                   recoveredPostMessage, recoveredExitThread];
const previousThreadId = replaceSlot(threadIdSlot, getThreadId);
const previousHook = replaceSlot(hookSlotImport, setHook);
const previousCreate = replaceSlot(createThreadSlot, createThread);
const previousClose = replaceSlot(closeHandleSlot, closeHandle);
const previousCallNext = replaceSlot(callNextHookSlot, recoveredCallNext);
const previousExitThread = replaceSlot(exitThreadSlot, recoveredExitThread);
const previousSleep = replaceSlot(sleepSlot, recoveredSleep);
const previousFindWindow = replaceSlot(findWindowSlot, recoveredFindWindow);
const previousPostMessage = replaceSlot(postMessageSlot, recoveredPostMessage);
Memory.protect(workerExitReturn, 1, 'rwx');
const previousWorkerExitReturn = workerExitReturn.readU8();
workerExitReturn.writeU8(0xc3);

function runCallbackProbe() {
  base.add(0x9030).writeU32(0x20);
  hookSlot.writeU32(0x4444);
  activeSlot.writeU8(0);
  recoveredTrace = '';
  const callback = new NativeFunction(
      base.add(0x1130), 'pointer', ['int', 'pointer', 'pointer'], 'stdcall');
  const first = callback(0, ptr(0x20), ptr(0)).toInt32();
  const second = callback(0, ptr(0x20), ptr(0)).toInt32();
  const negativeCode = callback(-1, ptr(0x20), ptr(0)).toInt32();
  const otherKey = callback(0, ptr(0x21), ptr(0)).toInt32();
  const negativeData = callback(0, ptr(0x20), ptr(0xffffffff)).toInt32();
  return 'callback=' + first + ',' + second + ',' + negativeCode + ',' +
         otherKey + ',' + negativeData + ' active=' +
         activeSlot.readU8() + ' next=' + recoveredTrace;
}

function runWorkerProbe() {
  const worker = new NativeFunction(
      base.add(0x1180), 'void', [], 'stdcall');

  shutdownSlot.writeU8(1);
  activeSlot.writeU8(0);
  delaySlot.writeU32(7);
  recoveredTrace = '';
  worker();
  const initial = recoveredTrace;

  shutdownSlot.writeU8(0);
  activeSlot.writeU8(0);
  delaySlot.writeU32(7);
  recoveredTrace = '';
  recoveredSleepLimit = 1;
  recoveredSleepCount = 0;
  recoveredWindow = 0x1234;
  worker();
  const waiting = recoveredTrace;

  shutdownSlot.writeU8(0);
  activeSlot.writeU8(1);
  delaySlot.writeU32(7);
  recoveredTrace = '';
  recoveredSleepLimit = 2;
  recoveredSleepCount = 0;
  recoveredWindow = 0x1234;
  worker();
  const clicks = recoveredTrace;
  return 'worker-initial=' + initial + ' worker-wait=' + waiting +
         ' worker-clicks=' + clicks;
}

try {
  const rows = vectors.map(vector => {
    trace = '';
    hookResult = vector.hookResult >>> 0;
    threadResult = vector.threadResult >>> 0;
    enabledSlot.writeU8(vector.enabled);
    moduleSlot.writeU32(vector.moduleHandle >>> 0);
    hookSlot.writeU32(0);
    expectThreadId = vector.enabled !== 0;
    expectHook = vector.enabled !== 0;
    expectThread = false;
    expectClose = false;
    recording = true;
    new NativeFunction(base.add(0x1200), 'void', [], 'mscdecl')();
    recording = false;
    return 'name=' + vector.name + ' trace=' + trace +
           ' hook=' + hookSlot.readU32();
  });
  rows.push(runCallbackProbe());
  rows.push(runWorkerProbe());
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  replaceSlot(threadIdSlot, previousThreadId);
  replaceSlot(hookSlotImport, previousHook);
  replaceSlot(createThreadSlot, previousCreate);
  replaceSlot(closeHandleSlot, previousClose);
  replaceSlot(callNextHookSlot, previousCallNext);
  replaceSlot(exitThreadSlot, previousExitThread);
  replaceSlot(sleepSlot, previousSleep);
  replaceSlot(findWindowSlot, previousFindWindow);
  replaceSlot(postMessageSlot, previousPostMessage);
  workerExitReturn.writeU8(previousWorkerExitReturn);
}
