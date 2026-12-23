const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const recordBase = 0x4b2c50;
let current = null;
let trace = '';
let candidateOrdinal = 0;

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

function makeFastcallReplacement(callback, stackArguments) {
  const code = [0x55, 0x89, 0xe5, 0x52];
  for (let index = stackArguments - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, 12, 0xc9);
  if (stackArguments !== 0) code.push(0xc2, 0, 0);
  else code.push(0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  if (stackArguments !== 0)
    stub.add(code.length - 2).writeU16(stackArguments * 4);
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

const initializeScratch = new NativeCallback(scratch => {
  event('scratch');
  return scratch;
}, 'pointer', ['pointer'], 'mscdecl');

const testRecordBits = new NativeCallback((record, mask) => {
  const index = recordIndex(record);
  const result = current.candidates.includes(index) ? 1 : 0;
  event('bits=' + recordOffset(record) + ':' + hex32(mask) + ':' +
        hex32(result));
  if (result !== 0) candidateOrdinal += 1;
  return result;
}, 'uint', ['pointer', 'uint'], 'mscdecl');

const actionIdentity = new NativeCallback(record => {
  const identity = current.action_ids[candidateOrdinal - 1] >>> 0;
  event('identity=' + recordOffset(record) + ':' + hex32(identity));
  return identity;
}, 'uint', ['pointer'], 'mscdecl');

const actionScore = new NativeCallback(record => {
  const score = current.scores[candidateOrdinal - 1] >>> 0;
  event('score=' + pointerHex(record) + ':' + hex32(score));
  return score;
}, 'uint', ['pointer'], 'mscdecl');

const currentHealth = new NativeCallback(record => {
  const health = current.healths[candidateOrdinal - 1] >>> 0;
  event('health=' + recordOffset(record) + ':' + hex32(health));
  return health;
}, 'uint', ['pointer'], 'mscdecl');

const coordinates = new NativeCallback(record => {
  const result = record.add(6);
  event('coordinates=+' + hex32(preferredVa(result) - recordBase));
  return result;
}, 'pointer', ['pointer'], 'mscdecl');

const copyCoordinates = new NativeCallback((destination, source) => {
  const sourceOffset = preferredVa(source) - recordBase;
  event('copy=+' + hex32(sourceOffset));
  const index = Math.floor(sourceOffset / 0x24);
  destination.writeU8(index & 0xff);
  destination.add(1).writeU8((index + 1) & 0xff);
  return destination;
}, 'pointer', ['pointer', 'pointer'], 'mscdecl');

const setMapOrigin = new NativeCallback((map, x, y) => {
  event('origin=' + pointerHex(map) + ':' + hex32(x & 0xff) + ':' +
        hex32(y & 0xff));
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');

const drawActionUnitCard = new NativeCallback(
    (unitIndex, mode, attackDelta, movementDelta, secondaryDelta,
     firstExtra, secondExtra, delayed) => {
  event('card=' + hex32(unitIndex) + ':' + hex32(mode) + ':' +
        hex32(attackDelta) + ':' + hex32(movementDelta) + ':' +
        hex32(secondaryDelta) + ':' + hex32(firstExtra) + ':' +
        hex32(secondExtra) + ':' + hex32(delayed));
}, 'void', ['uint', 'uint', 'int', 'int', 'uint', 'uint', 'uint', 'int'],
   'mscdecl');

const capHealth = new NativeCallback((record, limit) => {
  event('cap=' + recordOffset(record) + ':' + hex32(limit));
}, 'void', ['pointer', 'uint'], 'mscdecl');

const toggleSelection = new NativeCallback(action => {
  event('select=' + hex32(action));
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(initializeScratch, testRecordBits, actionIdentity, actionScore,
               currentHealth, coordinates, copyCoordinates, setMapOrigin,
               drawActionUnitCard, capHealth, toggleSelection);
muteAudio();
Interceptor.replace(address(0x45f710),
                    makeFastcallReplacement(initializeScratch, 0));
Interceptor.replace(address(0x4066e0),
                    makeThiscallReplacement(testRecordBits, 1));
Interceptor.replace(address(0x45f670),
                    makeFastcallReplacement(actionIdentity, 0));
Interceptor.replace(address(0x40721b),
                    makeFastcallReplacement(actionScore, 0));
Interceptor.replace(address(0x472c90),
                    makeFastcallReplacement(currentHealth, 0));
Interceptor.replace(address(0x403360),
                    makeFastcallReplacement(coordinates, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallReplacement(copyCoordinates, 1));
Interceptor.replace(address(0x45503f),
                    makeThiscallReplacement(setMapOrigin, 2));
Interceptor.replace(address(0x450984),
                    makeCdeclReplacement(drawActionUnitCard, 8));
Interceptor.replace(address(0x43f6cd),
                    makeFastcallReplacement(capHealth, 1));
Interceptor.replace(address(0x479a01),
                    makeCdeclReplacement(toggleSelection, 1));
Interceptor.flush();

const applySideDamage = new NativeFunction(
    address(0x44df61), 'void', ['pointer', 'pointer', 'uint'], 'fastcall');
keepAlive.push(applySideDamage);

function snapshot(vector) {
  current = vector;
  candidateOrdinal = 0;
  trace = '';
  applySideDamage(ptr(0), ptr(0), vector.side >>> 0);
  return vector.name + '|' + trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
