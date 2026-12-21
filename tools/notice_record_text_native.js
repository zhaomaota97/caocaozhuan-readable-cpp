const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, "0"); }
function hex8(value) { return (value & 0xff).toString(16).padStart(2, "0"); }
function bytesHex(pointer, count) {
  let result = "";
  for (let index = 0; index < count; index += 1) {
    result += hex8(pointer.add(index).readU8());
  }
  return result;
}
function checksum(pointer, count) {
  let result = 0;
  for (let index = 0; index < count; index += 1) {
    result = (Math.imul(result, 33) + pointer.add(index).readU8()) >>> 0;
  }
  return result;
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

const loadRecord = new NativeCallback((destination, recordIndex) => {
  events += "load:" + hex32(recordIndex) + ";";
  for (let index = 0; index < 200; index += 1) {
    destination.add(index).writeU8(
        (Math.imul(recordIndex, 37) + Math.imul(index, 11)) & 0xff);
  }
  destination.add(200).writeU8(0);
}, "void", ["pointer", "uint"], "mscdecl");
Interceptor.replace(address(0x40bfa4), loadRecord);
keepAlive.push(loadRecord);

const moveBytes = new NativeCallback((destination, source, byteCount) => {
  events += "move:" + hex32(destination) + ":" + hex32(byteCount) + ":" +
      hex32(checksum(source, byteCount)) + ";";
  Memory.copy(destination, source, byteCount);
  return destination;
}, "pointer", ["pointer", "pointer", "uint"], "mscdecl");
Interceptor.replace(address(0x4807f0), moveBytes);
keepAlive.push(moveBytes);

const setNotice = new NativeFunction(
    address(0x449e52), "void", ["pointer"], "thiscall");

function snapshot(vector) {
  current = vector;
  events = "";
  const notice = address(0x4b0758);
  notice.writeByteArray(new Array(0x16).fill(0x5a));
  const selector = Memory.alloc(1);
  selector.writeU8(vector.selector);
  setNotice(selector);
  return "name=" + vector.name + " events=" + events + "buffer=" +
      bytesHex(notice, 0x16);
}

send({rows: vectors.map(snapshot), done: true});
