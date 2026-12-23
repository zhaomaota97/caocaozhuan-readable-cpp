const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const unitBase = moduleBase.add(0x004B2C50 - 0x400000);
let current = null;
let events = '';
let receiver = null;
let itemPixels = null;
let captured = null;
let capturedResult = 0x811C9DC5;
let resultRows = [];
let traceRows = [];

function address(value) { return moduleBase.add(value - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function hexWidth(value, width) {
  return u32(value).toString(16).padStart(width, '0');
}
function event(value) { events += value + ';'; }
function fnv1a(bytes) {
  let hash = 0x811C9DC5;
  for (const byte of bytes) {
    hash = Math.imul((hash ^ byte) >>> 0, 0x01000193) >>> 0;
  }
  return hash >>> 0;
}
function hashMemory(pointer, size) {
  const data = pointer.readByteArray(size);
  return data === null ? 0x811C9DC5 : fnv1a(new Uint8Array(data));
}

function makeThiscallWrapper(callback, stackCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (stackCount === 0) code.push(0xc3);
  else code.push(0xc2, stackCount * 4 & 0xff, stackCount * 4 >> 8);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function installDirect(addressValue, callback) {
  Interceptor.replace(address(addressValue), callback);
  keepAlive.push(callback);
}

function installThis(addressValue, callback, stackCount) {
  const wrapper = makeThiscallWrapper(callback, stackCount);
  Interceptor.replace(address(addressValue), wrapper);
  keepAlive.push(callback);
}

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function fillMemory(target, count, callback) {
  const chunk = [];
  for (let index = 0; index < count; index += 1) {
    chunk.push(callback(index) & 0xff);
    if (chunk.length === 0x4000) {
      target.writeByteArray(chunk);
      target = target.add(chunk.length);
      chunk.length = 0;
    }
  }
  if (chunk.length !== 0) target.writeByteArray(chunk);
}

function unitIndex(pointer) {
  const value = u32(pointer);
  const start = u32(unitBase);
  const delta = value - start;
  return value >= start && delta < 0x73 * 0x24 && delta % 0x24 === 0
      ? delta / 0x24 : -1;
}

function prepare(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x20);
  fillMemory(receiver, 0x20, index => 0x20 + index);
  itemPixels = Memory.alloc(0x900);
  fillMemory(itemPixels, 0x900, () => 0);
  captured = Memory.alloc(0x900);
  fillMemory(captured, 0x900, () => 0);
  capturedResult = hashMemory(captured, 0x900);

  for (let unit = 0; unit < 0x73; unit += 1) {
    const record = unitBase.add(unit * 0x24);
    fillMemory(record, 0x24,
               index => unit * 7 + index * 13 + 1);
    const scan = unit === u32(vector.scan_index);
    record.writeU32(scan ? u32(vector.scan_identity) : u32(0x1000 + unit));
    record.add(6).writeU16(u32(vector.packed_coordinates) & 0xffff);
    record.add(0x0c).writeU8(scan ? vector.scan_configuration & 0xff : 1);
    record.add(0x10).writeU32(scan ? u32(vector.scan_available) : 0);
  }
}

const identity = new NativeCallback(record => {
  const index = unitIndex(record);
  const value = index === u32(current.scan_index)
      ? u32(current.scan_identity) : u32(0x1000 + index);
  event('identity:' + hex32(index >>> 0) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const configuration = new NativeCallback(record => {
  const index = unitIndex(record);
  const value = index === u32(current.scan_index)
      ? current.scan_configuration & 0xff : 1;
  event('configuration:' + hex32(index >>> 0) + ':' + hexWidth(value, 2));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const available = new NativeCallback(record => {
  const index = unitIndex(record);
  const value = index === u32(current.scan_index)
      ? u32(current.scan_available) : 0;
  event('available:' + hex32(index >>> 0) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const secondField = new NativeCallback(() => {
  const value = u32(current.high_resolved);
  event('high:second:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const firstField = new NativeCallback(() => {
  const value = u32(current.high_resolved);
  event('high:first:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const actionEvent = new NativeCallback((identityValue, code, start, finish) => {
  event('event:' + hex32(identityValue) + ':' + hex32(code) + ':' +
        hex32(start) + ':' + hex32(finish));
}, 'void', ['uint', 'uint', 'uint', 'uint'], 'mscdecl');

const actionIndex = new NativeCallback(() => {
  const value = u32(current.action_index);
  event('index:' + hexWidth(value, 2));
  return value & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

const coordinates = new NativeCallback(record => {
  event('coordinates:' + hex32(unitIndex(record) >>> 0));
  return record.add(6);
}, 'pointer', ['pointer'], 'mscdecl');

const origin = new NativeCallback(packed => {
  event('origin:' + hexWidth(packed & 0xffff, 4));
  return (BigInt(u32(current.origin_high)) << 32n) |
      BigInt(u32(current.origin_low));
}, 'uint64', ['uint'], 'mscdecl');

const lookup = new NativeCallback((_container, offset, first, count) => {
  event('lookup:' + hex32(offset) + ':' + hex32(first) + ':' + hex32(count));
  return itemPixels;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const capture = new NativeCallback((x, y, width, height, pixels) => {
  event('capture:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height));
  captured = pixels;
  for (let index = 0; index < width * height; index += 1) {
    pixels.add(index).writeU8((u32(x) + u32(y) + index * 17 + 3) & 0xff);
  }
  capturedResult = hashMemory(pixels, width * height);
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');

const construct = new NativeCallback(pointer => {
  event('construct');
  return pointer;
}, 'pointer', ['pointer'], 'mscdecl');

const openResource = new NativeCallback((_resource, path) => {
  const valid = path !== null && path.readUtf8String() === 'ITEM.E5';
  event('open:' + (valid ? 'ITEM.E5' : 'invalid'));
  return valid ? 1 : 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const decode = new NativeCallback((_resource, index, output) => {
  event('decode:' + hex32(index));
  for (let byte = 0; byte < 0x900; byte += 1) {
    output.add(byte).writeU8((u32(index) * 19 + byte * 29 + 7) & 0xff);
  }
  return 0x900;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');

const closeResource = new NativeCallback(() => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const destroyResource = new NativeCallback(() => {
  event('destroy');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

const sound = new NativeCallback((_state, value, restart) => {
  event('sound:' + hex32(value) + ':' + hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');

const retain = new NativeCallback(() => { event('retain'); }, 'void', [], 'mscdecl');
const wait = new NativeCallback(() => { event('wait'); }, 'void', [], 'mscdecl');
const release = new NativeCallback(() => { event('release'); }, 'void', [], 'mscdecl');

const draw = new NativeCallback((x, y, width, height, pixels, state) => {
  event('draw:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(state) + ':' +
        hex32(hashMemory(pixels, width * height)));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer', 'uint'], 'mscdecl');

const deadline = new NativeCallback((_timing, ticks) => {
  event('deadline:' + hex32(ticks));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const recordEntry = new NativeCallback(index => {
  event('record:' + hex32(index));
  return index;
}, 'uint', ['uint'], 'mscdecl');

const title = new NativeCallback((mode, text, recordValue) => {
  event('title:' + hex32(mode) + ':' + hex32(text) + ':' +
        hex32(recordValue));
  return mode;
}, 'uint', ['uint', 'pointer', 'uint'], 'mscdecl');

const itemClass = new NativeCallback(() => {
  const value = current.item_class & 0xff;
  event('class:' + hexWidth(value, 2));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const itemEarly = new NativeCallback(() => {
  const value = u32(current.early_flag);
  event('early:' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const add = new NativeCallback((_receiver, item) => {
  event('add:' + hexWidth(item, 2));
  return item & 0xff;
}, 'uchar', ['pointer', 'uchar'], 'mscdecl');

const insert = new NativeCallback((_receiver, item, amount, flag) => {
  event('insert:' + hexWidth(item, 2) + ':' + hexWidth(amount, 2) + ':' +
        hexWidth(flag, 2));
  return 0;
}, 'uchar', ['pointer', 'uchar', 'uchar', 'uchar'], 'mscdecl');

const refresh = new NativeCallback(record => {
  event('refresh:' + hex32(unitIndex(record) >>> 0));
}, 'void', ['pointer'], 'mscdecl');

function installDependencies() {
  installThis(0x0045F670, identity, 0);
  installThis(0x00418C90, configuration, 0);
  installThis(0x00472C90, available, 0);
  installThis(0x004560F0, secondField, 0);
  installThis(0x0045602B, firstField, 0);
  installDirect(0x0045778F, actionEvent);
  installThis(0x00477ADC, actionIndex, 0);
  installThis(0x00403360, coordinates, 0);
  installDirect(0x0044FA7E, origin);
  installThis(0x0047FA40, lookup, 3);
  installDirect(0x0047E251, capture);
  installThis(0x004032B0, construct, 0);
  installThis(0x0041FB35, openResource, 1);
  installThis(0x0041FC89, decode, 2);
  installThis(0x004192C5, closeResource, 0);
  installThis(0x004032D0, destroyResource, 0);
  installThis(0x0047467A, sound, 2);
  installDirect(0x0041E5DB, retain);
  installDirect(0x00451913, draw);
  installThis(0x00403340, deadline, 1);
  installDirect(0x0042C4E0, wait);
  installDirect(0x0041E5F6, release);
  installDirect(0x0040BEB8, recordEntry);
  installDirect(0x0042F699, title);
  installThis(0x0040C6EA, itemClass, 0);
  installThis(0x0040C76E, itemEarly, 0);
  installThis(0x0040DA45, add, 1);
  installThis(0x0040D79C, insert, 3);
  installThis(0x0043FCC9, refresh, 0);
}

const callTarget = new NativeFunction(
    address(0x0045991B), 'void',
    ['pointer', 'uint', 'uchar', 'int', 'uint', 'int'], 'thiscall');

function runOne(vector) {
  prepare(vector);
  callTarget(receiver, u32(vector.item_index), vector.amount & 0xff,
             vector.show_item | 0, u32(vector.target), vector.secondary | 0);
  resultRows.push(
      'name=' + vector.name +
      ' events=' + hex32(fnv1a(Array.from(new Uint8Array(
          events.split('').map(character => character.charCodeAt(0) & 0xff))))) +
      ' captured=' + hex32(capturedResult) +
      ' item=' + hex32(hashMemory(itemPixels, 0x900)) +
      ' receiver=' + hex32(hashMemory(receiver, 0x20)));
  traceRows.push(events);
}

try {
  muteAudio();
  installDependencies();
  for (const vector of vectors) {
    runOne(vector);
  }
  send({done: true, rows: resultRows, traces: traceRows});
} catch (error) {
  send({error: String(error) + '\n' + (error.stack || '')});
}
