const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiver = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function replaceIat(name, replacement) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(replacement);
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

const initializeTemporary = new NativeCallback(() => {
  events += "temp:init;";
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x4032b0), initializeTemporary);
keepAlive.push(initializeTemporary);

const destroyTemporary = new NativeCallback(() => {
  events += "temp:destroy;";
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x4032d0), destroyTemporary);
keepAlive.push(destroyTemporary);

const randomModulo = new NativeCallback(limit => {
  events += "random:" + hex32(limit) + ":" + hex32(current.random) + ";";
  return current.random;
}, "uint", ["uint"], "mscdecl");
Interceptor.replace(address(0x47fb13), randomModulo);
keepAlive.push(randomModulo);

const weatherIndex = new NativeCallback(receiverPointer => {
  const selection = receiverPointer.add(4).readU8();
  const value = (selection + current.weatherBias) & 0xff;
  events += "weather:00450000:" + hex32(selection) + ":" +
      hex32(value) + ";";
  return value;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x44a1d4), weatherIndex);
keepAlive.push(weatherIndex);

const killTimer = new NativeCallback((window, timerId) => {
  events += "killtimer:" + hex32(window) + ":" + hex32(timerId) + ";";
  return 1;
}, "int", ["pointer", "uint"], "stdcall");
replaceIat("KillTimer", killTimer);
keepAlive.push(killTimer);

const setTimer = new NativeCallback((window, timerId, elapsed) => {
  events += "settimer:" + hex32(window) + ":" + hex32(timerId) + ":" +
      hex32(elapsed) + ";";
  return 0x1234;
}, "uint", ["pointer", "uint", "uint", "pointer"], "stdcall");
replaceIat("SetTimer", setTimer);
keepAlive.push(setTimer);

const lookupPalette = new NativeCallback((object, offset, firstIndex, count) => {
  events += "lookup:" + hex32(object) + ":" + hex32(offset) + ":" +
      hex32(firstIndex) + ":" + hex32(count) + ";";
  return 0xc0001234;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x47fa40), lookupPalette);
keepAlive.push(lookupPalette);

const loadScene = new NativeCallback((scene, path, index, output, limit) => {
  events += "loadscene:" + hex32(scene) + ":" + hex32(path) + ":" +
      hex32(index) + ":" + hex32(output) + ":" + hex32(limit) + ";";
}, "void", ["pointer", "pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x4014f8), loadScene);
keepAlive.push(loadScene);

const addRecords = new NativeCallback((scene, requested, positions) => {
  events += "add:" + hex32(scene) + ":" + hex32(requested) + ":" +
      hex32(positions.readS32()) + ":" + hex32(positions.add(4).readS32()) +
      ";";
}, "void", ["pointer", "uint", "pointer"], "thiscall");
Interceptor.replace(address(0x4019a4), addRecords);
keepAlive.push(addRecords);

const selectSurface = new NativeCallback(surface => {
  events += "surface:" + hex32(surface) + ";";
}, "void", ["int"], "mscdecl");
Interceptor.replace(address(0x47cae3), selectSurface);
keepAlive.push(selectSurface);

const presentScene = new NativeCallback((scene, context, finalizePresentation) => {
  events += "present:" + hex32(scene) + ":" + hex32(context) + ":" +
      hex32(finalizePresentation) + ";";
}, "void", ["pointer", "pointer", "uint"], "thiscall");
Interceptor.replace(address(0x401e5c), presentScene);
keepAlive.push(presentScene);

const destroyScene = new NativeCallback(scene => {
  events += "destroyscene:" + hex32(scene) + ";";
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x4016ab), destroyScene);
keepAlive.push(destroyScene);

const loadWeather = new NativeCallback(() => {
  events += "loadweather:00450000;";
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x449ef0), loadWeather);
keepAlive.push(loadWeather);

const updateWeather = new NativeFunction(
    address(0x449f91), "void", ["pointer", "uint"], "thiscall");

function snapshot(vector) {
  current = vector;
  events = "";
  receiver = Memory.alloc(0x20);
  receiver.writeByteArray(new Array(0x20).fill(0));
  receiver.add(4).writeU8(vector.initialSelection);
  receiver.add(0x11).writeU8(0);
  address(0x486828).writeU32(vector.width);
  address(0x48682c).writeU32(vector.height);
  address(0x4b6a68).writePointer(ptr(0x00654321));
  updateWeather(receiver, vector.requested);
  return "name=" + vector.name + " events=" + events + "selection=" +
      hex32(receiver.add(4).readU8());
}

send({rows: vectors.map(snapshot), done: true});
