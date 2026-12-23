const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let object = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function yes(value) { return value ? "1" : "0"; }
function event(text) { events += text + ";"; }

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, "int", [], "mscdecl");
  const noSound = new NativeCallback(
      () => 0, "int", ["pointer", "uint"], "stdcall");
  const noMci = new NativeCallback(
      () => 0, "int", ["uint", "uint", "uint", "uint"], "stdcall");
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x68).readU32();
  for (let descriptor = moduleBase.add(importRva); ;
       descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xFF, 0x75, 8 + index * 4);
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (stackArgumentCount + 1) * 4, 0xC9);
  if (cleanupArgumentCount === 0) code.push(0xC3);
  else code.push(0xC2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

muteNativeAudioImports();

const getCapture = new NativeCallback(() => current.captured ?
    ptr(0x004b5fe8) : ptr(0), "pointer", [], "stdcall");
const releaseCapture = new NativeCallback(() => { event("release"); return 1; },
                                          "int", [], "stdcall");
const resolveRegion = new NativeCallback(_point => {
  event("hover=" + hex8(current.region));
  return current.region & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const refreshOrder = new NativeCallback(value => {
  event("refresh=" + yes(u32(value) === u32(object)));
}, "void", ["pointer"], "mscdecl");
const renderItems = new NativeCallback(value => {
  event("render=" + yes(u32(value) === u32(object)));
}, "void", ["pointer"], "mscdecl");
const paintStatus = new NativeCallback(value => {
  event("paint=" + yes(u32(value) === u32(object)));
}, "void", ["pointer"], "mscdecl");
keepAlive.push(getCapture, releaseCapture, resolveRegion, refreshOrder,
               renderItems, paintStatus);

address(0x00486384).writePointer(getCapture);
address(0x00486380).writePointer(releaseCapture);
Interceptor.replace(address(0x0045df3c), resolveRegion);
Interceptor.replace(
    address(0x0045f7d0), makeThiscallCallbackWrapper(refreshOrder, 0, 0));
Interceptor.replace(
    address(0x0045d217), makeThiscallCallbackWrapper(renderItems, 0, 0));
Interceptor.replace(
    address(0x0045e3f9), makeThiscallCallbackWrapper(paintStatus, 0, 0));
Interceptor.flush();

const target = new NativeFunction(
    address(0x0045e063), "uchar", ["pointer", "pointer"], "thiscall");
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  events = "";
  object = Memory.alloc(0x108);
  object.writeByteArray(new Array(0x108).fill(0xa5));
  object.add(0x104).writeU8(vector.initialHover);
  address(0x004b5fe8).writePointer(ptr(0x004b5fe8));
  address(0x0048e3a8).writeU32(vector.active);
  address(0x0048e3b4).writeU32(vector.build);
  for (let index = 0; index < 4; index += 1)
    address(0x0048e3b0 + index * 4).writeU32(vector.modes[index]);
  address(0x0048e3b4).writeU32(vector.build);
  const point = Memory.alloc(8);
  point.writeU32(0x1234);
  point.add(4).writeU32(0x5678);
  const result = target(object, point);
  return "name=" + vector.name + " result=" + u32(result) + " hover=" +
      object.add(0x104).readU8() + " active=" +
      hex8(address(0x0048e3a8).readU32()) + " build=" +
      hex8(address(0x0048e3b4).readU32()) + " events=" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
