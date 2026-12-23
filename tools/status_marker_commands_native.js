const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let trace = '';
let records = null;
let objectCells = null;
let markerCells = null;
let terrainCells = null;
let effectTiles = null;
let mapStorage = null;
let resource = null;
let soundState = null;
let commandObject = null;
let commandStream = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { trace += text + ';'; }

function appendWord(bytes, value) {
  bytes.push(u32(value) & 0xff, (u32(value) >>> 8) & 0xff);
}

function appendSelectedValue(bytes, selector, value) {
  appendWord(bytes, selector);
  appendWord(bytes, value);
  if (u32(selector) === 4) appendWord(bytes, u32(value) >>> 16);
}

function makeActionTerrainCommand(vector, remove) {
  const bytes = [];
  appendSelectedValue(bytes, 0x42, vector.flag);
  appendSelectedValue(bytes, 0x43, remove ? 1 : 0);
  appendSelectedValue(bytes, 0x44, remove ? 0 : vector.marker);
  appendSelectedValue(bytes, 4, vector.x);
  appendSelectedValue(bytes, 4, vector.y);
  appendSelectedValue(bytes, 0x26, vector.set_origin);
  appendSelectedValue(bytes, 0x26, remove ? 0 : vector.skip_side_effects);
  return bytes;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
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

function makeFastcallWrapper(callback) {
  const code = [0x55, 0x89, 0xe5, 0x51, 0xb8, 0, 0, 0, 0,
                0xff, 0xd0, 0x83, 0xc4, 0x04, 0xc9, 0xc3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(5).writePointer(callback);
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

function cellIndex(vector, x, y) {
  return u32(x) + u32(y) * u32(vector.width);
}

function setRecord(vector, index, marker, original, flag) {
  records.add(index * 5).writeByteArray([
    vector.x & 0xff, vector.y & 0xff, marker & 0xff,
    original & 0xff, flag & 0xff,
  ]);
  objectCells.add(cellIndex(vector, vector.x, vector.y)).writeU8(marker & 0xff);
}

function prepare(vector) {
  current = vector;
  trace = '';
  records = address(0x4b3d21);
  fillMemory(records, 0xfa * 5, () => 0xff);
  const cellCount = u32(vector.width) * u32(vector.height);
  mapStorage = Memory.alloc(0x1f40 + cellCount);
  mapStorage.writeByteArray(new Array(0x1f40 + cellCount).fill(0));
  objectCells = mapStorage.add(0x640);
  markerCells = mapStorage.add(0x1f40);
  fillMemory(objectCells, cellCount, index => 0x20 + (index & 0x1f));
  fillMemory(markerCells, cellCount, () => 0);
  terrainCells = Memory.alloc(cellCount * 0x900);
  fillMemory(terrainCells, cellCount * 0x900, index => index * 17 + 3);
  effectTiles = Memory.alloc(9 * 0x900);
  fillMemory(effectTiles, 9 * 0x900, () => 0);
  resource = Memory.alloc(65 * 4);
  fillMemory(resource, 65 * 4, () => 0);
  soundState = Memory.alloc(8);
  fillMemory(soundState, 8, () => 0);

  switch (u32(vector.setup)) {
    case 1:
      setRecord(vector, 0, 0x33, 0x44, vector.flag);
      break;
    case 2:
      records.add(0).writeByteArray([
        (vector.x ^ 1) & 0xff, vector.y & 0xff, 0x21, 0x22, 0x01,
      ]);
      setRecord(vector, 1, 0x33, 0x44, vector.flag);
      break;
    case 3:
      if (u32(vector.x) + 1 < u32(vector.width)) {
        objectCells.add(cellIndex(vector, u32(vector.x) + 1, vector.y))
            .writeU8(0x11);
      }
      break;
    case 4:
      if (u32(vector.y) + 1 < u32(vector.height)) {
        objectCells.add(cellIndex(vector, vector.x, u32(vector.y) + 1))
            .writeU8(0x11);
      }
      break;
    case 5:
      for (let index = 0; index < 0xfa; index += 1)
        records.add(index * 5 + 4).writeU8(0);
      break;
    case 6:
      setRecord(vector, 0, 0x21, 0x22, u32(vector.flag) ^ 1);
      setRecord(vector, 1, 0x33, 0x44, vector.flag);
      break;
    case 7:
      setRecord(vector, 0xf9, 0x33, 0x44, vector.flag);
      break;
    default:
      break;
  }

  address(0x4b422c).writeU8(vector.width & 0xff);
  address(0x4b422d).writeU8(vector.height & 0xff);
  address(0x4b4254).writeU32(u32(vector.camera_x));
  address(0x4b4258).writeU32(u32(vector.camera_y));
  address(0x4b0770).writeU16(u32(vector.pulse) & 0xffff);
}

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

function addU32(hash, value) {
  for (let shift = 0; shift < 32; shift += 8) {
    hash ^= (u32(value) >>> shift) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function stateHash(vector) {
  let hash = 0x811c9dc5;
  hash = addString(hash, trace);
  hash = addBytes(hash, records, 0xfa * 5);
  hash = addBytes(hash, objectCells, u32(vector.width) * u32(vector.height));
  hash = addBytes(hash, markerCells, u32(vector.width) * u32(vector.height));
  hash = addBytes(hash, terrainCells, u32(vector.width) * u32(vector.height) * 0x900);
  hash = addBytes(hash, effectTiles, 9 * 0x900);
  hash = addU32(hash, vector.width);
  hash = addU32(hash, vector.height);
  return hash >>> 0;
}

function partHash(pointer, count) {
  return hex32(addBytes(0x811c9dc5, pointer, count));
}

function stateParts(vector) {
  let traceHash = 0x811c9dc5;
  traceHash = addString(traceHash, trace);
  return hex32(traceHash) + ':' +
      partHash(records, 0xfa * 5) + ':' +
      partHash(objectCells, u32(vector.width) * u32(vector.height)) + ':' +
      partHash(markerCells, u32(vector.width) * u32(vector.height)) + ':' +
      partHash(terrainCells, u32(vector.width) * u32(vector.height) * 0x900) + ':' +
      partHash(effectTiles, 9 * 0x900);
}

const mapContainer = address(0x4aeb38);
const terrainContainer = address(0x4ae4a8);
const effectContainer = address(0x4ae4c8);
const selectContainer = new NativeCallback(
    (object, offset, unused1, unused2) => {
      const objectAddress = u32(object);
      if (objectAddress === u32(mapContainer)) return mapStorage.add(u32(offset));
      if (objectAddress === u32(terrainContainer))
        return terrainCells.add(u32(offset));
      if (objectAddress === u32(effectContainer))
        return effectTiles.add(u32(offset));
      event('unknown-container=' + hex32(objectAddress));
      return ptr(0);
    }, 'pointer', ['uint', 'uint', 'uint', 'pointer'], 'mscdecl');
keepAlive.push(selectContainer);
Interceptor.replace(address(0x47fa40),
                    makeThiscallWrapper(selectContainer, 3, 3));

const setOrigin = new NativeCallback((object, x, y) => {
  event('origin=' + hex32(u32(x) & 0xff) + ':' + hex32(u32(y) & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
keepAlive.push(setOrigin);
Interceptor.replace(address(0x45503f),
                    makeThiscallWrapper(setOrigin, 2, 2));

const clearResource = new NativeCallback(object => {
  event('clear');
  object.writeU32(0);
  return object;
}, 'pointer', ['pointer'], 'mscdecl');
const openResource = new NativeCallback((object, path) => {
  event('open=' + path.readUtf8String());
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const decodeResource = new NativeCallback((object, index, output) => {
  event('decode=' + hex32(index));
  fillMemory(output, 9 * 0x900, () => u32(index) + 1);
  return 1;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const closeResource = new NativeCallback(object => {
  event('close');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const destroyResource = new NativeCallback(object => {
  event('destroy');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
keepAlive.push(clearResource, openResource, decodeResource,
               closeResource, destroyResource);
Interceptor.replace(address(0x4032b0), makeFastcallWrapper(clearResource));
Interceptor.replace(address(0x41fb35),
                    makeThiscallWrapper(openResource, 1, 1));
Interceptor.replace(address(0x41fc89),
                    makeThiscallWrapper(decodeResource, 2, 2));
Interceptor.replace(address(0x4192c5),
                    makeFastcallWrapper(closeResource));
Interceptor.replace(address(0x4032d0),
                    makeFastcallWrapper(destroyResource));

const playSound = new NativeCallback((object, sound, restart) => {
  event('sound=' + hex32(sound) + ':' + hex32(restart));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  event('deadline=' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const wait = new NativeCallback(() => { event('wait'); }, 'void', [], 'mscdecl');
const refresh = new NativeCallback((object, x, y, width, height) => {
  event('refresh=' + hex32(u32(x) & 0xff) + ':' + hex32(u32(y) & 0xff) +
        ':' + hex32(u32(width) & 0xff) + ':' + hex32(u32(height) & 0xff));
}, 'void', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(playSound, setDeadline, wait, refresh);
Interceptor.replace(address(0x47467a),
                    makeThiscallWrapper(playSound, 2, 2));
Interceptor.replace(address(0x403340),
                    makeThiscallWrapper(setDeadline, 1, 1));
Interceptor.replace(address(0x42c4e0), wait);
Interceptor.replace(address(0x453b48),
                    makeThiscallWrapper(refresh, 4, 4));
Interceptor.flush();

muteAudio();

const placeMarker = new NativeFunction(
    address(0x456140), 'void',
    ['uint', 'uint', 'uint', 'uint', 'int', 'int'], 'stdcall');
const removeMarker = new NativeFunction(
    address(0x4567c1), 'void',
    ['uint', 'uint', 'uint', 'int'], 'stdcall');
const dispatchTerrainEdit = new NativeFunction(
    address(0x4166eb), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(placeMarker, removeMarker, dispatchTerrainEdit);

function snapshot(vector) {
  prepare(vector);
  let result = 0;
  let commandSummary = '';
  const operation = u32(vector.operation);
  if (operation === 0) {
    placeMarker(vector.x, vector.y, vector.marker, vector.flag,
                vector.set_origin | 0, vector.skip_side_effects | 0);
  } else if (operation === 1) {
    removeMarker(vector.x, vector.y, vector.flag, vector.set_origin | 0);
  } else {
    const bytes = makeActionTerrainCommand(vector, operation === 3);
    commandStream = Memory.alloc(bytes.length);
    commandStream.writeByteArray(bytes);
    commandObject = Memory.alloc(0x20);
    commandObject.writeByteArray(new Array(0x20).fill(0));
    commandObject.add(0x0c).writePointer(commandStream);
    result = dispatchTerrainEdit(commandObject);
    const cursor = commandObject.add(0x0c).readPointer();
    commandSummary = ' result=' + hex32(result) +
        ' command=' + hex32(addBytes(0x811c9dc5, commandStream, bytes.length)) +
        ' consumed=' + hex32(commandObject.add(0x08).readU32()) +
        ' cursor=' + hex32((u32(cursor) - u32(commandStream)) >>> 0);
    keepAlive.push(commandStream, commandObject);
  }
  traces.push(trace);
  return 'name=' + vector.name + ' state=' + hex32(stateHash(vector)) +
      ' parts=' + stateParts(vector) + commandSummary;
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
