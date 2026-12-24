'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
let buffer = null;
let events = '';
let newHandlerResult = 0;
let allocationResults = [0xffffffff];
let allocationIndex = 0;
let threadDataOffset = 0xffffffff;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

function pointerAt(offset) {
  return offset === 0xffffffff ? ptr(0) : buffer.add(offset);
}

function offsetOf(pointer) {
  return pointer.isNull() ? 0xffffffff : pointer.sub(buffer).toInt32() >>> 0;
}

function tableHash() {
  const bytes = new Uint8Array(base.add(0xa600).readByteArray(0x101));
  let hash = 2166136261;
  for (const byte of bytes) hash = Math.imul(hash ^ byte, 16777619) >>> 0;
  return hash;
}

const newHandler = new NativeCallback(size => {
  events += 'new-' + hex32(size) + ';';
  return newHandlerResult;
}, 'uint32', ['uint32'], 'mscdecl');
const allocate = new NativeCallback(size => {
  events += 'alloc-' + hex32(size) + ';';
  const result = allocationIndex < allocationResults.length
      ? allocationResults[allocationIndex] : 0xffffffff;
  allocationIndex++;
  return pointerAt(result);
}, 'pointer', ['uint32'], 'mscdecl');
const threadData = new NativeCallback(() => pointerAt(threadDataOffset),
                                      'pointer', [], 'mscdecl');
const runtimeInitializer = new NativeCallback(value => {
  events += 'init-' + hex32(value) + ';';
}, 'void', ['int'], 'mscdecl');
const keepAlive = [newHandler, allocate, threadData, runtimeInitializer];

Interceptor.replace(base.add(0x3dab), allocate);
Interceptor.replace(base.add(0x17c3), threadData);
Interceptor.replace(base.add(0x2ff7), runtimeInitializer);

function writeDword(address, value) {
  base.add(address).writeU32(value >>> 0);
}

function execute(operation) {
  const parts = operation.split(':');
  if (parts[0] === 'prepareReset') {
    writeDword(0xa5e4, 0xa5a5a5a5);
    writeDword(0xa5ec, 0x5a5a5a5a);
    base.add(0xa600).writeByteArray(new Uint8Array(0x101).fill(0xa5));
    writeDword(0xa704, 0xa5a5a5a5);
    base.add(0xa710).writeByteArray(new Uint8Array(12).fill(0xa5));
    writeDword(0xa94c, 0xa5a5a5a5);
    return 0xffffffff;
  } else if (parts[0] === 'resetCharacter') {
    new NativeFunction(base.add(0x2cb2), 'void', [], 'mscdecl')();
    return 0xffffffff;
  } else if (parts[0] === 'setInitFlag') {
    writeDword(0xa94c, parseHex(parts[1]));
    return 0xffffffff;
  } else if (parts[0] === 'initializeCharacter') {
    return new NativeFunction(base.add(0x3147), 'uint32', [], 'mscdecl')();
  } else if (parts[0] === 'setNewHandler') {
    newHandlerResult = parseHex(parts[2]);
    base.add(0xa400).writePointer(
        parseHex(parts[1]) === 0 ? ptr(0) : newHandler);
    return 0xffffffff;
  } else if (parts[0] === 'callNewHandler') {
    return new NativeFunction(base.add(0x3c88), 'uint32', ['uint32'],
                              'mscdecl')(parseHex(parts[1]));
  } else if (parts[0] === 'setNewHandlerMode') {
    writeDword(0xa404, parseHex(parts[1]));
    return 0xffffffff;
  } else if (parts[0] === 'setAllocationResult') {
    allocationResults = [parseHex(parts[1])];
    allocationIndex = 0;
    return 0xffffffff;
  } else if (parts[0] === 'setAllocationResults') {
    allocationResults = parts.slice(1).map(parseHex);
    allocationIndex = 0;
    return 0xffffffff;
  } else if (parts[0] === 'allocate') {
    return offsetOf(new NativeFunction(base.add(0x3e52), 'pointer',
                                      ['uint32'], 'mscdecl')(
        parseHex(parts[1])));
  } else if (parts[0] === 'setThreadData') {
    threadDataOffset = parseHex(parts[1]);
    return 0xffffffff;
  } else if (parts[0] === 'threadErrorRecord') {
    return offsetOf(new NativeFunction(base.add(0x48b3), 'pointer', [],
                                      'mscdecl')());
  }
  throw new Error('unknown AutoDLL runtime operation ' + operation);
}

try {
  const rows = vectors.map(vector => {
    buffer = Memory.alloc(0x100);
    buffer.writeByteArray(new Uint8Array(0x100).fill(0x5a));
    events = '';
    newHandlerResult = 0;
    allocationResults = [0xffffffff];
    allocationIndex = 0;
    threadDataOffset = 0xffffffff;
    writeDword(0xa5e4, 0);
    writeDword(0xa5ec, 0);
    base.add(0xa600).writeByteArray(new Uint8Array(0x101));
    writeDword(0xa704, 0);
    base.add(0xa710).writeByteArray(new Uint8Array(12));
    writeDword(0xa94c, 0);
    base.add(0xa400).writePointer(ptr(0));
    writeDword(0xa404, 0);
    let result = 0xffffffff;
    for (const operation of vector.operations.split(';')) {
      if (operation.length) result = execute(operation);
    }
    const state = [
      base.add(0xa5e4).readU32(), base.add(0xa5ec).readU32(), tableHash(),
      base.add(0xa704).readU32(), base.add(0xa710).readU32(),
      base.add(0xa714).readU32(), base.add(0xa718).readU32(),
      base.add(0xa94c).readU32(),
    ].map(hex32).join('-');
    const row = vector.name + ' ' + hex32(result) + ' events=' + events +
        ' state=' + state;
    return row;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Interceptor.revert(base.add(0x3dab));
  Interceptor.revert(base.add(0x17c3));
  Interceptor.revert(base.add(0x2ff7));
}
