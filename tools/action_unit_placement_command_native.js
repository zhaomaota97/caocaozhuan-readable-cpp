const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let command = null;
let events = '';
let valueIndex = 0;
let nestedStorage = null;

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

function fixedReceiver(receiver) {
  return receiver.equals(address(0x4b5df0)) ? 'fixed' : 'other';
}

const selectValue = new NativeCallback((receiver, selector) => {
  event('select:' + hex32(selector));
  switch (u32(selector)) {
    case 0x40: return current.mode_result | 0;
    case 2: return current.identity_result | 0;
    case 4: {
      const index = valueIndex++;
      if (index === 0) return current.first_result | 0;
      if (index === 1) return current.second_result | 0;
      return current.third_result | 0;
    }
    case 0x2b: return current.payload_result | 0;
    default: return 0x7fffffff;
  }
}, 'uint', ['pointer', 'uint'], 'mscdecl');
const configurationIsThree = new NativeCallback(() => {
  event('configuration:' + hex32(current.config_result));
  return current.config_result | 0;
}, 'uint', [], 'mscdecl');
const packedWord = new NativeCallback((record) => {
  if (record.equals(address(0x492f90))) {
    const value = current.packed_value & 0xffff;
    event('packed:' + hex32(value));
    return value;
  }
  event('packed-word:other');
  return 0;
}, 'uint16', ['pointer'], 'mscdecl');
const configurationByte = new NativeCallback((record) => {
  if (record.equals(address(0x492f90))) {
    const value = current.packed_value & 0xff;
    event('packed:' + hex32(value));
    return value;
  }
  const index = Math.floor(
      record.sub(address(0x4b2c50)).toUInt32() / 0x24) >>> 0;
  const value = current.lookup_type & 0xff;
  event('type:' + hex32(index) + ':' + hex32(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');
const nestedValue = new NativeCallback((record, index) => {
  event('nested:' +
        (record.equals(address(0x492f90)) ? 'fixed' : 'other') + ':' +
        hex32(index));
  nestedStorage.writeU32(current.nested_value);
  return nestedStorage;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
const placeStatusRecord = new NativeCallback(
    (identifier, destinationX, destinationY, payload) => {
  event('place:' + hex32(u32(identifier) & 0xffff) + ':' +
        hex32(u32(destinationX) & 0xffff) + ':' +
        hex32(u32(destinationY) & 0xffff) + ':' +
        hex32(u32(payload) & 0xffff));
  return current.placement_result | 0;
}, 'uint', ['uint', 'uint', 'uint', 'uint'], 'mscdecl');
const restoreActionUnit = new NativeCallback(
    (receiver, action, x, y, target) => {
  event('restore:' + fixedReceiver(receiver) + ':' + hex32(action) + ':' +
        hex32(u32(x) & 0xff) + ':' + hex32(u32(y) & 0xff) + ':' +
        hex32(u32(target) & 0xffff));
  return 1;
}, 'int', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const setDialogActionWord = new NativeCallback((action) => {
  event('dialog:' + hex32(u32(action) & 0xffff));
  return 0;
}, 'uint', ['uint'], 'mscdecl');

nestedStorage = Memory.alloc(4);
keepAlive.push(selectValue, configurationIsThree, packedWord,
               configurationByte,
               nestedValue, placeStatusRecord, restoreActionUnit,
               setDialogActionWord);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(configurationByte, 0, 0));
Interceptor.replace(address(0x418dd0),
                    makeThiscallWrapper(nestedValue, 1, 1));
Interceptor.replace(address(0x429159),
                    makeCdeclWrapper(placeStatusRecord, 4));
Interceptor.replace(address(0x459487),
                    makeThiscallWrapper(restoreActionUnit, 4, 4));
Interceptor.replace(address(0x418c00),
                    makeThiscallWrapper(packedWord, 0, 0));
Interceptor.replace(address(0x42c858),
                    makeCdeclWrapper(setDialogActionWord, 1));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x4132d4), 'uint', ['pointer'], 'mscdecl');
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
  valueIndex = 0;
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
