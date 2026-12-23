const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let unitRecord = null;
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
  if (pointer.equals(unitRecord)) return 'unit';
  const va = preferredVa(pointer);
  if (va === current.fixed_va) return 'fixed';
  if (va === 0x4b0770) return 'modeglobal';
  return 'other';
}

function recordHex() {
  return Array.from(new Uint8Array(unitRecord.readByteArray(0x80)), byte =>
    byte.toString(16).padStart(2, '0')).join('');
}

const actionRecordClass = new NativeCallback(receiver => {
  const result = u32(current.class_result) & 0xff;
  event('class:' + label(receiver) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const globalMode = new NativeCallback(receiver => {
  const result = u32(current.global_mode_result) & 0xff;
  event('modeglobal:' + label(receiver) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const storeClassRow = new NativeCallback((receiver, value) => {
  event('storeclass:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const storeGrowthCount = new NativeCallback((receiver, value) => {
  event('storecount:' + label(receiver) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const calculateGrowth = new NativeCallback((receiver, lane) => {
  const index = u32(lane) & 7;
  const result = index < current.growth_results.length
      ? current.growth_results[index] | 0 : 0;
  event('growth:' + label(receiver) + ':' + hex32(lane) + ':' +
        hex32(result));
  return result;
}, 'int', ['pointer', 'uint'], 'mscdecl');

const incrementValue = new NativeCallback((receiver, lane, amount) => {
  event('increment:' + label(receiver) + ':' + hex32(u32(lane) & 0xff) + ':' +
        hex32(amount));
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');

keepAlive.push(actionRecordClass, globalMode, storeClassRow,
               storeGrowthCount, calculateGrowth, incrementValue);
muteAudio();
Interceptor.replace(address(0x40dff0),
                    makeThiscallWrapper(storeClassRow, 1, 1));
Interceptor.replace(address(0x40e010),
                    makeThiscallWrapper(storeGrowthCount, 1, 1));
Interceptor.replace(address(0x41df70),
                    makeThiscallWrapper(actionRecordClass, 0, 0));
Interceptor.replace(address(0x409560),
                    makeThiscallWrapper(globalMode, 0, 0));
Interceptor.replace(address(0x4089cb),
                    makeThiscallWrapper(calculateGrowth, 1, 1));
Interceptor.replace(address(0x406e17),
                    makeThiscallWrapper(incrementValue, 2, 2));
Interceptor.flush();

const updateGrowth = new NativeFunction(
    address(0x442890), 'void', ['pointer', 'uint', 'uint'], 'thiscall');
keepAlive.push(updateGrowth);

const rows = [];
for (const vector of vectors) {
  unitRecord = Memory.alloc(0x80);
  unitRecord.writeByteArray(
      new Array(0x80).fill(u32(vector.record_seed) & 0xff));
  unitRecord.writeU32(u32(vector.action_index));
  current = {
    ...vector,
    fixed_va: (0x4a1b68 + Math.imul(u32(vector.action_index), 0x48)) >>> 0,
  };
  events = '';
  updateGrowth(unitRecord, u32(vector.mode), u32(vector.growth_count));
  rows.push('name=' + vector.name + ' record=' + recordHex() +
            ' events=' + events);
}

send({done: true, rows});
