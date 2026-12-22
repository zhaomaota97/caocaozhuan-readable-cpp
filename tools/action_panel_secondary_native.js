const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }
function unitIndex(record) {
  return record.sub(address(0x4b2c50)).toUInt32() / 0x24;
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
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function install(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallCallbackWrapper(callback, argumentCount));
}

muteNativeAudioImports();

const marker = new NativeCallback((_record, markerId) => {
  let bit = 0;
  const id = u32(markerId) & 0xff;
  if (id === 0x23) bit = 0;
  else if (id === 0x24) bit = 1;
  else if (id === 0x25) bit = 2;
  else if (id === 0x26) bit = 3;
  else if (id === 0x3e) bit = 4;
  const value = (current.marker_mask >> bit) & 1;
  event("mark:" + hex8(id) + ":" + hex8(value));
  return value >>> 0;
}, "uint", ["pointer", "int"], "mscdecl");
const setBits = new NativeCallback((record, mask) => {
  event("bits:" + hex8(unitIndex(record)) + ":" + hex32(mask));
}, "void", ["pointer", "uint"], "mscdecl");
const state = new NativeCallback(() => {
  event("state:" + hex8(current.state));
  return current.state & 0xff;
}, "uint8", [], "mscdecl");
const random = new NativeCallback(threshold => {
  event("random:" + hex32(threshold) + ":" + hex8(current.random));
  return current.random & 0xff;
}, "uint8", ["uint"], "mscdecl");
const draw = new NativeCallback((unit, mode, attack, movement,
                                 fifth, sixth, score, specialZero) => {
  event("draw:" + hex8(unit) + ":" + hex8(mode) + ":" + hex32(attack) +
        ":" + hex32(movement) + ":" + hex32(fifth) + ":" + hex32(sixth) +
        ":" + hex32(score) + ":" + hex8(specialZero));
}, "void", ["uint", "uint", "uint", "uint", "uint", "uint", "uint",
            "uint"], "mscdecl");
const attackValue = new NativeCallback(() => {
  event("field-attack:" + hex32(current.attack_value));
  return current.attack_value >>> 0;
}, "uint", [], "mscdecl");
const movementValue = new NativeCallback(() => {
  event("field-move:" + hex32(current.movement_value));
  return current.movement_value >>> 0;
}, "uint", [], "mscdecl");
const attackLimit = new NativeCallback((_record, limit) => {
  event("cap-attack:" + hex32(limit));
}, "void", ["pointer", "uint"], "mscdecl");
const movementLimit = new NativeCallback((_record, limit) => {
  event("cap-move:" + hex32(limit));
}, "void", ["pointer", "uint"], "mscdecl");
const classId = new NativeCallback(() => {
  event("class:" + hex32(current.class_id));
  return current.class_id >>> 0;
}, "uint", [], "mscdecl");
const secondary = new NativeCallback((_record, mode, value) => {
  event("secondary:" + hex32(mode) + ":" + hex32(value));
}, "void", ["pointer", "uint", "int"], "mscdecl");
const byte5Zero = new NativeCallback(() => {
  const value = current.byte5 === 0 ? 1 : 0;
  event("zero:" + hex8(value));
  return value >>> 0;
}, "uint", [], "mscdecl");
const binding = new NativeCallback((_record, value) => {
  event("binding:" + hex32(value) + ":" + hex8(current.binding));
  return current.binding & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");
const sound = new NativeCallback((_state, soundId, unit, zero, restart) => {
  event("sound:" + hex8(soundId) + ":" + hex8(unit) + ":" +
        hex32(zero) + ":" + hex32(restart));
  return 1;
}, "uint", ["pointer", "uint", "uint", "int", "int"], "mscdecl");
const clearBits = new NativeCallback((record, mask) => {
  event("clear:" + hex8(unitIndex(record)) + ":" + hex32(mask));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(marker, setBits, state, random, draw, attackValue,
               movementValue, attackLimit, movementLimit, classId, secondary,
               byte5Zero, binding, sound, clearBits);
install(0x407a09, marker, 1);
install(0x4066c0, setBits, 1);
install(0x406610, state, 0);
Interceptor.replace(address(0x47fb32), random);
Interceptor.replace(address(0x450984), draw);
install(0x472c90, attackValue, 0);
install(0x43f6cd, attackLimit, 1);
install(0x472840, movementValue, 0);
install(0x43f70e, movementLimit, 1);
install(0x45f670, classId, 0);
install(0x4082d6, secondary, 2);
install(0x43ff54, byte5Zero, 0);
install(0x40db3e, binding, 1);
install(0x41dc43, sound, 4);
install(0x406690, clearBits, 1);
Interceptor.flush();

const run = new NativeFunction(
    address(0x405889), "void", ["pointer"], "thiscall");
keepAlive.push(run);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0xa5));
  receiver.writeU8(vector.mode);
  receiver.add(1).writeU8(0x5a);
  for (let index = 0; index < vector.selectors.length; index += 1)
    receiver.add(0x10 + index).writeU8(vector.selectors[index]);
  receiver.add(8).writePointer(address(0x4a2000));
  for (let index = 0; index < vector.attacks.length; index += 1) {
    receiver.add(0x84 + index * 4).writeU32(vector.attacks[index]);
    receiver.add(0x254 + index * 4).writeU32(vector.movements[index]);
    receiver.add(0x430 + index * 4).writeU32(vector.scores[index]);
  }
  receiver.add(0x424).writeU8(vector.special);
  run(receiver);
  return `name=${vector.name} byte1=${hex8(receiver.add(1).readU8())} ` +
      `events=${events}`;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
