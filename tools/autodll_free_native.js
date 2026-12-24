'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const heapFreeSlot = base.add(0x7058);
const blockStorage = Memory.alloc(1);
const ownerStorage = Memory.alloc(20);
let events = '';
let ownerPresent = false;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function replaceSlot(slot, replacement) {
  Memory.protect(slot, Process.pointerSize, 'rw-');
  const previous = slot.readPointer();
  slot.writePointer(replacement);
  return previous;
}

function replaceEntry(target, replacement) {
  Memory.protect(target, Process.pageSize, 'rwx');
  const original = target.readByteArray(6);
  const address = replacement.toUInt32();
  target.writeByteArray([
    0x68,
    address & 0xff,
    (address >>> 8) & 0xff,
    (address >>> 16) & 0xff,
    (address >>> 24) & 0xff,
    0xc3,
  ]);
  return original;
}

const enterLock = new NativeCallback(index => {
  events += 'enter:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const releaseLock = new NativeCallback(index => {
  events += 'release:' + hex32(index) + ';';
}, 'void', ['uint32'], 'mscdecl');
const findContainingRecord = new NativeCallback(address => {
  events += 'find:' +
            (address === blockStorage.toUInt32() ? 'block' : 'other') + ':' +
            (ownerPresent ? 'hit' : 'miss') + ';';
  return ownerPresent ? ownerStorage : ptr(0);
}, 'pointer', ['uint32'], 'mscdecl');
const freeSpecialBlock = new NativeCallback((owner, block) => {
  events += 'free-special:' +
            (owner.equals(ownerStorage) ? 'owner' : 'other') + ':' +
            (block.equals(blockStorage) ? 'block' : 'other') + ';';
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const heapFree = new NativeCallback((heap, flags, block) => {
  events += 'heap-free:' + hex32(heap.toUInt32()) + ':' + hex32(flags) + ':' +
            (block.equals(blockStorage) ? 'block' : 'other') + ';';
  return 1;
}, 'uint32', ['pointer', 'uint32', 'pointer'], 'stdcall');

const keepAlive = [enterLock, releaseLock, findContainingRecord,
                   freeSpecialBlock, heapFree];
const previousHeapFree = replaceSlot(heapFreeSlot, heapFree);
const entryTargets = [base.add(0x2994), base.add(0x28df),
                      base.add(0x31ad), base.add(0x31d8)];
const replacements = [enterLock, releaseLock, findContainingRecord,
                      freeSpecialBlock];
const originalEntries = entryTargets.map(
    (target, index) => replaceEntry(target, replacements[index]));
const freeBlock = new NativeFunction(base.add(0x1a99), 'void', ['pointer'],
                                     'mscdecl');

try {
  const rows = vectors.map(vector => {
    events = '';
    ownerPresent = vector.owner === 'present';
    base.add(0xa824).writeU32(parseHex(vector.startup_mode));
    base.add(0xa820).writeU32(0x3000);
    freeBlock(vector.block === 'present' ? blockStorage : ptr(0));
    return vector.name + ' events=' + events;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  for (let index = 0; index < entryTargets.length; ++index) {
    Memory.protect(entryTargets[index], Process.pageSize, 'rwx');
    entryTargets[index].writeByteArray(originalEntries[index]);
  }
  replaceSlot(heapFreeSlot, previousHeapFree);
}
