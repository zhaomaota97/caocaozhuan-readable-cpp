const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x2000);
const record = moduleBase.add(0x4b3d08 - 0x400000);
keepAlive.push(object, record);
let current = null;
let queryIndex = 0;
let timingIndex = 0;
let trace = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex2(value) {
  return (value & 0xff).toString(16).toLowerCase().padStart(2, "0");
}

function makeThiscallCallbackWrapper(
    callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const headers = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = headers.add(20).add(0x68).readU32();
  if (importRva === 0) return;
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

const selectCursor = new NativeCallback(value => {
  trace += "cursor:" + (value & 0xff) + ";";
}, "void", ["uint"], "mscdecl");
const storeState = new NativeCallback((_object, value) => {
  trace += "state:" + (value & 0xff) + ";";
}, "void", ["pointer", "uint"], "mscdecl");
const startDelay = new NativeCallback(value => {
  trace += "delay:" + value + ";";
}, "void", ["int"], "mscdecl");
const interactionCode = new NativeCallback(() => {
  const value = queryIndex < current.queries.length
      ? current.queries[queryIndex++] : "1";
  trace += "query:" + value + ";";
  return value === "0" ? 0 : 1;
}, "uint", [], "mscdecl");
const timingReady = new NativeCallback(_timing => {
  const value = timingIndex < current.timing.length
      ? current.timing[timingIndex++] : "1";
  trace += "timing:" + value + ";";
  return value === "0" ? 0 : 1;
}, "uint", ["pointer"], "mscdecl");
const refreshCursor = new NativeCallback(_object => {
  trace += "refresh-cursor;";
}, "void", ["pointer"], "mscdecl");
const incrementRecord = new NativeCallback(recordPointer => {
  trace += "increment;";
  const value = recordPointer.add(5).readU8();
  recordPointer.add(5).writeU8((value + 1) & 7);
}, "void", ["pointer"], "mscdecl");
const refreshMap = new NativeCallback(_object => {
  trace += "refresh-map;";
}, "void", ["pointer"], "mscdecl");

const storeStateWrapper = makeThiscallCallbackWrapper(storeState, 1, 1);
const timingReadyWrapper = makeThiscallCallbackWrapper(timingReady, 0, 0);
const refreshCursorWrapper = makeThiscallCallbackWrapper(
    refreshCursor, 0, 0);
const incrementRecordWrapper = makeThiscallCallbackWrapper(
    incrementRecord, 0, 0);
const refreshMapWrapper = makeThiscallCallbackWrapper(refreshMap, 0, 0);
keepAlive.push(selectCursor, storeState, startDelay, interactionCode,
               timingReady, refreshCursor, incrementRecord, refreshMap,
               storeStateWrapper, timingReadyWrapper, refreshCursorWrapper,
               incrementRecordWrapper, refreshMapWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x42b81b), selectCursor);
Interceptor.replace(address(0x453e81), storeStateWrapper);
Interceptor.replace(address(0x42c4cb), startDelay);
Interceptor.replace(address(0x42c56b), interactionCode);
Interceptor.replace(address(0x42f7f0), timingReadyWrapper);
Interceptor.replace(address(0x453ea8), refreshCursorWrapper);
Interceptor.replace(address(0x406730), incrementRecordWrapper);
Interceptor.replace(address(0x453b13), refreshMapWrapper);

const scrollMapCursor = new NativeFunction(
    address(0x455cb2), "void", ["pointer"], "thiscall");
keepAlive.push(scrollMapCursor);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  queryIndex = 0;
  timingIndex = 0;
  trace = "";
  object.writeByteArray(new Array(0x2000).fill(0));
  record.writeByteArray(new Array(8).fill(0));
  record.add(5).writeU8(vector.recordByte & 0xff);
  try {
    scrollMapCursor(object);
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
  return "name=" + vector.name + " trace=" + trace + " record=" +
      hex2(record.add(5).readU8());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
