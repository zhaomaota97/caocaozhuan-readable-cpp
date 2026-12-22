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

const classId = new NativeCallback(() => {
  event("class:" + hex32(current.class_id));
  return current.class_id >>> 0;
}, "uint", [], "mscdecl");
const marker = new NativeCallback((_record, markerId) => {
  const value = (u32(markerId) & 0xff) === 0x28
      ? current.action_marker : current.target_marker;
  event("marker:" + hex8(markerId) + ":" + hex8(value));
  return value >>> 0;
}, "uint", ["pointer", "int"], "mscdecl");
const getCoordinates = new NativeCallback(() => {
  coordinates.writeU16(current.coordinates);
  event("coordinates");
  return coordinates;
}, "pointer", [], "mscdecl");
const copy = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event("copy:" + hex8(source.readU8()) + ":" +
        hex8(source.add(1).readU8()));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const variant = new NativeCallback(() => {
  event("variant");
  return 0x5a;
}, "uint8", [], "mscdecl");
const field10 = new NativeCallback(() => {
  event("field:" + hex32(current.field10));
  return current.field10 >>> 0;
}, "uint", [], "mscdecl");
const bits = new NativeCallback((_record, mask) => {
  event("bits:" + hex32(mask) + ":" + hex8(current.bit8));
  return current.bit8 & 0xff;
}, "uint8", ["pointer", "uint"], "mscdecl");
const range = new NativeCallback((_record, position, value,
                                  flags, blocked) => {
  const result = current.range_result & 0xff;
  event("range:" + hex8(position.readU8()) + ":" +
        hex8(position.add(1).readU8()) + ":" + hex32(value) + ":" +
        hex8(flags) + ":" + hex8(blocked) + ":" + hex8(result));
  return result;
}, "uint8", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
const select = new NativeCallback((unit, mode) => {
  event("select:" + hex8(unit) + ":" + hex8(mode));
}, "void", ["uint8", "uint8"], "mscdecl");
const run = new NativeCallback((_receiver, unit, mode) => {
  event("run:" + hex8(unit) + ":" + hex8(mode));
}, "void", ["pointer", "uint8", "uint8"], "mscdecl");

keepAlive.push(classId, marker, getCoordinates, copy, variant, field10, bits,
               range, select, run);
install(0x45f670, classId, 0);
install(0x407a09, marker, 1);
install(0x403360, getCoordinates, 0);
install(0x4065a0, copy, 1);
install(0x43f8be, variant, 0);
install(0x472c90, field10, 0);
install(0x4066e0, bits, 1);
install(0x436586, range, 5);
Interceptor.replace(address(0x435829), select);
install(0x4064f1, run, 2);
Interceptor.flush();

const finish = new NativeFunction(
    address(0x40639a), "void", ["pointer"], "thiscall");
keepAlive.push(finish);

function snapshot(vector) {
  current = vector;
  events = "";
  address(0x492e04).writeU32(vector.gate);
  address(0x4b2c28).writeU8(0xa5);
  const receiver = Memory.alloc(0x620);
  receiver.writeByteArray(new Array(0x620).fill(0xa5));
  receiver.writeU8(vector.mode);
  receiver.add(1).writeU8(0x5a);
  receiver.add(8).writeU32(0x004a2000);
  receiver.add(0x10).writeU8(vector.selector);
  finish(receiver);
  return `name=${vector.name} byte1=${hex8(receiver.add(1).readU8())} ` +
      `gate=${hex32(address(0x492e04).readU32())} ` +
      `selected=${hex8(address(0x4b2c28).readU8())} events=${events}`;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
