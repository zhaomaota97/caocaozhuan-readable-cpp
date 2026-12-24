'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const enabledSlot = base.add(0x9039);
const moduleSlot = base.add(0x9940);
const hookSlot = base.add(0x9944);
const shutdownSlot = base.add(0x9949);
const unhookSlot = base.add(0x710c);
let trace = '';
let recording = false;
let unhookResult = 1;
const patchStubs = [];

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const initialize = new NativeCallback(() => {
  if (recording) trace += 'initialize;';
}, 'void', [], 'mscdecl');
const install = new NativeCallback(() => {
  if (recording) trace += 'install;';
}, 'void', [], 'mscdecl');
const unhook = new NativeCallback(handle => {
  if (recording) trace += 'unhook:' + handle.toUInt32() + ';';
  return unhookResult;
}, 'uint32', ['pointer'], 'stdcall');

const keepAlive = [initialize, install, unhook];
const previousUnhook = replaceSlot(unhookSlot, unhook);

function patchNoArgumentTarget(target, callback) {
  const original = target.readByteArray(5);
  const stub = Memory.alloc(Process.pageSize);
  patchStubs.push(stub);
  Memory.protect(stub, Process.pageSize, 'rwx');
  const relative = ptr(callback).toUInt32() - stub.add(5).toUInt32();
  Memory.patchCode(stub, 6, code => code.writeByteArray([
    0xe8,
    relative & 0xff,
    (relative >>> 8) & 0xff,
    (relative >>> 16) & 0xff,
    (relative >>> 24) & 0xff,
    0xc3,
  ]));
  const jump = stub.toUInt32() - target.add(5).toUInt32();
  Memory.protect(target, Process.pageSize, 'rwx');
  Memory.patchCode(target, 5, code => code.writeByteArray([
    0xe9,
    jump & 0xff,
    (jump >>> 8) & 0xff,
    (jump >>> 16) & 0xff,
    (jump >>> 24) & 0xff,
  ]));
  return original;
}

const initializeTarget = base.add(0x1000);
const installTarget = base.add(0x1200);
const initializeBytes = patchNoArgumentTarget(initializeTarget, initialize);
const installBytes = patchNoArgumentTarget(installTarget, install);

try {
  const rows = vectors.map(vector => {
    trace = '';
    enabledSlot.writeU8(vector.enabled);
    moduleSlot.writeU32(0);
    hookSlot.writeU32(vector.hookHandle >>> 0);
    shutdownSlot.writeU8(0);
    recording = true;
    const result = new NativeFunction(
        base.add(0x1250), 'uint32', ['pointer', 'uint32', 'pointer'],
        'stdcall')(ptr(vector.instance >>> 0), vector.reason >>> 0, ptr(0));
    recording = false;
    return 'name=' + vector.name + ' result=' + (result >>> 0) +
           ' trace=' + trace + ' module=' + moduleSlot.readU32() +
           ' shutdown=' + shutdownSlot.readU8();
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  initializeTarget.writeByteArray(initializeBytes);
  installTarget.writeByteArray(installBytes);
  replaceSlot(unhookSlot, previousUnhook);
}
