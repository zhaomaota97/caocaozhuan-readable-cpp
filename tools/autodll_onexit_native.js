'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let trace = '';
let reallocIndex = 0;

const allocationBuffer = Memory.alloc(0x3000);
const replacementOne = Memory.alloc(0x3000);
const replacementTwo = Memory.alloc(0x3000);

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function event(text) {
  trace += text + ';';
}

function next(values, index) {
  return index < values.length ? values[index] : 0;
}

function label(pointer) {
  if (pointer.isNull()) return 'null';
  const value = pointer.toUInt32() >>> 0;
  const storages = [
    [allocationBuffer, 'allocation'],
    [replacementOne, 'replacement-1'],
    [replacementTwo, 'replacement-2'],
  ];
  for (const [basePointer, name] of storages) {
    const start = basePointer.toUInt32() >>> 0;
    if (value >= start && value < start + 0x3000) {
      const offset = (value - start) >>> 0;
      return offset === 0 ? name : name + '+' + hex32(offset);
    }
  }
  return hex32(value);
}

function replaceEntry(target, replacement) {
  Memory.protect(target, Process.pageSize, 'rwx');
  const original = target.readByteArray(6);
  const address = replacement.toUInt32();
  target.writeByteArray([
    0x68,
    address & 0xff,
    (address >>> 8) & 0xff,
    (address >>> 16) & 0xff,
    (address >>> 24) & 0xff,
    0xc3,
  ]);
  return original;
}

const memorySize = new NativeCallback(memory => {
  event('memory-size=' + label(memory) + ':' + hex32(current.memorySize));
  return current.memorySize >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');

const reallocate = new NativeCallback((memory, size) => {
  const success = next(current.reallocResults, reallocIndex++) !== 0;
  const result = success ? (reallocIndex === 1 ? replacementOne : replacementTwo)
                         : ptr(0);
  event('realloc=' + label(memory) + ':' + hex32(size) + ':' + label(result));
  return result;
}, 'pointer', ['pointer', 'uint32'], 'mscdecl');

keepAlive.push(memorySize, reallocate);
const targets = [base.add(0x4a69), base.add(0x48bc)];
const replacements = [memorySize, reallocate];
const originals = targets.map(
    (target, index) => replaceEntry(target, replacements[index]));
const appendEntry = base.add(0x29c5);
const appendStub = Memory.alloc(32);
{
  const callSite = appendStub.add(4);
  const displacement = (appendEntry.toUInt32() -
                        callSite.add(5).toUInt32()) | 0;
  Memory.protect(appendStub, Process.pageSize, 'rwx');
  appendStub.writeByteArray([
    0x8b, 0x7c, 0x24, 0x04,
    0xe8,
    displacement & 0xff,
    (displacement >>> 8) & 0xff,
    (displacement >>> 16) & 0xff,
    (displacement >>> 24) & 0xff,
    0xc3,
  ]);
}
const append = new NativeFunction(
    appendStub, 'uint32', ['uint32'], 'mscdecl');
keepAlive.push(append);

function run(vector) {
  current = vector;
  trace = '';
  reallocIndex = 0;
  allocationBuffer.writeByteArray(new Array(0x3000).fill(0x5a));
  replacementOne.writeByteArray(new Array(0x3000).fill(0xa5));
  replacementTwo.writeByteArray(new Array(0x3000).fill(0x3c));
  base.add(0xa948).writePointer(allocationBuffer);
  base.add(0xa944).writePointer(
      allocationBuffer.add(vector.cursorOffset >>> 0));
  const result = append(vector.handler >>> 0);
  const allocation = base.add(0xa948).readPointer();
  const cursor = base.add(0xa944).readPointer();
  const written = result === 0 ? 'none' : label(cursor.sub(4)) + ':' +
      hex32(vector.handler);
  const offset = (cursor.toUInt32() - allocation.toUInt32()) >>> 0;
  return vector.name + '|' + trace + 'write=' + written +
      ';state=' + label(allocation) + ':' + hex32(offset) +
      ';result=' + hex32(result) + ';';
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
} finally {
  for (let index = 0; index < targets.length; ++index) {
    Memory.protect(targets[index], Process.pageSize, 'rwx');
    targets[index].writeByteArray(originals[index]);
  }
}
