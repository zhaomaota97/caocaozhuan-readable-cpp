const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let trace = '';
let lookupIndex = 0;
let queryIndex = 0;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function hexByte(value) { return value.toString(16).padStart(2, '0'); }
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
const lookup = new NativeCallback(identifier => {
  const index = lookupIndex++;
  const result = current.lookups[index];
  event('lookup=' + hex32(identifier) + ':' + hexByte(result));
  return result;
}, 'uint8', ['pointer'], 'mscdecl');
const coordinates = new NativeCallback(record => {
  event('coordinates=' + hex32(record));
  return coordinateBuffer;
}, 'pointer', ['pointer'], 'mscdecl');
const copyCoordinates = new NativeCallback((destination, source) => {
  const low = source.readU8();
  const high = source.add(1).readU8();
  destination.writeU8(low);
  destination.add(1).writeU8(high);
  event('copy=' + hexByte(low) + ':' + hexByte(high));
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');
const queryResource = new NativeCallback(identifier => {
  identifier &= 0xFF;
  let result = 0;
  if (queryIndex < 3) {
    result = current.resources[queryIndex++];
  } else if (identifier === (current.hits[0] + 3)) {
    result = current.scan_results[0];
  } else if (identifier === (current.hits[1] + 3)) {
    result = current.scan_results[1];
  }
  event('resource=' + hex32(identifier) + ':' + hexByte(result));
  return result;
}, 'uint32', ['uint32'], 'mscdecl');
const recordByte = new NativeCallback(record => {
  const index = Math.floor((record - address(0x4A1140)) / 0x19);
  return index === current.hits[0] || index === current.hits[1] ? 1 : 0;
}, 'uint8', ['pointer'], 'mscdecl');

keepAlive.push(lookup, coordinates, copyCoordinates, queryResource, recordByte);
Interceptor.replace(address(0x477ADC), makeThiscallWrapper(lookup, 0));
Interceptor.replace(address(0x403360), makeThiscallWrapper(coordinates, 0));
Interceptor.replace(address(0x4065A0),
                    makeThiscallWrapper(copyCoordinates, 1));
Interceptor.replace(address(0x41A284), makeCdeclWrapper(queryResource, 1));
Interceptor.replace(address(0x409600), makeThiscallWrapper(recordByte, 0));
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x434F84), 'void', [], 'mscdecl');
keepAlive.push(initialize);

function snapshot(vector) {
  current = vector;
  trace = '';
  lookupIndex = 0;
  queryIndex = 0;
  address(0x4B2C18).writeU16(0);
  address(0x4B2C0C).writeU32(0);
  address(0x4B2C04).writeU32(0);
  address(0x4B2C14).writeU32(0);
  address(0x4B2C10).writeU8(0);
  address(0x4B2C08).writeU32(0);
  coordinateBuffer.writeU16(vector.pair & 0xFFFF);
  initialize();
  return 'name=' + vector.name + ' trace=' + trace +
      ' coordinate=' + hex32(address(0x4B2C18).readU16()) +
      ' object0c=' + hex32(address(0x4B2C0C).readU32()) +
      ' object04=' + hex32(address(0x4B2C04).readU32()) +
      ' record=' + hex32(address(0x4B2C14).readU32()) +
      ' flag10=' + hexByte(address(0x4B2C10).readU8()) +
      ' flag08=' + hex32(address(0x4B2C08).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
