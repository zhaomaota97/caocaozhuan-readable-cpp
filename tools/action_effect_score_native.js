const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }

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

muteNativeAudioImports();

let activeActionRecord = null;
const classCallback = new NativeCallback((_this) => {
  return current.class_byte;
}, "uint", ["pointer"], "thiscall");
const kindCallback = new NativeCallback((actionType) => {
  return current.kind;
}, "uint", ["uint"], "mscdecl");
const identityCallback = new NativeCallback((_this) => {
  return current.unit_identity;
}, "uint", ["pointer"], "thiscall");
const attackCallback = new NativeCallback((_this) => {
  return current.unit_attack;
}, "uint", ["pointer"], "thiscall");
const scoreCallback = new NativeCallback((_this, _owner) => {
  return current.score;
}, "uint", ["pointer", "pointer"], "fastcall");
const stateCallback = new NativeCallback((_this) => {
  return current.special_word;
}, "uint", ["pointer"], "thiscall");
const subtractCallback = new NativeCallback((first, second) => {
  return first > second ? (first - second) >>> 0 : 0;
}, "uint", ["uint", "uint"], "mscdecl");
const recordCallback = new NativeCallback((_this) => {
  if (_this.equals(activeActionRecord)) {
    return current.action_byte;
  }
  return current.selected_byte;
}, "uint", ["pointer"], "thiscall");
for (const [entry, callback] of [
  [0x425ab0, classCallback], [0x449bac, kindCallback],
  [0x45f670, identityCallback], [0x472c90, attackCallback],
  [0x4072bd, scoreCallback], [0x406630, stateCallback],
  [0x47fa9e, subtractCallback], [0x4065d0, recordCallback],
]) {
  Interceptor.replace(address(entry), callback);
  keepAlive.push(callback);
}
const effectScore = new NativeFunction(
    address(0x420efb), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(effectScore);

function snapshot(vector) {
  current = vector;
  const object = Memory.alloc(0x4b0);
  const actionRecord = Memory.alloc(0x48);
  object.writeByteArray(Array(0x4b0).fill(0));
  actionRecord.writeByteArray(Array(0x48).fill(0));
  object.writeU8(vector.action_type & 0xff);
  object.add(0x0c).writeU8(vector.selected_index & 0xff);
  object.add(4).writePointer(actionRecord);
  object.add(0x4a8).writeU32(vector.gate >>> 0);
  object.add(0x84 + (vector.selector & 0xff) * 4)
      .writeU32(vector.available >>> 0);
  activeActionRecord = actionRecord;
  const result = effectScore(object, vector.selector >>> 0);
  return "name=" + vector.name + " result=" + hex32(result);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + " vector=" + (current && current.name)});
}
