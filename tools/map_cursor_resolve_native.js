const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x62);
const position = Memory.alloc(2);
keepAlive.push(object, position);
let current = null;
let events = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value & 0xff).toString(16).toUpperCase().padStart(2, "0");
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

const subtractEntry = new NativeCallback((first, second) => {
  const lhs = first & 0xff;
  const rhs = second & 0xff;
  events += "sat:" + lhs + ":" + rhs + ",";
  return lhs > rhs ? lhs - rhs : 0;
}, "uchar", ["uint", "uint"], "mscdecl");

const refreshEntry = new NativeCallback((_object, x, y, width, height) => {
  events += "refresh:" + (x & 0xff) + ":" + (y & 0xff) + ":" +
      (width & 0xff) + ":" + (height & 0xff) + ",";
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");

const refreshWrapper = makeThiscallCallbackWrapper(refreshEntry, 4, 4);
keepAlive.push(subtractEntry, refreshEntry, refreshWrapper);
muteNativeAudioImports();
Interceptor.replace(address(0x47fad0), subtractEntry);
Interceptor.replace(address(0x453b48), refreshWrapper);

const resolveCursor = new NativeFunction(
    address(0x4544d3), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(resolveCursor);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  object.writeByteArray(new Array(0x62).fill(0xee));
  object.add(0x04).writeU32(vector.originX >>> 0);
  object.add(0x08).writeU32(vector.originY >>> 0);
  object.add(0x14).writeU32(vector.width >>> 0);
  object.add(0x18).writeU32(vector.height >>> 0);
  object.add(0x61).writeU8(vector.refreshMode & 0xff);
  position.writeU8(vector.positionX & 0xff);
  position.add(1).writeU8(vector.positionY & 0xff);
  events = "";
  try {
    resolveCursor(object, position);
  } catch (error) {
    throw new Error(vector.name + ": " + error + " events=" + events);
  }
  return vector.name + "\t" + hex8(object.add(0x54).readU8()) + ":" +
      hex8(object.add(0x55).readU8()) + "\t" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
