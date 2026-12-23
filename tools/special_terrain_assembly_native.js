const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';
let coordinateCount = 0;
let mapBuffer = null;
let imageBuffer = null;
let tileBuffer = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function byteHex(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, '0');
}
function wordHex(value) {
  return u32(value).toString(16).padStart(8, '0');
}
function event(text) { events += text + ';'; }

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

const writeCoordinate = new NativeCallback((coordinate, x, y) => {
  coordinateCount += 1;
  coordinate.writeU8(x & 0xff);
  coordinate.add(1).writeU8(y & 0xff);
  return coordinate;
}, 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');

const resolveBuffer = new NativeCallback((owner, offset, _secondary, _alignment) => {
  const value = u32(owner);
  if (value === 0x004aeb38) return mapBuffer;
  if (value === 0x004ae4c8) return imageBuffer;
  if (value === 0x004ae4a8) return tileBuffer.add(u32(offset));
  return ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const beginLoader = new NativeCallback((_loader) => {}, 'void', ['pointer'],
                                       'mscdecl');

const openGate = new NativeCallback((_loader, filename) => {
  return u32(filename) === 0x0048bbb8 ? 1 : 0;
}, 'int', ['pointer', 'pointer'], 'mscdecl');

const readGate = new NativeCallback((_loader, entry, destination) => {
  entry = u32(entry);
  event('gate=' + wordHex(entry));
  const bytes = new Uint8Array(0x900);
  for (let index = 0; index < bytes.length; index += 1)
    bytes[index] = (index * 17 + entry * 31) & 0xff;
  destination.writeByteArray(bytes);
  return 0x900;
}, 'uint', ['pointer', 'uint', 'pointer'], 'mscdecl');

const finishLoader = new NativeCallback((_loader) => 1, 'uint', ['pointer'],
                                        'mscdecl');

const destroyLoader = new NativeCallback((_loader) => {
  event('destroy');
}, 'void', ['pointer'], 'mscdecl');

const copyBytes = new NativeCallback((source, destination, length) => {
  const slot = (u32(source) - u32(imageBuffer)) >>> 0;
  event('copy=' + slot.toString(16).padStart(4, '0'));
  destination.writeByteArray(source.readByteArray(u32(length)));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(writeCoordinate, resolveBuffer, beginLoader, openGate, readGate,
               finishLoader, destroyLoader, copyBytes);
muteAudio();
Interceptor.replace(address(0x418cd0), makeThiscallWrapper(writeCoordinate, 2, 2));
Interceptor.replace(address(0x47fa40), makeThiscallWrapper(resolveBuffer, 3, 3));
Interceptor.replace(address(0x4032b0), makeThiscallWrapper(beginLoader, 0, 0));
Interceptor.replace(address(0x41fb35), makeThiscallWrapper(openGate, 1, 1));
Interceptor.replace(address(0x41fc89), makeThiscallWrapper(readGate, 2, 2));
Interceptor.replace(address(0x4192c5), makeThiscallWrapper(finishLoader, 0, 0));
Interceptor.replace(address(0x4032d0), makeThiscallWrapper(destroyLoader, 0, 0));
Interceptor.replace(address(0x47fcfd), makeCdeclWrapper(copyBytes, 3));
Interceptor.flush();

const assemble = new NativeFunction(address(0x456de6), 'void', [], 'mscdecl');
keepAlive.push(assemble);

function fnv1a(buffer, length) {
  let hash = 2166136261;
  for (let index = 0; index < length; index += 1) {
    hash ^= buffer.add(index).readU8();
    hash = Math.imul(hash, 16777619) >>> 0;
  }
  return hash >>> 0;
}

function snapshot(vector) {
  current = vector;
  events = '';
  coordinateCount = 0;
  mapBuffer = Memory.alloc(0x10000);
  imageBuffer = Memory.alloc(0x5100);
  tileBuffer = Memory.alloc(0x900 * 16);
  mapBuffer.writeByteArray(new Uint8Array(0x10000));
  imageBuffer.writeByteArray(new Uint8Array(0x5100));
  const tiles = new Uint8Array(0x900 * 16);
  for (let index = 0; index < tiles.length; index += 1)
    tiles[index] = (index * 13 + 7) & 0xff;
  tileBuffer.writeByteArray(tiles);

  const records = new Uint8Array(0xfa * 5);
  for (let index = 0; index < 0xfa; index += 1)
    records[index * 5 + 4] = 0xff;
  for (const entry of vector.entries) {
    const offset = entry.index * 5;
    records[offset] = entry.x;
    records[offset + 1] = entry.y;
    records[offset + 2] = entry.tile;
    records[offset + 3] = entry.overlay;
    records[offset + 4] = entry.asset;
    event('record=' + byteHex(entry.index) + ':' + byteHex(entry.x) + ':' +
          byteHex(entry.y) + ':' + byteHex(entry.tile) + ':' +
          byteHex(entry.overlay) + ':' + byteHex(entry.asset));
  }
  address(0x4b3d21).writeByteArray(records);
  address(0x4b422c).writeU8(vector.width);
  address(0x4b422d).writeU8(vector.height);
  assemble();
  return 'name=' + vector.name + ' trace=' + events + ' coordinates=' +
      coordinateCount + ' map=' + wordHex(fnv1a(mapBuffer, 0x10000)) +
      ' image=' + wordHex(fnv1a(imageBuffer, 0x5100)) +
      ' tiles=' + wordHex(fnv1a(tileBuffer, 0x900 * 16));
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
