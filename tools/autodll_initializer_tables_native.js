'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const callbackResults = new Uint32Array(6);
let events = '';

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function parseHex(text) {
  return parseInt(text, 16) >>> 0;
}

const argumentCallback = new NativeCallback(argument => {
  events += 'pre-1-arg-' + hex32(argument) + ';';
  return callbackResults[0];
}, 'uint32', ['uint32'], 'mscdecl');

const firstCallbacks = [];
for (let slot = 0; slot < 3; slot += 1) {
  firstCallbacks.push(new NativeCallback(() => {
    const index = slot + 1;
    events += 'first-' + index + '-' + hex32(callbackResults[slot]) + ';';
    return callbackResults[slot];
  }, 'uint32', [], 'mscdecl'));
}

const secondCallbacks = [];
for (let slot = 0; slot < 2; slot += 1) {
  secondCallbacks.push(new NativeCallback(() => {
    const index = slot + 4;
    const resultIndex = slot + 3;
    events += 'second-' + index + '-' + hex32(callbackResults[resultIndex]) +
        ';';
    return callbackResults[resultIndex];
  }, 'uint32', [], 'mscdecl'));
}

const statusCallback = new NativeCallback(token => {
  events += 'status-' + hex32(token) + ';';
  return 0;
}, 'uint32', ['uint32'], 'mscdecl');

const keepAlive = [argumentCallback, statusCallback,
                   ...firstCallbacks, ...secondCallbacks];

const argumentSlot = base.add(0xa950);
const firstSlots = [base.add(0x900c), base.add(0x9010), base.add(0x9014)];
const secondSlots = [base.add(0x9000), base.add(0x9004)];
const slots = [argumentSlot, ...firstSlots, ...secondSlots];
const originalSlots = slots.map(slot => slot.readU32() >>> 0);
Memory.protect(base.add(0x9000), 0x60, 'rwx');
Memory.protect(argumentSlot, Process.pointerSize, 'rwx');

Interceptor.replace(base.add(0x2aa5), statusCallback);

const runInitializerTables = new NativeFunction(
    base.add(0x163d), 'uint32', ['uint32'], 'mscdecl');

function configure(vector) {
  const callbackIds = vector.callback_ids.map(parseHex);
  argumentSlot.writePointer(
      callbackIds[0] === 0 ? ptr(0) : argumentCallback);
  for (let index = 0; index < 3; index += 1) {
    firstSlots[index].writePointer(
        callbackIds[index + 1] === 0 ? ptr(0) : firstCallbacks[index]);
  }
  for (let index = 0; index < 2; index += 1) {
    secondSlots[index].writePointer(
        callbackIds[index + 4] === 0 ? ptr(0) : secondCallbacks[index]);
  }
  for (let index = 0; index < 6; index += 1) {
    callbackResults[index] = parseHex(vector.results[index]);
  }
}

try {
  const rows = vectors.map(vector => {
    events = '';
    configure(vector);
    const result = runInitializerTables(parseHex(vector.argument));
    return vector.name + ' ' + hex32(result) + ' events=' + events;
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
} finally {
  Interceptor.revert(base.add(0x2aa5));
  for (let index = 0; index < slots.length; index += 1) {
    slots[index].writeU32(originalSlots[index]);
  }
}
