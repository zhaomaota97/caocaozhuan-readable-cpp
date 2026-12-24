'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

const recordBuffer = Memory.alloc(0x100);
const initializerBuffer = Memory.alloc(0x10);
const temporaryBuffer = Memory.alloc(0x10);
const nestedBuffer = Memory.alloc(0x20);
const timeBuffer = Memory.alloc(0x200);
const localeBuffer = Memory.alloc(0x100);
const staticLocale = base.add(0x92E8);
const temporaryGlobal = base.add(0xA5E8);
const defaultLocaleGlobal = base.add(0x933C);
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function same(pointer, other) {
  return !pointer.isNull() && pointer.equals(other);
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  const value = pointer.toInt32() >>> 0;
  for (let index = 0; index < 6; index += 1) {
    if (value === (0x24000000 + index * 0x1000)) {
      return 'owned-' + index;
    }
  }
  if (same(pointer, initializerBuffer)) return 'initializer';
  if (same(pointer, temporaryBuffer)) return 'temporary';
  if (same(pointer, localeBuffer) || same(pointer, staticLocale)) {
    return 'locale';
  }
  if (same(pointer, recordBuffer)) return 'record';
  for (let index = 0; index < 5; index += 1) {
    if (value === (nestedBuffer.toInt32() >>> 0) + index * 4) {
      return 'nested-' + index;
    }
  }
  return hex32(value);
}

function event(text) {
  trace += text + ';';
}

const freeMemory = new NativeCallback(pointer => {
  event('free=' + label(pointer));
}, 'void', ['pointer'], 'mscdecl');
const lock = new NativeCallback(number => {
  event('lock=' + number);
}, 'void', ['int'], 'mscdecl');
const unlock = new NativeCallback(number => {
  event('unlock=' + number);
}, 'void', ['int'], 'mscdecl');
const releaseLocale = new NativeCallback(locale => {
  event('release-locale=' + label(locale));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(freeMemory, lock, unlock, releaseLocale);
Interceptor.replace(base.add(0x1A99), freeMemory);
Interceptor.replace(base.add(0x2994), lock);
Interceptor.replace(base.add(0x28DF), unlock);
Interceptor.replace(base.add(0x2AB7), releaseLocale);
Interceptor.flush();

const releaseThreadRecord = new NativeFunction(
    base.add(0x1834), 'void', ['pointer'], 'stdcall');
keepAlive.push(releaseThreadRecord);

function clearBuffers() {
  recordBuffer.writeByteArray(new Array(0x100).fill(0));
  initializerBuffer.writeByteArray(new Array(0x10).fill(0));
  temporaryBuffer.writeByteArray(new Array(0x10).fill(0));
  nestedBuffer.writeByteArray(new Array(0x20).fill(0));
  timeBuffer.writeByteArray(new Array(0x200).fill(0));
  localeBuffer.writeByteArray(new Array(0x100).fill(0));
  staticLocale.writeByteArray(new Array(0x54).fill(0));
}

function run(vector) {
  trace = '';
  clearBuffers();

  const ownedOffsets = [0x24, 0x2C, 0x34, 0x3C, 0x44, 0x48];
  for (let index = 0; index < ownedOffsets.length; index += 1) {
    if ((vector.ownedMask & (1 << index)) !== 0) {
      recordBuffer.add(ownedOffsets[index]).writePointer(
          ptr(0x24000000 + index * 0x1000));
    }
  }
  if (vector.initializerMode === 'default') {
    recordBuffer.add(0x54).writePointer(base.add(0x90A0));
  } else if (vector.initializerMode === 'owned') {
    recordBuffer.add(0x54).writePointer(initializerBuffer);
  }

  temporaryBuffer.writeU32(vector.temporaryCount >>> 0);
  if (vector.temporaryMode === 'count' || vector.temporaryMode === 'static') {
    recordBuffer.add(0x60).writePointer(temporaryBuffer);
  }

  let locale = localeBuffer;
  if (vector.localeMode === 'static') locale = staticLocale;
  locale.writeU32(vector.localeCount >>> 0);
  if (vector.localeMode !== 'null') {
    locale.add(0x4C).writePointer(timeBuffer);
    timeBuffer.add(0xB4).writeU32(7);
  }
  if (vector.nestedMode === 'all') {
    locale.add(0x2C).writePointer(nestedBuffer.add(0));
    locale.add(0x34).writePointer(nestedBuffer.add(4));
    locale.add(0x30).writePointer(nestedBuffer.add(8));
    locale.add(0x40).writePointer(nestedBuffer.add(12));
    nestedBuffer.add(16).writeU32(5);
  }
  if (vector.localeMode !== 'null') {
    recordBuffer.add(0x64).writePointer(locale);
  }

  temporaryGlobal.writePointer(temporaryBuffer);
  defaultLocaleGlobal.writePointer(
      vector.localeMode === 'default' ? localeBuffer : ptr(0x30000000));

  releaseThreadRecord(vector.recordPresent ? recordBuffer : ptr(0));

  let output = vector.name + '|' + trace;
  output += 'temporary=' + hex32(temporaryBuffer.readU32()) + ';';
  output += 'locale=' + hex32(locale.readU32()) + ':' +
      hex32(nestedBuffer.readU32()) + ':' +
      hex32(nestedBuffer.add(4).readU32()) + ':' +
      hex32(nestedBuffer.add(8).readU32()) + ':' +
      hex32(nestedBuffer.add(12).readU32()) + ':' +
      hex32(timeBuffer.add(0xB4).readU32()) + ';';
  return output;
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n trace=' + trace});
}
