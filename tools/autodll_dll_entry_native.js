'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let recording = false;
let activeThreadId = 0;

function append(text) {
  if (recording && Process.getCurrentThreadId() === activeThreadId) {
    trace += text;
  }
}

function patchJump(target, callback) {
  const relative = ptr(callback).toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
  ]));
}

function replaceSlot(slot, callback) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const registeredCallback = new NativeCallback((instance, reason, reserved) => {
  append('callback:' + (reason >>> 0) + ';');
  return current.callbackResult | 0;
}, 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');
const initializeRuntime = new NativeCallback((instance, reason, reserved) => {
  append('init:' + (reason >>> 0) + ';');
  return current.initResult | 0;
}, 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');
const processNotification = new NativeCallback((instance, reason, reserved) => {
  append('process:' + (reason >>> 0) + ';');
  return current.processResult | 0;
}, 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');
keepAlive.push(registeredCallback, initializeRuntime, processNotification);
patchJump(base.add(0x134b), initializeRuntime);
patchJump(base.add(0x1250), processNotification);
Interceptor.flush();

try {
  const runEntry = new NativeFunction(
      base.add(0x14cc), 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');
  const callbackSlot = base.add(0xa958);
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    base.add(0xa120).writeS32(vector.startupCount | 0);
    replaceSlot(callbackSlot, vector.callbackPresent === 0
        ? ptr(0) : registeredCallback);
    activeThreadId = Process.getCurrentThreadId();
    recording = true;
    const result = runEntry(ptr(vector.instance >>> 0), vector.reason >>> 0,
                            ptr(0));
    recording = false;
    return 'name=' + vector.name + ' result=' + result +
        ' ref=' + base.add(0xa120).readS32() + ' trace=' + trace;
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
}
