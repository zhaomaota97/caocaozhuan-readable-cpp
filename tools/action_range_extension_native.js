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

muteNativeAudioImports();

const object = Memory.alloc(0x40);
const coordinates = Memory.alloc(2);
const candidateList = address(0x4ac748);
const selection = address(0x4b2c20);

const variant = new NativeCallback(() => current.variant & 0xff,
    'uint', ['pointer'], 'mscdecl');
const expand = new NativeCallback((_object, packed, mode, flags, blocked) => {
  return current.expanded & 0xff;
}, 'uint', ['pointer', 'pointer', 'uint', 'uint', 'uint'], 'mscdecl');
const score = new NativeCallback((_object, candidate, packed) => {
  const index = current.candidates.indexOf(candidate & 0xff);
  if (((packed >>> 0) & 0xffff) !== current.packedCoordinate) return 0;
  return index < 0 ? 0 : current.scores[index] & 0xff;
}, 'uint', ['pointer', 'uint', 'uint'], 'mscdecl');

Interceptor.replace(address(0x43f8be),
                    makeThiscallReplacement(variant, 0));
Interceptor.replace(address(0x436586),
                    makeThiscallReplacement(expand, 4));
Interceptor.replace(address(0x438a20),
                    makeThiscallReplacement(score, 2));
const extensionScore = new NativeFunction(
    address(0x438965), 'uint', ['pointer', 'pointer', 'pointer'], 'fastcall');
keepAlive.push(extensionScore);
Interceptor.flush();

function snapshot(vector) {
  current = Object.assign({}, vector);
  object.writeByteArray(Array(0x40).fill(0xa5));
  coordinates.writeU16(current.packedCoordinate & 0xffff);
  candidateList.writeByteArray(current.candidates.concat([0xff]));
  selection.writeByteArray(Array(0x2d).fill(0xa5));
  const result = extensionScore(object, ptr(0), coordinates);
  return current.name + (result & 0xff).toString(16).padStart(2, '0') +
      hexBytes(selection, 0x2d);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + ' vector=' +
        (current && current.name)});
}
