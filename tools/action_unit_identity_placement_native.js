const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function hex64(value) {
  return BigInt(value).toString(16).padStart(16, '0');
}
function event(text) { events += text + ';'; }
function fixed(pointer, va) {
  return pointer.equals(address(va)) ? 'fixed' : 'other';
}
function rangeOffset(pointer, base, size) {
  if (pointer.compare(base) < 0 || pointer.compare(base.add(size)) >= 0)
    return 'ffffffff';
  return hex32(pointer.sub(base).toUInt32());
}
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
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

const unitRecord = Memory.alloc(0x24);
const mapEntries = [];
for (let index = 0; index < 0x73; index += 1)
  mapEntries.push(Memory.alloc(0x10));
const imageBuffer = Memory.alloc(0x900);
const sprite = Memory.alloc(0x900);
const coordinates = Memory.alloc(2);

function unitOffset(pointer) {
  return rangeOffset(pointer, unitRecord, 0x24);
}
function mapEntryIndex(pointer) {
  for (let index = 0; index < mapEntries.length; index += 1)
    if (pointer.equals(mapEntries[index])) return hex32(index);
  return 'ffffffff';
}

const resolveIdentity = new NativeCallback(identity => {
  const present = current.vector.resolved !== 0;
  event('resolve:' + hex32(identity) + ':' +
        (present ? 'unit' : 'missing'));
  return present ? unitRecord : ptr(0xffffffff);
}, 'pointer', ['uint'], 'mscdecl');

const configurationType = new NativeCallback((record) => {
  const value = current.vector.configuration_type & 0xff;
  event('type:' + unitOffset(record) + ':' + hex32(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const lookupMapEntry = new NativeCallback((record, index) => {
  const entry = mapEntries[index];
  event('lookup:' + fixed(record, 0x492f90) + ':' + hex32(index) +
        ':' + mapEntryIndex(entry) + ':fixture');
  return entry;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const usesExtendedAnimation = new NativeCallback((record) => {
  const value = current.vector.extended >>> 0;
  event('extended:' + unitOffset(record) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');

const recordCoordinates = new NativeCallback((record) => {
  event('coordinates:' + unitOffset(record) + ':fixture');
  return coordinates;
}, 'pointer', ['pointer'], 'mscdecl');

const copyCoordinates = new NativeCallback((destination, source) => {
  const before = destination.readU16();
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  const after = destination.readU16();
  event('copy:' + hex32(before) + ':' + hex32(after) + ':' +
        rangeOffset(source, coordinates, 2));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const applyMapPosition = new NativeCallback(
    (record, x, y, imageFlags, skipStateUpdate) => {
  event('position:' + unitOffset(record) + ':' + hex32(x & 0xff) + ':' +
        hex32(y & 0xff) + ':' + hex32(imageFlags) + ':' +
        hex32(skipStateUpdate));
  return 1;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const setMapOrigin = new NativeCallback((state, x, y) => {
  event('origin:' + fixed(state, 0x4b4250) + ':' + hex32(x & 0xff) + ':' +
        hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const playSoundReset = new NativeCallback((state, sound, restart) => {
  event('sound:' + fixed(state, 0x4b69b0) + ':' + hex32(sound) + ':' +
        hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');

const refreshActionMap = new NativeCallback((record) => {
  event('refresh:' + unitOffset(record));
}, 'void', ['pointer'], 'mscdecl');

const tileOrigin = new NativeCallback(coordinatesValue => {
  const result = (BigInt(current.vector.origin_low >>> 0) |
      (BigInt(current.vector.origin_high >>> 0) << 32n));
  event('tile-origin:' + hex32(coordinatesValue & 0xffff) + ':' +
        hex64(result));
  return result;
}, 'uint64', ['uint'], 'mscdecl');

const cameraRelativeTile = new NativeCallback((output, packed) => {
  output.writeU16(current.vector.relative & 0xffff);
  event('relative:' + hex32(packed & 0xffff) + ':' +
        hex32(output.readU16()));
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const unitImageIndex = new NativeCallback(() => {
  return current.vector.unit_byte_four & 0xff;
}, 'uchar', ['pointer'], 'mscdecl');

const selectUnitSprite = new NativeCallback(unitIndex => {
  event('sprite:' + hex32(unitIndex) + ':fixture');
  return sprite;
}, 'pointer', ['uint'], 'mscdecl');

const imageContainerInitial = new NativeCallback(container => {
  event('initial:' + fixed(container, 0x4ae4c8) + ':fixture');
  return imageBuffer;
}, 'pointer', ['pointer'], 'mscdecl');

const fillImageBytes = new NativeCallback((destination, count, value) => {
  event('fill:' + rangeOffset(destination, imageBuffer, 0x900) + ':' +
        hex32(count) + ':' + hex32(value));
  destination.writeByteArray(new Array(count).fill(value & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const imageContainerExtent = new NativeCallback(
    (container, imageOffset, firstIndex, count) => {
  const result = imageBuffer.add(imageOffset);
  event('extent:' + fixed(container, 0x4ae4c8) + ':' +
        hex32(imageOffset) + ':' + hex32(firstIndex) + ':' +
        hex32(count) + ':' + rangeOffset(result, imageBuffer, 0x900));
  return result;
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const copyImageBytes = new NativeCallback((source, destination, count) => {
  event('image-copy:' + rangeOffset(source, sprite, 0x900) + ':' +
        rangeOffset(destination, imageBuffer, 0x900) + ':' +
        hex32(count));
  destination.writeByteArray(source.readByteArray(count));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');

const retainFrame = new NativeCallback(() => {
  event('retain');
}, 'void', [], 'mscdecl');

const drawActionFormTile = new NativeCallback((x, y) => {
  event('tile:' + hex32(x) + ':' + hex32(y));
}, 'void', ['int', 'int'], 'mscdecl');

const renderUnitImage = new NativeCallback(
    (x, y, width, height, unitIndex, pixels) => {
  event('render:' + hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unitIndex) + ':' +
        rangeOffset(pixels, imageBuffer, 0x900));
}, 'void', ['int', 'int', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');

const releaseFrame = new NativeCallback(() => {
  event('release');
}, 'void', [], 'mscdecl');

const setTimingDeadline = new NativeCallback((state, amount) => {
  event('deadline:' + fixed(state, 0x4b1b18) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const waitForTiming = new NativeCallback(() => {
  event('wait');
}, 'void', [], 'mscdecl');

const initializeMap = new NativeCallback((state) => {
  event('initialize:' + fixed(state, 0x4b3d08));
}, 'void', ['pointer'], 'mscdecl');

keepAlive.push(resolveIdentity, configurationType, lookupMapEntry,
               usesExtendedAnimation, recordCoordinates, copyCoordinates,
               applyMapPosition, setMapOrigin, playSoundReset,
               refreshActionMap, tileOrigin, cameraRelativeTile,
               unitImageIndex, selectUnitSprite, imageContainerInitial,
               fillImageBytes, imageContainerExtent, copyImageBytes,
               retainFrame, drawActionFormTile, renderUnitImage,
               releaseFrame, setTimingDeadline, waitForTiming,
               initializeMap, unitRecord, imageBuffer, sprite, coordinates,
               ...mapEntries);

muteAudio();
Interceptor.replace(address(0x456079),
                    makeCdeclWrapper(resolveIdentity, 1));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(configurationType, 0, 0));
Interceptor.replace(address(0x418dd0),
                    makeThiscallWrapper(lookupMapEntry, 1, 1));
Interceptor.replace(address(0x4573c1),
                    makeCdeclWrapper(usesExtendedAnimation, 1));
Interceptor.replace(address(0x442b03),
                    makeThiscallWrapper(applyMapPosition, 4, 4));
Interceptor.replace(address(0x403360),
                    makeThiscallWrapper(recordCoordinates, 0, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallWrapper(copyCoordinates, 1, 1));
Interceptor.replace(address(0x45503f),
                    makeThiscallWrapper(setMapOrigin, 2, 2));
Interceptor.replace(address(0x47467a),
                    makeThiscallWrapper(playSoundReset, 2, 2));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallWrapper(refreshActionMap, 0, 0));
Interceptor.replace(address(0x44fa7e),
                    makeCdeclWrapper(tileOrigin, 1));
Interceptor.replace(address(0x44fa1f),
                    makeCdeclWrapper(cameraRelativeTile, 2));
Interceptor.replace(address(0x41c2b0),
                    makeThiscallWrapper(unitImageIndex, 0, 0));
Interceptor.replace(address(0x43e572),
                    makeCdeclWrapper(selectUnitSprite, 1));
Interceptor.replace(address(0x40e090),
                    makeThiscallWrapper(imageContainerInitial, 0, 0));
Interceptor.replace(address(0x47fd13),
                    makeCdeclWrapper(fillImageBytes, 3));
Interceptor.replace(address(0x47fa40),
                    makeThiscallWrapper(imageContainerExtent, 3, 3));
Interceptor.replace(address(0x47fcfd),
                    makeCdeclWrapper(copyImageBytes, 3));
Interceptor.replace(address(0x41e5db),
                    makeCdeclWrapper(retainFrame, 0));
Interceptor.replace(address(0x4036f9),
                    makeCdeclWrapper(drawActionFormTile, 2));
Interceptor.replace(address(0x45137c),
                    makeCdeclWrapper(renderUnitImage, 6));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclWrapper(releaseFrame, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallWrapper(setTimingDeadline, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclWrapper(waitForTiming, 0));
Interceptor.replace(address(0x44a88a),
                    makeThiscallWrapper(initializeMap, 0, 0));
Interceptor.flush();

const placeIdentity = new NativeFunction(
    address(0x4570ee), 'int',
    ['pointer', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(placeIdentity);

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function eventsHash() {
  let hash = 0x811c9dc5;
  for (let index = 0; index < events.length; index += 1) {
    hash ^= events.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function snapshot(vector) {
  current = {vector};
  events = '';
  unitRecord.writeByteArray(new Array(0x24).fill(0xa5));
  unitRecord.add(4).writeU8(vector.unit_byte_four & 0xff);
  for (const entry of mapEntries) {
    entry.writeByteArray(new Array(0x10).fill(0));
    entry.writeU32(0xdeadbeef);
  }
  if (vector.match_index < mapEntries.length) {
    const entry = mapEntries[vector.match_index];
    entry.writeU32(vector.identity >>> 0);
    entry.add(4).writeU16(
        ((vector.entry_x & 0xff) | ((vector.entry_y & 0xff) << 8)) & 0xffff);
    entry.add(8).writeU32(vector.entry_flags >>> 0);
  }
  coordinates.writeU8(vector.coordinate_x & 0xff);
  coordinates.add(1).writeU8(vector.coordinate_y & 0xff);
  imageBuffer.writeByteArray(new Array(0x900).fill(0));
  const spriteBytes = new Uint8Array(0x900);
  for (let index = 0; index < spriteBytes.length; index += 1)
    spriteBytes[index] = (index * 37 + 11) & 0xff;
  sprite.writeByteArray(spriteBytes);

  const result = placeIdentity(address(0x4b5df0), vector.identity >>> 0,
                               vector.first >>> 0, vector.second >>> 0);
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(eventsHash()) +
      ' image=' + hex32(fnv1a(imageBuffer, 0x900));
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
