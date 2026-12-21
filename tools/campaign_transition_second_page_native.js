const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';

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

const coordinateBuffer = Memory.alloc(2);
const initializePair = new NativeCallback(pair => {
  pair.writeU8(0x5A);
  pair.add(1).writeU8(0xA5);
  event('pair');
  return pair;
}, 'pointer', ['pointer'], 'mscdecl');
const restore = new NativeCallback((receiver, text, mode) => {
  event('restore=' + hex32(receiver) + ':' + hex32(text) + ':' + hex32(mode));
  return current.restore_result >>> 0;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const markTile = new NativeCallback(coordinate => {
  event('mark=' + hex32(coordinate & 0xFFFF));
}, 'void', ['uint32'], 'mscdecl');
const clearTile = new NativeCallback(coordinate => {
  event('clear=' + hex32(coordinate & 0xFFFF));
}, 'void', ['uint32'], 'mscdecl');
const coordinates = new NativeCallback(record => {
  event('coordinates=' + hex32(record));
  return coordinateBuffer;
}, 'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((pair, source) => {
  const low = source.readU8();
  const high = source.add(1).readU8();
  pair.writeU8(low);
  pair.add(1).writeU8(high);
  event('copy=' + low.toString(16).padStart(2, '0') + ':' +
        high.toString(16).padStart(2, '0'));
  return pair;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const actionRestore = new NativeCallback(
    (receiver, action, x, y, target) => {
  event('action-restore=' + hex32(receiver) + ':' + hex32(action) + ':' +
        hex32(x) + ':' + hex32(y) + ':' + hex32(target));
  return current.action_result | 0;
}, 'int32', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const select = new NativeCallback(
    (receiver, action, target, state, first, second, third) => {
  event('select=' + hex32(receiver) + ':' + hex32(action) + ':' +
        hex32(target) + ':' + hex32(state) + ':' + hex32(first) + ':' +
        hex32(second) + ':' + hex32(third));
}, 'void',
   ['pointer', 'uint32', 'int32', 'uint32', 'uint32', 'uint32', 'uint32'],
   'mscdecl');
const setDeadline = new NativeCallback((object, amount) => {
  event('deadline=' + hex32(amount));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const wait = new NativeCallback(() => {
  event('wait');
}, 'void', [], 'mscdecl');
const reset = new NativeCallback(receiver => {
  event('reset=' + hex32(receiver));
}, 'void', ['pointer'], 'mscdecl');
const showEvent = new NativeCallback((receiver, action, value, first, second) => {
  event('event=' + hex32(receiver) + ':' + hex32(action) + ':' + hex32(value) +
        ':' + hex32(first) + ':' + hex32(second));
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const sound = new NativeCallback((state, soundValue, restart) => {
  event('sound=' + hex32(state) + ':' + hex32(soundValue) + ':' +
        hex32(restart));
}, 'void', ['pointer', 'int32', 'int32'], 'mscdecl');
const score = new NativeCallback(record => {
  event('score=' + hex32(record));
  return current.score;
}, 'uint8', ['pointer'], 'mscdecl');
const render = new NativeCallback(
    (record, source, scoreValue, first, second, third, variant) => {
  const low = source.readU8();
  const high = source.add(1).readU8();
  event('render=' + hex32(record) + ':' +
        low.toString(16).padStart(2, '0') + ':' +
        high.toString(16).padStart(2, '0') + ':' + hex32(scoreValue) + ':' +
        hex32(first) + ':' + hex32(second) + ':' + hex32(third) + ':' +
        hex32(variant));
  return current.score;
}, 'uint8', ['pointer', 'pointer', 'uint32', 'uint32', 'uint32', 'uint32',
             'int32'], 'mscdecl');
const store = new NativeCallback((object, value) => {
  event('store=' + hex32(object) + ':' + hex32(value));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const variant = new NativeCallback(record => {
  event('variant=' + hex32(record));
  return current.variant;
}, 'uint8', ['pointer'], 'mscdecl');
const outline = new NativeCallback(
    (map, packedCoordinate, pattern, includeCenter) => {
  event('outline=' + hex32(map) + ':' + hex32(packedCoordinate & 0xFFFF) + ':' +
        hex32(pattern) + ':' + hex32(includeCenter));
}, 'void',
   ['pointer', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const refreshState = new NativeCallback(map => {
  event('refresh-state=' + hex32(map));
}, 'void', ['pointer'], 'mscdecl');
const refreshRegion = new NativeCallback(map => {
  event('refresh-region=' + hex32(map));
}, 'void', ['pointer'], 'mscdecl');
keepAlive.push(
    initializePair, restore, markTile, clearTile, coordinates, copyCoordinates,
    actionRestore, select, setDeadline, wait, reset, showEvent, sound, score,
    render, store, variant, outline, refreshState, refreshRegion);

Interceptor.replace(address(0x45F710), makeThiscallWrapper(initializePair, 0));
Interceptor.replace(address(0x45965D), makeThiscallWrapper(restore, 2));
Interceptor.replace(address(0x433726), makeCdeclWrapper(markTile, 1));
Interceptor.replace(address(0x43378D), makeCdeclWrapper(clearTile, 1));
Interceptor.replace(address(0x403360), makeThiscallWrapper(coordinates, 0));
Interceptor.replace(address(0x4065A0),
                    makeThiscallWrapper(copyCoordinates, 1));
Interceptor.replace(address(0x459487),
                    makeThiscallWrapper(actionRestore, 4));
Interceptor.replace(address(0x457428), makeThiscallWrapper(select, 6));
Interceptor.replace(address(0x403340), makeThiscallWrapper(setDeadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclWrapper(wait, 0));
Interceptor.replace(address(0x44049E), makeThiscallWrapper(reset, 0));
Interceptor.replace(address(0x45778F), makeThiscallWrapper(showEvent, 4));
Interceptor.replace(address(0x47467A), makeThiscallWrapper(sound, 2));
Interceptor.replace(address(0x43F74F), makeThiscallWrapper(score, 0));
Interceptor.replace(address(0x438308), makeThiscallWrapper(render, 6));
Interceptor.replace(address(0x4350F0), makeThiscallWrapper(store, 1));
Interceptor.replace(address(0x43F8BE), makeThiscallWrapper(variant, 0));
Interceptor.replace(address(0x4539DC), makeThiscallWrapper(outline, 3));
Interceptor.replace(address(0x453E32),
                    makeThiscallWrapper(refreshState, 0));
Interceptor.replace(address(0x453B13),
                    makeThiscallWrapper(refreshRegion, 0));
Interceptor.flush();

const renderPage = new NativeFunction(
    address(0x4337F4), 'void', [], 'mscdecl');
keepAlive.push(renderPage);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x4B2C18).writeU16(vector.coordinate & 0xFFFF);
  address(0x4B2C04).writeU32(vector.object >>> 0);
  address(0x4B2C14).writeU32(vector.record >>> 0);
  coordinateBuffer.writeU16(vector.pair & 0xFFFF);
  renderPage();
  return 'name=' + vector.name + ' trace=' + trace +
      ' coordinate=' + hex32(address(0x4B2C18).readU16()) +
      ' object=' + hex32(address(0x4B2C04).readU32()) +
      ' record=' + hex32(address(0x4B2C14).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
