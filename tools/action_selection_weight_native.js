const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let identityCalls = 0;
let actionRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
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
    const target = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function selectedRecord(identity) {
  const va = (0x004a1b68 + Math.imul(identity >>> 0, 0x48)) >>> 0;
  return address(va);
}

const recordByte = new NativeCallback(record => {
  const isActing = record.equals(actionRecord);
  const value = isActing ? current.actingByte : current.selectedByte;
  event("record:" + hex32(isActing ? 1 : record) + ":" +
        hex32(value & 0xff));
  return value & 0xff;
}, "uint8", ["pointer"], "thiscall");

const identity = new NativeCallback(record => {
  const value = identityCalls++ === 0 ? current.unitIndex
                                      : current.secondUnitIndex;
  event("identity:" + hex32(record) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "thiscall");

const classByte = new NativeCallback(record => {
  event("class:" + hex32(record) + ":" + hex32(current.classByte & 0xff));
  return current.classByte & 0xff;
}, "uint8", ["pointer"], "thiscall");

const predicate = new NativeCallback(record => {
  event("predicate:" + hex32(record) + ":" + hex32(current.predicateResult));
  return current.predicateResult >>> 0;
}, "uint", ["pointer"], "thiscall");

const score = new NativeCallback(record => {
  event("score:" + hex32(record) + ":" + hex32(current.score & 0xff));
  return current.score & 0xff;
}, "uint8", ["pointer"], "thiscall");

keepAlive.push(recordByte, identity, classByte, predicate, score);
Interceptor.replace(address(0x4065d0), recordByte);
Interceptor.replace(address(0x45f670), identity);
Interceptor.replace(address(0x425ab0), classByte);
Interceptor.replace(address(0x43ff54), predicate);
Interceptor.replace(address(0x4072bd), score);
Interceptor.flush();

const selectionWeight = new NativeFunction(
    address(0x4213a3), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(selectionWeight);

function snapshot(vector) {
  current = vector;
  events = "";
  identityCalls = 0;
  const object = Memory.alloc(0x600);
  actionRecord = Memory.alloc(0x48);
  object.writeByteArray(Array(0x600).fill(0));
  actionRecord.writeByteArray(Array(0x48).fill(0));
  object.writeU8(vector.actionType & 0xff);
  object.add(0x0c).writeU8(vector.unitSelector & 0xff);
  object.add(4).writePointer(actionRecord);
  object.add(0x84 + (vector.slotIndex & 0xff) * 4)
      .writeU32(vector.slotValue >>> 0);
  const result = selectionWeight(object, vector.slotIndex >>> 0);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
