const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let trace = '';

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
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

const initializeSurfaces = new NativeCallback(() => {
  event('surfaces');
}, 'void', [], 'mscdecl');

const readDimensions = new NativeCallback((width, height) => {
  width.writeU32(current.width >>> 0);
  height.writeU32(current.height >>> 0);
  event('dimensions=' + hex32(current.width) + ':' + hex32(current.height));
}, 'void', ['pointer', 'pointer'], 'mscdecl');

const initializePair = new NativeCallback((pair, value) => {
  pair.writeU32(current.pair_value >>> 0);
  pair.add(4).writeU32(current.pair_value >>> 0);
  event('pair=' + hex32(current.pair_value));
  return pair;
}, 'pointer', ['pointer', 'uint'], 'mscdecl');

const setSurfaceMode = new NativeCallback(value => {
  event('mode=' + hex32(value));
}, 'void', ['uint'], 'mscdecl');

keepAlive.push(initializeSurfaces, readDimensions, initializePair,
               setSurfaceMode);
muteAudio();
Interceptor.replace(address(0x47cf49),
                    makeCdeclReplacement(initializeSurfaces, 0));
Interceptor.replace(address(0x47d1a5),
                    makeCdeclReplacement(readDimensions, 2));
Interceptor.replace(address(0x47fa78),
                    makeThiscallReplacement(initializePair, 1));
Interceptor.replace(address(0x47d1ca),
                    makeCdeclReplacement(setSurfaceMode, 1));
Interceptor.flush();

const initializeFormatState = new NativeFunction(
    address(0x480638), 'void', [], 'mscdecl');
keepAlive.push(initializeFormatState);

function snapshot(vector) {
  current = vector;
  trace = '';
  initializeFormatState();
  const addresses = [
    0x4bcc38, 0x4bcc08, 0x4bcc0c, 0x4bcc20, 0x4bcc24, 0x4bcc28,
    0x4bcc2c, 0x4bcc1c, 0x4bcc18, 0x48ece0, 0x4bcc3c, 0x4bcc34,
    0x4bcc30,
  ];
  let state = '';
  for (const va of addresses) {
    state += hex32(va) + ':' + hex32(address(va).readU32()) + ';';
  }
  return vector.name + '|' + trace + 'state=' + state;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name) + ' events=' + trace});
}
