const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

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

const getCurrentDirectory = new NativeCallback((capacity, buffer) => {
  buffer.writeByteArray(new Array(capacity).fill(0xcc));
  if (capacity !== 0) buffer.writeU8(current.arg0 & 0xff);
  events += "cwd:" + hex32(capacity) + ":" + hex32(current.arg0 & 0xff) + ";";
  return current.arg1;
}, "uint", ["uint", "pointer"], "stdcall");
replaceIat("GetCurrentDirectoryA", getCurrentDirectory);
keepAlive.push(getCurrentDirectory);

const drawMasked = new NativeCallback((x, y, width, height, mask) => {
  events += "draw:" + hex32(x) + ":" + hex32(y) + ":" + hex32(width) + ":" +
      hex32(height) + ":" + hex32(mask) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
Interceptor.replace(address(0x47e382), drawMasked);
keepAlive.push(drawMasked);

const abort482770 = new NativeCallback(() => {
  events += "abort:00482770:" + hex32(current.target_result) + ";";
  return current.target_result;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x482770), abort482770);
keepAlive.push(abort482770);

const terminate483e80 = new NativeCallback(() => {
  events += "terminate:00483e80:" + hex32(current.target_result) + ";";
  return current.target_result;
}, "uint", [], "mscdecl");
Interceptor.replace(address(0x483e80), terminate483e80);
keepAlive.push(terminate483e80);

const currentDrive = new NativeFunction(
    address(0x4805a0), "uint", [], "mscdecl");
const guardedDraw = new NativeFunction(
    address(0x4806bd), "void", ["int", "int", "uint", "int", "pointer"],
    "stdcall");
const dispatchException = new NativeFunction(
    address(0x482230), "uint", ["pointer"], "mscdecl");
const abortWrapper = new NativeFunction(
    address(0x4827de), "uint", [], "mscdecl");

function snapshot(vector) {
  current = vector;
  events = "";
  address(0x48ecf4).writeU32(vector.flag);
  let result = 0;
  switch (vector.function) {
    case 0x004805a0:
      events += "entry:cwd;";
      result = currentDrive();
      break;
    case 0x004806bd:
      events += "entry:draw:" + hex32(vector.flag) + ";";
      guardedDraw(vector.arg0 | 0, vector.arg1 | 0, vector.arg2,
                  vector.arg3 | 0, ptr(vector.arg4));
      break;
    case 0x00482230: {
      events += "entry:dispatch:" + hex32(vector.code) + ";";
      const storage = Memory.alloc(8);
      const record = Memory.alloc(8);
      record.writeU32(vector.code);
      storage.writePointer(record);
      result = dispatchException(storage);
      break;
    }
    case 0x004827de:
      events += "entry:abort-wrapper;";
      result = abortWrapper();
      break;
    default:
      events += "invalid;";
      break;
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      events;
}

send({rows: vectors.map(snapshot), done: true});
