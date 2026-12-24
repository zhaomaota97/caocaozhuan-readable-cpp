const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, "0");
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function original(value) {
  return (u32(value) - u32(moduleBase) + 0x400000) >>> 0;
}
function tag(value) {
  if (value !== null && value.equals(current.action)) return "action";
  if (value !== null && value.equals(current.unit)) return "unit";
  return hex32(original(value));
}
function event(text) { events += text + ";"; }
function sequenceValue(values, index) {
  return index < values.length ? values[index] : values[values.length - 1];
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
  if (importRva === 0) return;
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
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).
            readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallWrapper(callback, argumentCount) {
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
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallWrapper(callback, argumentCount));
}

const entryByte = new NativeCallback(entry => {
  const value = current.vector.entry;
  event("entry:" + tag(entry) + ":" + hex8(value));
  return value;
}, "uint8", ["pointer"], "mscdecl");
const marker = new NativeCallback((unit, markerId) => {
  const value = current.vector.marker >>> 0;
  event("marker:" + tag(unit) + ":" + hex8(markerId) + ":" + hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");
const divisor = new NativeCallback((unit, markerId) => {
  const value = current.vector.divisor;
  event("divisor:" + tag(unit) + ":" + hex8(markerId) + ":" + hex8(value));
  return value;
}, "uint8", ["pointer", "uint"], "mscdecl");
const score500 = new NativeCallback(action => {
  const value = sequenceValue(current.vector.scores_500,
                              current.score500Index);
  current.score500Index += 1;
  event("score500:" + tag(action) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const score250 = new NativeCallback(action => {
  const value = sequenceValue(current.vector.scores_250,
                              current.score250Index);
  current.score250Index += 1;
  event("score250:" + tag(action) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const unitAttack = new NativeCallback(unit => {
  const value = sequenceValue(current.vector.attacks,
                              current.attackIndex);
  current.attackIndex += 1;
  event("attack:" + tag(unit) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const unitMovement = new NativeCallback(unit => {
  const value = sequenceValue(current.vector.movements,
                              current.movementIndex);
  current.movementIndex += 1;
  event("movement:" + tag(unit) + ":" + hex32(value));
  return value >>> 0;
}, "uint", ["pointer"], "mscdecl");
const alignCamera = new NativeCallback((map, unit, mode) => {
  event("align:" + hex32(original(map)) + ":" + hex8(unit) + ":" +
        hex32(mode));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const drawCard = new NativeCallback(
    (unit, mode, attack, movement, secondary, firstExtra, secondExtra,
     delayed) => {
  event("card:" + hex8(unit) + ":" + hex8(mode) + ":" + hex32(attack) + ":" +
        hex32(movement) + ":" + hex32(secondary) + ":" + hex32(firstExtra) +
        ":" + hex32(secondExtra) + ":" + hex32(delayed));
}, "void", ["uint", "uint", "int", "int", "uint", "uint", "uint", "int"],
   "mscdecl");
const attackCap = new NativeCallback((unit, value) => {
  event("attack-cap:" + tag(unit) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const movementCap = new NativeCallback((unit, value) => {
  event("movement-cap:" + tag(unit) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");
const setDigit = new NativeCallback((action, value, refresh) => {
  event("digit:" + tag(action) + ":" + hex32(value) + ":" + hex32(refresh));
}, "void", ["pointer", "uint", "int"], "mscdecl");
const setSecondary = new NativeCallback((action, mode, value) => {
  event("secondary:" + tag(action) + ":" + hex32(mode) + ":" + hex32(value));
}, "void", ["pointer", "uint", "int"], "mscdecl");
const unitAction = new NativeCallback(unit => {
  const value = current.vector.action >>> 0;
  event("action:" + tag(unit) + ":" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");
const toggle = new NativeCallback(action => {
  event("toggle:" + hex32(action));
}, "void", ["uint"], "mscdecl");

keepAlive.push(entryByte, marker, divisor, score500, score250, unitAttack,
               unitMovement, alignCamera, drawCard, attackCap, movementCap,
               setDigit, setSecondary, unitAction, toggle);
installThis(0x425ad0, entryByte, 0);
installThis(0x407a09, marker, 1);
installThis(0x407af2, divisor, 1);
installThis(0x40721b, score500, 0);
installThis(0x40724a, score250, 0);
installThis(0x472c90, unitAttack, 0);
installThis(0x472840, unitMovement, 0);
installThis(0x454f10, alignCamera, 2);
Interceptor.replace(address(0x450984), drawCard);
installThis(0x43f6cd, attackCap, 1);
installThis(0x43f70e, movementCap, 1);
installThis(0x408950, setDigit, 2);
installThis(0x4082d6, setSecondary, 2);
installThis(0x45f670, unitAction, 0);
Interceptor.replace(address(0x479a01), toggle);
Interceptor.flush();
muteNativeAudioImports();

const applyPreview = new NativeFunction(
    address(0x422f0d), "void", ["pointer"], "thiscall");
keepAlive.push(applyPreview);

function run(vector) {
  const state = Memory.alloc(0x4b0);
  const action = Memory.alloc(0x100);
  const unit = Memory.alloc(0x100);
  state.writeByteArray(new Uint8Array(0x4b0).fill(0xa5));
  action.writeByteArray(new Uint8Array(0x100).fill(0x5a));
  unit.writeByteArray(new Uint8Array(0x100).fill(0xc3));
  state.writeU8(vector.action_class);
  state.add(1).writeU8(vector.source);
  state.add(0x0c).writeU8(vector.selector);
  state.add(0x84).writeU32(vector.clamp);
  state.add(0x2d0).writeU32(vector.secondary_primary);
  state.add(0x2d4).writeU32(vector.secondary_value);
  state.add(0x4ac).writeU32(vector.enabled);
  state.add(4).writePointer(action);
  state.add(8).writePointer(unit);
  action.add(0x2d).writeU8(vector.action_digit);
  current = {
    vector,
    state,
    action,
    unit,
    score500Index: 0,
    score250Index: 0,
    attackIndex: 0,
    movementIndex: 0,
  };
  events = "";
  applyPreview(state);
  return "name=" + vector.name + " events=" + events + "done=1";
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "|" + events});
}
