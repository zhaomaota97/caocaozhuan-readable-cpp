const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let record = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function hexRecord() {
  return Array.from(new Uint8Array(record.readByteArray(0x40)),
      value => value.toString(16).padStart(2, "0")).join("");
}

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
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArgumentCount + 1) * 4, 0xC9);
  if (cleanupArgumentCount === 0) code.push(0xC3);
  else code.push(0xC2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const conditionBand = new NativeCallback(condition => {
  event("band=" + hex8(condition));
  return current.band & 0xff;
}, "uint", ["pointer"], "mscdecl");
const predicate = new NativeCallback((actionRecord, conditionIndex) => {
  event("predicate=" + (actionRecord.equals(record) ? "1:" : "0:") +
        hex8(conditionIndex & 0xff));
  return current.predicate;
}, "uint", ["pointer", "uint"], "mscdecl");
const active = new NativeCallback(condition => {
  event("active=" + hex8(condition));
  return current.active ? 1 : 0;
}, "uint", ["pointer"], "mscdecl");
const store = new NativeCallback((actionRecord, lane, index, value, flags) => {
  event("store=" + hex8(lane) + ":" + hex8(index) + ":" + hex8(value) +
        ":" + hex8(flags));
  actionRecord.add(0x2e + (lane & 0xff) * 3).writeU8(index & 0xff);
  actionRecord.add(0x2f + (lane & 0xff) * 3).writeU8(value & 0xff);
  actionRecord.add(0x30 + (lane & 0xff) * 3).writeU8(flags & 0xff);
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const selectedRecord = new NativeCallback(actionRecord => {
  event("selected=" + (actionRecord.equals(record) ? "1" : "0"));
  return current.selected & 0xffff;
}, "uint16", ["pointer"], "mscdecl");
const configurationClear = new NativeCallback(selected => {
  event("configuration=" + hex8(selected));
  return current.configuration ? 1 : 0;
}, "int", ["uint"], "mscdecl");
const recordByte18 = new NativeCallback(condition => {
  event("record18=" + hex8(condition));
  return current.recordByte18 & 0xff;
}, "uint8", ["pointer"], "mscdecl");
const applyFixedValue = new NativeCallback((index, value) => {
  event("apply=" + hex8(index) + ":" + hex8(value));
}, "void", ["uint", "uint"], "mscdecl");
keepAlive.push(conditionBand, predicate, active, store, selectedRecord,
               configurationClear, recordByte18, applyFixedValue);

Interceptor.replace(
    address(0x40c6ea), makeThiscallCallbackWrapper(conditionBand, 0, 0));
Interceptor.replace(
    address(0x407907), makeThiscallCallbackWrapper(predicate, 1, 1));
Interceptor.replace(
    address(0x40c76e), makeThiscallCallbackWrapper(active, 0, 0));
Interceptor.replace(
    address(0x407d78), makeThiscallCallbackWrapper(store, 4, 4));
Interceptor.replace(
    address(0x409500), makeThiscallCallbackWrapper(selectedRecord, 0, 0));
Interceptor.replace(address(0x41a190), configurationClear);
Interceptor.replace(
    address(0x409600), makeThiscallCallbackWrapper(recordByte18, 0, 0));
Interceptor.replace(address(0x41a1b0), applyFixedValue);
Interceptor.flush();

const select = new NativeFunction(
    address(0x407dec), "void", ["pointer", "uint", "int", "uint8"],
    "thiscall");
keepAlive.push(select);

function snapshot(vector) {
  current = vector;
  events = "";
  record = Memory.alloc(0x40);
  record.writeByteArray(Array(0x40).fill(0xa5));
  record.add(0x2c).writeU8(vector.progress & 0xff);
  select(record, vector.selector, vector.index | 0, vector.requested & 0xff);
  return "name=" + vector.name + " result=void events=" + events +
      " object=" + hexRecord();
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error)});
}
