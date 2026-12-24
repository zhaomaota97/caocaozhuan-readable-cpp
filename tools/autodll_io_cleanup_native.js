'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const deleteCriticalSectionSlot = base.add(0x7070);
const chunksBase = base.add(0xa840);
const capacitySlot = base.add(0xa828);
const keepAlive = [];
let currentBuffer = null;
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseMap(text) {
  return text.length === 0 ? [] : text.split(',').map(assignment => {
    const fields = assignment.split(':');
    return [parseInt(fields[0], 16) >>> 0,
            parseInt(fields[1], 16) >>> 0];
  });
}

function pointerOffset(pointer) {
  if (pointer.isNull()) return 0xffffffff;
  return pointer.sub(currentBuffer).toInt32() >>> 0;
}

function hashChunk(pointer) {
  const bytes = new Uint8Array(pointer.readByteArray(0x480));
  let hash = 0x811c9dc5;
  for (let index = 0; index < bytes.length; index += 1) {
    hash = Math.imul((hash ^ bytes[index]) >>> 0, 0x01000193) >>> 0;
  }
  return hash;
}

const recordDelete = new NativeCallback(section => {
  trace += 'delete:' + hex32(pointerOffset(section)) + ';';
}, 'void', ['pointer'], 'stdcall');
const recordFree = new NativeCallback(chunk => {
  trace += 'free:' + hex32(pointerOffset(chunk)) + ';';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(recordDelete, recordFree);

const originalDelete = deleteCriticalSectionSlot.readPointer();
Memory.protect(deleteCriticalSectionSlot, Process.pointerSize, 'rwx');
deleteCriticalSectionSlot.writePointer(recordDelete);
Interceptor.replace(base.add(0x1a99), recordFree);
const destroyIoHandles = new NativeFunction(
    base.add(0x1dc3), 'void', [], 'mscdecl');
keepAlive.push(destroyIoHandles);

try {
  const rows = vectors.map(vector => {
    trace = '';
    currentBuffer = Memory.alloc(0x20000);
    currentBuffer.writeByteArray(new Uint8Array(0x20000).fill(0x5a));
    capacitySlot.writeU32(vector.capacity >>> 0);
    for (let slot = 0; slot < 64; slot += 1) {
      chunksBase.add(slot * 4).writePointer(ptr(0));
    }

    const slots = parseMap(vector.slotsText);
    for (const [slot, offset] of slots) {
      const chunk = currentBuffer.add(offset);
      chunksBase.add(slot * 4).writePointer(chunk);
      for (let index = 0; index < 32; index += 1) {
        chunk.add(index * 0x24 + 8).writeU32(0);
      }
    }
    for (const [globalIndex, counter] of parseMap(vector.countersText)) {
      const chunk = chunksBase.add(Math.floor(globalIndex / 32) * 4)
          .readPointer();
      if (chunk.isNull()) throw new Error('cleanup counter has no chunk');
      chunk.add((globalIndex % 32) * 0x24 + 8).writeU32(counter);
    }

    destroyIoHandles();
    let text = vector.name + ' trace=' + trace + ' capacity=' +
        hex32(capacitySlot.readU32()) + ' slots=';
    const remaining = [];
    for (let slot = 0; slot < 64; slot += 1) {
      const chunk = chunksBase.add(slot * 4).readPointer();
      if (!chunk.isNull()) {
        remaining.push(slot.toString() + ':' + hex32(pointerOffset(chunk)));
      }
    }
    text += remaining.length === 0 ? 'none' : remaining.join(',');
    text += ' chunks=';
    const chunkTexts = [];
    for (const [slot, offset] of slots) {
      chunkTexts.push(slot.toString() + ':' +
                      hex32(hashChunk(currentBuffer.add(offset))));
    }
    text += chunkTexts.length === 0 ? 'none' : chunkTexts.join(',');
    return text;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  deleteCriticalSectionSlot.writePointer(originalDelete);
  Interceptor.revert(base.add(0x1a99));
}
