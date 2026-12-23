const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const traces = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function recordOffset(record, base) {
  return hex32(record.sub(address(base)).toUInt32());
}
function fixed(pointer, va) {
  return pointer.equals(address(va)) ? 'fixed' : 'other';
}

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

const selectValue = new NativeCallback((command, selector) => {
  const value = u32(selector);
  event('select:' + hex32(value));
  if (value === 0x40) return current.mode_result | 0;
  if (value === 2) return current.identity_result | 0;
  if (value === 4) return current.index_result | 0;
  return 0x7fffffff;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const configurationIsThree = new NativeCallback(() => {
  event('mode:' + hex32(current.predicate_result & 0xff));
  return current.predicate_result | 0;
}, 'uint', [], 'mscdecl');

const identityPlacement = new NativeCallback(
    (receiver, identity, first, second) => {
  event('place:' + fixed(receiver, 0x4b5df0) + ':' +
        hex32(identity) + ':' + hex32(first) + ':' + hex32(second));
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');

const configurationType = new NativeCallback((record) => {
  const value = current.configuration_type_result & 0xff;
  event('type:' + recordOffset(record, 0x4b2c50) + ':' + hex32(value));
  return value;
}, 'uchar', ['pointer'], 'mscdecl');

const lookupMapEntry = new NativeCallback((record, index) => {
  event('lookup:' + fixed(record, 0x492f90) + ':' + hex32(index));
  return mapEntry;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const applyMapPosition = new NativeCallback(
    (record, x, y, imageFlags, skipStateUpdate) => {
  event('position:' + recordOffset(record, 0x4b2c50) + ':' +
        hex32(u32(x) & 0xff) + ':' + hex32(u32(y) & 0xff) + ':' +
        hex32(imageFlags) + ':' +
        hex32(skipStateUpdate));
  return 1;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const soundReset = new NativeCallback((state, sound, restart) => {
  event('sound:' + fixed(state, 0x4b69b0) + ':' + hex32(sound) + ':' +
        hex32(restart));
}, 'void', ['pointer', 'int', 'int'], 'mscdecl');

const setOrigin = new NativeCallback((state, x, y) => {
  event('origin:' + fixed(state, 0x4b4250) + ':' +
        hex32(u32(x) & 0xff) + ':' + hex32(u32(y) & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const refreshMap = new NativeCallback((record) => {
  event('refresh:' + recordOffset(record, 0x4b2c50));
}, 'void', ['pointer'], 'mscdecl');

const initializeMap = new NativeCallback((state) => {
  event('initialize:' + fixed(state, 0x4b3d08));
}, 'void', ['pointer'], 'mscdecl');

const setDeadline = new NativeCallback((state, amount) => {
  event('deadline:' + fixed(state, 0x4b1b18) + ':' + hex32(amount));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const waitForTiming = new NativeCallback(() => {
  event('wait');
}, 'void', [], 'mscdecl');

const mapEntry = Memory.alloc(0x10);
keepAlive.push(selectValue, configurationIsThree, identityPlacement,
               configurationType, lookupMapEntry, applyMapPosition,
               soundReset, setOrigin, refreshMap, initializeMap,
               setDeadline, waitForTiming, mapEntry);
muteAudio();
Interceptor.replace(address(0x4183f7),
                    makeThiscallWrapper(selectValue, 1, 1));
Interceptor.replace(address(0x40b922),
                    makeCdeclWrapper(configurationIsThree, 0));
Interceptor.replace(address(0x4570ee),
                    makeThiscallWrapper(identityPlacement, 3, 3));
Interceptor.replace(address(0x418c90),
                    makeThiscallWrapper(configurationType, 0, 0));
Interceptor.replace(address(0x418dd0),
                    makeThiscallWrapper(lookupMapEntry, 1, 1));
Interceptor.replace(address(0x442b03),
                    makeThiscallWrapper(applyMapPosition, 4, 4));
Interceptor.replace(address(0x47467a),
                    makeThiscallWrapper(soundReset, 2, 2));
Interceptor.replace(address(0x45503f),
                    makeThiscallWrapper(setOrigin, 2, 2));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallWrapper(refreshMap, 0, 0));
Interceptor.replace(address(0x44a88a),
                    makeThiscallWrapper(initializeMap, 0, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallWrapper(setDeadline, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclWrapper(waitForTiming, 0));
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x414f42), 'uint', ['pointer'], 'mscdecl');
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
  mapEntry.writeByteArray(new Array(0x10).fill(0));
  mapEntry.add(4).writeU8(vector.entry_x & 0xff);
  mapEntry.add(5).writeU8(vector.entry_y & 0xff);
  mapEntry.add(8).writeU32(vector.entry_flags >>> 0);
  const command = Memory.alloc(0x80);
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
