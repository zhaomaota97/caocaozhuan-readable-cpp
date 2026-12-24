'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

const recordBuffer = Memory.alloc(0x8C);
const ownedLocale = Memory.alloc(0x54);
const staticLocale = base.add(0x92E8);
const defaultLocale = Memory.alloc(0x54);
const ownedNested = Memory.alloc(0x20);
const staticNested = Memory.alloc(0x20);
const defaultNested = Memory.alloc(0x20);
const ownedTime = Memory.alloc(0x200);
const staticTime = Memory.alloc(0x200);
const defaultTime = Memory.alloc(0x200);
const defaultLocaleSlot = base.add(0x933C);
let trace = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  if (pointer.equals(defaultLocale)) return 'default';
  if (pointer.equals(staticLocale)) return 'static';
  if (pointer.equals(ownedLocale)) return 'owned';
  return 'other';
}

const getRecord = new NativeCallback(() => recordBuffer,
                                     'pointer', [], 'mscdecl');
const releaseLocale = new NativeCallback(locale => {
  trace = 'release=' + label(locale) + ';';
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(getRecord, releaseLocale);
Interceptor.replace(base.add(0x17C3), getRecord);
Interceptor.replace(base.add(0x2AB7), releaseLocale);
Interceptor.flush();

const restoreLocale = new NativeFunction(
    base.add(0x2B87), 'pointer', [], 'mscdecl');
keepAlive.push(restoreLocale);

function initialiseLocale(locale, nested, time, count, nestedMode) {
  locale.writeByteArray(new Array(0x54).fill(0));
  nested.writeByteArray(new Array(0x20).fill(0));
  time.writeByteArray(new Array(0x200).fill(0));
  locale.writeU32(count >>> 0);
  locale.add(0x4C).writePointer(time);
  time.add(0xB4).writeU32((count + 10) >>> 0);
  if (nestedMode === 'all') {
    for (let index = 0; index < 4; index += 1) {
      nested.add(index * 4).writeU32((count + 1) >>> 0);
    }
    locale.add(0x2C).writePointer(nested);
    locale.add(0x34).writePointer(nested.add(4));
    locale.add(0x30).writePointer(nested.add(8));
    locale.add(0x40).writePointer(nested.add(12));
  }
}

function localeState(locale, nested, time) {
  return hex32(locale.readU32()) + ':' +
      hex32(nested.readU32()) + ':' +
      hex32(nested.add(4).readU32()) + ':' +
      hex32(nested.add(8).readU32()) + ':' +
      hex32(nested.add(12).readU32()) + ':' +
      hex32(time.add(0xB4).readU32());
}

function run(vector) {
  trace = '';
  recordBuffer.writeByteArray(new Array(0x8C).fill(0));
  initialiseLocale(ownedLocale, ownedNested, ownedTime,
                   vector.oldCount, vector.oldNested);
  initialiseLocale(staticLocale, staticNested, staticTime,
                   vector.oldCount, vector.oldNested);
  initialiseLocale(defaultLocale, defaultNested, defaultTime,
                   vector.defaultCount, vector.defaultNested);
  if (vector.oldMode === 'owned') {
    recordBuffer.add(0x64).writePointer(ownedLocale);
  } else if (vector.oldMode === 'static') {
    recordBuffer.add(0x64).writePointer(staticLocale);
  } else if (vector.oldMode === 'default') {
    recordBuffer.add(0x64).writePointer(defaultLocale);
  }
  defaultLocaleSlot.writePointer(defaultLocale);

  const result = restoreLocale();
  return vector.name + '|' + trace + 'return=' + label(result) +
      ';record=' + label(recordBuffer.add(0x64).readPointer()) +
      ';owned=' + localeState(ownedLocale, ownedNested, ownedTime) +
      ';static=' + localeState(staticLocale, staticNested, staticTime) +
      ';default=' + localeState(defaultLocale, defaultNested, defaultTime) +
      ';';
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack + '\n trace=' + trace});
}
