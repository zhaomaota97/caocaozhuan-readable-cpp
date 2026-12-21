const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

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

const initialize = new NativeCallback(() => {
  events += "init:object;";
}, "void", ["pointer"], "thiscall");
Interceptor.replace(address(0x4032b0), initialize);
keepAlive.push(initialize);

const openResource = new NativeCallback((_resource, path) => {
  events += "open:object:" + hex32(path) + ";";
}, "void", ["pointer", "pointer"], "thiscall");
Interceptor.replace(address(0x41fb35), openResource);
keepAlive.push(openResource);

const lookupPalette = new NativeCallback((object, offset, firstIndex, count) => {
  events += "lookup:" + hex32(object) + ":" + hex32(offset) + ":" +
      hex32(firstIndex) + ":" + hex32(count) + ";";
  return 0xcafe1000 + current.weather;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x47fa40), lookupPalette);
keepAlive.push(lookupPalette);

const weatherIndex = new NativeCallback(receiver => {
  events += "weather:" + hex32(receiver) + ":" + hex32(current.weather) + ";";
  return current.weather;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x44a1d4), weatherIndex);
keepAlive.push(weatherIndex);

const decode = new NativeCallback((_resource, index, output) => {
  events += "decode:object:" + hex32(index) + ":" + hex32(output) + ";";
}, "void", ["pointer", "int", "pointer"], "thiscall");
Interceptor.replace(address(0x41fc89), decode);
keepAlive.push(decode);

const closeResource = new NativeCallback(() => {
  events += "close:object:" + hex32(current.closeResult) + ";";
  return current.closeResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4192c5), closeResource);
keepAlive.push(closeResource);

const destroyResource = new NativeCallback(() => {
  events += "destroy:object:" + hex32(current.destroyResult) + ";";
  return current.destroyResult;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4032d0), destroyResource);
keepAlive.push(destroyResource);

const loadWeather = new NativeFunction(
    address(0x449ef0), "void", ["pointer"], "thiscall");

function snapshot(vector) {
  current = vector;
  events = "";
  loadWeather(ptr(0x00450000));
  return "name=" + vector.name + " events=" + events;
}

send({rows: vectors.map(snapshot), done: true});
