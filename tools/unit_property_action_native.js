const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x20, {lifeTime: "script"});
const unitBase = address(0x4b2c50);
const actionBase = address(0x4a1b68);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) {
  if (trace.length !== 0) trace += "/";
  trace += text;
}
function identity(pointer, base, stride) {
  const delta = pointer.sub(base).toUInt32();
  return hex(Math.floor(delta / stride), 8) + ":" +
      hex(delta % stride, 8);
}

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importDirectory = ntHeaders.add(20).add(0x68);
  const importRva = importDirectory.readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(
        lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement =
            importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}
muteNativeAudioImports();

const selectUnit = new NativeCallback(
    function(source, interaction, mode, classIndex) {
      const windowState = this.context.ecx;
      if (windowState.toUInt32() !== address(0x4b4250).toUInt32()) {
        throw new Error("unexpected selection window state");
      }
      const base = object.toUInt32() & 0xffffff00;
      const sameParent = (source & 0xffffff00) === base &&
          (interaction & 0xffffff00) === base &&
          (classIndex & 0xffffff00) === base;
      event("select-parent:" + (sameParent ? "1" : "0"));
      event("select:" + hex(source & 0xff, 2) + ":" +
            hex(interaction & 0xff, 2) + ":" + hex(mode, 2) + ":" +
            hex(classIndex & 0xff, 2));
      return current.selected;
    }, "uint8", ["uint", "uint", "uint", "uint"], "stdcall");

const actionIndex = new NativeCallback(function() {
  const unit = this.context.ecx;
  event("action-index:" + hex(unit.sub(unitBase).toUInt32() / 0x24, 2));
  return current.action_index;
}, "uint", [], "stdcall");

const availability = new NativeCallback((item, unit, suppress) => {
  const sameParent = (item & 0xffffff00) ===
      (object.toUInt32() & 0xffffff00);
  event("availability-parent:" + (sameParent ? "1" : "0"));
  event("availability:" + hex(item & 0xff, 2) + ":" +
        hex(unit & 0xff, 2) + ":" + suppress);
  return current.availability;
}, "uint", ["uint", "uint", "int"], "mscdecl");

const renderEffect = new NativeCallback(function(effect) {
  event("render:" + hex(effect & 0xff, 2));
}, "void", ["int"], "stdcall");

const clearBits = new NativeCallback(function(mask) {
  const unit = this.context.ecx;
  event("clear:" + hex(unit.sub(unitBase).toUInt32() / 0x24, 2) + ":" +
        hex(mask, 8));
}, "void", ["uint"], "stdcall");

for (const [rva, callback] of [
  [0x45533d, selectUnit], [0x45f670, actionIndex],
  [0x41c4e9, availability], [0x41c762, renderEffect],
  [0x418da0, clearBits],
]) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}

const prepare = new NativeFunction(
    address(0x41cf61), "void", ["pointer"], "thiscall");
keepAlive.push(prepare);

function snapshot(vector) {
  current = vector;
  trace = "";
  const bytes = [];
  for (let index = 0; index < object.readByteArray(0x20).byteLength; index++) {
    bytes.push(0x5a + index * 3);
  }
  bytes[0] = vector.item;
  bytes[1] = vector.selector;
  bytes[2] = vector.source;
  bytes[0x18] = vector.class_index;
  object.writeByteArray(bytes);
  prepare(object);

  const unit = object.add(8).readPointer();
  const action = object.add(0x10).readPointer();
  const memory = Array.from(new Uint8Array(object.readByteArray(0x20)));
  const head = memory.slice(0, 8).concat(memory.slice(0x18, 0x20))
      .map(value => hex(value & 0xff, 2)).join("");
  const unitIdentity = vector.selected === 0xff
      ? "none:0" : identity(unit, unitBase, 0x24);
  const actionIdentity = vector.selected === 0xff
      ? "none:0" : identity(action, actionBase, 0x48);

  return "case=" + vector.name + "|object=" + head + "|unit=" +
      unitIdentity + "|action=" + actionIdentity + "|trace=" + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
