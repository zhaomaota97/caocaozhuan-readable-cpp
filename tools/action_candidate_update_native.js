const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let current = null;
let selectorIndex = 0;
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
  const index = selectorIndex++;
  const value = index < current.selectors.length
      ? current.selectors[index] : 0;
  trace += 'select=' + streamToken(object) + ':' + hex32(selector) + ':' +
      hex32(value) + ';';
  return value;
}, 'uint', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x4183f7),
    makeThiscallCallbackWrapper(readSelector, 1));

const resolveRecord = new NativeCallback((state, index) => {
  trace += 'record=' + hex32(index) + ';';
  return state.add(0x2044 + (index >>> 0) * 0x40);
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x418dd0),
    makeThiscallCallbackWrapper(resolveRecord, 1));

const kindFlag = new NativeCallback((kind) => {
  const value = kind >>> 0;
  trace += 'kind=' + hex32(value & 0xff) + ';';
  switch (value & 0xff) {
    case 0: return 0x20;
    case 1: return 0x08;
    case 2: return 0x40;
    case 3: return 0x10;
    default: return 0x40;
  }
}, 'uint', ['uint'], 'mscdecl');
Interceptor.replace(address(0x449b27), kindFlag);
keepAlive.push(kindFlag);

const updateCandidate = new NativeFunction(
    address(0x415e31), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(updateCandidate);
const state = address(0x492f90);
const command = Memory.alloc(8);

function snapshot(vector) {
  current = vector;
  selectorIndex = 0;
  trace = '';
  stream = command;
  for (let index = 0; index < 0x3d0c; index += 1) {
    state.add(index).writeU8(0x5a);
  }
  const record = state.add(0x2044 + vector.index * 0x40);
  record.writeU32(vector.identity);
  record.add(4).writeU8(0x11);
  record.add(5).writeU8(0x22);
  record.add(6).writeU8(0x33);
  record.add(7).writeU8(0x44);
  record.add(8).writeU32(vector.flags);
  const result = updateCandidate(command);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' +
      trace + ' record=' + hex32(record.readU32()) + ':' +
      hex32(record.add(4).readU32()) + ':' +
      hex32(record.add(8).readU32());
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
