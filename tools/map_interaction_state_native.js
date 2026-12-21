const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x1b88);
const cursorAddress = Memory.alloc(2);
keepAlive.push(cursorAddress);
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
const updateCursorEntry = new NativeCallback(() => {
  trace += "update;";
  cursorAddress.writeU8(0x11);
  cursorAddress.add(1).writeU8(0x22);
  return cursorAddress;
}, "pointer", ["pointer"], "mscdecl");
const copyEntry = new NativeCallback((destination, source) => {
  trace += "copy:" + hex2(source.readU8()) + ":" +
      hex2(source.add(1).readU8()) + ";";
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const clientRectangleEntry = new NativeCallback((window, rectangle) => {
  trace += "client:" + window.toUInt32() + ";";
  rectangle.writeS32(current.client[0]);
  rectangle.add(4).writeS32(current.client[1]);
  rectangle.add(8).writeS32(current.client[2]);
  rectangle.add(12).writeS32(current.client[3]);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const hitTestEntry = new NativeCallback(() => {
  trace += "hit;";
  return current.hitTest & 0xff;
}, "int", [], "mscdecl");
const cursorStyleEntry = new NativeCallback(style => {
  trace += "style:" + hex2(style) + ";";
}, "void", ["int"], "mscdecl");
const activeWindowEntry = new NativeCallback(() => {
  trace += "active;";
  return ptr(current.active ? 0x11223344 : 0x55667788);
}, "pointer", [], "stdcall");
const interactionEntry = new NativeCallback(() => {
  trace += "query;";
  return current.interaction >>> 0;
}, "uint", [], "mscdecl");
const deadlineEntry = new NativeCallback((_timing, amount) => {
  trace += "deadline:" + (amount >>> 0) + ";";
}, "void", ["pointer", "uint"], "mscdecl");
const refreshEntry = new NativeCallback(() => {
  trace += "refresh;";
}, "void", ["pointer"], "mscdecl");
const moveEntry = new NativeCallback((_object, x, y, mode) => {
  trace += "move:" + x + ":" + y + ":" + hex2(mode) + ";";
}, "void", ["pointer", "int", "int", "uint"], "mscdecl");
const waitEntry = new NativeCallback(() => {
  trace += "wait;";
}, "void", [], "mscdecl");

const initializeWrapper = makeThiscallCallbackWrapper(initializeEntry, 0, 0);
const updateCursorWrapper = makeThiscallCallbackWrapper(updateCursorEntry, 0, 0);
const copyWrapper = makeThiscallCallbackWrapper(copyEntry, 1, 1);
const deadlineWrapper = makeThiscallCallbackWrapper(deadlineEntry, 1, 1);
const refreshWrapper = makeThiscallCallbackWrapper(refreshEntry, 0, 0);
const moveWrapper = makeThiscallCallbackWrapper(moveEntry, 3, 3);
keepAlive.push(initializeEntry, updateCursorEntry, copyEntry,
    clientRectangleEntry, hitTestEntry, cursorStyleEntry, activeWindowEntry,
    interactionEntry, deadlineEntry, refreshEntry, moveEntry, waitEntry,
    initializeWrapper, updateCursorWrapper, copyWrapper, deadlineWrapper,
    refreshWrapper, moveWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x45f710), initializeWrapper);
Interceptor.replace(address(0x454003), updateCursorWrapper);
Interceptor.replace(address(0x4065a0), copyWrapper);
Interceptor.replace(address(0x403340), deadlineWrapper);
Interceptor.replace(address(0x453e32), refreshWrapper);
Interceptor.replace(address(0x454b7e), moveWrapper);
Interceptor.replace(address(0x47c156), hitTestEntry);
Interceptor.replace(address(0x42b81b), cursorStyleEntry);
Interceptor.replace(address(0x42c56b), interactionEntry);
Interceptor.replace(address(0x42c4e0), waitEntry);
address(0x4862ec).writePointer(clientRectangleEntry);
address(0x486260).writePointer(activeWindowEntry);
const updateInteraction = new NativeFunction(
    address(0x454709), "int", ["pointer"], "thiscall");
keepAlive.push(updateInteraction);
Interceptor.flush();

function resetVectorState(vector) {
  current = vector;
  trace = "";
  object.writeByteArray(new Array(0x1b88).fill(0));
  object.add(0x14).writeS32(vector.object[2]);
  object.add(0x18).writeS32(vector.object[3]);
  object.add(0x3c).writeS32(vector.object[0]);
  object.add(0x40).writeS32(vector.object[1]);
  object.add(0x04).writeS32(vector.object[4]);
  object.add(0x08).writeS32(vector.object[5]);
  object.add(0x1b70).writeS32(vector.mouseX);
  object.add(0x1b74).writeS32(vector.mouseY);
  address(0x4b422c).writeU8(vector.mapWidth & 0xff);
  address(0x4b422d).writeU8(vector.mapHeight & 0xff);
  address(0x4b4234).writeU8(0);
  address(0x4b6a68).writeU32(0x11223344);
}

function snapshot(vector) {
  resetVectorState(vector);
  try {
    const result = updateInteraction(object);
    return "name=" + vector.name + " trace=" + trace +
        " result=" + result + " edge=" + hex2(address(0x4b4234).readU8());
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
}

try {
  const rows = [];
  for (const vector of vectors) {
    send({progress: vector.name});
    rows.push(snapshot(vector));
  }
  send({done: true, rows});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
