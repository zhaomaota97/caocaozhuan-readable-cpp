'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const indexSlot = base.add(0x9068);
const getSlot = base.add(0xa180);
const setSlot = base.add(0xa184);
const explicitStorage = Memory.alloc(4);
const implicitStorage = Memory.alloc(4);
let trace = '';
let getHit = false;
let recording = false;
let activeIndex = 0xffffffff;

function pointerTag(pointer) {
  if (pointer.equals(explicitStorage)) return 'explicit';
  if (pointer.equals(implicitStorage)) return 'implicit';
  if (pointer.isNull()) return 'null';
  return 'other';
}

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

const getValue = new NativeCallback(index => {
  if (recording && (index >>> 0) === activeIndex) {
    trace += 'get:' + (index >>> 0) + ';';
  }
  return getHit ? implicitStorage : ptr(0);
}, 'pointer', ['uint32'], 'stdcall');
const cleanup = new NativeCallback(pointer => {
  if (recording) trace += 'cleanup:' + pointerTag(pointer) + ';';
}, 'void', ['pointer'], 'mscdecl');
const setValue = new NativeCallback((index, pointer) => {
  if (recording && (index >>> 0) === activeIndex) {
    trace += 'set:' + (index >>> 0) + ':' + pointerTag(pointer) + ';';
  }
  return 1;
}, 'uint32', ['uint32', 'pointer'], 'stdcall');

const keepAlive = [getValue, cleanup, setValue];
const previousGet = replaceSlot(getSlot, getValue);
const previousSet = replaceSlot(setSlot, setValue);
const cleanupTarget = base.add(0x1834);
const originalCleanupBytes = cleanupTarget.readByteArray(5);
const cleanupStub = Memory.alloc(Process.pageSize);
Memory.protect(cleanupStub, Process.pageSize, 'rwx');
cleanupStub.writeByteArray([
  0x8b, 0x44, 0x24, 0x04,       // mov eax, [esp + 4]
  0x50,                         // push eax
  0xe8, 0, 0, 0, 0,             // call cleanup callback
  0x83, 0xc4, 0x04,             // add esp, 4
  0xc2, 0x04, 0x00,             // ret 4
]);
const relativeCallback = ptr(cleanup).toUInt32() - cleanupStub.add(10).toUInt32();
cleanupStub.add(6).writeS32(relativeCallback);
Memory.protect(cleanupTarget, Process.pageSize, 'rwx');
cleanupTarget.writeByteArray([
  0xe9,
  (cleanupStub.toUInt32() - cleanupTarget.add(5).toUInt32()) & 0xff,
  ((cleanupStub.toUInt32() - cleanupTarget.add(5).toUInt32()) >>> 8) & 0xff,
  ((cleanupStub.toUInt32() - cleanupTarget.add(5).toUInt32()) >>> 16) & 0xff,
  ((cleanupStub.toUInt32() - cleanupTarget.add(5).toUInt32()) >>> 24) & 0xff,
]);

try {
  const rows = vectors.map(vector => {
    trace = '';
    getHit = vector.getState === 'hit';
    activeIndex = vector.flsIndex >>> 0;
    indexSlot.writeS32(vector.flsIndex | 0);
    const data = vector.dataState === 'explicit' ? explicitStorage : ptr(0);
    recording = true;
    new NativeFunction(base.add(0x197b), 'void', ['pointer'], 'mscdecl')(data);
    recording = false;
    return 'name=' + vector.name + ' trace=' + trace +
           ' index=' + indexSlot.readS32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: (error.stack || String(error)) + ' trace=' + trace});
} finally {
  cleanupTarget.writeByteArray(originalCleanupBytes);
  replaceSlot(getSlot, previousGet);
  replaceSlot(setSlot, previousSet);
}
