'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const leaveCriticalSectionSlot = base.add(0x709c);
const rtlUnwindSlot = base.add(0x70bc);
const lockTableBase = base.add(0x91c0);
const keepAlive = [];
let currentBuffer = null;
let events = '';
let rtlFields = [0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff];

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function addEvent(value) {
  events += value + ';';
}

function offsetOf(pointer) {
  if (pointer.isNull()) return 0xffffffff;
  return pointer.sub(currentBuffer).toInt32() >>> 0;
}

function pointerAt(offset) {
  return offset === 0xffffffff ? ptr(0) : currentBuffer.add(offset);
}

function callWithPatchedPointer(slot, replacement, operation) {
  Memory.protect(slot, Process.pointerSize, 'rwx');
  const original = slot.readPointer();
  slot.writePointer(replacement);
  try {
    return operation();
  } finally {
    slot.writePointer(original);
  }
}

const leaveCriticalSection = new NativeCallback(section => {
  addEvent('leave:' + hex32(offsetOf(section)));
}, 'void', ['pointer'], 'stdcall');
const rtlUnwind = new NativeCallback((targetFrame, targetIp, record, value) => {
  addEvent('rtl-unwind:' + hex32(offsetOf(targetFrame)) + ':' +
           hex32(offsetOf(targetIp)) + ':' + hex32(offsetOf(record)) + ':' +
           hex32(offsetOf(value)));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
keepAlive.push(leaveCriticalSection, rtlUnwind);

const operations = {
  dummy: 0x12a0,
  releaseLock8Primary: 0x161c,
  releaseLock13Primary: 0x1966,
  releaseLock12Primary: 0x1972,
  releaseLock4A: 0x1aec,
  releaseLock4B: 0x1bb4,
  releaseLock10: 0x298b,
  releaseLock8B: 0x2a9f,
  releaseLock12B: 0x2c7a,
  releaseLock13B: 0x313e,
  releaseLock4C: 0x3e1d,
  releaseLock4D: 0x4a24,
  releaseLock4E: 0x4ad6,
};

function lockStateText() {
  let text = 'locks=';
  let first = true;
  for (let index = 0; index < 36; index += 1) {
    const section = lockTableBase.add(index * 8).readPointer();
    if (section.isNull()) continue;
    if (!first) text += ',';
    first = false;
    text += index.toString() + ':' + hex32(offsetOf(section));
  }
  if (first) text += 'none';
  return text;
}

function callOperation(operation) {
  if (operation === 'dummy') {
    new NativeFunction(base.add(0x12a0), 'void', [], 'mscdecl')();
  } else if (operation.startsWith('setLock:')) {
    const fields = operation.slice(8).split(':');
    const index = parseInt(fields[0], 16) >>> 0;
    const offset = parseInt(fields[1], 16) >>> 0;
    lockTableBase.add(index * 8).writePointer(pointerAt(offset));
  } else if (operation.startsWith('releaseIndexed:')) {
    const index = parseInt(operation.slice(15), 16) >>> 0;
    callWithPatchedPointer(leaveCriticalSectionSlot, leaveCriticalSection,
        () => new NativeFunction(base.add(0x28df), 'void', ['uint32'],
                                 'mscdecl')(index));
  } else if (Object.prototype.hasOwnProperty.call(operations, operation)) {
    callWithPatchedPointer(leaveCriticalSectionSlot, leaveCriticalSection,
        () => new NativeFunction(base.add(operations[operation]), 'void', [],
                                 'mscdecl')());
  } else if (operation.startsWith('setRtl:')) {
    rtlFields = operation.slice(7).split(':').map(
        value => parseInt(value, 16) >>> 0);
  } else if (operation === 'rtlUnwind') {
    callWithPatchedPointer(rtlUnwindSlot, rtlUnwind,
        () => new NativeFunction(base.add(0x609e), 'void',
            ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall')(
                pointerAt(rtlFields[0]), pointerAt(rtlFields[1]),
                pointerAt(rtlFields[2]), pointerAt(rtlFields[3])));
  } else {
    throw new Error('unknown AutoDLL lock operation: ' + operation);
  }
}

try {
  const rows = vectors.map(vector => {
    events = '';
    rtlFields = [0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff];
    const buffer = Memory.alloc(0x1000);
    currentBuffer = buffer;
    buffer.writeByteArray(new Uint8Array(0x1000).fill(0x5a));
    for (let index = 0; index < 36; index += 1) {
      lockTableBase.add(index * 8).writePointer(ptr(0));
    }
    for (const operation of vector.operations.split(';')) {
      if (operation.length) callOperation(operation);
    }
    const row = vector.name + ' returns=- events=' + events +
        ' state=' + lockStateText();
    send({progress: vector.name + ':done'});
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
