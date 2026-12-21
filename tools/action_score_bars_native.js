const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let unitEntryCalls = 0;
let receiver = null;
let actionRecord = null;
let actionEntry = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex4(value) {
  return (u32(value) & 0xffff).toString(16).padStart(4, "0");
}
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

const recordByteCallback = new NativeCallback(pointer => {
  if (pointer.equals(actionRecord)) {
    event("record-byte:receiver:" + hex8(current.receiverByte));
    return current.receiverByte & 0xff;
  }
  event("record-byte:entry:" + hex8(current.entryByte));
  return current.entryByte & 0xff;
}, "int", ["pointer"], "mscdecl");

const unitEntryCallback = new NativeCallback(pointer => {
  if (unitEntryCalls === 0) {
    event("unit-record:" + hex8(receiver.add(1).readU8()));
  }
  unitEntryCalls += 1;
  event("unit-entry:" + hex8(current.entryIndex));
  if (unitEntryCalls === 1 ||
      current.function.toLowerCase() === "3a85") {
    event("entry:" + hex8(current.entryIndex));
  }
  return current.entryIndex;
}, "uint", ["pointer"], "mscdecl");

const unitFieldCallback = new NativeCallback(() => {
  return current.unitField;
}, "uint", [], "mscdecl");

const tripleCallback = new NativeCallback((pointer, index) => {
  event("triple:record=" +
        hex8(pointer.equals(actionRecord) ? 1 : 0) +
        ":index=" + hex8(index) + ":value=" + hex8(current.triple));
  return current.triple & 0xff;
}, "int", ["pointer", "uint"], "mscdecl");

const conditionCallback = new NativeCallback(index => {
  event("condition:" + hex8(index) + ":" + hex8(current.conditionClass));
  return current.conditionClass;
}, "uint", ["uint"], "mscdecl");

const scoreCallback = new NativeCallback(pointer => {
  event("score:record=" + hex8(pointer.equals(actionRecord) ? 1 : 0) +
        ":" + hex8(current.score));
  return current.score & 0xff;
}, "int", ["pointer"], "mscdecl");

const saturatingCallback = new NativeCallback((first, second) => {
  const result = first > second ? (first - second) >>> 0 : 0;
  event("saturating:" + hex8(first) + ":" + hex8(second) + ":" +
        hex8(result));
  return result;
}, "uint", ["uint", "uint"], "mscdecl");

const specialWordCallback = new NativeCallback(() => {
  event("special-word:" + hex4(current.globalWord));
  return current.globalWord & 0xffff;
}, "uint", [], "mscdecl");

const receiverPredicateCallback = new NativeCallback(pointer => {
  event("receiver-gate:" + hex8(current.receiverGate) +
        ":record=" + hex8(1));
  return current.receiverGate;
}, "uint", ["pointer"], "mscdecl");

Interceptor.replace(
    address(0x4065d0), makeThiscallCallbackWrapper(recordByteCallback, 0, 0));
Interceptor.replace(
    address(0x45f670), makeThiscallCallbackWrapper(unitEntryCallback, 0, 0));
Interceptor.replace(
    address(0x472c90), makeThiscallCallbackWrapper(unitFieldCallback, 0, 0));
Interceptor.replace(
    address(0x4065f0), makeThiscallCallbackWrapper(tripleCallback, 1, 1));
Interceptor.replace(address(0x40681a), conditionCallback);
Interceptor.replace(
    address(0x4072bd), makeThiscallCallbackWrapper(scoreCallback, 0, 0));
Interceptor.replace(address(0x47fa9e), saturatingCallback);
Interceptor.replace(
    address(0x406630), makeThiscallCallbackWrapper(specialWordCallback, 0, 0));
Interceptor.replace(
    address(0x43ff54),
    makeThiscallCallbackWrapper(receiverPredicateCallback, 0, 0));
Interceptor.flush();

const calls = {
  "379b": new NativeFunction(
      address(0x40379b), "uint", ["pointer", "uint"], "thiscall"),
  "397d": new NativeFunction(
      address(0x40397d), "uint", ["pointer", "uint"], "thiscall"),
  "3a85": new NativeFunction(
      address(0x403a85), "uint", ["pointer", "uint"], "thiscall"),
};
for (const value of Object.values(calls)) keepAlive.push(value);

function snapshot(vector) {
  current = vector;
  events = "";
  unitEntryCalls = 0;
  receiver = Memory.alloc(0x608);
  actionRecord = Memory.alloc(0x48);
  actionEntry = Memory.alloc(0x48);
  const unit = Memory.alloc(0x24);
  receiver.writeByteArray(Array(0x608).fill(0));
  actionRecord.writeByteArray(Array(0x48).fill(0));
  actionEntry.writeByteArray(Array(0x48).fill(0));
  unit.writeByteArray(Array(0x24).fill(0));
  receiver.add(1).writeU8(vector.unitIndex & 0xff);
  actionRecord.add(0x2c).writeU8(vector.receiverByte & 0xff);
  receiver.add(8).writePointer(actionRecord);
  receiver.add(0x600).writeU32(vector.gate600 >>> 0);
  const indexed = vector.unitIndex & 0xff;
  receiver.add(indexed * 4 + 0x84).writeU32(vector.selected84 >>> 0);
  receiver.add(indexed * 4 + 0x254).writeU32(vector.selected254 >>> 0);
  unit.add(0x10).writeU32(vector.unitField >>> 0);
  const result = calls[vector.function.toLowerCase()](
      receiver, vector.unitIndex);
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  throw new Error(String(error) + " events=" + events);
}
