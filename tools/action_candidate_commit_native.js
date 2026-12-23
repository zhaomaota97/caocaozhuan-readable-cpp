const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
const traces = [];
let record = null;
let nested = null;
let image = null;
let sprite = null;
let toggled = 0xffffffff;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclWrapper(callback, stackCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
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

function rangeOffset(pointer, base, size) {
  const value = u32(pointer);
  const start = u32(base);
  return value >= start && value - start < size
      ? hex32(value - start)
      : 'outside';
}

function label(pointer) {
  if (pointer === null) return 'null';
  if (pointer.equals(record)) return 'record';
  if (pointer.equals(nested)) return 'nested';
  if (pointer.equals(image)) return 'image';
  if (pointer.equals(sprite)) return 'sprite';
  return hex32(pointer);
}

function prepare(vector) {
  current = vector;
  events = '';
  toggled = 0xffffffff;
  record = Memory.alloc(0x24);
  fillMemory(record, 0x24, index => 0x40 + index);
  record.add(4).writeU8(vector.unit_class & 0xff);
  record.add(6).writeU8(vector.x & 0xff);
  record.add(7).writeU8(vector.y & 0xff);
  nested = Memory.alloc(0x10);
  fillMemory(nested, 0x10, index => 0x80 + index);
  nested.add(8).writeU32(u32(vector.nested_flags));
  image = Memory.alloc(0x900);
  sprite = Memory.alloc(0x900);
  fillMemory(image, 0x900, index => index * 13 + 7);
  fillMemory(sprite, 0x900, index => index * 29 + 11);
}

const resolveIdentity = new NativeCallback(identity => {
  const present = u32(current.resolved) !== 0;
  event('resolve:' + hex32(identity) + ':' + (present ? 'record' : 'missing'));
  return present ? record : ptr(0xffffffff);
}, 'pointer', ['uint'], 'mscdecl');
const configurationType = new NativeCallback(object => {
  event('type:' + label(object) + ':' + hex32(current.configuration_type));
  return current.configuration_type & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');
const lookupNested = new NativeCallback((base, index) => {
  const identity = u32(index) === u32(current.match_index)
      ? u32(current.identity)
      : (u32(current.identity) ^ 0x80000000) >>> 0;
  nested.writeU32(identity);
  event('nested:' + hex32(base) + ':' + hex32(index) + ':' + label(nested));
  return nested;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const kindFlag = new NativeCallback(kind => {
  const value = u32(kind) & 0xff;
  event('kind:' + hex32(value));
  let result = 0x40;
  if (value === 0) result = 0x20;
  else if (value === 1) result = 0x08;
  else if (value === 2) result = 0x40;
  else if (value === 3) result = 0x10;
  return result;
}, 'uint', ['uint'], 'mscdecl');
const extended = new NativeCallback(object => {
  event('extended:' + label(object) + ':' + hex32(current.extended));
  return current.extended;
}, 'uint', ['pointer'], 'mscdecl');
const initializeAction = new NativeCallback(
    (object, identity, flags, x, y) => {
  event('initialize:' + label(object) + ':' + hex32(identity) + ':' +
        hex32(flags) + ':' + hex32(u32(x) & 0xff) + ':' +
        hex32(u32(y) & 0xff));
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const playSound = new NativeCallback((state, sound, restart) => {
  event('sound:' + hex32(state) + ':' + hex32(sound) + ':' +
        hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const setOrigin = new NativeCallback((state, x, y) => {
  event('origin:' + hex32(state) + ':' + hex32(u32(x) & 0xff) + ':' +
        hex32(u32(y) & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const refresh = new NativeCallback(object => {
  event('refresh:' + label(object));
}, 'void', ['pointer'], 'mscdecl');
const tileOrigin = new NativeCallback(coordinates => {
  event('tile-origin:' + hex32(coordinates & 0xffff) + ':' +
        hex32(current.origin_low) + ':' + hex32(current.origin_high));
  return (BigInt(u32(current.origin_low)) |
      (BigInt(u32(current.origin_high)) << 32n));
}, 'uint64', ['uint'], 'mscdecl');
const relativeTile = new NativeCallback((output, coordinates) => {
  output.writeU16(current.relative & 0xffff);
  event('relative:' + hex32(coordinates) + ':' + hex32(output.readU16()));
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const recordClass = new NativeCallback(object => {
  const value = current.unit_class & 0xff;
  event('class:' + label(object) + ':' + hex32(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');
const selectSprite = new NativeCallback(unitIndex => {
  event('sprite:' + hex32(unitIndex));
  return sprite;
}, 'pointer', ['uint'], 'mscdecl');
const imageContainer = new NativeCallback(container => {
  event('initial:' + hex32(container));
  return image;
}, 'pointer', ['pointer'], 'mscdecl');
const fillImage = new NativeCallback((destination, count, value) => {
  event('fill:' + rangeOffset(destination, image, 0x900) + ':' +
        hex32(count) + ':' + hex32(value));
  destination.writeByteArray(new Array(u32(count)).fill(value & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const imageSlice = new NativeCallback((container, offset, first, count) => {
  event('slice:' + hex32(container) + ':' + hex32(offset) + ':' +
        hex32(first) + ':' + hex32(count));
  return image.add(u32(offset));
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const copyImage = new NativeCallback((source, destination, count) => {
  event('copy:' + rangeOffset(source, sprite, 0x900) + ':' +
        rangeOffset(destination, image, 0x900) + ':' + hex32(count));
  destination.writeByteArray(source.readByteArray(u32(count)));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const retainFrame = new NativeCallback(() => event('retain'),
                                       'void', [], 'mscdecl');
const releaseFrame = new NativeCallback(() => event('release'),
                                        'void', [], 'mscdecl');
const drawTile = new NativeCallback((x, y) => {
  event('draw:' + hex32(x) + ':' + hex32(y));
}, 'void', ['int', 'int'], 'mscdecl');
const renderImage = new NativeCallback(
    (x, y, width, height, unitIndex, pixels) => {
  event('render:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unitIndex) + ':' +
        rangeOffset(pixels, image, 0x900));
}, 'void', ['int', 'int', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const deadline = new NativeCallback((state, amount) => {
  event('deadline:' + hex32(state) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const wait = new NativeCallback(() => event('wait'), 'void', [], 'mscdecl');
const initializeMap = new NativeCallback(state => {
  event('map:' + hex32(state));
}, 'void', ['pointer'], 'mscdecl');
const actionValue = new NativeCallback(object => {
  const value = u32(current.action_value);
  event('value:' + label(object) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const toggleAction = new NativeCallback(action => {
  toggled = u32(action);
  event('toggle:' + hex32(action));
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(resolveIdentity, configurationType, lookupNested, kindFlag,
               extended, initializeAction, playSound, setOrigin, refresh,
               tileOrigin, relativeTile, recordClass, selectSprite,
               imageContainer, fillImage, imageSlice, copyImage, retainFrame,
               releaseFrame, drawTile, renderImage, deadline, wait,
               initializeMap, actionValue, toggleAction);

muteAudio();
Interceptor.replace(address(0x456079), makeCdeclWrapper(resolveIdentity, 1));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(configurationType, 0, 0));
Interceptor.replace(address(0x418dd0),
                    makeThiscallWrapper(lookupNested, 1, 1));
Interceptor.replace(address(0x449b27), makeCdeclWrapper(kindFlag, 1));
Interceptor.replace(address(0x4573c1), makeCdeclWrapper(extended, 1));
Interceptor.replace(address(0x44274c),
                    makeThiscallWrapper(initializeAction, 4, 4));
Interceptor.replace(address(0x47467a),
                    makeThiscallWrapper(playSound, 2, 2));
Interceptor.replace(address(0x45503f),
                    makeThiscallWrapper(setOrigin, 2, 2));
Interceptor.replace(address(0x43fcc9), makeThiscallWrapper(refresh, 0, 0));
Interceptor.replace(address(0x44fa7e), makeCdeclWrapper(tileOrigin, 1));
Interceptor.replace(address(0x44fa1f), makeCdeclWrapper(relativeTile, 2));
Interceptor.replace(address(0x41c2b0),
                    makeThiscallWrapper(recordClass, 0, 0));
Interceptor.replace(address(0x43e572), makeCdeclWrapper(selectSprite, 1));
Interceptor.replace(address(0x40e090),
                    makeThiscallWrapper(imageContainer, 0, 0));
Interceptor.replace(address(0x47fd13), makeCdeclWrapper(fillImage, 3));
Interceptor.replace(address(0x47fa40),
                    makeThiscallWrapper(imageSlice, 3, 3));
Interceptor.replace(address(0x47fcfd), makeCdeclWrapper(copyImage, 3));
Interceptor.replace(address(0x41e5db), makeCdeclWrapper(retainFrame, 0));
Interceptor.replace(address(0x4036f9), makeCdeclWrapper(drawTile, 2));
Interceptor.replace(address(0x45137c), makeCdeclWrapper(renderImage, 6));
Interceptor.replace(address(0x41e5f6), makeCdeclWrapper(releaseFrame, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallWrapper(deadline, 1, 1));
Interceptor.replace(address(0x42c4e0), makeCdeclWrapper(wait, 0));
Interceptor.replace(address(0x44a88a),
                    makeThiscallWrapper(initializeMap, 0, 0));
Interceptor.replace(address(0x45f670),
                    makeThiscallWrapper(actionValue, 0, 0));
Interceptor.replace(address(0x479a01), makeCdeclWrapper(toggleAction, 1));
Interceptor.flush();

const commitCandidate = new NativeFunction(
    address(0x4591a1), 'int', ['uint', 'uint', 'uint', 'uint'],
    'stdcall');
keepAlive.push(commitCandidate);

function addBytes(hash, pointer, count) {
  for (let index = 0; index < count; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function addString(hash, text) {
  for (let index = 0; index < text.length; index += 1) {
    hash ^= text.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function snapshot(vector) {
  prepare(vector);
  const result = commitCandidate(
      vector.identity, vector.x & 0xff, vector.y & 0xff, vector.kind & 0xff);
  const row = 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(addString(0x811c9dc5, events)) +
      ' record=' + hex32(addBytes(0x811c9dc5, record, 0x24)) +
      ' nested=' + hex32(addBytes(0x811c9dc5, nested, 0x10)) +
      ' image=' + hex32(addBytes(0x811c9dc5, image, 0x900)) +
      ' toggled=' + hex32(toggled);
  traces.push(events);
  return row;
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + events, traces});
}
