"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
const dimensions = Memory.alloc(2);
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function address32(pointer) {
  return Number(pointer.sub(moduleBase).add(0x400000)) >>> 0;
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function event(text) {
  if (events.length !== 0) events += ";";
  events += text;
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
  Interceptor.replace(
      address(va), makeThiscallCallbackWrapper(callback, argumentCount));
}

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
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      target.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

const prepareMotion = new NativeCallback(object => {
  event("prepare:" + (address32(object) === 0x004b4250 ? "geometry" : "bad"));
}, "void", ["pointer"], "mscdecl");

const setBorders = new NativeCallback((object, rectangle) => {
  event("borders:" +
        (address32(object) === 0x004b3d08 ? "condition" : "bad") + ":" +
        (address32(rectangle) === address32(current.object) + 0x38
            ? "rectangle" : "bad") + ":" +
        hex32(rectangle.readS32()) + ":" +
        hex32(rectangle.add(4).readS32()) + ":" +
        hex32(rectangle.add(8).readS32()) + ":" +
        hex32(rectangle.add(12).readS32()));
}, "void", ["pointer", "pointer"], "mscdecl");

const mapDimensions = new NativeCallback(object => {
  event("dimensions:" +
        (address32(object) === 0x004b3d08 ? "condition" : "bad"));
  return dimensions;
}, "pointer", ["pointer"], "mscdecl");

const storeOriginX = new NativeCallback((object, value) => {
  event("store-x:" +
        (address32(object) === 0x004b4250 ? "geometry" : "bad") + ":" +
        hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const storeOriginY = new NativeCallback((object, value) => {
  event("store-y:" +
        (address32(object) === 0x004b4250 ? "geometry" : "bad") + ":" +
        hex32(value));
}, "void", ["pointer", "uint"], "mscdecl");

const resetObject = new NativeCallback(object => {
  event("reset:" +
        (address32(object) === address32(current.object) ? "object" : "bad"));
}, "void", ["pointer"], "mscdecl");

const releaseCapture = new NativeCallback(() => {
  event("release-capture");
  return 1;
}, "int", [], "stdcall");

const selectSurface = new NativeCallback(surface => {
  event("select-surface:" + hex32(surface));
}, "void", ["int"], "mscdecl");

keepAlive.push(prepareMotion, setBorders, mapDimensions, storeOriginX,
               storeOriginY, resetObject, releaseCapture, selectSurface);
install(0x45461c, prepareMotion, 0);
install(0x44a842, setBorders, 1);
install(0x461c70, mapDimensions, 0);
install(0x455db9, storeOriginX, 1);
install(0x455de0, storeOriginY, 1);
install(0x460d59, resetObject, 0);
address(0x486380).writePointer(releaseCapture);
Interceptor.replace(address(0x47cae3), selectSurface);
Interceptor.flush();

const finishDrag = new NativeFunction(
    address(0x461157), "void", ["pointer"], "thiscall");
keepAlive.push(finishDrag);

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x48);
  object.writeByteArray(new Array(0x48).fill(0xa5));
  object.writeU32(vector.active);
  object.add(0x38).writeU32(vector.left);
  object.add(0x3c).writeU32(vector.top);
  object.add(0x40).writeU32(vector.right);
  object.add(0x44).writeU32(vector.bottom);
  dimensions.writeU8(vector.dimension_x);
  dimensions.add(1).writeU8(vector.dimension_y);
  current.object = object;
  finishDrag(object);
  return "case=" + vector.name + "|result=00000000|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
