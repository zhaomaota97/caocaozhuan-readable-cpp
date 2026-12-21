const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiver = null;
let valueRecord = null;
let actionRecord = null;
let unitLogged = false;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  if (importRva === 0) throw new Error("Ekd5.exe has no import directory");
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const value631Callback = new NativeCallback(pointer => {
  const receiverValue = pointer.equals(valueRecord);
  if (!receiverValue && !unitLogged) {
    event("unit-record:" + hex8(current.unitIndex));
    unitLogged = true;
  }
  event("value631:record=" + hex8(receiverValue ? 1 : 0) + ":" +
        hex8(receiverValue ? current.value : current.unitValue));
  return receiverValue ? current.value : current.unitValue;
}, "uint", ["pointer"], "mscdecl");

const value67fCallback = new NativeCallback(pointer => {
  const receiverValue = pointer.equals(valueRecord);
  if (!receiverValue && !unitLogged) {
    event("unit-record:" + hex8(current.unitIndex));
    unitLogged = true;
  }
  event("value67f:record=" + hex8(receiverValue ? 1 : 0) + ":" +
        hex8(receiverValue ? current.value : current.unitValue));
  return receiverValue ? current.value : current.unitValue;
}, "uint", ["pointer"], "mscdecl");

const markerCallback = new NativeCallback((pointer, marker) => {
  event("marker:record=" + hex8(pointer.equals(actionRecord) ? 1 : 0) +
        ":index=" + hex8(marker) + ":" + hex8(current.marker));
  return current.marker >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");

Interceptor.replace(
    address(0x43f631),
    makeThiscallCallbackWrapper(value631Callback, 0, 0));
Interceptor.replace(
    address(0x43f67f),
    makeThiscallCallbackWrapper(value67fCallback, 0, 0));
Interceptor.replace(
    address(0x407a09),
    makeThiscallCallbackWrapper(markerCallback, 1, 1));
Interceptor.flush();

const calls = {
  "5ce6": new NativeFunction(
      address(0x405ce6), "uint", ["pointer"], "thiscall"),
  "5d69": new NativeFunction(
      address(0x405d69), "uint", ["pointer"], "thiscall"),
};
for (const value of Object.values(calls)) keepAlive.push(value);

function snapshot(vector) {
  current = vector;
  events = "";
  unitLogged = false;
  receiver = Memory.alloc(0x20);
  valueRecord = Memory.alloc(0x24);
  actionRecord = Memory.alloc(0x48);
  receiver.writeByteArray(Array(0x20).fill(0));
  valueRecord.writeByteArray(Array(0x24).fill(0));
  actionRecord.writeByteArray(Array(0x48).fill(0));
  receiver.add(1).writeU8(vector.unitIndex & 0xff);
  receiver.add(8).writePointer(actionRecord);
  receiver.add(0x0c).writePointer(valueRecord);
  const result = calls[vector.function.toLowerCase()](receiver);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  throw new Error(String(error) + " events=" + events);
}
