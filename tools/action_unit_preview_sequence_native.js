const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let coordinateBytes = null;
let flags = [];
let scoreForClass = [];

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

function selectorFromRecord(record) {
  return ((u32(record) - 0x004b2c50) / 0x24) & 0xff;
}

muteNativeAudioImports();
coordinateBytes = Memory.alloc(2);

const preview = new NativeCallback((receiver, index) => {
  event("preview:" + hex32(u32(index) & 0xff) + ":" +
        hex32(receiver.add(1).readU8()));
}, "void", ["pointer", "uint"], "mscdecl");

const coordinates = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  const pair = current.coordinates[selector];
  coordinateBytes.writeU8(pair & 0xff);
  coordinateBytes.add(1).writeU8((pair >>> 8) & 0xff);
  event("coordinates:" + hex32(selector) + ":" + hex32(pair));
  return coordinateBytes;
}, "pointer", ["pointer"], "mscdecl");

const copy = new NativeCallback((destination, source) => {
  const first = source.readU8();
  const second = source.add(1).readU8();
  destination.writeU8(first);
  destination.add(1).writeU8(second);
  event("copy:" + hex32(first) + ":" + hex32(second));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");

const cameraX = new NativeCallback(() => {
  event("camera-x:" + hex32(current.camera_x));
  return current.camera_x >>> 0;
}, "uint", [], "mscdecl");

const cameraY = new NativeCallback(() => {
  event("camera-y:" + hex32(current.camera_y));
  return current.camera_y >>> 0;
}, "uint", [], "mscdecl");

const deadline = new NativeCallback((_timing, value) => {
  event("deadline:" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const wait = new NativeCallback(() => { event("wait"); }, "void", [], "mscdecl");
const retain = new NativeCallback(() => { event("retain"); }, "void", [], "mscdecl");
const release = new NativeCallback(() => { event("release"); }, "void", [], "mscdecl");

const tile = new NativeCallback((x, y) => {
  event("tile:" + hex32(x) + ":" + hex32(y));
}, "void", ["int", "int"], "mscdecl");

const actionValue = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  const value = current.modes[selector] >>> 0;
  event("value:" + hex32(selector) + ":" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const mapUnit = new NativeCallback((x, y, unit) => {
  event("unit:" + hex32(x) + ":" + hex32(y) + ":" + hex32(unit));
}, "void", ["int", "int", "uint"], "mscdecl");

const lookup = new NativeCallback((_container, offset, first, count) => {
  event("lookup:" + hex32(offset) + ":" + hex32(first) + ":" + hex32(count));
  return (0x30000000 + u32(offset)) >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const image = new NativeCallback((x, y, width, height, unit, pixels) => {
  event("image:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
        hex32(height) + ":" + hex32(u32(unit) & 0xff) + ":" + hex32(pixels));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");

const label = new NativeCallback((unit, value, color, shadow) => {
  event("label:" + hex32(u32(unit) & 0xff) + ":" + hex32(value) + ":" +
        hex32(color) + ":" + hex32(shadow));
}, "void", ["uint", "uint", "uint8", "uint8"], "mscdecl");

const sound = new NativeCallback((_state, code, restart) => {
  event("sound:" + hex32(code) + ":" + hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");

const unitClass = new NativeCallback(record => {
  const selector = selectorFromRecord(record);
  const value = current.classes[selector] >>> 0;
  event("class:" + hex32(selector) + ":" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const subtract = new NativeCallback((first, second) => {
  const result = u32(first) < u32(second) ? 0 : (u32(first) - u32(second)) >>> 0;
  event("subtract:" + hex32(first) + ":" + hex32(second) + ":" + hex32(result));
  return result;
}, "uint", ["uint", "uint"], "mscdecl");

const score = new NativeCallback(record => {
  const classId = ((u32(record) - 0x004a1b68) / 0x48) & 0xff;
  const value = scoreForClass[classId] >>> 0;
  event("score:" + hex32(classId) + ":" + hex32(value));
  return value;
}, "uint", ["pointer"], "mscdecl");

const bits = new NativeCallback((record, value) => {
  const selector = selectorFromRecord(record);
  flags[selector] = (flags[selector] | u32(value)) >>> 0;
  event("bits:" + hex32(selector) + ":" + hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(preview, coordinates, copy, cameraX, cameraY, deadline, wait,
               retain, release, tile, actionValue, mapUnit, lookup, image,
               label, sound, unitClass, subtract, score, bits);
install(0x403d85, preview, 1);
install(0x403360, coordinates, 0);
install(0x4065a0, copy, 1);
install(0x451a93, cameraX, 0);
install(0x451aa4, cameraY, 0);
install(0x403340, deadline, 1);
Interceptor.replace(address(0x42c4e0), wait);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
Interceptor.replace(address(0x4036f9), tile);
install(0x472c90, actionValue, 0);
Interceptor.replace(address(0x43eb1f), mapUnit);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x45137c), image);
Interceptor.replace(address(0x44faf1), label);
install(0x47467a, sound, 2);
install(0x45f670, unitClass, 0);
Interceptor.replace(address(0x47fa9e), subtract);
install(0x40721b, score, 0);
install(0x442718, bits, 1);
Interceptor.flush();

const update = new NativeFunction(
    address(0x404186), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(update);

function run(vector) {
  current = vector;
  events = "";
  flags = new Array(256).fill(0);
  scoreForClass = new Array(256).fill(0);
  for (let selector = 1; selector < vector.classes.length; selector += 1)
    scoreForClass[vector.classes[selector] & 0xff] = vector.scores[selector] >>> 0;

  const receiver = Memory.alloc(0x700);
  receiver.writeByteArray(new Array(0x700).fill(0));
  for (let index = 0; index * 2 + 1 < vector.ids.length; index += 1) {
    receiver.add(0x10 + index).writeU8(
        parseInt(vector.ids.slice(index * 2, index * 2 + 2), 16));
  }
  receiver.add(1).writeU8(0xa5);
  for (let selector = 1; selector < vector.slot84.length; selector += 1) {
    receiver.add(0x84 + selector * 4).writeU32(vector.slot84[selector]);
    receiver.add(0x254 + selector * 4).writeU32(vector.slot254[selector]);
  }
  receiver.add(0x604).writeU32(vector.flag604);

  update(receiver, vector.operation);
  return "name=" + vector.name + " first=" +
      hex32(receiver.add(1).readU8()) + " flags=" + hex32(flags[1]) + ":" +
      hex32(flags[2]) + " events=" + events;
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
