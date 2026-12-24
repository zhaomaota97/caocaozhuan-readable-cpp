'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const enabledSlot = base.add(0x9039);
const moduleSlot = base.add(0x9940);
const hookSlot = base.add(0x9944);
const threadIdSlot = base.add(0x7018);
const hookSlotImport = base.add(0x70fc);
const createThreadSlot = base.add(0x7014);
const closeHandleSlot = base.add(0x7010);
let trace = '';
let recording = false;
let hookResult = 0;
let threadResult = 0;
let expectThreadId = false;
let expectHook = false;
let expectThread = false;
let expectClose = false;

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
    trace += 'hook:' + type + ':' + callback.sub(base).toUInt32() + ':' +
             moduleHandle.toUInt32() + ':' + (threadId >>> 0) + ';';
    expectHook = false;
    expectThread = hookResult !== 0;
  }
  return ptr(hookResult);
}, 'pointer', ['int', 'pointer', 'pointer', 'uint32'], 'stdcall');
const createThread = new NativeCallback((
    attributes, stackSize, start, parameter, flags, threadId) => {
  if (recording && expectThread) {
    trace += 'thread:' + (attributes.isNull() ? 'null:' : 'nonnull:') +
             stackSize.toUInt32() + ':' + start.sub(base).toUInt32() + ':' +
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

const keepAlive = [getThreadId, setHook, createThread, closeHandle];
const previousThreadId = replaceSlot(threadIdSlot, getThreadId);
const previousHook = replaceSlot(hookSlotImport, setHook);
const previousCreate = replaceSlot(createThreadSlot, createThread);
const previousClose = replaceSlot(closeHandleSlot, closeHandle);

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
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  replaceSlot(threadIdSlot, previousThreadId);
  replaceSlot(hookSlotImport, previousHook);
  replaceSlot(createThreadSlot, previousCreate);
  replaceSlot(closeHandleSlot, previousClose);
}
