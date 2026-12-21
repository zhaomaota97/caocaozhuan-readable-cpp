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

const renderScene = new NativeCallback((scene, centerX, centerY) => {
  events += "render:" + hex32(scene) + ":" + hex32(centerX) + ":" +
      hex32(centerY) + ";";
}, "void", ["pointer", "int", "int"], "thiscall");
Interceptor.replace(address(0x403014), renderScene);
keepAlive.push(renderScene);

const setDeadline = new NativeCallback((timing, amount) => {
  events += "deadline:" + hex32(timing) + ":" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x403340), setDeadline);
keepAlive.push(setDeadline);

const pump = new NativeCallback(() => {
  events += "pump;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x42c4e0), pump);
keepAlive.push(pump);

const forwardOverview = new NativeCallback((receiver, message) => {
  let bytes = "";
  for (let index = 0; index < 8; index += 1) {
    bytes += message.add(index).readU8().toString(16).padStart(2, "0");
  }
  events += "overview:" + hex32(receiver) + ":" + bytes + ";";
  return current.target_result;
}, "uint", ["pointer", "pointer"], "thiscall");
Interceptor.replace(address(0x468ebe), forwardOverview);
keepAlive.push(forwardOverview);

const presentSceneEvent = new NativeFunction(
    address(0x421879), "void", ["pointer", "int", "int"], "thiscall");
const sendOverview = new NativeFunction(
    address(0x4698af), "uint", ["pointer"], "thiscall");

function snapshot(vector) {
  current = vector;
  events = "";
  let result = 0;
  switch (vector.function) {
    case 0x00421879:
      presentSceneEvent(ptr(vector.arg0), vector.arg0 | 0, vector.arg1 | 0);
      break;
    case 0x004698af:
      result = sendOverview(ptr(vector.arg0));
      break;
    default:
      events += "invalid;";
      break;
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      events;
}

send({rows: vectors.map(snapshot), done: true});
