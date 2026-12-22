const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let coordinates = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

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
coordinates = Memory.alloc(2);

const attack = new NativeCallback(() => { event("attack"); },
                                 "void", [], "mscdecl");
const state = new NativeCallback(() => {
  event("state:" + hex8(current.state));
  return current.state & 0xff;
}, "uint8", [], "mscdecl");
const select = new NativeCallback((unit, mode) => {
  event("select:" + hex8(unit) + ":" + hex8(mode));
}, "void", ["uint8", "uint8"], "mscdecl");
const special = new NativeCallback((_receiver, index) => {
  event("special:" + hex32(index));
}, "void", ["pointer", "uint"], "mscdecl");
const store = new NativeCallback((_record, value) => {
  event("store:" + hex8(value));
}, "void", ["pointer", "uint"], "mscdecl");
const getCoordinates = new NativeCallback(() => {
  coordinates.writeU16(current.coordinates);
  event("coordinates");
  return coordinates;
}, "pointer", [], "mscdecl");
const follow = new NativeCallback((_object, x, y, unit) => {
  event("follow:" + hex8(x) + ":" + hex8(y) + ":" + hex8(unit));
}, "void", ["pointer", "uint8", "uint8", "uint"], "mscdecl");
const random = new NativeCallback(threshold => {
  event("random:" + hex32(threshold) + ":" + hex8(current.random));
  return current.random & 0xff;
}, "uint8", ["uint"], "mscdecl");
const format = new NativeCallback((output, unit) => {
  output.writeUtf8String("hook-text");
  event("format:" + hex32(unit));
}, "void", ["pointer", "uint"], "mscdecl");
const refresh = new NativeCallback(() => { event("refresh"); },
                                  "void", [], "mscdecl");
const restore = new NativeCallback((text, unit) => {
  event("restore:" + text.readUtf8String() + ":" + hex32(unit));
}, "void", ["pointer", "uint"], "mscdecl");
const finish = new NativeCallback(() => { event("finish"); },
                                 "void", [], "mscdecl");

keepAlive.push(attack, state, select, special, store, getCoordinates, follow,
               random, format, refresh, restore, finish);
install(0x403b8f, attack, 0);
install(0x43e320, state, 0);
Interceptor.replace(address(0x435829), select);
install(0x403d85, special, 1);
install(0x406670, store, 1);
install(0x403360, getCoordinates, 0);
install(0x455123, follow, 3);
Interceptor.replace(address(0x47fb32), random);
Interceptor.replace(address(0x40c02f), format);
install(0x43fcc9, refresh, 0);
Interceptor.replace(address(0x45965d), restore);
install(0x4044e9, finish, 0);
Interceptor.flush();

const run = new NativeFunction(
    address(0x405744), "void", ["pointer"], "thiscall");
keepAlive.push(run);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0xa5));
  receiver.writeU8(vector.mode);
  receiver.add(1).writeU8(0x5a);
  receiver.add(4).writeU32(vector.unit);
  receiver.add(0xc).writeU32(0x004a1000);
  receiver.add(0x10).writeU8(vector.selector);
  receiver.add(0x604).writeU32(vector.flag604);
  run(receiver);
  return `name=${vector.name} byte1=${hex8(receiver.add(1).readU8())} events=${events}`;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
