'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];

function hexBytes(pointer, size) {
  let result = '';
  for (let index = 0; index < size; index += 1) {
    result += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return result;
}

function parseHex(text) {
  const result = [];
  for (let index = 0; index < text.length; index += 2) {
    result.push(parseInt(text.substring(index, index + 2), 16));
  }
  return result;
}

function readCString(pointer) {
  let result = '';
  for (let index = 0; ; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += String.fromCharCode(value);
  }
  return result;
}

let trace = '';
let current = null;
let blockAddress = null;
let vectorAddress = null;
let stringAllocationIndex = 0;
const stringAddresses = [];

const initializeCharacterState = new NativeCallback(() => {
  trace += 'init;';
  return current.initializeReturn >>> 0;
}, 'uint', [], 'mscdecl');

const measure = new NativeCallback(pointer => readCString(pointer).length >>> 0,
                                   'uint', ['pointer'], 'mscdecl');

const allocate = new NativeCallback(size => {
  const count = size >>> 0;
  if (vectorAddress.isNull() && stringAllocationIndex === 0) {
    if (!current.vectorAvailable) {
      trace += 'fail-vector:' + count + ';';
      return ptr(0);
    }
    trace += 'alloc-vector:' + count + ';';
    vectorAddress = Memory.alloc(count);
    for (let index = 0; index < count; index += 1) {
      vectorAddress.add(index).writeU8(0);
    }
    return vectorAddress;
  }
  stringAllocationIndex += 1;
  if (current.stringFailure === stringAllocationIndex) {
    trace += 'fail-string:' + count + ';';
    return ptr(0);
  }
  trace += 'alloc-string:' + count + ';';
  const result = Memory.alloc(count);
  stringAddresses.push(result);
  return result;
}, 'pointer', ['uint'], 'mscdecl');

const release = new NativeCallback(pointer => {
  if (pointer.equals(blockAddress)) {
    trace += 'release-source;';
  } else if (pointer.equals(vectorAddress)) {
    trace += 'release-vector;';
    vectorAddress = ptr(0);
  }
}, 'void', ['pointer'], 'mscdecl');

const copy = new NativeCallback((destination, source) => {
  trace += 'copy:' + readCString(source) + ';';
  let index = 0;
  do {
    const value = source.add(index).readU8();
    destination.add(index).writeU8(value);
    index += 1;
    if (value === 0) break;
  } while (true);
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(initializeCharacterState, measure, allocate, release, copy);
Interceptor.replace(base.add(0x3147), initializeCharacterState);
Interceptor.replace(base.add(0x3f70), measure);
Interceptor.replace(base.add(0x3e52), allocate);
Interceptor.replace(base.add(0x1a99), release);
Interceptor.replace(base.add(0x3e70), copy);
Interceptor.flush();

const initializeEnvironment = new NativeFunction(
    base.add(0x1e0f), 'int', [], 'mscdecl');
keepAlive.push(initializeEnvironment);
const characterStateSlot = base.add(0xa94c);
const blockSlot = base.add(0xa124);
const vectorSlot = base.add(0xa158);
const initializedSlot = base.add(0xa940);

try {
  const rows = vectors.map(vector => {
    current = vector;
    trace = '';
    vectorAddress = ptr(0);
    stringAllocationIndex = 0;
    stringAddresses.length = 0;
    const blockBytes = parseHex(vector.blockHex);
    blockAddress = Memory.alloc(Math.max(blockBytes.length, 1));
    blockAddress.writeByteArray(blockBytes);
    keepAlive.push(blockAddress);
    characterStateSlot.writeU32(vector.charInitialized >>> 0);
    blockSlot.writePointer(blockBytes.length === 0 ? ptr(0) : blockAddress);
    vectorSlot.writePointer(ptr(0));
    initializedSlot.writeU32(0);
    const result = initializeEnvironment();
    let entries = '';
    if (!vectorAddress.isNull()) {
      for (let index = 0; ; index += 1) {
        const entryPointer = vectorAddress.add(index * 4).readPointer();
        if (entryPointer.isNull()) break;
        if (entries.length !== 0) entries += ',';
        entries += readCString(entryPointer);
      }
    }
    const block = blockSlot.readPointer().isNull() ? 'null' : 'retained';
    return 'name=' + vector.name + ' trace=' + trace + ' result=' + result +
        ' block=' + block + ' vector=' + entries + ' initialized=' +
        initializedSlot.readU32();
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
