const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const buffers = new Map();
let current = null;
let trace = '';
let currentArchive = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function event(text) { trace += text + ';'; }
function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--)
    code.push(0xFF, 0x75, 0x08 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9,
            0xC2, externalArguments * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}
function makeThiscallFourCaller(rva) {
  const code = [0x55, 0x89, 0xE5,
                0xFF, 0x75, 0x14,
                0xFF, 0x75, 0x10,
                0xFF, 0x75, 0x0C,
                0xFF, 0x75, 0x08,
                0xB9, 0x44, 0x44, 0x44, 0x44,
                0xE8, 0, 0, 0, 0,
                0x5D, 0xC3];
  const trampoline = Memory.alloc(code.length);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = address(rva);
  trampoline.add(21).writeS32(target.sub(trampoline.add(25)).toInt32());
  keepAlive.push(trampoline);
  return new NativeFunction(
      trampoline, 'void', ['uint32', 'int32', 'int32', 'int32'], 'mscdecl');
}
function bufferFor(offset) {
  const key = offset >>> 0;
  let pointer = buffers.get(key);
  if (pointer === undefined) {
    pointer = Memory.alloc(0x20000);
    buffers.set(key, pointer);
  }
  return pointer;
}
function pointerTag(pointer) {
  for (const [offset, candidate] of buffers) {
    if (candidate.compare(pointer) <= 0) {
      const delta = pointer.sub(candidate).toUInt32();
      if (delta < 0x20000) return hex32((offset + delta) >>> 0);
    }
  }
  return 'unknown:' + pointer.toString();
}

const initialize = new NativeCallback(resource => {
  resource.writeU32(0);
  event('init');
  return resource;
}, 'pointer', ['pointer'], 'mscdecl');
const destroy = new NativeCallback(resource => {
  resource.writeU32(0);
  event('destroy');
}, 'void', ['pointer'], 'mscdecl');
const initializePair = new NativeCallback(pair => pair,
                                           'pointer', ['pointer'], 'mscdecl');
const findUnit = new NativeCallback(record => {
  event('find=' + hex32(current.action >>> 0));
  return current.action >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const unitState = new NativeCallback(record => current.state & 0xFF,
                                     'uint32', ['pointer'], 'mscdecl');
const coordinatePointer = new NativeCallback(record => current.coordinates,
                                             'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((destination, source) => {
  const packed = source.readU16();
  destination.writeU16(packed);
  event('coords=' + (packed & 0xFF) + ',' + (packed >>> 8));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const setOrigin = new NativeCallback((receiver, x, y) => {
  event('origin=' + (x & 0xFF) + ',' + (y & 0xFF));
}, 'void', ['pointer', 'uint32', 'uint32'], 'mscdecl');
const cameraX = new NativeCallback(receiver => current.camera_x | 0,
                                   'int32', ['pointer'], 'mscdecl');
const cameraY = new NativeCallback(receiver => current.camera_y | 0,
                                   'int32', ['pointer'], 'mscdecl');
const score = new NativeCallback(receiver => current.score & 0xFF,
                                 'uint32', ['pointer'], 'mscdecl');
const variant = new NativeCallback(receiver => current.variant & 0xFF,
                                   'uint32', ['pointer'], 'mscdecl');
const noOperation = new NativeCallback(() => {}, 'void', [], 'mscdecl');
const retain = new NativeCallback(() => event('retain'), 'void', [], 'mscdecl');
const release = new NativeCallback(() => event('release'), 'void', [], 'mscdecl');
const deadline = new NativeCallback((receiver, ticks) => {
  event('deadline=' + (ticks >>> 0));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const wait = new NativeCallback(() => event('wait'), 'void', [], 'mscdecl');
const allocate = new NativeCallback((receiver, offset, second, third) => {
  return bufferFor(offset);
}, 'pointer', ['pointer', 'uint32', 'int32', 'int32'], 'mscdecl');
const copyBuffer = new NativeCallback((destination, source, bytes) => {
  event('copy=' + pointerTag(destination) + '>' + pointerTag(source) + ':' +
        hex32(bytes));
}, 'void', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const reverseRows = new NativeCallback((width, rows, source, destination) => {
  event('reverse=' + (width & 0xFFFF) + ',' + (rows | 0) + ':' +
        pointerTag(source) + '>' + pointerTag(destination));
}, 'void', ['uint32', 'int32', 'pointer', 'pointer'], 'mscdecl');
const openArchive = new NativeCallback((resource, archive) => {
  currentArchive = archive.readUtf8String();
  return 1;
}, 'int32', ['pointer', 'pointer'], 'mscdecl');
const decodeSprite = new NativeCallback((resource, index, pixels) => {
  event('open=' + currentArchive + ':' + (index | 0) + ':' +
        pointerTag(pixels));
  return 0;
}, 'uint32', ['pointer', 'int32', 'pointer'], 'mscdecl');
const closeArchive = new NativeCallback(resource => 1,
                                        'uint32', ['pointer'], 'mscdecl');
const playSound = new NativeCallback((receiver, sound, restart) => {
  event('sound=' + (sound | 0) + ',' + (restart | 0));
}, 'void', ['pointer', 'int32', 'int32'], 'mscdecl');
const drawTile = new NativeCallback((x, y) => {
  event('tile=' + (x | 0) + ',' + (y | 0));
}, 'void', ['int32', 'int32'], 'mscdecl');
const renderUnit = new NativeCallback(
    (x, y, width, height, unit, pixels) => {
  event('render=' + (x | 0) + ',' + (y | 0) + ',' + (width >>> 0) + ',' +
        (height >>> 0) + ',' + (unit & 0xFF) + '@' + pointerTag(pixels));
}, 'void', ['int32', 'int32', 'uint32', 'uint32', 'uint32', 'pointer'],
   'mscdecl');
const drawBitmap = new NativeCallback(
    (x, y, width, height, pixels, surface) => {
  event('bitmap=' + (x | 0) + ',' + (y | 0) + ',' + (width >>> 0) + ',' +
        (height | 0) + '@' + pointerTag(pixels) + ':' + (surface >>> 0));
}, 'void',
   ['int32', 'int32', 'uint32', 'int32', 'pointer', 'uint32'], 'mscdecl');
const capture = new NativeCallback((x, y, width, height, pixels) => {
  event('capture=' + (x | 0) + ',' + (y | 0) + ',' + (width >>> 0) + ',' +
        (height | 0) + '@' + pointerTag(pixels));
}, 'void', ['int32', 'int32', 'uint32', 'int32', 'pointer'], 'mscdecl');
const drawMapUnit = new NativeCallback((x, y, unit) => {
  event('map-unit=' + (x | 0) + ',' + (y | 0) + ',' + (unit & 0xFF));
}, 'void', ['int32', 'int32', 'uint32'], 'mscdecl');
const refreshMap = new NativeCallback(receiver => event('refresh'),
                                      'void', ['pointer'], 'mscdecl');
const renderMap = new NativeCallback((receiver, x, y, width, height) => {
  event('map=' + (x & 0xFF) + ',' + (y & 0xFF) + ',' + (width & 0xFF) + ',' +
        (height & 0xFF));
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const saturatingSubtract = new NativeCallback((first, second) => {
  return (first >>> 0) >= (second >>> 0) ? (first - second) >>> 0 : 0;
}, 'uint32', ['uint32', 'uint32'], 'mscdecl');

keepAlive.push(initialize, destroy, initializePair, findUnit, unitState,
               coordinatePointer, copyCoordinates, setOrigin, cameraX, cameraY,
               score, variant, noOperation, retain, release, deadline, wait,
               allocate, copyBuffer, reverseRows, openArchive, decodeSprite,
               closeArchive, playSound, drawTile, renderUnit, drawBitmap,
               capture, drawMapUnit, refreshMap, renderMap, saturatingSubtract);

Interceptor.replace(address(0x4032B0), makeThiscallWrapper(initialize, 0));
Interceptor.replace(address(0x4032D0), makeThiscallWrapper(destroy, 0));
Interceptor.replace(address(0x403340), makeThiscallWrapper(deadline, 1));
Interceptor.replace(address(0x403360), makeThiscallWrapper(coordinatePointer, 0));
Interceptor.replace(address(0x4036F9), makeCdeclWrapper(drawTile, 2));
Interceptor.replace(address(0x4065A0), makeThiscallWrapper(copyCoordinates, 1));
Interceptor.replace(address(0x418C90), makeThiscallWrapper(unitState, 0));
Interceptor.replace(address(0x4192C5), makeThiscallWrapper(closeArchive, 0));
Interceptor.replace(address(0x41C2B0), makeThiscallWrapper(noOperation, 0));
Interceptor.replace(address(0x41E5DB), makeCdeclWrapper(retain, 0));
Interceptor.replace(address(0x41E5F6), makeCdeclWrapper(release, 0));
Interceptor.replace(address(0x41EE53), makeCdeclWrapper(reverseRows, 4));
Interceptor.replace(address(0x41FB35), makeThiscallWrapper(openArchive, 1));
Interceptor.replace(address(0x41FC89), makeThiscallWrapper(decodeSprite, 2));
Interceptor.replace(address(0x42C4E0), makeCdeclWrapper(wait, 0));
Interceptor.replace(address(0x43E320), makeThiscallWrapper(variant, 0));
Interceptor.replace(address(0x43EB1F), makeCdeclWrapper(drawMapUnit, 3));
Interceptor.replace(address(0x43FC48), makeThiscallWrapper(score, 0));
Interceptor.replace(address(0x43FCC9), makeThiscallWrapper(refreshMap, 0));
Interceptor.replace(address(0x45137C), makeCdeclWrapper(renderUnit, 6));
Interceptor.replace(address(0x451913), makeCdeclWrapper(drawBitmap, 6));
Interceptor.replace(address(0x4519E6), makeCdeclWrapper(capture, 5));
Interceptor.replace(address(0x451A93), makeThiscallWrapper(cameraX, 0));
Interceptor.replace(address(0x451AA4), makeThiscallWrapper(cameraY, 0));
Interceptor.replace(address(0x45218F), makeThiscallWrapper(renderMap, 4));
Interceptor.replace(address(0x45503F), makeThiscallWrapper(setOrigin, 2));
Interceptor.replace(address(0x45F670), makeThiscallWrapper(findUnit, 0));
Interceptor.replace(address(0x45F710), makeThiscallWrapper(initializePair, 0));
Interceptor.replace(address(0x47467A), makeThiscallWrapper(playSound, 2));
Interceptor.replace(address(0x47FA40), makeThiscallWrapper(allocate, 3));
Interceptor.replace(address(0x47FA9E), makeCdeclWrapper(saturatingSubtract, 2));
Interceptor.replace(address(0x47FCFD), makeCdeclWrapper(copyBuffer, 3));
Interceptor.flush();

const playEvent = makeThiscallFourCaller(0x45778F);
keepAlive.push(playEvent);

function snapshot(vector) {
  current = vector;
  current.coordinates = Memory.alloc(2);
  current.coordinates.writeU16(vector.coordinate & 0xFFFF);
  trace = '';
  playEvent(vector.action, vector.event, vector.start, vector.finish);
  return 'name=' + vector.name + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
