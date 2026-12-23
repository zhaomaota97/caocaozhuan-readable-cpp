const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let command = null;
let events = '';
let positionStorage = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function makeCdeclWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeThiscallWrapper(callback, stackCount, cleanupWords) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanupWords === 0) code.push(0xc3);
  else code.push(0xc2, cleanupWords * 4, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length,
                   cursor => cursor.writeByteArray(code));
  stub.add(3 + stackCount * 3 + 2).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function muteAudio() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const nt = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = nt.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const name = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (name !== 'winmm.dll' && name !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva || firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (name === 'winmm.dll') {
        replacement = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function recordIndex(record) {
  return u32(Math.floor(
      record.sub(address(0x4b2c50)).toUInt32() / 0x24));
}

function receiverName(receiver, expected) {
  return receiver.equals(address(expected)) ? 'fixed' : 'other';
}

const selectValue = new NativeCallback((receiver, selector) => {
  event('select:' + hex32(selector));
  return u32(selector) === 2 ? current.identity_result | 0 : 0x7fffffff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const configurationIsThree = new NativeCallback(() => {
  event('configuration:' + hex32(current.configuration_result));
  return current.configuration_result | 0;
}, 'uint', [], 'mscdecl');
const recordIdentity = new NativeCallback((record) => {
  const index = recordIndex(record);
  event('identity:' + hex32(index));
  return index === u32(current.match_index)
      ? current.identity_result & 0xffff : (0x12340000 | index);
}, 'uint', ['pointer'], 'mscdecl');
const configurationByte = new NativeCallback((record) => {
  const index = recordIndex(record);
  const value = current.match_type & 0xff;
  event('type:' + hex32(index) + ':' + hex32(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');
const recordPosition = new NativeCallback((record) => {
  event('position:' + hex32(recordIndex(record)));
  positionStorage.writeU16(current.coordinate & 0xffff);
  return positionStorage;
}, 'pointer', ['pointer'], 'mscdecl');
const focusPosition = new NativeCallback((receiver, x, y) => {
  event('focus:' + receiverName(receiver, 0x4b4250) + ':' +
        hex32(x & 0xff) + ':' + hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
const prepareRecord = new NativeCallback((record) => {
  event('prepare:' + hex32(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const selectUnit = new NativeCallback((receiver, index) => {
  event('unit:' + receiverName(receiver, 0x4b4250) + ':' +
        hex32(index & 0xff));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const drawRecord = new NativeCallback((record) => {
  event('draw:' + hex32(recordIndex(record)));
}, 'void', ['pointer'], 'mscdecl');
const delay = new NativeCallback((receiver, milliseconds) => {
  event('delay:' + receiverName(receiver, 0x4b1b18) + ':' +
        hex32(milliseconds));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const tick = new NativeCallback(() => {
  event('tick');
}, 'void', [], 'mscdecl');
const finish = new NativeCallback((receiver) => {
  event('finish:' + receiverName(receiver, 0x4b4250));
}, 'void', ['pointer'], 'mscdecl');

positionStorage = Memory.alloc(2);
keepAlive.push(selectValue, configurationIsThree, recordIdentity,
               configurationByte, recordPosition, focusPosition,
               prepareRecord, selectUnit, drawRecord, delay, tick, finish);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x45f670),
                    makeThiscallWrapper(recordIdentity, 0, 0));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(configurationByte, 0, 0));
Interceptor.replace(address(0x403360),
                    makeThiscallWrapper(recordPosition, 0, 0));
Interceptor.replace(address(0x45503f),
                    makeThiscallWrapper(focusPosition, 2, 2));
Interceptor.replace(address(0x44049e),
                    makeThiscallWrapper(prepareRecord, 0, 0));
Interceptor.replace(address(0x453a40),
                    makeThiscallWrapper(selectUnit, 1, 1));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallWrapper(drawRecord, 0, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallWrapper(delay, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclWrapper(tick, 0));
Interceptor.replace(address(0x453e32),
                    makeThiscallWrapper(finish, 0, 0));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x416e17), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(dispatch);

function fnv1a(pointer, count) {
  let hash = 0x811c9dc5;
  for (let index = 0; index < count; index += 1) {
    hash ^= pointer.add(index).readU8();
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function eventsHash() {
  let hash = 0x811c9dc5;
  for (let index = 0; index < events.length; index += 1) {
    hash ^= events.charCodeAt(index) & 0xff;
    hash = Math.imul(hash, 0x01000193) >>> 0;
  }
  return hash;
}

function snapshot(vector) {
  current = vector;
  events = '';
  command = Memory.alloc(0x80);
  command.writeByteArray(new Array(0x80).fill(vector.command_seed & 0xff));
  const result = dispatch(command);
  traces.push(events);
  return 'name=' + vector.name + ' result=' + hex32(result) +
      ' events=' + hex32(eventsHash()) +
      ' command=' + hex32(fnv1a(command, 0x80));
}

try {
  send({done: true, rows: vectors.map(snapshot), traces});
} catch (error) {
  send({error: error.stack || String(error)});
}
