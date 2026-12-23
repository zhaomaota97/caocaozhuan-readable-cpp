const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = 0x4b2c50;
let current = null;
let trace = '';

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function pointerHex(pointer) {
  return hex32(pointer.toUInt32());
}

function preferredVa(pointer) {
  return (pointer.sub(moduleBase).toUInt32() + 0x400000) >>> 0;
}

function recordIndex(record) {
  return Math.floor((preferredVa(record) - recordBase) / 0x24);
}

function recordOffset(record) {
  return '+' + hex32(preferredVa(record) - recordBase);
}

function bitSet(mask, index) {
  return Math.floor(mask / Math.pow(2, index)) % 2 === 1;
}

function event(text) {
  trace += text + ';';
}

function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function makeCdeclReplacement(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, argumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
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

const testRecordMask = new NativeCallback((record, mask) => {
  const index = recordIndex(record);
  const failures = mask === 2 ? current.mask_two_failures
                              : current.mask_four_failures;
  const result = bitSet(failures, index) ? 1 : 0;
  event('mask=' + recordOffset(record) + ':' + hex32(mask) + ':' +
        hex32(result));
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const readConfiguration = new NativeCallback(record => {
  const result = bitSet(current.configuration_two, recordIndex(record)) ? 2 : 0;
  event('config=' + recordOffset(record) + ':' + hex32(result));
  return result;
}, 'uchar', ['pointer'], 'mscdecl');

const readStatus = new NativeCallback(record => {
  const result = bitSet(current.status_seven, recordIndex(record)) ? 7 : 0;
  event('status=' + recordOffset(record) + ':' + hex32(result));
  return result;
}, 'uchar', ['pointer'], 'mscdecl');

const primaryAvailable = new NativeCallback(record => {
  const result = bitSet(current.primary_available, recordIndex(record)) ? 1 : 0;
  event('primary=' + recordOffset(record) + ':' + hex32(result));
  return result;
}, 'uint', ['pointer'], 'mscdecl');

const testRecordBits = new NativeCallback((record, mask) => {
  const result = bitSet(current.bits_eight_failures, recordIndex(record)) ? 1 : 0;
  event('bits=' + recordOffset(record) + ':' + hex32(mask) + ':' +
        hex32(result));
  return result;
}, 'uchar', ['pointer', 'uint'], 'mscdecl');

const executeTitleAction = new NativeCallback(mode => {
  event('menu=' + hex32(mode));
  return 1;
}, 'uint', ['uint'], 'mscdecl');

const refreshMap = new NativeCallback(map => {
  event('refresh=' + pointerHex(map));
}, 'void', ['pointer'], 'mscdecl');

const focusUnit = new NativeCallback((map, unitIndex) => {
  event('focus=' + pointerHex(map) + ':' + hex32(unitIndex));
}, 'void', ['pointer', 'uint'], 'mscdecl');

keepAlive.push(testRecordMask, readConfiguration, readStatus, primaryAvailable,
               testRecordBits, executeTitleAction, refreshMap, focusUnit);
muteAudio();
Interceptor.replace(address(0x425af0),
                    makeThiscallReplacement(testRecordMask, 1));
Interceptor.replace(address(0x418c90),
                    makeThiscallReplacement(readConfiguration, 0));
Interceptor.replace(address(0x425ad0),
                    makeThiscallReplacement(readStatus, 0));
Interceptor.replace(address(0x43ff54),
                    makeThiscallReplacement(primaryAvailable, 0));
Interceptor.replace(address(0x4066e0),
                    makeThiscallReplacement(testRecordBits, 1));
Interceptor.replace(address(0x42f699),
                    makeCdeclReplacement(executeTitleAction, 1));
Interceptor.replace(address(0x453e32),
                    makeThiscallReplacement(refreshMap, 0));
Interceptor.replace(address(0x455298),
                    makeThiscallReplacement(focusUnit, 1));
Interceptor.flush();

const rotateSelection = new NativeFunction(
    address(0x44e706), 'uint', [], 'mscdecl');
keepAlive.push(rotateSelection);

function snapshot(vector) {
  current = vector;
  trace = '';
  address(0x4b4238).writeU8(vector.round_trigger & 0xff);
  const result = rotateSelection() >>> 0;
  const trigger = address(0x4b4238).readU8();
  return vector.name + '|result=' + hex32(result) + ';trigger=' +
      hex32(trigger) + ';trace=' + trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
