const vectors = __VECTORS__;
const module = Process.getModuleByName('Ekd5.exe');
const moduleBase = module.base;
const keepAlive = [];
let stores = 0;
let resets = 0;
let lookups = 0;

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

muteNativeAudioImports();

const storeIndexed = new NativeCallback((object, index, value) => {
  stores += 1;
  object.add(0x38 + (index >>> 0) * 4).writeU32(value >>> 0);
}, 'void', ['pointer', 'uint', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x4184d1),
    makeThiscallCallbackWrapper(storeIndexed, 2));

const resetStatus = new NativeCallback(() => {
  resets += 1;
}, 'void', [], 'mscdecl');
Interceptor.replace(address(0x426c32), resetStatus);

const resolveRecord = new NativeCallback((state, index) => {
  lookups += 1;
  return state.add(0x2044 + (index >>> 0) * 0x40);
}, 'pointer', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x418dd0),
    makeThiscallCallbackWrapper(resolveRecord, 1));

const initializeState = new NativeFunction(
    address(0x412230), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(initializeState);
const candidateTable = address(0x48b350);
const fixedState = address(0x492f90);
const object = Memory.alloc(0x438);

function objectHex() {
  const values = [];
  for (let index = 0; index < 0x100; index += 1) {
    values.push(hex32(object.add(0x38 + index * 4).readU32()));
  }
  return values.join(',');
}
function recordHex() {
  const values = [];
  for (let index = 0; index < 0x73; index += 1) {
    const record = fixedState.add(0x2044 + index * 0x40);
    values.push(hex32(record.readU32()) + ':' + hex32(record.add(8).readU32()));
  }
  return values.join(',');
}

function snapshot(vector) {
  stores = 0;
  resets = 0;
  lookups = 0;
  for (let index = 0; index < 0x438; index += 1) {
    object.add(index).writeU8((vector.seed + index * 13) & 0xff);
  }
  for (let index = 0; index < 0x3d0c; index += 1) {
    fixedState.add(index).writeU8(
        (vector.seed + 0x80 + index * 7) & 0xff);
  }
  for (let index = 0; index < 0x100; index += 1) {
    candidateTable.add(index * 4).writeU32(0xffff);
  }
  for (let index = 0; index < vector.candidates.length; index += 1) {
    candidateTable.add(index * 4).writeU32(vector.candidates[index]);
  }
  const result = initializeState(object);
  return 'name=' + vector.name + ' ret=' + hex32(result) +
      ' trace=stores=' + hex32(stores) + ' resets=' + hex32(resets) +
      ' lookups=' + hex32(lookups) + ' object=' + objectHex() +
      ' records=' + recordHex();
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error)});
}
