'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const values = {};
let events = '';
let callResult = -1;
let copyInfoResult = 0;
let copyInfo = null;
let oemCodePage = 0;
let ansiCodePage = 0;
let allocationResults = [1];
let allocationIndex = 0;
const pool = Memory.alloc(0x1800);
let poolOffset = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function addEvent(text) {
  if (events.length) events += ';';
  events += text;
}

function globalBytes(address, size) {
  return new Uint8Array(base.add(address).readByteArray(size));
}

function globalU32(address) {
  return base.add(address).readU32();
}

function fnv1a(digest, bytes) {
  for (const value of bytes) {
    digest ^= BigInt(value);
    digest = BigInt.asUintN(64, digest * 1099511628211n);
  }
  return digest;
}

function hashU32(digest, value) {
  const bytes = new Uint8Array(4);
  new DataView(bytes.buffer).setUint32(0, value >>> 0, true);
  return fnv1a(digest, bytes);
}

function stateDigest() {
  let digest = 14695981039346656037n;
  digest = fnv1a(digest, globalBytes(0xa600, 0x101));
  digest = fnv1a(digest, globalBytes(0xa710, 10));
  digest = fnv1a(digest, globalBytes(0xa720, 0x100));
  digest = hashU32(digest, globalU32(0xa5e4));
  digest = hashU32(digest, globalU32(0xa704));
  digest = hashU32(digest, globalU32(0xa5ec));
  digest = hashU32(digest, globalU32(0xa3fc));
  digest = hashU32(digest, globalU32(0xa4b8));
  const cache = base.add(0xa5e8).readPointer();
  const cacheOffset = cache.isNull()
    ? 0xffffffff : cache.sub(pool).toInt32() >>> 0;
  digest = hashU32(digest, cacheOffset);
  if (!cache.isNull()) {
    digest = fnv1a(digest,
                   new Uint8Array(cache.readByteArray(0x220)));
  }
  return digest.toString(16).padStart(16, '0');
}

const getStringTypeCallback = new NativeCallback(
    (informationType, _source, sourceLength, characterTypes, codePage,
     locale) => {
      addEvent('type:' + (informationType >>> 0) + ':' +
               (sourceLength >>> 0) + ':' + (codePage >>> 0) + ':' +
               (locale >>> 0));
      for (let index = 0; index < sourceLength; index += 1) {
        characterTypes.add(index * 2).writeU16(
            ((index * 3 + 1) & 3) === 0 ? 1 :
            (((index * 5 + 2) & 7) === 0 ? 2 : 0));
      }
      return 1;
    }, 'int', ['uint32', 'pointer', 'int', 'pointer', 'uint32', 'uint32',
               'int'], 'mscdecl');

const mapStringCallback = new NativeCallback(
    (locale, flags, _source, sourceLength, destination, destinationLength,
     codePage) => {
      addEvent('map:' + (locale >>> 0) + ':' + (flags >>> 0) + ':' +
               (sourceLength >>> 0) + ':' + (destinationLength >>> 0) + ':' +
               (codePage >>> 0));
      for (let index = 0;
           index < sourceLength && index < destinationLength; index += 1) {
        destination.add(index).writeU8(
            flags === 0x100 ? (index ^ 0x5a) : (index + 0x33));
      }
      return 1;
    }, 'int', ['uint32', 'uint32', 'pointer', 'int', 'pointer', 'int',
               'uint32', 'int'], 'mscdecl');

const getCodePageInfoCallback = new NativeCallback(
    (codePage, information) => {
      addEvent('cp:' + (codePage >>> 0) + ':' + (copyInfoResult >>> 0));
      information.writeByteArray(copyInfo.readByteArray(0x14));
      return copyInfoResult;
    }, 'int', ['uint32', 'pointer'], 'stdcall');

const getOemCodePageCallback = new NativeCallback(() => {
  addEvent('oem');
  return oemCodePage;
}, 'uint32', [], 'stdcall');

const getAnsiCodePageCallback = new NativeCallback(() => {
  addEvent('ansi');
  return ansiCodePage;
}, 'uint32', [], 'stdcall');

const allocateCallback = new NativeCallback(size => {
  const result = allocationIndex < allocationResults.length
    ? allocationResults[allocationIndex++] : 1;
  addEvent('alloc:' + (size >>> 0) + ':' + (result >>> 0));
  if (result === 0) return ptr(0);
  const allocation = pool.add(poolOffset);
  poolOffset += (size + 15) & ~15;
  return allocation;
}, 'pointer', ['uint32'], 'mscdecl');

const freeCallback = new NativeCallback(memory => {
  const offset = memory.isNull()
    ? 0xffffffff : memory.sub(pool).toInt32() >>> 0;
  addEvent('free:' + (offset >>> 0));
}, 'void', ['pointer'], 'mscdecl');

const lockCallback = new NativeCallback(index => {
  addEvent('lock:' + (index >>> 0));
}, 'void', ['uint32'], 'mscdecl');

const unlockCallback = new NativeCallback(index => {
  addEvent('unlock:' + (index >>> 0));
}, 'void', ['uint32'], 'mscdecl');

const keepAlive = [getStringTypeCallback, mapStringCallback,
                   getCodePageInfoCallback, getOemCodePageCallback,
                   getAnsiCodePageCallback, allocateCallback, freeCallback,
                   lockCallback, unlockCallback];

Interceptor.replace(base.add(0x4f48), getStringTypeCallback);
Interceptor.replace(base.add(0x5190), mapStringCallback);
Interceptor.replace(base.add(0x3e52), allocateCallback);
Interceptor.replace(base.add(0x1a99), freeCallback);
Interceptor.replace(base.add(0x2994), lockCallback);
Interceptor.replace(base.add(0x28df), unlockCallback);
Memory.protect(base.add(0x70a4), 0x10, 'rw');
base.add(0x70ac).writePointer(getCodePageInfoCallback);
base.add(0x70a8).writePointer(getOemCodePageCallback);
base.add(0x70a4).writePointer(getAnsiCodePageCallback);

const setSbcs = new NativeFunction(base.add(0x2cdb), 'void', [], 'mscdecl');
const installCodePage = new NativeFunction(
    base.add(0x2e67), 'int', ['uint32'], 'mscdecl');
const setCodePage = new NativeFunction(
    base.add(0x2ff7), 'int', ['int'], 'mscdecl');

function resetState(operation) {
  const parts = operation.split(':');
  const fill = parseHex(parts[1]);
  base.add(0xa600).writeByteArray(new Uint8Array(0x101).fill(fill));
  base.add(0xa710).writeByteArray(new Uint8Array(10).fill(fill));
  base.add(0xa720).writeByteArray(new Uint8Array(0x100).fill(fill));
  base.add(0xa5e4).writeU32(parseHex(parts[2]));
  base.add(0xa704).writeU32(parseHex(parts[3]));
  base.add(0xa5ec).writeU32(parseHex(parts[4]));
  base.add(0xa3fc).writeU32(parseHex(parts[5]));
  base.add(0xa4b8).writeU32(parseHex(parts[6]));
  pool.writeByteArray(new Uint8Array(0x1800).fill(0));
  poolOffset = 0;
  if (parseHex(parts[7]) !== 0) {
    base.add(0xa5e8).writePointer(pool);
    poolOffset = 0x220;
  } else {
    base.add(0xa5e8).writePointer(ptr(0));
  }
  events = '';
  callResult = -1;
  copyInfoResult = 0;
  copyInfo = Memory.alloc(0x20);
  copyInfo.writeByteArray(new Uint8Array(0x20).fill(0));
  oemCodePage = 0;
  ansiCodePage = 0;
  allocationResults = [1];
  allocationIndex = 0;
}

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'seed') return;
  if (parts[0] === 'cpinfo') {
    copyInfoResult = parseHex(parts[1]);
    copyInfo.writeU32(parseHex(parts[2]));
    if (parts.length > 3 && parts[3].length) {
      const bytes = new Uint8Array(parts[3].length / 2);
      for (let index = 0; index < bytes.length; index += 1) {
        bytes[index] = parseInt(parts[3].substr(index * 2, 2), 16);
      }
      copyInfo.add(6).writeByteArray(bytes);
    }
  } else if (parts[0] === 'oem') {
    oemCodePage = parseHex(parts[1]);
  } else if (parts[0] === 'ansi') {
    ansiCodePage = parseHex(parts[1]);
  } else if (parts[0] === 'alloc') {
    allocationResults = parts[1].split(',').map(parseHex);
  } else if (parts[0] === 'sbcs') {
    setSbcs();
  } else if (parts[0] === 'install') {
    callResult = installCodePage(parseHex(parts[1]));
  } else if (parts[0] === 'set') {
    callResult = setCodePage(parseHex(parts[1]) | 0);
  } else {
    throw new Error('unknown code-page operation: ' + operation);
  }
}

try {
  const rows = vectors.map(vector => {
    const operations = vector.operations.split(';');
    resetState(operations[0]);
    for (const operation of operations) {
      if (operation.length) execute(operation);
    }
    send({progress: vector.name});
    return vector.name + ' ' + hex32(callResult) + ' ' + stateDigest() +
      ' events=' + events;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
