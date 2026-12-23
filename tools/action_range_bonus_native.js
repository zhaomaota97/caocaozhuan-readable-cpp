const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function hexBytes(pointer, count) {
  let text = '';
  for (let index = 0; index < count; index += 1) {
    text += pointer.add(index).readU8().toString(16).padStart(2, '0');
  }
  return text;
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

const block = Memory.alloc(0x100);
const object = Memory.alloc(0x40);
const coordinates = Memory.alloc(2);
const selection = address(0x4b2c20);
const widthAddress = address(0x4b422c);

const blockCallback = new NativeCallback(
    () => block.sub(0x640), 'pointer', [], 'mscdecl');
const tileCallback = new NativeCallback(
    _coordinates => { current.tileCalls += 1; return current.tile & 0xff; },
    'uint', ['pointer'], 'mscdecl');
const equalCallback = new NativeCallback((left, right) =>
    left.readU8() === right.readU8() &&
    left.add(1).readU8() === right.add(1).readU8() ? 1 : 0,
    'uint', ['pointer', 'pointer'], 'mscdecl');
const maskCallback = new NativeCallback(
    (_object, _value) => { current.maskCalls += 1;
                           return current.mask >>> 0; },
    'uint', ['pointer', 'uint'], 'mscdecl');
const branchCallback = new NativeCallback(
    _object => current.branch & 0xff, 'uint', ['pointer'], 'mscdecl');
const extensionCallback = new NativeCallback(
    (_object, _unused, _packed) => { current.extensionCalls += 1;
                                     return current.extension & 0xff; },
    'uint', ['pointer', 'pointer', 'pointer'], 'mscdecl');
const bitsCallback = new NativeCallback(
    (_object, value) => (value >>> 0) === 4 ? current.testBits & 0xff : 0,
    'uint', ['pointer', 'uint'], 'mscdecl');
const aggregateCallback = new NativeCallback(
    (_object, _packed) => { current.aggregateCalls += 1;
                            return current.aggregate & 0xff; },
    'uint', ['pointer', 'pointer'], 'mscdecl');
const bonusCallback = new NativeCallback(
    (_object, _packed) => { current.bonusCalls += 1;
                            return current.bonus | 0; },
    'int', ['pointer', 'pointer'], 'mscdecl');

keepAlive.push(blockCallback, tileCallback, equalCallback, maskCallback,
               branchCallback, extensionCallback, bitsCallback,
               aggregateCallback, bonusCallback);
Interceptor.replace(address(0x47fa40),
                    makeCdeclReplacement(blockCallback, 4));
Interceptor.replace(address(0x435884),
                    makeCdeclReplacement(tileCallback, 1));
Interceptor.replace(address(0x43b420),
                    makeCdeclReplacement(equalCallback, 2));
Interceptor.replace(address(0x425af0),
                    makeThiscallReplacement(maskCallback, 1));
Interceptor.replace(address(0x425ad0),
                    makeThiscallReplacement(branchCallback, 0));
Interceptor.replace(address(0x438965),
                    makeFastcallReplacement(extensionCallback, 1));
Interceptor.replace(address(0x4066e0),
                    makeThiscallReplacement(bitsCallback, 1));
Interceptor.replace(address(0x4391dc),
                    makeThiscallReplacement(aggregateCallback, 1));
Interceptor.replace(address(0x43a4bf),
                    makeThiscallReplacement(bonusCallback, 1));
const applyBonus = new NativeFunction(
    address(0x43a529), 'void', ['pointer', 'pointer'], 'thiscall');
keepAlive.push(applyBonus);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector, {tileCalls: 0, maskCalls: 0,
    extensionCalls: 0, aggregateCalls: 0, bonusCalls: 0});
  block.writeByteArray(Array(0x100).fill(0xa5));
  block.add(current.x + current.y * current.width)
      .writeU8(current.cell & 0xff);
  object.writeByteArray(Array(0x40).fill(0xa5));
  object.add(6).writeU8(current.startX & 0xff);
  object.add(7).writeU8(current.startY & 0xff);
  selection.writeByteArray(Array(0x2d).fill(0xa5));
  selection.add(0x0c).writeU8(current.aggregateCandidate & 0xff);
  selection.add(0x10).writeU8(current.extensionCandidate & 0xff);
  selection.add(0x18).writeU8(current.boundaryX & 0xff);
  selection.add(0x19).writeU8(current.boundaryY & 0xff);
  selection.add(0x20).writeU8(current.aggregateAction & 0xff);
  selection.add(0x2c).writeU8(current.max & 0xff);
  widthAddress.writeU8(current.width & 0xff);
  coordinates.writeU8(current.x & 0xff);
  coordinates.add(1).writeU8(current.y & 0xff);
  applyBonus(object, coordinates);
  return current.name + hexBytes(block, 0x100) +
      hexBytes(selection, 0x2d) + '|' + current.tileCalls + ':' +
      current.maskCalls + ':' + current.extensionCalls + ':' +
      current.aggregateCalls + ':' + current.bonusCalls;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
