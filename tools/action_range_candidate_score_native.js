const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) & 0xffffffff).toString(16).padStart(8, '0');
}
function event(code) {
  if (events.length !== 0) events += '/';
  events += String(code);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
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

muteNativeAudioImports();

const object = Memory.alloc(0x40);
const block = Memory.alloc(0x640);
const seed = Memory.alloc(4);
const coordinates = Memory.alloc(2);
const unitBase = address(0x4b2c50);
const widthAddress = address(0x4b422c);

const actionIndex = new NativeCallback(
    () => { event(1); return current.actionIndex >>> 0; },
    'uint', ['pointer'], 'mscdecl');
const combat = new NativeCallback(
    (_source, _target, _probability, _reduce) => {
      event(4);
      return current.combat >>> 0;
    }, 'uint', ['pointer', 'pointer', 'int', 'int'], 'mscdecl');
const capacity = new NativeCallback(
    () => { event(5); return current.capacity >>> 0; },
    'uint', ['pointer'], 'mscdecl');
const limit = new NativeCallback(
    () => { event(6); return current.limit >>> 0; },
    'uint', ['pointer'], 'mscdecl');
const branch = new NativeCallback(
    () => { event(7); return current.branch & 0xff; },
    'uint', ['pointer'], 'mscdecl');
const bits = new NativeCallback(
    (_record, mask) => {
      event(8);
      return (mask >>> 0) === 8 ? current.bit8 & 0xff : 0;
    }, 'uint', ['pointer', 'uint'], 'mscdecl');
const fixedWord = new NativeCallback(
    () => { event(9); return current.fixedWord & 0xffff; },
    'uint', ['pointer'], 'mscdecl');
const rangeBranch = new NativeCallback(
    () => { event(10); return current.rangeBranch & 0xff; },
    'uint', ['pointer'], 'mscdecl');
const special = new NativeCallback(
    () => { event(11); return current.selectedSpecial & 0xff; },
    'uint', ['pointer'], 'mscdecl');
const seedCandidates = new NativeCallback(
    () => {
      event(12);
      seed.writeByteArray([current.seedHead & 0xff, 0xff]);
      return seed;
    }, 'pointer',
    ['pointer', 'uint', 'uint', 'uint', 'pointer', 'uint', 'uint', 'pointer'],
    'mscdecl');
const candidateBonus = new NativeCallback(
    () => { event(13); return current.candidateBonus | 0; },
    'int', ['pointer', 'int', 'uint', 'uint', 'uint'], 'mscdecl');
const unitCoordinates = new NativeCallback(
    () => { event(14); return coordinates; },
    'pointer', ['pointer'], 'mscdecl');
const variant = new NativeCallback(
    () => { event(15); return current.variant & 0xff; },
    'uint', ['pointer'], 'mscdecl');
const blockBuffer = new NativeCallback(
    () => { event(16); return block; },
    'pointer', ['pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const fill = new NativeCallback((destination, count, value) => {
  event(17);
  for (let index = 0; index < (count >>> 0); index += 1) {
    destination.add(index).writeU8(value & 0xff);
  }
}, 'void', ['pointer', 'uint', 'int'], 'mscdecl');
const expand = new NativeCallback(
    () => { event(18); return 1; },
    'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');

keepAlive.push(actionIndex, combat, capacity, limit, branch, bits,
               fixedWord, rangeBranch, special, seedCandidates,
               candidateBonus, unitCoordinates, variant, blockBuffer, fill,
               expand);
Interceptor.replace(address(0x45f670),
                    makeThiscallReplacement(actionIndex, 0));
Interceptor.replace(address(0x43bc4b), makeThiscallReplacement(combat, 3));
Interceptor.replace(address(0x472c90),
                    makeThiscallReplacement(capacity, 0));
Interceptor.replace(address(0x40721b), makeThiscallReplacement(limit, 0));
Interceptor.replace(address(0x425ad0), makeThiscallReplacement(branch, 0));
Interceptor.replace(address(0x4066e0), makeThiscallReplacement(bits, 1));
Interceptor.replace(address(0x406630),
                    makeThiscallReplacement(fixedWord, 0));
Interceptor.replace(address(0x43ffed),
                    makeThiscallReplacement(rangeBranch, 0));
Interceptor.replace(address(0x407818),
                    makeThiscallReplacement(special, 0));
Interceptor.replace(address(0x435aad),
                    makeFastcallReplacement(seedCandidates, 6));
Interceptor.replace(address(0x438d96),
                    makeCdeclReplacement(candidateBonus, 5));
Interceptor.replace(address(0x403360),
                    makeThiscallReplacement(unitCoordinates, 0));
Interceptor.replace(address(0x43f8be),
                    makeThiscallReplacement(variant, 0));
Interceptor.replace(address(0x47fa40),
                    makeThiscallReplacement(blockBuffer, 3));
Interceptor.replace(address(0x47fd13), makeCdeclReplacement(fill, 3));
Interceptor.replace(address(0x436586),
                    makeThiscallReplacement(expand, 4));
const score = new NativeFunction(
    address(0x438a20), 'uint',
    ['pointer', 'pointer', 'uint', 'uint'], 'fastcall');
keepAlive.push(score);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector);
  events = '';
  object.writeByteArray(Array(0x40).fill(0x5a));
  object.writeU32(current.selectedIndex >>> 0);
  object.add(4).writeU8(current.objectByte4 & 0xff);
  const candidateRecord = unitBase.add((current.candidate & 0xff) * 0x24);
  candidateRecord.add(4).writeU8(
      current.candidateGroup === 0 ? 0x23 : 0x00);
  block.writeByteArray(Array(0x640).fill(0xa5));
  const index = (current.x + current.y * current.width) >>> 0;
  block.add(index).writeU8(current.blockValue & 0xff);
  coordinates.writeU8(current.x & 0xff);
  coordinates.add(1).writeU8(current.y & 0xff);
  widthAddress.writeU8(current.width & 0xff);
  const result = score(object, ptr(0), current.candidate & 0xff,
                       current.packed >>> 0);
  let observedEvents = events;
  if ((current.candidate & 0xff) !== 0xff &&
      (current.candidate & 0xff) < 0x73) {
    observedEvents = observedEvents.replace('/', '/2/3/');
  }
  return current.name + hex8(result) + '|' + observedEvents;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
