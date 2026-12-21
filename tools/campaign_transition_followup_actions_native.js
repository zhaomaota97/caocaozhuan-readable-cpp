'use strict';

const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const vectors = __VECTORS__;
const keepAlive = [];
let current = null;
let trace = '';

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function hexByte(value) { return (value & 0xff).toString(16).padStart(2, '0'); }
function record(text) { trace += text + ';'; }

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

const restore = new NativeCallback((receiver, text, mode) => {
  record('r=' + hex32(receiver) + ':' + hex32(text) + ':' + hex32(mode));
  return 0;
}, 'uint32', ['pointer', 'pointer', 'uint32'], 'mscdecl');
const event = new NativeCallback((receiver, action, value, first, second) => {
  record('e=' + hex32(receiver) + ':' + hex32(action) + ':' + hex32(value) +
         ':' + hex32(first) + ':' + hex32(second));
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32'], 'mscdecl');
const selection = new NativeCallback(
    (receiver, action, target, state, first, second, third) => {
  record('s=' + hex32(receiver) + ':' + hex32(action) + ':' + hex32(target) +
         ':' + hexByte(state) + ':' + hex32(first) + ':' + hex32(second) +
         ':' + hex32(third));
}, 'void', ['pointer', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
            'uint32'], 'mscdecl');
const query = new NativeCallback((text, mode) => {
  record('q=' + hex32(text));
  return current.query;
}, 'uint32', ['pointer', 'int32'], 'mscdecl');
const sound = new NativeCallback((receiver, id, restart) => {
  record('a=' + hex32(receiver) + ':' + hex32(id) + ':' + hex32(restart));
}, 'void', ['pointer', 'int32', 'int32'], 'mscdecl');
const deadline = new NativeCallback((receiver, ticks) => {
  record('d=' + hex32(receiver) + ':' + hex32(ticks));
}, 'void', ['pointer', 'int32'], 'mscdecl');
const wait = new NativeCallback(() => { record('w'); },
                                'void', [], 'mscdecl');
const grow = new NativeCallback((receiver, amount, rebuild) => {
  record('g=' + hex32(receiver) + ':' + hexByte(amount) + ':' +
         hex32(rebuild));
  return amount;
}, 'uint8', ['pointer', 'uint8', 'int32'], 'mscdecl');
const score500 = new NativeCallback(receiver => {
  record('l5=' + hex32(receiver));
  return current.score500 >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const score250 = new NativeCallback(receiver => {
  record('l2=' + hex32(receiver));
  return current.score250 >>> 0;
}, 'uint32', ['pointer'], 'mscdecl');
const cap500 = new NativeCallback((receiver, limit) => {
  record('c5=' + hex32(receiver) + ':' + hex32(limit));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const cap250 = new NativeCallback((receiver, limit) => {
  record('c2=' + hex32(receiver) + ':' + hex32(limit));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const clampedAdd = new NativeCallback((receiver, amount) => {
  record('v=' + hex32(receiver) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint32'], 'mscdecl');
const title = new NativeCallback((mode, formatArguments) => {
  record('t=' + hex32(mode) + ':' + hex32(formatArguments));
  return 1;
}, 'uint32', ['uint32', 'pointer'], 'mscdecl');
const recordByte = new NativeCallback(receiver => {
  const index = Math.floor((receiver.toUInt32() - address(0x4A1140).toUInt32()) /
                           0x19);
  const active = current.active[index] ? 1 : 0;
  record('b=' + hexByte(index) + ':' + hexByte(active));
  return active;
}, 'uint8', ['pointer'], 'mscdecl');
const stateBand = new NativeCallback(receiver => {
  const index = Math.floor((receiver.toUInt32() - address(0x4A1140).toUInt32()) /
                           0x19);
  const band = current.bands[index] & 0xff;
  record('n=' + hexByte(index) + ':' + hexByte(band));
  return band;
}, 'uint8', ['pointer'], 'mscdecl');
const insert = new NativeCallback((receiver, index, value, extra) => {
  record('i=' + hex32(receiver) + ':' + hexByte(index) + ':' +
         hexByte(value) + ':' + hexByte(extra));
  return 0;
}, 'uint8', ['pointer', 'uint8', 'uint8', 'uint8'], 'mscdecl');

keepAlive.push(restore, event, selection, query, sound, deadline, wait, grow,
               score500, score250, cap500, cap250, clampedAdd, title,
               recordByte, stateBand, insert);

Interceptor.replace(address(0x45965D), makeThiscallWrapper(restore, 2));
Interceptor.replace(address(0x45778F), makeThiscallWrapper(event, 4));
Interceptor.replace(address(0x457428), makeThiscallWrapper(selection, 6));
Interceptor.replace(address(0x42DE12), makeCdeclWrapper(query, 2));
Interceptor.replace(address(0x47467A), makeThiscallWrapper(sound, 2));
Interceptor.replace(address(0x403340), makeThiscallWrapper(deadline, 1));
Interceptor.replace(address(0x42C4E0), makeCdeclWrapper(wait, 0));
Interceptor.replace(address(0x4073B8), makeThiscallWrapper(grow, 2));
Interceptor.replace(address(0x40721B), makeThiscallWrapper(score500, 0));
Interceptor.replace(address(0x40724A), makeThiscallWrapper(score250, 0));
Interceptor.replace(address(0x43F6CD), makeThiscallWrapper(cap500, 1));
Interceptor.replace(address(0x43F70E), makeThiscallWrapper(cap250, 1));
Interceptor.replace(address(0x40DBED), makeThiscallWrapper(clampedAdd, 1));
Interceptor.replace(address(0x42F699), makeCdeclWrapper(title, 2));
Interceptor.replace(address(0x409600), makeThiscallWrapper(recordByte, 0));
Interceptor.replace(address(0x40C6EA), makeThiscallWrapper(stateBand, 0));
Interceptor.replace(address(0x40D79C), makeThiscallWrapper(insert, 3));
Interceptor.flush();

const followup = new NativeFunction(address(0x4347FF), 'void', [], 'mscdecl');
const unitTable = new NativeFunction(address(0x434D33), 'void', [], 'mscdecl');
keepAlive.push(followup, unitTable);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x4B2C10).writeU8(vector.flag & 0xff);
  address(0x4B2C0C).writeU32(0x004B2CBC);
  if (vector.function === 'followup') {
    followup();
  } else {
    unitTable();
  }
  return 'name=' + vector.name + ' trace=' + trace +
      'flag=' + hexByte(address(0x4B2C10).readU8()) +
      'object=' + hex32(address(0x4B2C0C).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
