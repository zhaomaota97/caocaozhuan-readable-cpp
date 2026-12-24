const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function original(value) {
  return (value.toUInt32() - moduleBase.toUInt32() + 0x400000) >>> 0;
}
function hex(value, size) {
  return (value >>> 0).toString(16).padStart(size, '0');
}
function hex8(value) { return hex(value, 2); }
function hex32(value) { return hex(value, 8); }
function hex64(value) {
  return BigInt.asUintN(64, BigInt(value)).toString(16).padStart(16, '0');
}
function event(text) { events += text + ';'; }
function sequenceValue(values, index, fallback) {
  return values.length === 0 ? fallback :
      values[Math.min(index, values.length - 1)];
}
function recordAt(index) { return address(0x4b2c50 + index * 0x24); }
function recordIndex(record) {
  return ((original(record) - 0x4b2c50) / 0x24) & 0xff;
}
function tag(pointer) {
  if (pointer === null || pointer.isNull()) return 'null';
  if (pointer.equals(current.object)) return 'object';
  if (pointer.equals(current.object.add(0x2cb))) return 'object+2cb';
  if (pointer.equals(current.resource)) return 'resource';
  const raw = pointer.toUInt32();
  const value = original(pointer);
  if (value === 0x4ae4c8) return 'images';
  if (value === 0x4b1b18) return 'timing';
  if (value === 0x4b69b0) return 'sound';
  if (value === 0x4b4250) return 'camera';
  if (value >= 0x4b2c50 && value < 0x4b2c50 + 0x73 * 0x24) {
    return 'record:' + hex8(recordIndex(pointer)) +
        (value === 0x4b2c50 + recordIndex(pointer) * 0x24 + 6 ? '+coords' : '');
  }
  return hex32(raw);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, 'rw-');
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallWrapper(callback, argumentCount, cleanupCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (cleanupCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, argumentCount, cleanupCount) {
  Interceptor.replace(address(va),
      makeThiscallWrapper(callback, argumentCount, cleanupCount));
}

muteNativeAudioImports();

const constructResource = new NativeCallback(record => {
  record.writeU32(0);
  event('construct:resource');
  return record;
}, 'pointer', ['pointer'], 'mscdecl');
const openResource = new NativeCallback((record, path) => {
  event('open:resource:path=' + path.readUtf8String());
  return current.vector.open_result ? 1 : 0;
}, 'uint', ['pointer', 'pointer'], 'mscdecl');
const decodeResource = new NativeCallback((record, index, output) => {
  event('decode:resource:index=' + hex32(index) + ':output=' + tag(output));
  return current.vector.decode_result;
}, 'uint', ['pointer', 'uint', 'pointer'], 'mscdecl');
const closeResource = new NativeCallback(record => {
  record.writeU32(0);
  event('close:resource');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');
const lookupContainer = new NativeCallback((container, offset, first, count) => {
  const value = sequenceValue(current.vector.lookups,
                              current.lookupIndex++, 0) >>> 0;
  event('lookup:container=' + tag(container) + ':offset=' + hex32(offset) +
        ':first=' + hex32(first) + ':count=' + hex32(count) +
        ':result=' + hex32(value));
  return ptr(value);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const actionIcon = new NativeCallback((record, source) => {
  event('icon:record=' + hex8(recordIndex(record)) + ':source=' +
        hex8(source) + ':result=' + hex8(current.vector.icon));
  return current.vector.icon;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const setDeadline = new NativeCallback((timing, amount) => {
  event('deadline:timing=' + tag(timing) + ':amount=' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const playSound = new NativeCallback((state, sound, restart) => {
  event('sound:state=' + tag(state) + ':sound=' + hex32(sound) +
        ':restart=' + hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');
const coordinates = new NativeCallback(record => {
  const pointer = recordAt(recordIndex(record)).add(6);
  event('coordinates:record=' + hex8(recordIndex(record)) + ':x=' +
        hex8(pointer.readU8()) + ':y=' + hex8(pointer.add(1).readU8()));
  return pointer;
}, 'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy:destination=' + tag(destination) + ':source=' + tag(source));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const setMapOrigin = new NativeCallback((camera, x, y) => {
  event('origin:camera=' + tag(camera) + ':x=' + hex8(x & 0xff) + ':y=' +
        hex8(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const retainFrame = new NativeCallback(() => event('retain-frame'),
                                       'void', [], 'mscdecl');
const prepareMapOrigin = new NativeCallback(camera => {
  event('prepare-map:camera=' + tag(camera));
}, 'void', ['pointer'], 'mscdecl');
const storeRecordByte0f = new NativeCallback((record, value) => {
  const index = recordIndex(record);
  recordAt(index).add(0x0f).writeU8(value & 0xff);
  event('store-0f:record=' + hex8(index) + ':value=' + hex8(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const selectUnitImage = new NativeCallback((unit, image) => {
  event('select-image:unit=' + hex8(unit & 0xff) + ':image=' +
        hex8(image & 0xff));
}, 'void', ['uint', 'uint'], 'mscdecl');
const refreshActionMap = new NativeCallback(record => {
  event('refresh-map:record=' + hex8(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const stateByte = new NativeCallback(record => {
  event('state:value=' + hex8(current.vector.state));
  return current.vector.state;
}, 'uint', ['pointer'], 'mscdecl');
const reverseRows = new NativeCallback((width, rows, source, destination) => {
  event('reverse:width=' + hex32(width) + ':rows=' + hex32(rows) +
        ':source=' + hex32(source) + ':destination=' + hex32(destination));
}, 'void', ['uint', 'int', 'uint', 'uint'], 'mscdecl');
const relativeTile = new NativeCallback((output, packed) => {
  output.writeU16(current.vector.relative);
  event('relative:packed=' + hex32(packed & 0xffff) + ':result=' +
        hex32(current.vector.relative));
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const tileOrigin = new NativeCallback(packed => {
  event('tile-origin:packed=' + hex32(packed & 0xffff) + ':result=' +
        hex64(current.vector.tile_origin));
  return current.vector.tile_origin;
}, 'uint64', ['uint'], 'mscdecl');
const captureSurface = new NativeCallback((x, y, width, height, bitmap) => {
  event('capture:x=' + hex32(x) + ':y=' + hex32(y) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':bitmap=' + tag(bitmap));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer'], 'mscdecl');
const drawTile = new NativeCallback((x, y) => {
  event('draw-tile:x=' + hex32(x) + ':y=' + hex32(y));
}, 'void', ['int', 'int'], 'mscdecl');
const renderUnit = new NativeCallback((x, y, width, height, unit, bitmap) => {
  event('render:x=' + hex32(x) + ':y=' + hex32(y) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':unit=' + hex8(unit) +
        ':bitmap=' + tag(bitmap));
}, 'void', ['int', 'int', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const releaseFrame = new NativeCallback(() => event('release-frame'),
                                        'void', [], 'mscdecl');
const waitFrame = new NativeCallback(() => event('wait-frame'),
                                     'void', [], 'mscdecl');
const clock = new NativeCallback(() => {
  const value = sequenceValue(current.vector.clocks,
                              current.clockIndex++, 0) >>> 0;
  event('clock:index=' + hex32(current.clockIndex - 1) + ':value=' +
        hex32(value));
  return value;
}, 'uint', [], 'mscdecl');
const pointerSelf = new NativeCallback(pointer => {
  event('pointer-self:value=' + hex32(original(pointer)));
  return pointer;
}, 'pointer', ['pointer'], 'mscdecl');
const titleAction = new NativeCallback((mode, format, argument) => {
  const formatValue = original(format);
  event('title-action:mode=' + hex32(mode) + ':format=' +
        (formatValue === 0x48b8a8 ? 'attack-format' : hex32(formatValue)) +
        ':argument=' + hex32(argument));
  return current.vector.title_result;
}, 'uint', ['uint', 'pointer', 'uint'], 'mscdecl');
const drawOffsetBitmap = new NativeCallback(
    (x, y, width, height, bitmap, surface) => {
  event('draw-offset:x=' + hex32(x) + ':y=' + hex32(y) + ':width=' +
        hex32(width) + ':height=' + hex32(height) + ':bitmap=' + tag(bitmap) +
        ':surface=' + hex32(surface));
}, 'void', ['int', 'int', 'uint', 'int', 'pointer', 'uint'], 'mscdecl');
const destroyResource = new NativeCallback(record => {
  record.writeU32(0);
  event('destroy:resource');
  return 1;
}, 'uint', ['pointer'], 'mscdecl');

installThis(0x4032b0, constructResource, 0, 0);
installThis(0x41fb35, openResource, 1, 1);
installThis(0x41fc89, decodeResource, 2, 2);
installThis(0x4192c5, closeResource, 0, 0);
installThis(0x47fa40, lookupContainer, 3, 3);
installThis(0x43fc48, actionIcon, 1, 1);
installThis(0x403340, setDeadline, 1, 1);
installThis(0x47467a, playSound, 2, 2);
installThis(0x403360, coordinates, 0, 0);
installThis(0x4065a0, copyCoordinates, 1, 1);
installThis(0x45503f, setMapOrigin, 2, 2);
Interceptor.replace(address(0x41e5db), retainFrame);
installThis(0x45461c, prepareMapOrigin, 0, 0);
installThis(0x406670, storeRecordByte0f, 1, 1);
Interceptor.replace(address(0x435829), selectUnitImage);
installThis(0x43fcc9, refreshActionMap, 0, 0);
installThis(0x43e320, stateByte, 0, 0);
Interceptor.replace(address(0x41ee53), reverseRows);
Interceptor.replace(address(0x44fa1f), relativeTile);
Interceptor.replace(address(0x44fa7e), tileOrigin);
Interceptor.replace(address(0x4519e6), captureSurface);
Interceptor.replace(address(0x4036f9), drawTile);
Interceptor.replace(address(0x45137c), renderUnit);
Interceptor.replace(address(0x41e5f6), releaseFrame);
Interceptor.replace(address(0x42c4e0), waitFrame);
Interceptor.replace(address(0x47eb97), clock);
installThis(0x45f710, pointerSelf, 0, 0);
Interceptor.replace(address(0x42f699), titleAction);
Interceptor.replace(address(0x451913), drawOffsetBitmap);
installThis(0x4032d0, destroyResource, 0, 0);
Interceptor.flush();

const present = new NativeFunction(address(0x4218d6), 'void', ['pointer'],
                                   'thiscall');
keepAlive.push(present);

function run(vector) {
  const object = Memory.alloc(0x4b4);
  object.writeByteArray(new Uint8Array(0x4b4));
  const resource = Memory.alloc(0x104);
  resource.writeByteArray(new Uint8Array(0x104).fill(0xff));
  address(0x4b2c50).writeByteArray(new Uint8Array(0x73 * 0x24));
  object.writeU8(vector.action);
  object.add(1).writeU8(vector.source);
  object.add(0x0d).writeU8(vector.candidate);
  object.add(0x254).writeU8(vector.flags);
  recordAt(vector.candidate).add(6).writeU8(vector.candidate_x);
  recordAt(vector.candidate).add(7).writeU8(vector.candidate_y);
  recordAt(vector.source).add(6).writeU8(vector.source_x);
  recordAt(vector.source).add(7).writeU8(vector.source_y);
  current = {vector, object, resource, lookupIndex: 0, clockIndex: 0};
  events = '';
  present(object);
  let result = 'name=' + vector.name;
  result += ' events=' + events;
  result += ' action=' + hex8(object.readU8());
  result += ' candidate=' + hex8(object.add(0x0d).readU8());
  result += ' copy=' + hex8(object.add(0x2cb).readU8()) + ':' +
      hex8(object.add(0x2cc).readU8());
  result += ' source-0f=' + hex8(recordAt(vector.source).add(0x0f).readU8());
  return result;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '|' + events});
}
