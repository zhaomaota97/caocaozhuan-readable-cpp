const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) { return value >>> 0; }
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, '0'); }
function hex16(value) { return (u32(value) & 0xffff).toString(16).padStart(4, '0'); }
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function hex64(value) { return value.toString(16).padStart(16, '0'); }
function event(text) { events += text + ';'; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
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

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount,
                                  cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function recordIndex(pointer) {
  const value = pointer.toUInt32();
  const base = value >= 0x004b2c50 && value < 0x004b2c50 + 0x2400
      ? 0x004b2c50 : current.targets.toUInt32();
  return (value - base) / 0x24 >>> 0;
}

function unitLabel(pointer) {
  if (pointer.equals(current.source)) return 'source';
  const addressValue = pointer.toUInt32();
  if (addressValue >= 0x004b2c50 && addressValue < 0x004b2c50 + 0x2400)
    return 'unit' + hex8((addressValue - 0x004b2c50) / 0x24);
  const base = current.targets.toUInt32();
  if (addressValue >= base && addressValue < base + 0x2400)
    return 'unit' + hex8((addressValue - base) / 0x24);
  return hex32(addressValue);
}

function label(pointer) {
  if (pointer === null || pointer.isNull()) return 'null';
  if (pointer.equals(current.resource)) return 'resource';
  if (pointer.equals(current.coordinates)) return 'coordinates';
  const value = pointer.toUInt32();
  if (value === 0x004ae4c8) return 'image-container';
  if (value === 0x004b4250) return 'map';
  if (value === 0x004b1b18) return 'timing';
  if (value >= 0xa0000000 && value < 0xa0008000)
    return 'image' + hex16(value - 0xa0000000);
  return unitLabel(pointer);
}

muteNativeAudioImports();

const recordCoordinatesCallback = new NativeCallback(source => {
  event('record-coordinates:' + unitLabel(source));
  return source.add(6);
}, 'pointer', ['pointer'], 'mscdecl');
const setCoordinatesCallback = new NativeCallback((coordinates, first, second) => {
  coordinates.writeU8(first & 0xff);
  coordinates.add(1).writeU8(second & 0xff);
  event('set:' + hex8(first) + ':' + hex8(second));
  return coordinates;
}, 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');
const neighborCoordinatesCallback = new NativeCallback((source, direction) => {
  const index = direction & 7;
  const packed = current.neighbors[index] >>> 0;
  current.coordinates.writeU16(packed);
  current.direction = index;
  event('neighbor:' + hex8(index) + ':' + hex16(packed));
  return current.coordinates;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const copyCoordinatesCallback = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event('copy-coordinates:' + hex8(source.readU8()) + ':' +
        hex8(source.add(1).readU8()));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const occupantCallback = new NativeCallback(coordinates => {
  const value = current.occupants[current.direction] & 0xff;
  current.directionForUnit[value] = current.direction;
  event('occupant:' + hex8(coordinates.readU8()) + ':' +
        hex8(coordinates.add(1).readU8()) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const unitRecordCallback = new NativeCallback(index => {
  event('unit-record:' + hex8(index));
  current.directionForUnit[index & 0xff] = current.direction;
  return current.targets.add((index & 0xff) * 0x24);
}, 'pointer', ['uint'], 'mscdecl');
const actionClassCallback = new NativeCallback(record => {
  const index = recordIndex(record);
  const value = current.classes[current.directionForUnit[index & 0xff]] & 0xff;
  event('class:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const sameGroupCallback = new NativeCallback(record => {
  if (record.equals(current.source)) {
    const value = current.sourceGroup !== 0 ? 1 : 0;
    event('group:source:' + hex8(value));
    return value;
  }
  const index = recordIndex(record);
  const value =
      current.groups[current.directionForUnit[index & 0xff]] !== 0 ? 1 : 0;
  event('group:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const configurationCallback = new NativeCallback(record => {
  const index = recordIndex(record);
  const value =
      current.configurations[current.directionForUnit[index & 0xff]] & 0xff;
  event('configuration:' + hex8(index) + ':' + hex8(value));
  return value;
}, 'uint8', ['pointer'], 'mscdecl');
const resetResourceCallback = new NativeCallback(resource => {
  current.resource = resource;
  resource.writeU32(0);
  event('reset:' + label(resource));
}, 'void', ['pointer'], 'mscdecl');
const openResourceCallback = new NativeCallback((resource, path) => {
  event('open:' + label(resource) + ':' + path.readUtf8String());
  return 1;
}, 'uint8', ['pointer', 'pointer'], 'mscdecl');
const containerCallback = new NativeCallback((container, offset, first, count) => {
  event('container:' + label(container) + ':' + hex16(offset) + ':' +
        hex8(first) + ':' + hex8(count));
  return ptr((0xa0000000 + u32(offset)) >>> 0);
}, 'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const decodeCallback = new NativeCallback((resource, index, output) => {
  event('decode:' + label(resource) + ':' + hex8(index) + ':' + label(output));
  return 0x900;
}, 'uint', ['pointer', 'int', 'pointer'], 'mscdecl');
const unitClassCallback = new NativeCallback(record => {
  event('unit-class:' + unitLabel(record) + ':' + hex8(current.unitClass));
  return current.unitClass & 0xff;
}, 'uint8', ['pointer'], 'mscdecl');
const iconCallback = new NativeCallback((record, unitClass) => {
  event('icon:' + unitLabel(record) + ':' + hex8(unitClass) + ':' +
        hex8(current.actionIcon));
  return current.actionIcon & 0xff;
}, 'uint8', ['pointer', 'uint'], 'mscdecl');
const closeResourceCallback = new NativeCallback(resource => {
  event('close:' + label(resource));
  return 0;
}, 'uint', ['pointer'], 'mscdecl');
const reverseCallback = new NativeCallback((width, rows, source, destination) => {
  event('reverse:' + hex8(width) + ':' + hex8(rows) + ':' + label(source) +
        ':' + label(destination));
}, 'void', ['uint', 'int', 'pointer', 'pointer'], 'mscdecl');
const copyImageCallback = new NativeCallback((source, destination, bytes) => {
  event('copy-image:' + label(source) + ':' + label(destination) + ':' +
        hex32(bytes));
}, 'void', ['pointer', 'pointer', 'uint'], 'mscdecl');
const originCallback = new NativeCallback((map, x, y) => {
  event('origin:' + label(map) + ':' + hex8(x) + ':' + hex8(y));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const tileOriginCallback = new NativeCallback(coordinates => {
  const value = BigInt(current.origin);
  event('tile-origin:' + hex16(coordinates) + ':' + hex64(value));
  return value;
}, 'uint64', ['uint'], 'mscdecl');
const relativeCallback = new NativeCallback((output, packed) => {
  output.writeU16(current.relative & 0xffff);
  event('relative:' + hex16(packed) + ':' + hex16(current.relative));
  return output;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const retainCallback = new NativeCallback(() => { event('retain'); },
                                          'void', [], 'mscdecl');
const drawCallback = new NativeCallback((x, y) => {
  event('draw:' + hex8(x) + ':' + hex8(y));
}, 'void', ['int', 'int'], 'mscdecl');
const renderCallback = new NativeCallback((x, y, width, height, unit, pixels) => {
  event('render:' + hex32(x) + ':' + hex32(y) + ':' + hex8(width) + ':' +
        hex8(height) + ':' + hex8(unit) + ':' + label(pixels));
}, 'void', ['int', 'int', 'uint', 'uint', 'uint', 'pointer'], 'mscdecl');
const releaseCallback = new NativeCallback(() => { event('release'); },
                                           'void', [], 'mscdecl');
const deadlineCallback = new NativeCallback((timing, amount) => {
  event('deadline:' + label(timing) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const waitCallback = new NativeCallback(() => { event('wait'); },
                                        'void', [], 'mscdecl');
const destroyCallback = new NativeCallback(resource => {
  event('destroy:' + label(resource));
  return 0;
}, 'uint', ['pointer'], 'mscdecl');

Interceptor.replace(address(0x403360),
                    makeThiscallCallbackWrapper(recordCoordinatesCallback, 0, 0));
Interceptor.replace(address(0x418cd0),
                    makeThiscallCallbackWrapper(setCoordinatesCallback, 2, 2));
Interceptor.replace(address(0x4359f5),
                    makeCdeclCallbackWrapper(neighborCoordinatesCallback, 2, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallCallbackWrapper(copyCoordinatesCallback, 1, 1));
Interceptor.replace(address(0x435884),
                    makeCdeclCallbackWrapper(occupantCallback, 1, 0));
Interceptor.replace(address(0x43b470),
                    makeThiscallCallbackWrapper(actionClassCallback, 0, 0));
Interceptor.replace(address(0x406710),
                    makeThiscallCallbackWrapper(sameGroupCallback, 0, 0));
Interceptor.replace(address(0x418c90),
                    makeThiscallCallbackWrapper(configurationCallback, 0, 0));
Interceptor.replace(address(0x4032b0),
                    makeThiscallCallbackWrapper(resetResourceCallback, 0, 0));
Interceptor.replace(address(0x41fb35),
                    makeThiscallCallbackWrapper(openResourceCallback, 1, 1));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(containerCallback, 3, 3));
Interceptor.replace(address(0x41fc89),
                    makeThiscallCallbackWrapper(decodeCallback, 2, 2));
Interceptor.replace(address(0x41c2b0),
                    makeThiscallCallbackWrapper(unitClassCallback, 0, 0));
Interceptor.replace(address(0x43fc48),
                    makeThiscallCallbackWrapper(iconCallback, 1, 1));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeResourceCallback, 0, 0));
Interceptor.replace(address(0x47fcfd),
                    makeCdeclCallbackWrapper(copyImageCallback, 3, 0));
Interceptor.replace(address(0x41ee53),
                    makeCdeclCallbackWrapper(reverseCallback, 4, 0));
Interceptor.replace(address(0x45503f),
                    makeThiscallCallbackWrapper(originCallback, 2, 2));
Interceptor.replace(address(0x44fa7e),
                    makeCdeclCallbackWrapper(tileOriginCallback, 1, 0));
Interceptor.replace(address(0x44fa1f),
                    makeCdeclCallbackWrapper(relativeCallback, 2, 0));
Interceptor.replace(address(0x41e5db),
                    makeCdeclCallbackWrapper(retainCallback, 0, 0));
Interceptor.replace(address(0x4036f9),
                    makeCdeclCallbackWrapper(drawCallback, 2, 0));
Interceptor.replace(address(0x45137c),
                    makeCdeclCallbackWrapper(renderCallback, 6, 0));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclCallbackWrapper(releaseCallback, 0, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(deadlineCallback, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclCallbackWrapper(waitCallback, 0, 0));
Interceptor.replace(address(0x4032d0),
                    makeThiscallCallbackWrapper(destroyCallback, 0, 0));

const callEffect = new NativeFunction(
    address(0x43d108), 'uint', ['pointer'], 'thiscall');
keepAlive.push(callEffect);
Interceptor.flush();

function snapshot(vector) {
  const source = Memory.alloc(0x24);
  source.writeByteArray(new Array(0x24).fill(0));
  source.add(4).writeU8(vector.sourceGroup & 0xff);
  source.add(6).writeByteArray([
    vector.sourceX & 0xff, vector.sourceY & 0xff]);
  current = Object.assign({}, vector, {
    source: source,
    targets: Memory.alloc(0x2400),
    coordinates: Memory.alloc(2),
    resource: Memory.alloc(0x104),
    direction: 0,
    directionForUnit: new Array(0x100).fill(-1),
    origin: BigInt(vector.origin),
  });
  current.targets.writeByteArray(new Array(0x2400).fill(0));
  current.coordinates.writeU16(0);
  current.resource.writeByteArray(new Array(0x104).fill(0xcc));
  events = '';
  try {
    const result = callEffect(current.source);
    return 'name=' + vector.name + ' result=' + hex32(result) +
        ' events=' + events;
  } catch (error) {
    throw new Error(String(error) + ' events=' + events);
  }
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
