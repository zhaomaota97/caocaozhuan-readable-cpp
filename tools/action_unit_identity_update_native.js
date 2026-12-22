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

const actionRecordBase = 0x004a1b68;
const unitRecordBase = 0x004b2c50;

const readSelector = new NativeCallback((object, selector) => {
  const index = readIndex++;
  const value = index === 0 ? current.action : current.value;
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

const findUnit = new NativeCallback((actionRecord) => {
  const actionIndex = Math.floor(
      (actionRecord.toUInt32() - actionRecordBase) / 0x48) >>> 0;
  trace += 'lookup=' + hex32(actionIndex) + ';';
  return current.unit;
}, 'uint8', ['pointer'], 'mscdecl');
Interceptor.replace(
    address(0x477adc),
    makeThiscallCallbackWrapper(findUnit, 0));

const storeUnitField = new NativeCallback((unitRecord, value) => {
  trace += 'store=' + hex32(unitRecord) + ':' + hex32(value) + ';';
}, 'void', ['pointer', 'uint'], 'mscdecl');
Interceptor.replace(
    address(0x418cb0),
    makeThiscallCallbackWrapper(storeUnitField, 1));

const updateIdentity = new NativeFunction(
    address(0x413c56), 'uint', ['pointer'], 'mscdecl');
keepAlive.push(updateIdentity);
const command = Memory.alloc(8);

function snapshot(vector) {
  current = vector;
  readIndex = 0;
  trace = '';
  stream = command;
  const result = updateIdentity(command);
  return 'name=' + vector.name + ' ret=' + hex32(result) + ' trace=' + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: error.stack || String(error) + '\ntrace=' + trace});
}
