'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

const localeBuffer = Memory.alloc(0x100);
const sharedMarker = Memory.alloc(4);
const monetaryMarker = Memory.alloc(4);
const numericMarker = Memory.alloc(4);
const categoryMarker = Memory.alloc(4);
const timeBuffer = Memory.alloc(0x200);
const categoryTailBuffer = Memory.alloc(0x200);
const defaultShared = Memory.alloc(4);
const defaultMonetary = Memory.alloc(4);
const defaultNumeric = Memory.alloc(4);
const defaultCategory = Memory.alloc(4);
const defaultTime = Memory.alloc(0x200);
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  if (pointer.equals(localeBuffer)) return 'locale';
  if (pointer.equals(sharedMarker)) return 'marker';
  if (pointer.equals(monetaryMarker)) return 'monetary';
  if (pointer.equals(numericMarker)) return 'numeric';
  if (pointer.equals(categoryMarker)) return 'category';
  if (pointer.equals(timeBuffer)) return 'time';
  if (pointer.equals(categoryTailBuffer.add(0x100))) {
    return 'category-tail-source';
  }
  if (pointer.equals(categoryTailBuffer.add(2))) return 'category-tail';
  return 'other';
}

function event(text) {
  trace += text + ';';
}

const freeMemory = new NativeCallback(pointer => {
  event('free=' + label(pointer));
}, 'void', ['pointer'], 'mscdecl');
const releaseSubtable = new NativeCallback(pointer => {
  event('release-subtable=' + label(pointer));
}, 'void', ['pointer'], 'mscdecl');
const releaseTime = new NativeCallback(time => {
  event('release-time=' + label(time));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(freeMemory, releaseSubtable, releaseTime);
Interceptor.replace(base.add(0x1A99), freeMemory);
Interceptor.replace(base.add(0x4CCE), releaseSubtable);
Interceptor.replace(base.add(0x4C6F), releaseSubtable);
Interceptor.replace(base.add(0x4ADF), releaseTime);
Interceptor.flush();

const releaseLocale = new NativeFunction(
    base.add(0x2AB7), 'void', ['pointer'], 'mscdecl');
keepAlive.push(releaseLocale);

function clearBuffers() {
  localeBuffer.writeByteArray(new Array(0x100).fill(0));
  sharedMarker.writeU32(0);
  monetaryMarker.writeU32(0);
  numericMarker.writeU32(0);
  categoryMarker.writeU32(0);
  timeBuffer.writeByteArray(new Array(0x200).fill(0));
  categoryTailBuffer.writeByteArray(new Array(0x200).fill(0));
  defaultShared.writeU32(0);
  defaultMonetary.writeU32(0);
  defaultNumeric.writeU32(0);
  defaultCategory.writeU32(0);
  defaultTime.writeByteArray(new Array(0x200).fill(0));
}

function setPointerField(mode, fieldOffset, owned, defaultValue) {
  if (mode === 'owned') {
    localeBuffer.add(fieldOffset).writePointer(owned);
  } else if (mode === 'default') {
    localeBuffer.add(fieldOffset).writePointer(ptr(defaultValue));
  }
}

function run(vector) {
  trace = '';
  clearBuffers();
  sharedMarker.writeU32(vector.sharedMarker >>> 0);
  monetaryMarker.writeU32(vector.monetaryMarker >>> 0);
  numericMarker.writeU32(vector.numericMarker >>> 0);
  categoryMarker.writeU32(vector.categoryMarker >>> 0);
  timeBuffer.add(0xB4).writeU32(vector.timeMarker >>> 0);

  setPointerField(vector.sharedMode, 0x2C, sharedMarker, defaultShared);
  if (vector.sharedMode === 'null') {
    localeBuffer.add(0x3C).writePointer(ptr(0));
  } else {
    localeBuffer.add(0x3C).writePointer(
        vector.sharedMode === 'owned' ? sharedMarker : defaultShared);
  }
  setPointerField(vector.monetaryMode, 0x34, monetaryMarker, defaultMonetary);
  setPointerField(vector.numericMode, 0x30, numericMarker, defaultNumeric);
  setPointerField(vector.categoryMode, 0x40, categoryMarker, defaultCategory);
  if (vector.categoryMode === 'owned') {
    localeBuffer.add(0x44).writePointer(categoryTailBuffer.add(0x100));
  }
  setPointerField(vector.timeMode, 0x50, timeBuffer, defaultTime);

  base.add(0xA478).writePointer(defaultShared);
  base.add(0xA5C0).writePointer(defaultMonetary);
  base.add(0xA5C4).writePointer(defaultNumeric);
  base.add(0xA5BC).writePointer(defaultCategory);
  base.add(0xA474).writePointer(defaultTime);

  releaseLocale(localeBuffer);
  return vector.name + '|' + trace + 'markers=' +
      hex32(sharedMarker.readU32()) + ':' +
      hex32(monetaryMarker.readU32()) + ':' +
      hex32(numericMarker.readU32()) + ':' +
      hex32(categoryMarker.readU32()) + ':' +
      hex32(timeBuffer.add(0xB4).readU32()) + ';';
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n trace=' + trace});
}
