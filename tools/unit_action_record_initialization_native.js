const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let record = null;
let events = '';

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

function preferredVa(pointer) {
  return ((pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0);
}

function label(pointer) {
  if (pointer.equals(record)) return 'record';
  if (preferredVa(pointer) === current.fixed_va) return 'fixed';
  return 'other';
}

function packedMode(flags) {
  switch (u32(flags) & 3) {
    case 0: return 0;
    case 1: return 2;
    case 2: return 1;
    default: return 3;
  }
}

function priorityKind(flags) {
  const bits = u32(flags);
  if ((bits & 8) !== 0) return 1;
  if ((bits & 0x10) !== 0) return 3;
  if ((bits & 0x20) !== 0) return 0;
  return 2;
}

function recordHex() {
  return Array.from(new Uint8Array(record.readByteArray(0x80)), byte =>
    byte.toString(16).padStart(2, '0')).join('');
}

const storeByte0c = new NativeCallback((receiver, value) => {
  event('store0c:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const packLowBits = new NativeCallback(flags => {
  const result = packedMode(flags);
  event('pack:' + hex32(flags) + ':' + hex32(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

const chooseMode = new NativeCallback((receiver, mode) => {
  event('mode:' + label(receiver) + ':' + hex32(mode));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const storeByte0f = new NativeCallback((receiver, value) => {
  event('store0f:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const priority = new NativeCallback(flags => {
  const result = priorityKind(flags);
  event('priority:' + hex32(flags) + ':' + hex32(result));
  return result;
}, 'uint', ['uint'], 'mscdecl');

const applyPosition = new NativeCallback(
    (receiver, x, y, imageState, skipStateUpdate) => {
  event('position:' + label(receiver) + ':' + hex32(u32(x) & 0xff) + ':' +
        hex32(u32(y) & 0xff) + ':' + hex32(imageState) + ':' +
        hex32(skipStateUpdate));
  return current.position_result | 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');

const score500 = new NativeCallback(receiver => {
  event('score500:' + label(receiver));
  return current.score_500_result | 0;
}, 'uint', ['pointer'], 'mscdecl');

const score250 = new NativeCallback(receiver => {
  event('score250:' + label(receiver));
  return current.score_250_result | 0;
}, 'uint', ['pointer'], 'mscdecl');

const configurationIsClear = new NativeCallback(actionIndex => {
  const result = u32(current.configuration_result) & 0xff;
  event('configuration:' + hex32(actionIndex) + ':' + hex32(result));
  return result === 0 ? 0 : 1;
}, 'uint', ['uint'], 'mscdecl');

const readOrder = new NativeCallback(receiver => {
  const result = u32(current.order_result) & 0xff;
  event('readorder:' + label(receiver) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const saturatingByteSum = new NativeCallback((first, second, limit) => {
  const sum = (u32(first) & 0xff) + (u32(second) & 0xff);
  const bounded = u32(limit) & 0xff;
  const result = sum < bounded ? sum : bounded;
  event('sum:' + hex32(first) + ':' + hex32(second) + ':' +
        hex32(limit) + ':' + hex32(result));
  return result;
}, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');

const storeOrder = new NativeCallback((receiver, value) => {
  event('storeorder:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const storeAction = new NativeCallback((receiver, value) => {
  event('storeaction:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const storeByte29 = new NativeCallback((receiver, value) => {
  event('store29:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

keepAlive.push(storeByte0c, packLowBits, chooseMode, storeByte0f, priority,
               applyPosition, score500, score250, configurationIsClear,
               readOrder, saturatingByteSum, storeOrder, storeAction,
               storeByte29);
muteAudio();
Interceptor.replace(address(0x443120),
                    makeThiscallWrapper(storeByte0c, 1, 1));
Interceptor.replace(address(0x449b7b),
                    makeCdeclWrapper(packLowBits, 1));
Interceptor.replace(address(0x43fbd0),
                    makeThiscallWrapper(chooseMode, 1, 1));
Interceptor.replace(address(0x406670),
                    makeThiscallWrapper(storeByte0f, 1, 1));
Interceptor.replace(address(0x449ae8),
                    makeCdeclWrapper(priority, 1));
Interceptor.replace(address(0x442b03),
                    makeThiscallWrapper(applyPosition, 4, 4));
Interceptor.replace(address(0x40721b),
                    makeThiscallWrapper(score500, 0, 0));
Interceptor.replace(address(0x40724a),
                    makeThiscallWrapper(score250, 0, 0));
Interceptor.replace(address(0x41a190),
                    makeCdeclWrapper(configurationIsClear, 1));
Interceptor.replace(address(0x4327a0),
                    makeThiscallWrapper(readOrder, 0, 0));
Interceptor.replace(address(0x47fab5),
                    makeCdeclWrapper(saturatingByteSum, 3));
Interceptor.replace(address(0x443160),
                    makeThiscallWrapper(storeOrder, 1, 1));
Interceptor.replace(address(0x443180),
                    makeThiscallWrapper(storeAction, 1, 1));
Interceptor.replace(address(0x443100),
                    makeThiscallWrapper(storeByte29, 1, 1));
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x44274c), 'void',
    ['pointer', 'uint', 'uint', 'uint', 'uint'], 'thiscall');
keepAlive.push(initialize);

const rows = [];
for (const vector of vectors) {
  record = Memory.alloc(0x80);
  record.writeByteArray(new Array(0x80).fill(u32(vector.record_seed) & 0xff));
  current = {
    ...vector,
    fixed_va: (0x4a1b68 + Math.imul(u32(vector.action_index), 0x48)) >>> 0,
  };
  events = '';
  initialize(record, u32(vector.action_index), u32(vector.packed_flags),
             u32(vector.x), u32(vector.y));
  rows.push('name=' + vector.name + ' record=' + recordHex() +
            ' events=' + events);
}

send({done: true, rows});
