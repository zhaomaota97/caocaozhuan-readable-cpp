'use strict';

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
const classRecordBase = 0x004a1140;
const classRecordStride = 0x19;
let callbackTrace = '';

function address(value) {
  return moduleBase.add(value - 0x400000);
}

function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function derivedClass(classRecord) {
  const delta = (u32(classRecord) - classRecordBase) >>> 0;
  if (delta % classRecordStride !== 0) {
    throw new Error('unexpected class-record pointer: 0x' + delta.toString(16));
  }
  return delta / classRecordStride;
}

function event(tag, value) {
  callbackTrace += tag + value + ';';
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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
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
      let callback = noAudio;
      if (name === 'winmm.dll') {
        callback = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String() === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(callback);
    }
  }
}

function thiscall(callback, stackCount, cleanup) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackCount + 1) * 4, 0xc9);
  if (cleanup === 0) code.push(0xc3);
  else code.push(0xc2, cleanup * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, codeWriter => codeWriter.writeByteArray(code));
  stub.add(5 + stackCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function replaceClassHelper(nativeAddress, callback, stackCount, cleanup) {
  const callbackType = stackCount === 0
      ? ['pointer'] : ['pointer', 'uint'];
  const nativeCallback = new NativeCallback(
      callback, 'int', callbackType, 'mscdecl');
  keepAlive.push(nativeCallback);
  Interceptor.replace(
      address(nativeAddress), thiscall(nativeCallback, stackCount, cleanup));
}

muteAudio();

replaceClassHelper(0x0040c6ea, classRecord =>
    (event('b', derivedClass(classRecord) >>> 0),
     derivedClass(classRecord) & 3), 0, 0);
replaceClassHelper(0x0040c74c, classRecord =>
    (event('b', derivedClass(classRecord) >>> 0),
     ((derivedClass(classRecord) & 3) < 2) ? 1 : 0), 0, 0);
replaceClassHelper(0x0040c72a, classRecord =>
    (event('n', derivedClass(classRecord) >>> 0),
     ((derivedClass(classRecord) & 3) !== 3) ? 1 : 0), 0, 0);
replaceClassHelper(0x00409540, classRecord =>
    (event('s', derivedClass(classRecord) >>> 0),
     ((derivedClass(classRecord) * 29) + 7) & 0xff), 0, 0);
replaceClassHelper(0x0040c674, (classRecord, modifier) =>
    (event('v', (derivedClass(classRecord) * 0x100) + (u32(modifier) & 0xff)),
     ((derivedClass(classRecord) * 5) + (u32(modifier) & 0xff)) & 0xff), 1, 1);
replaceClassHelper(0x0040e070, classRecord =>
    (event('c', derivedClass(classRecord) >>> 0),
     ((derivedClass(classRecord) * 11) + 6) >>> 0), 0, 0);
replaceClassHelper(0x0040d73b, (table, unitClass) =>
    (event('q', u32(unitClass) & 0xff),
     ((u32(unitClass) * 17) + 2) & 0xff), 1, 1);
replaceClassHelper(0x0040db3e, (table, unitClass) =>
    (event('m', u32(unitClass) & 0xff),
     ((u32(unitClass) * 13) + 1) & 0xff), 1, 1);
replaceClassHelper(0x0040c7a9, (classRecord, modifier) => {
  const lowModifier = u32(modifier) & 0xff;
  event('t', (derivedClass(classRecord) * 0x100) + lowModifier);
  return (derivedClass(classRecord) * 23) + lowModifier;
}, 1, 1);
replaceClassHelper(0x0040c76e, classRecord =>
    (event('e', derivedClass(classRecord) >>> 0),
     (derivedClass(classRecord) & 4) !== 0 ? 1 : 0), 0, 0);

const formattedQuantity = new NativeCallback((unitClass, output) =>
    (event('f', u32(unitClass) & 0xff),
     ((u32(unitClass) * 7) + 4) >>> 0),
    'uint', ['uint', 'pointer'], 'mscdecl');
const actionRecordCount = new NativeCallback(unitClass =>
    (event('a', u32(unitClass) & 0xff),
     ((u32(unitClass) * 19) + 3) & 0xff),
    'uint', ['uint'], 'mscdecl');
keepAlive.push(formattedQuantity, actionRecordCount);
Interceptor.replace(address(0x004621bb), formattedQuantity);
Interceptor.replace(address(0x00467676), actionRecordCount);

const compare = new NativeFunction(
    address(0x004671a5), 'int', ['pointer', 'pointer', 'int'], 'stdcall');
keepAlive.push(compare);

function encodeUnit(unit) {
  const record = Memory.alloc(16);
  record.writeByteArray(new Array(16).fill(0));
  record.writeU8(unit.unitClass & 0xff);
  record.add(2).writeU8(unit.byteTwo & 0xff);
  record.add(3).writeU8(unit.byteThree & 0xff);
  record.add(4).writeU32(unit.dwordFour >>> 0);
  record.add(8).writeU32(unit.dwordEight >>> 0);
  return record;
}

function snapshot(vector) {
  const first = encodeUnit(vector.first);
  const second = encodeUnit(vector.second);
  callbackTrace = '';
  const result = compare(first, second, vector.mode | 0) | 0;
  return 'name=' + vector.name + ' result=' + result + ' trace=' + callbackTrace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
