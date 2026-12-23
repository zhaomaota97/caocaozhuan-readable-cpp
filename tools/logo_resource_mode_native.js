const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let holder = null;
let container = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex2(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, "0");
}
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

function bytesHex(pointer, size) {
  return Array.from(new Uint8Array(pointer.readByteArray(size)))
      .map(value => value.toString(16).padStart(2, "0")).join("");
}

muteNativeAudioImports();

const clearHolder = new NativeCallback(object => {
  holder = object;
  object.writeU32(0);
  event("clear");
  return object;
}, "pointer", ["pointer"], "mscdecl");

const readResource = new NativeCallback((object, path) => {
  event("read=" + yes(u32(object) === u32(holder)) + ":" +
        path.readUtf8String());
  return current.readResult & 0xff;
}, "uchar", ["pointer", "pointer"], "mscdecl");

const locateBlock = new NativeCallback(
    (object, offset, firstIndex, count) => {
      event("block=" + yes(u32(object) === 0x004aeb50) + ":" +
            hex8(offset) + ":" + hex8(firstIndex) + ":" + hex8(count));
      return u32(current.blockResult);
    }, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");

const decodeResource = new NativeCallback((object, index, output) => {
  event("decode=" + yes(u32(object) === u32(holder)) + ":" + hex8(index) +
        ":" + yes(u32(output) === u32(current.blockResult)));
  return 1;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");

const closeHolder = new NativeCallback(object => {
  event("close=" + yes(u32(object) === u32(holder)));
  return 1;
}, "uint", ["pointer"], "mscdecl");

const destroyHolder = new NativeCallback(object => {
  event("destroy=" + yes(u32(object) === u32(holder)));
  return 1;
}, "uint", ["pointer"], "mscdecl");

const readConfiguration = new NativeCallback(selector => {
  event("config-read=" + hex8(selector));
  return current.configuration & 0xff;
}, "uchar", ["uint"], "mscdecl");

const writeConfiguration = new NativeCallback((selector, value) => {
  event("config-write=" + hex8(selector) + ":" + hex2(value));
}, "void", ["uint", "uchar"], "mscdecl");

keepAlive.push(clearHolder, readResource, locateBlock, decodeResource,
               closeHolder, destroyHolder, readConfiguration,
               writeConfiguration);
Interceptor.replace(
    address(0x004032b0), makeThiscallCallbackWrapper(clearHolder, 0, 0));
Interceptor.replace(
    address(0x0041fb35), makeThiscallCallbackWrapper(readResource, 1, 1));
Interceptor.replace(
    address(0x0047fa40), makeThiscallCallbackWrapper(locateBlock, 3, 3));
Interceptor.replace(
    address(0x0041fc89), makeThiscallCallbackWrapper(decodeResource, 2, 2));
Interceptor.replace(
    address(0x004192c5), makeThiscallCallbackWrapper(closeHolder, 0, 0));
Interceptor.replace(
    address(0x004032d0), makeThiscallCallbackWrapper(destroyHolder, 0, 0));
Interceptor.replace(address(0x0041a284), readConfiguration);
Interceptor.replace(address(0x0041a1b0), writeConfiguration);
Interceptor.flush();

const target = new NativeFunction(
    address(0x0040af77), "uchar", ["pointer", "uint", "int"], "thiscall");
keepAlive.push(target);

function snapshot(vector) {
  current = vector;
  holder = null;
  events = "";
  container = Memory.alloc(12);
  container.writeByteArray(Array(12).fill(0xa5));
  container.add(4).writeU32(vector.initial);
  const result = target(container.add(4), vector.requested, vector.update);
  return "name=" + vector.name + " result=" + hex2(result) +
      " events=" + events + " container=" + bytesHex(container, 12);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
