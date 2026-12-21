const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x1b88);
const staticPosition = moduleBase.add(0x4b4248 - 0x400000);
const initializationFlags = moduleBase.add(0x4b5de4 - 0x400000);
const gameWindow = moduleBase.add(0x4b6a68 - 0x400000);
keepAlive.push(object);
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
  trace += pointer.equals(staticPosition) ? "init:static;" : "init:scratch;";
  return pointer;
}, "pointer", ["pointer"], "mscdecl");
const exitEntry = new NativeCallback(callback => {
  trace += callback === 0x45418a ? "exit:45418a;" : "exit:other;";
  return 0;
}, "int", ["uint"], "mscdecl");
const clientRectangleEntry = new NativeCallback((_window, rectangle) => {
  rectangle.add(0).writeS32(0);
  rectangle.add(4).writeS32(0);
  rectangle.add(8).writeS32(current.clientRight | 0);
  rectangle.add(12).writeS32(current.clientBottom | 0);
  trace += "rect:" + (current.clientRight | 0) + ":" +
      (current.clientBottom | 0) + ";";
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const activeWindowEntry = new NativeCallback(() => {
  const matches = (current.activeWindow & 0xff) !== 0;
  trace += matches ? "active:match;" : "active:other;";
  return ptr(matches ? 0x12345678 : 0x11111111);
}, "pointer", [], "stdcall");
const equalEntry = new NativeCallback((left, right) => {
  const a0 = left.readU8(), a1 = left.add(1).readU8();
  const b0 = right.readU8(), b1 = right.add(1).readU8();
  const result = a0 === b0 && a1 === b1 ? 1 : 0;
  trace += "equal:" + hex2(a0) + ":" + hex2(a1) + ":" +
      hex2(b0) + ":" + hex2(b1) + ":" + hex2(result) + ";";
  return result;
}, "uint", ["pointer", "pointer"], "mscdecl");
const prepareEntry = new NativeCallback(() => {
  trace += "prepare;";
}, "void", [], "mscdecl");
const copyEntry = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  trace += "copy:" + hex2(source.readU8()) + ":" +
      hex2(source.add(1).readU8()) + ";";
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const retainEntry = new NativeCallback(() => { trace += "retain;"; },
    "void", [], "mscdecl");
const resolveEntry = new NativeCallback((_object, position) => {
  trace += "resolve:" + hex2(position.readU8()) + ":" +
      hex2(position.add(1).readU8()) + ";";
}, "void", ["pointer", "pointer"], "mscdecl");
const releaseEntry = new NativeCallback(() => { trace += "release;"; },
    "void", [], "mscdecl");

const initializeWrapper = makeThiscallCallbackWrapper(initializeEntry, 0, 0);
const copyWrapper = makeThiscallCallbackWrapper(copyEntry, 1, 1);
const prepareWrapper = makeThiscallCallbackWrapper(prepareEntry, 0, 0);
const resolveWrapper = makeThiscallCallbackWrapper(resolveEntry, 1, 1);
keepAlive.push(initializeEntry, exitEntry, clientRectangleEntry,
    activeWindowEntry, equalEntry, prepareEntry, copyEntry, retainEntry,
    resolveEntry, releaseEntry, initializeWrapper, copyWrapper,
    prepareWrapper, resolveWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x45f710), initializeWrapper);
Interceptor.replace(address(0x481100), exitEntry);
Interceptor.replace(address(0x43b420), equalEntry);
Interceptor.replace(address(0x45461c), prepareWrapper);
Interceptor.replace(address(0x4065a0), copyWrapper);
Interceptor.replace(address(0x41e5db), retainEntry);
Interceptor.replace(address(0x4544d3), resolveWrapper);
Interceptor.replace(address(0x41e5f6), releaseEntry);
address(0x4862ec).writePointer(clientRectangleEntry);
address(0x486260).writePointer(activeWindowEntry);
gameWindow.writeU32(0x12345678);

const updateCursor = new NativeFunction(
    address(0x454003), "pointer", ["pointer"], "thiscall");
keepAlive.push(updateCursor);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  trace = "";
  object.writeByteArray(new Array(0x1b88).fill(0));
  object.add(0x04).writeU32(vector.originX >>> 0);
  object.add(0x08).writeU32(vector.originY >>> 0);
  object.add(0x14).writeU32(vector.extentX >>> 0);
  object.add(0x18).writeU32(vector.extentY >>> 0);
  object.add(0x3c).writeU32(vector.mapLeft >>> 0);
  object.add(0x40).writeU32(vector.mapTop >>> 0);
  object.add(0x54).writeU8(vector.cursorX54 & 0xff);
  object.add(0x1b70).writeU32(vector.mouseX >>> 0);
  object.add(0x1b74).writeU32(vector.mouseY >>> 0);
  initializationFlags.writeU8(vector.initializationFlags & 0xff);
  staticPosition.writeU8(vector.coordinateX & 0xff);
  staticPosition.add(1).writeU8(vector.coordinateY & 0xff);
  gameWindow.writeU32(0x12345678);
  try {
    const returned = updateCursor(object);
    return "name=" + vector.name + " trace=" + trace +
        " state=" + hex2(returned.readU8()) + ":" +
        hex2(returned.add(1).readU8());
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
