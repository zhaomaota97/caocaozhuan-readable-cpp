'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const buffer = Memory.alloc(0x400);
const defaultLocale = Memory.alloc(0x28);
let events = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function offsetOf(pointer) {
  if (pointer.isNull()) return 0xffffffff;
  return pointer.sub(buffer).toInt32() >>> 0;
}

function pointerAt(value) {
  return value === 0xffffffff ? ptr(0) : buffer.add(value);
}

function addEvent(value) {
  events += value + ';';
}

const freeCallback = new NativeCallback(memory => {
  addEvent('free:' + hex32(offsetOf(memory)));
}, 'void', ['pointer'], 'mscdecl');

Interceptor.replace(base.add(0x1a99), freeCallback);

function clearRecord(storage) {
  storage.writeByteArray(new Uint8Array(0x28));
}

function storePointer(offset, value) {
  buffer.add(offset).writePointer(pointerAt(value));
}

function setArray(storage, offset, value) {
  storage.add(offset).writePointer(pointerAt(value));
}

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'numeric') {
    new NativeFunction(base.add(0x4c6f), 'void', ['pointer'],
                       'mscdecl')(buffer);
  } else if (parts[0] === 'number_null') {
    new NativeFunction(base.add(0x4c6f), 'void', ['pointer'],
                       'mscdecl')(ptr(0));
  } else if (parts[0] === 'monetary') {
    new NativeFunction(base.add(0x4cce), 'void', ['pointer'],
                       'mscdecl')(buffer);
  } else if (parts[0] === 'monetary_null') {
    new NativeFunction(base.add(0x4cce), 'void', ['pointer'],
                       'mscdecl')(ptr(0));
  } else if (parts[0] === 'time') {
    new NativeFunction(base.add(0x4adf), 'void', ['pointer'],
                       'mscdecl')(buffer);
  } else if (parts[0] === 'time_null') {
    new NativeFunction(base.add(0x4adf), 'void', ['pointer'],
                       'mscdecl')(ptr(0));
  } else if (parts[0] === 'set' && parts[1] === 'number') {
    const index = parseInt(parts[2], 16) >>> 0;
    const value = parseInt(parts[3], 16) >>> 0;
    storePointer(index * Process.pointerSize, value);
  } else if (parts[0] === 'set' && parts[1] === 'monetary') {
    const index = parseInt(parts[2], 16) >>> 0;
    const value = parseInt(parts[3], 16) >>> 0;
    storePointer(0x0c + index * Process.pointerSize, value);
  } else if (parts[0] === 'set' && parts[1] === 'time') {
    const index = parseInt(parts[2], 16) >>> 0;
    const value = parseInt(parts[3], 16) >>> 0;
    storePointer(index * Process.pointerSize, value);
  } else if (parts[0] === 'set' && parts[1] === 'default_number') {
    setArray(defaultLocale,
             (parseInt(parts[2], 16) >>> 0) * Process.pointerSize,
             parseInt(parts[3], 16) >>> 0);
  } else if (parts[0] === 'set' && parts[1] === 'static_number') {
    const index = parseInt(parts[2], 16) >>> 0;
    base.add(0x97bc + index * Process.pointerSize).writePointer(
        pointerAt(parseInt(parts[3], 16) >>> 0));
  } else if (parts[0] === 'set' && parts[1] === 'default_monetary') {
    setArray(defaultLocale,
             0x0c + (parseInt(parts[2], 16) >>> 0) * Process.pointerSize,
             parseInt(parts[3], 16) >>> 0);
  } else if (parts[0] === 'set' && parts[1] === 'static_monetary') {
    const index = parseInt(parts[2], 16) >>> 0;
    base.add(0x97c8 + index * Process.pointerSize).writePointer(
        pointerAt(parseInt(parts[3], 16) >>> 0));
  } else {
    throw new Error('unknown locale cleanup operation: ' + operation);
  }
}

try {
  const rows = vectors.map(vector => {
    buffer.writeByteArray(new Uint8Array(0x400));
    clearRecord(defaultLocale);
    events = '';
    base.add(0x97ec).writePointer(defaultLocale);
    base.add(0x97bc).writeByteArray(new Uint8Array(10 * Process.pointerSize));
    for (const operation of vector.operations.split(';')) {
      if (operation.length) execute(operation);
    }
    send({progress: vector.name + ':done'});
    return vector.name + ' events=' + events;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Interceptor.revert(base.add(0x1a99));
}
