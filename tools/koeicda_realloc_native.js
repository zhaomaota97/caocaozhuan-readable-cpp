'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let input = null;
let reallocIndex = 0;
let heapAllocIndex = 0;
let smallAllocIndex = 0;
let newHandlerIndex = 0;
let findIndex = 0;

const memoryBuffer = Memory.alloc(0x300);
const mallocBuffer = Memory.alloc(0x300);
const reallocBuffer = Memory.alloc(0x300);
const heapAllocBuffer = Memory.alloc(0x300);
const smallAllocBuffer = Memory.alloc(0x300);
input = memoryBuffer.add(0x10);

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function next(values, index) {
  if (index >= values.length) return 0;
  return values[index];
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  const value = pointer.toInt32() >>> 0;
  if (value === (input.toInt32() >>> 0)) return 'input';
  if (value === (mallocBuffer.toInt32() >>> 0)) return 'malloc';
  if (value === (reallocBuffer.toInt32() >>> 0)) return 'realloc';
  if (value === (heapAllocBuffer.toInt32() >>> 0)) return 'heap-alloc';
  if (value === (smallAllocBuffer.toInt32() >>> 0)) return 'small-alloc';
  if (value === 0x00700000) return 'region-1';
  if (value === 0x00800000) return 'region-2';
  return hex32(value);
}

const mallocMemory = new NativeCallback(size => {
  event('malloc=' + hex32(size));
  return mallocBuffer;
}, 'pointer', ['uint'], 'mscdecl');

const freeMemory = new NativeCallback(memory => {
  event('free=' + label(memory));
}, 'void', ['pointer'], 'mscdecl');

const heapAllocate = new NativeCallback((heap, flags, size) => {
  const success = next(current.heapAllocResults, heapAllocIndex++) !== 0;
  event('heap-alloc=' + hex32(heap.toInt32() >>> 0) + ':' + hex32(flags) +
        ':' + hex32(size) + ':' + (success ? 'yes' : 'no'));
  return success ? heapAllocBuffer : ptr(0);
}, 'pointer', ['pointer', 'uint', 'uint'], 'stdcall');

const heapReallocate = new NativeCallback((heap, flags, memory, size) => {
  const success = next(current.heapReallocResults, reallocIndex++) !== 0;
  event('heap-realloc=' + hex32(heap.toInt32() >>> 0) + ':' + hex32(flags) +
        ':' + label(memory) + ':' + hex32(size) + ':' +
        (success ? 'yes' : 'no'));
  return success ? reallocBuffer : ptr(0);
}, 'pointer', ['pointer', 'uint', 'pointer', 'uint'], 'stdcall');

const lock = new NativeCallback(number => {
  event('lock=' + hex32(number));
}, 'void', ['int'], 'mscdecl');

const unlock = new NativeCallback(number => {
  event('unlock=' + hex32(number));
}, 'void', ['int'], 'mscdecl');

const findSmallBlock = new NativeCallback(address => {
  const present = findIndex++ === 0 ? current.regionPresent :
      current.refindRegionPresent;
  const result = present ? (findIndex === 1 ? 0x00700000 : 0x00800000) : 0;
  event('find=' + label(ptr(address)) + ':' + hex32(result));
  return ptr(result);
}, 'pointer', ['uint'], 'mscdecl');

const resizeSmallBlock = new NativeCallback((region, memory, size) => {
  event('resize=' + label(region) + ':' + label(memory) + ':' + hex32(size) +
        ':' + (current.resizeResult !== 0 ? 'yes' : 'no'));
  return current.resizeResult | 0;
}, 'int', ['pointer', 'pointer', 'uint'], 'mscdecl');

const allocateSmallBlock = new NativeCallback(size => {
  const success = next(current.smallAllocResults, smallAllocIndex++) !== 0;
  event('small-alloc=' + hex32(size) + ':' + (success ? 'yes' : 'no'));
  return success ? smallAllocBuffer : ptr(0);
}, 'pointer', ['uint'], 'mscdecl');

const freeSmallBlock = new NativeCallback((region, memory) => {
  event('free-small=' + label(region) + ':' + label(memory));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const memoryCopy = new NativeCallback((destination, source, count) => {
  event('copy=' + label(destination) + '<-' + label(source) + ':' +
        hex32(count));
  Memory.copy(destination, source, count);
  return destination;
}, 'pointer', ['pointer', 'pointer', 'uint'], 'mscdecl');

const callNewHandler = new NativeCallback(size => {
  const result = next(current.newHandlerResults, newHandlerIndex++);
  event('new-handler=' + hex32(size) + ':' + hex32(result));
  return result >>> 0;
}, 'uint', ['uint'], 'mscdecl');

keepAlive.push(mallocMemory, freeMemory, heapAllocate, heapReallocate, lock,
               unlock, findSmallBlock, resizeSmallBlock, allocateSmallBlock,
               freeSmallBlock, memoryCopy, callNewHandler);
Interceptor.replace(base.add(0x3C92), mallocMemory);
Interceptor.replace(base.add(0x18D4), freeMemory);
Interceptor.replace(base.add(0x27D4), lock);
Interceptor.replace(base.add(0x271F), unlock);
Interceptor.replace(base.add(0x2FED), findSmallBlock);
Interceptor.replace(base.add(0x34ED), resizeSmallBlock);
Interceptor.replace(base.add(0x37CC), allocateSmallBlock);
Interceptor.replace(base.add(0x3018), freeSmallBlock);
Interceptor.replace(base.add(0x3E40), memoryCopy);
Interceptor.replace(base.add(0x3AC8), callNewHandler);

function replaceImport(address, replacement) {
  Memory.protect(address, Process.pointerSize, 'rw-');
  address.writePointer(replacement);
}

replaceImport(base.add(0x604C), heapAllocate);
replaceImport(base.add(0x60A4), heapReallocate);
Interceptor.flush();

const reallocate = new NativeFunction(
    base.add(0x46FC), 'pointer', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(reallocate);

function run(vector) {
  current = vector;
  trace = '';
  reallocIndex = 0;
  heapAllocIndex = 0;
  smallAllocIndex = 0;
  newHandlerIndex = 0;
  findIndex = 0;
  memoryBuffer.writeByteArray(new Array(0x300).fill(0x5A));
  input.sub(4).writeU32((vector.oldSize + 1) >>> 0);
  base.add(0x9004).writeU32(vector.heapMode >>> 0);
  base.add(0x9000).writePointer(ptr(0x00A00000));
  base.add(0x8DBC).writeU32(vector.threshold >>> 0);
  base.add(0x8BEC).writeU32(vector.newHandlerMode >>> 0);
  const result = reallocate(vector.memoryPresent ? input : ptr(0),
                            vector.size >>> 0);
  return vector.name + '|' + trace + 'result=' + label(result) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
