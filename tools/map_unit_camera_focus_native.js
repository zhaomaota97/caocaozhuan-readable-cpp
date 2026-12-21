const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x62);
const coordinates = Memory.alloc(2);
const frameLock = moduleBase.add(0x497a70 - 0x400000);
keepAlive.push(object, coordinates);
let current = null;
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

const initializeEntry = new NativeCallback(pointer => {
  trace += "init;";
  return pointer;
}, "pointer", ["pointer"], "mscdecl");
const stateEntry = new NativeCallback(() => {
  trace += "state:" + hex2(current.state) + ";";
  return current.state & 0xff;
}, "uchar", [], "mscdecl");
const releaseEntry = new NativeCallback(() => {
  trace += "wait;";
  const count = frameLock.readU8();
  if (count !== 0) frameLock.writeU8(count - 1);
}, "void", [], "mscdecl");
const coordinateEntry = new NativeCallback(() => {
  trace += "coordinates;";
  return coordinates;
}, "pointer", [], "mscdecl");
const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  trace += "copy:" + hex2(source.readU8()) + ":" +
      hex2(source.add(1).readU8()) + ";";
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const prepareEntry = new NativeCallback(() => {
  trace += "prepare;";
}, "void", [], "mscdecl");
const centerEntry = new NativeCallback((_object, x, y) => {
  trace += "center:" + hex2(x) + ":" + hex2(y) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const resolveEntry = new NativeCallback((_object, position) => {
  trace += "resolve:" + hex2(position.readU8()) + ":" +
      hex2(position.add(1).readU8()) + ";";
}, "void", ["pointer", "pointer"], "mscdecl");
const resetEntry = new NativeCallback(() => {
  trace += "reset;";
}, "void", [], "mscdecl");

const initializeWrapper = makeThiscallCallbackWrapper(initializeEntry, 0, 0);
const stateWrapper = makeThiscallCallbackWrapper(stateEntry, 0, 0);
const coordinateWrapper = makeThiscallCallbackWrapper(coordinateEntry, 0, 0);
const copyWrapper = makeThiscallCallbackWrapper(copyEntry, 1, 1);
const prepareWrapper = makeThiscallCallbackWrapper(prepareEntry, 0, 0);
const centerWrapper = makeThiscallCallbackWrapper(centerEntry, 2, 2);
const resolveWrapper = makeThiscallCallbackWrapper(resolveEntry, 1, 1);
const resetWrapper = makeThiscallCallbackWrapper(resetEntry, 0, 0);
keepAlive.push(initializeEntry, stateEntry, releaseEntry, coordinateEntry,
               copyEntry, prepareEntry, centerEntry, resolveEntry, resetEntry,
               initializeWrapper, stateWrapper, coordinateWrapper, copyWrapper,
               prepareWrapper, centerWrapper, resolveWrapper, resetWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x45f710), initializeWrapper);
Interceptor.replace(address(0x418c90), stateWrapper);
Interceptor.replace(address(0x41e5f6), releaseEntry);
Interceptor.replace(address(0x403360), coordinateWrapper);
Interceptor.replace(address(0x4065a0), copyWrapper);
Interceptor.replace(address(0x45461c), prepareWrapper);
Interceptor.replace(address(0x45503f), centerWrapper);
Interceptor.replace(address(0x4544d3), resolveWrapper);
Interceptor.replace(address(0x44049e), resetWrapper);

const focusUnit = new NativeFunction(
    address(0x455298), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(focusUnit);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  trace = "";
  object.writeByteArray(new Array(0x62).fill(0));
  object.add(0x04).writeU32(vector.originX >>> 0);
  object.add(0x08).writeU32(vector.originY >>> 0);
  object.add(0x14).writeU32(vector.extentX >>> 0);
  object.add(0x18).writeU32(vector.extentY >>> 0);
  object.add(0x61).writeU8(vector.cursorMode & 0xff);
  coordinates.writeU8(vector.coordinateX & 0xff);
  coordinates.add(1).writeU8(vector.coordinateY & 0xff);
  frameLock.writeU8(vector.lockCount & 0xff);
  try {
    focusUnit(object, 0);
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
  return "name=" + vector.name + " trace=" + trace + " lock=" +
      hex2(frameLock.readU8());
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
