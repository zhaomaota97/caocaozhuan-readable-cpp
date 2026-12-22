const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let readIndex = 0;
let trace = '';
let stream = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (typeof value === 'number' ? value >>> 0 : value.toUInt32())
      .toString(16).padStart(8, '0');
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9, 0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = name.startsWith('mci') ? noMci :
          (name.includes('sound') ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}
function streamToken(pointer) {
  return pointer.equals(stream) ? 'stream' : 'other';
}

muteNativeAudioImports();

const readSelector = new NativeCallback((object, selector) => {
  const index = readIndex++;
  const value = index === 0 ? current.selector : current.value;
  trace += 'select=' + streamToken(object) + ':' + hex32(selector) + ':' +
      hex32(value) + ';';
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x4183f7),
    makeThiscallCallbackWrapper(readSelector, 1));

const modeIsThree = new NativeCallback(() => {
  trace += current.mode ? 'mode=three;' : 'mode=other;';
  return current.mode ? 1 : 0;
}, 'int', [], 'mscdecl');
Interceptor.replace(address(0x40b922), modeIsThree);
keepAlive.push(modeIsThree);

const dispatchConfiguration = new NativeCallback((state) => {
  trace += 'dispatch=' + hex32(state) + ';';
}, 'void', ['pointer'], 'mscdecl');
Interceptor.replace(
    address(0x449eca),
    makeThiscallCallbackWrapper(dispatchConfiguration, 0));

const updateConfiguration = new NativeFunction(
    address(0x417068), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(updateConfiguration);
const state = address(0x4b3d08);
const command = Memory.alloc(8);

function snapshot(vector) {
  current = vector;
  readIndex = 0;
  trace = '';
  stream = command;
  state.add(0).writeU8(0xa1);
  state.add(1).writeU8(0xa2);
  state.add(2).writeU8(vector.base);
  state.add(3).writeU8(vector.current);
  state.add(4).writeU8(0xa5);
  const result = updateConfiguration(command);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' +
      trace + ' state=' + hex32(state.add(0).readU8()) + ':' +
      hex32(state.add(1).readU8()) + ':' +
      hex32(state.add(2).readU8()) + ':' +
      hex32(state.add(3).readU8()) + ':' +
      hex32(state.add(4).readU8());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
