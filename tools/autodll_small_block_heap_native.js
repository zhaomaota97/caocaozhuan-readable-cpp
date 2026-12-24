'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const buffer = Memory.alloc(0x16000);
const kTable = 0x20;
const kDescriptor = 0x80;
const kRegion = 0x600;
const kFirst = 0x700;
let activeScenario = '';
let events = '';
const keepAlive = [];

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function word(offset) {
  return buffer.add(offset).readU32() >>> 0;
}

function writeWord(offset, value) {
  buffer.add(offset).writeU32(value >>> 0);
}

function pointer(offset) {
  return buffer.add(offset);
}

function pointerOffset(value) {
  if (value.isNull()) return 0xffffffff >>> 0;
  const result = value.sub(buffer).toInt32();
  return result >= 0 && result < 0x16000 ? result >>> 0 : 0xfffffffe >>> 0;
}

function writePointer(offset, value) {
  buffer.add(offset).writePointer(value);
}

function normalizedHash() {
  const begin = buffer.toUInt32() >>> 0;
  const end = (begin + 0x16000) >>> 0;
  let hash = 2166136261 >>> 0;
  for (let offset = 0; offset < 0x16000; offset += 4) {
    let value = word(offset);
    if (begin <= end ? value >= begin && value < end :
                       value >= begin || value < end) {
      value = (value - begin) >>> 0;
    }
    for (let byte = 0; byte < 4; byte += 1) {
      hash = Math.imul(hash ^ ((value >>> (byte * 8)) & 0xff), 16777619);
    }
  }
  return hash >>> 0;
}

function linkFree(groupOffset, blockOffset, size) {
  const blockClass = (size / 16 - 1) >>> 0;
  const headOffset = groupOffset + blockClass * 8;
  const mask = (0x80000000 >>> blockClass) >>> 0;
  writeWord(blockOffset, size);
  writeWord(blockOffset + size - 4, size);
  writePointer(blockOffset + 4, pointer(headOffset));
  writePointer(blockOffset + 8, pointer(headOffset));
  writePointer(headOffset + 4, pointer(blockOffset));
  writePointer(headOffset + 8, pointer(blockOffset));
  buffer.add(kDescriptor + 4 + blockClass).writeU8(1);
  writeWord(kDescriptor + 0x44, mask);
  writeWord(kTable, mask);
}

function initializeGroup(descriptorOffset, groupIndex = 0) {
  writeWord(descriptorOffset, groupIndex);
  buffer.add(descriptorOffset + 0x43).writeU8(1);
  const groupOffset = descriptorOffset + 0x144 + groupIndex * 0x204;
  for (let blockClass = 0; blockClass < 0x3f; blockClass += 1) {
    const head = groupOffset + blockClass * 8;
    writePointer(head + 4, pointer(head));
    writePointer(head + 8, pointer(head));
  }
}

const heapAllocate = new NativeCallback((heap, flags, bytes) => {
  if (pointerOffset(heap) !== 0x1000) return ptr(0);
  events += 'ha:' + hex32(pointerOffset(heap)) + ':' + hex32(flags) + ':' +
            hex32(bytes) + ';';
  return activeScenario === 'region_descriptor_failure'
      ? ptr(0) : pointer(kDescriptor);
}, 'pointer', ['pointer', 'uint32', 'uint32'], 'stdcall');
const heapReallocate = new NativeCallback((heap, flags, block, bytes) => {
  if (pointerOffset(heap) !== 0x1000) return ptr(0);
  events += 'hr:' + hex32(pointerOffset(heap)) + ':' + hex32(flags) + ':' +
            hex32(pointerOffset(block)) + ':' + hex32(bytes) + ';';
  return pointer(kTable);
}, 'pointer', ['pointer', 'uint32', 'pointer', 'uint32'], 'stdcall');
const heapFree = new NativeCallback((heap, flags, block) => {
  if (pointerOffset(heap) !== 0x1000) return 0;
  events += 'hf:' + hex32(pointerOffset(heap)) + ':' + hex32(flags) + ':' +
            hex32(pointerOffset(block)) + ';';
  return 1;
}, 'int32', ['pointer', 'uint32', 'pointer'], 'stdcall');
const virtualAllocate = new NativeCallback((address, bytes, type, protect) => {
  events += 'va:' + hex32(pointerOffset(address)) + ':' + hex32(bytes) + ':' +
            hex32(type) + ':' + hex32(protect) + ';';
  if (activeScenario === 'region_virtual_failure' ||
      activeScenario === 'alloc_group_failure') {
    return ptr(0);
  }
  if (!address.isNull()) return address;
  return pointer(activeScenario === 'alloc_new_region' ? 0x4500 : kRegion);
}, 'pointer', ['pointer', 'uint32', 'uint32', 'uint32'], 'stdcall');
const virtualFree = new NativeCallback((address, bytes, type) => {
  events += 'vf:' + hex32(pointerOffset(address)) + ':' + hex32(bytes) + ':' +
            hex32(type) + ';';
  return 1;
}, 'int32', ['pointer', 'uint32', 'uint32'], 'stdcall');
keepAlive.push(heapAllocate, heapReallocate, heapFree, virtualAllocate,
               virtualFree);

const slots = [base.add(0x705c), base.add(0x70b4), base.add(0x7058),
               base.add(0x70b0), base.add(0x7090)];
for (const slot of slots) Memory.protect(slot, Process.pointerSize, 'rwx');
const originals = slots.map(slot => slot.readPointer());
slots[0].writePointer(heapAllocate);
slots[1].writePointer(heapReallocate);
slots[2].writePointer(heapFree);
slots[3].writePointer(virtualAllocate);
slots[4].writePointer(virtualFree);

const appendRegion = new NativeFunction(base.add(0x34f0), 'pointer', [],
                                         'mscdecl');
const allocateGroup = new NativeFunction(base.add(0x35a7), 'int32',
                                          ['pointer'], 'mscdecl');
const resizeBlock = new NativeFunction(base.add(0x36ad), 'int32',
                                        ['pointer', 'pointer', 'uint32'],
                                        'mscdecl');
const allocateBlock = new NativeFunction(base.add(0x398c), 'pointer',
                                          ['uint32'], 'mscdecl');
const releaseBlock = new NativeFunction(base.add(0x31d8), 'void',
                                         ['pointer', 'pointer'], 'mscdecl');
keepAlive.push(appendRegion, allocateGroup, resizeBlock, allocateBlock,
               releaseBlock);

function resetState() {
  buffer.writeByteArray(new Uint8Array(0x16000).fill(0));
  events = '';
  base.add(0xa820).writePointer(pointer(0x1000));
  base.add(0xa5c8).writePointer(ptr(0));
  base.add(0xa5cc).writeU32(0);
  base.add(0xa5d0).writePointer(ptr(0));
  base.add(0xa5d4).writeU32(0);
  base.add(0xa5d8).writePointer(ptr(0));
  base.add(0xa5dc).writeU32(0);
  base.add(0xa5e0).writeU32(0);
}

function setState(first, count, table, regionSize, current, capacity, index) {
  base.add(0xa5c8).writePointer(first === null ? ptr(0) : pointer(first));
  base.add(0xa5cc).writeU32(count);
  base.add(0xa5d0).writePointer(table === null ? ptr(0) : pointer(table));
  base.add(0xa5d4).writeU32(regionSize);
  base.add(0xa5d8).writePointer(current === null ? ptr(0) : pointer(current));
  base.add(0xa5dc).writeU32(capacity);
  base.add(0xa5e0).writeU32(index);
}

function configure(scenario) {
  resetState();
  if (scenario.startsWith('region_')) {
    setState(null, 0, kTable, 0, null, 0, 0);
  } else if (scenario.startsWith('group_')) {
    setState(null, 1, kTable, 0, null, 0x10, 0);
    writePointer(kTable + 0xc, pointer(kRegion));
    writePointer(kTable + 0x10, pointer(kDescriptor));
    writeWord(kTable + 8, scenario === 'group_committed' ? 0x7fffffff : 0xffffffff);
    buffer.add(kDescriptor + 0x43).writeU8(1);
  } else if (scenario.startsWith('resize_')) {
    setState(kTable, 1, kTable, 0x3f8, kTable, 0x10, 0);
    writePointer(kTable + 0xc, pointer(kRegion));
    writePointer(kTable + 0x10, pointer(kDescriptor));
    initializeGroup(kDescriptor);
    let currentSize = 0x40;
    let followingSize = 1;
    if (scenario === 'resize_grow_merge') followingSize = 0x40;
    if (scenario === 'resize_grow_exact') followingSize = 0x20;
    if (scenario === 'resize_shrink_plain') currentSize = 0x80;
    if (scenario === 'resize_shrink_merge') {
      currentSize = 0x80;
      followingSize = 0x40;
    }
    writeWord(kFirst, currentSize + 1);
    writeWord(kFirst + currentSize - 4, currentSize + 1);
    const following = kFirst + currentSize;
    if (followingSize & 1) {
      writeWord(following, 1);
    } else {
      linkFree(kDescriptor + 0x144, following, followingSize);
      writeWord(following + followingSize, 1);
    }
  } else if (scenario.startsWith('alloc_')) {
    setState(null, scenario === 'alloc_new_region' ? 0 : 1, kTable,
             0x3f8, kTable, 0x10, 0);
    if (scenario !== 'alloc_new_region') {
      writePointer(kTable + 0xc, pointer(0x4500));
      writePointer(kTable + 0x10, pointer(kDescriptor));
      if (scenario === 'alloc_new_group' || scenario === 'alloc_group_failure') {
        writeWord(kTable + 8, 0xffffffff);
        writeWord(kDescriptor, 0xffffffff);
      } else {
        initializeGroup(kDescriptor);
        writeWord(kTable + 8, 0xffffffff);
        linkFree(kDescriptor + 0x144, 0x4700, 0x80);
      }
    }
  } else if (scenario.startsWith('release_')) {
    setState(kTable, 2, kTable, 0x3f8, kTable, 0x10, 0);
    writePointer(kTable + 0xc, pointer(kRegion));
    writePointer(kTable + 0x10, pointer(kDescriptor));
    writePointer(kTable + 0x20, pointer(0x900));
    writePointer(kTable + 0x24, pointer(0xc00));
    initializeGroup(kDescriptor);
    const releaseRegion = scenario === 'release_region';
    const decommit = scenario === 'release_decommit' || releaseRegion;
    const mergeNext = scenario === 'release_next';
    writeWord(kTable + 8, releaseRegion ? 0x7fffffff : 0);
    writeWord(kTable + 4, decommit ? 1 : 0);
    buffer.add(kDescriptor + 0x43).writeU8(1);
    writeWord(kDescriptor + 0x144, decommit ? 1 : 2);
    if (mergeNext) {
      const mask = (0x80000000 >>> 3) >>> 0;
      writeWord(kTable, mask);
      writeWord(kDescriptor + 0x44, mask);
      buffer.add(kDescriptor + 7).writeU8(1);
      linkFree(kDescriptor + 0x144, kFirst + 0x40, 0x40);
    }
    writeWord(kFirst - 4, 1);
    writeWord(kFirst, 0x41);
    writeWord(kFirst + 0x3c, 0x41);
    writeWord(kFirst + (mergeNext ? 0x80 : 0x40), 1);
  }
}

function execute(vector) {
  activeScenario = vector.scenario;
  configure(activeScenario);
  let result = 0;
  if (vector.operation === 'append') {
    result = pointerOffset(appendRegion());
  } else if (vector.operation === 'group') {
    result = allocateGroup(pointer(kTable)) >>> 0;
  } else if (vector.operation === 'resize') {
    const requested = vector.scenario === 'resize_grow_exact' ? 0x49 :
                      vector.scenario === 'resize_grow_fail' ? 0x60 :
                      vector.scenario === 'resize_grow_merge' ? 0x50 : 0x40;
    result = resizeBlock(pointer(kTable), pointer(kFirst + 4), requested) >>> 0;
  } else if (vector.operation === 'allocate') {
    result = pointerOffset(allocateBlock(0x20));
  } else if (vector.operation === 'release') {
    releaseBlock(pointer(kTable), pointer(kFirst + 4));
    result = 0xffffffff;
  } else {
    throw new Error('unknown small-block operation ' + vector.operation);
  }
  const state = [base.add(0xa5c8).readPointer(), base.add(0xa5cc).readU32(),
                 base.add(0xa5d0).readPointer(), base.add(0xa5d4).readU32(),
                 base.add(0xa5d8).readPointer(), base.add(0xa5dc).readU32(),
                 base.add(0xa5e0).readU32()];
  const stateText = [pointerOffset(state[0]), state[1], pointerOffset(state[2]),
                     state[3], pointerOffset(state[4]), state[5], state[6]]
      .map(hex32).join(':');
  return vector.name + ' returns=' + hex32(result) + ' state=' + stateText +
      ' hash=' + hex32(normalizedHash()) + ' events=' + events;
}

try {
  const rows = vectors.map(execute);
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  slots.forEach((slot, index) => slot.writePointer(originals[index]));
}
