"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let iconAddress = null;
let sourceAddress = null;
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
  events += text + ";";
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  code.push(0xc2, argumentCount * 4, 0);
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

function containerName(container) {
  const value = address32(container);
  if (value === 0x004ae4c8) return "image";
  if (value === 0x004aab80) return "unit";
  return "bad";
}

const lookup = new NativeCallback((container, offset, first, count) => {
  const name = containerName(container);
  event("lookup:" + name + ":offset=" + hex32(offset) + ":first=" +
        hex32(first) + ":count=" + hex32(count));
  return name === "image" ? iconAddress : sourceAddress;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const clear = new NativeCallback((destination, value, bytes) => {
  event("clear:destination=" +
        (destination.equals(iconAddress) ? "image" : "bad") +
        ":value=" + hex32(value) + ":bytes=" + hex32(bytes));
  return destination;
}, "pointer", ["pointer", "int32", "uint"], "mscdecl");

const magnify = new NativeCallback((source, output, width, height) => {
  event("magnify:source=" + (source.equals(sourceAddress) ? "unit" : "bad") +
        ":output=" + (output.equals(iconAddress) ? "image" : "bad") +
        ":width=" + hex32(width) + ":height=" + hex32(height));
}, "void", ["pointer", "pointer", "uint", "uint"], "mscdecl");

const sound = new NativeCallback((state, value, restart) => {
  event("sound:state=" +
        (address32(state) === 0x004b69b0 ? "global" : "bad") +
        ":value=" + hex32(value) + ":restart=" + hex32(restart));
}, "void", ["pointer", "int32", "int32"], "mscdecl");

const retain = new NativeCallback(() => event("retain"), "void", [],
                                  "mscdecl");
const release = new NativeCallback(() => event("release"), "void", [],
                                   "mscdecl");

const configure = new NativeCallback((surface, color, mode) => {
  event("configure:" + hex32(surface) + ":" + hex32(color) + ":" +
        hex32(mode));
}, "void", ["uint", "uint", "uint"], "mscdecl");

const surfaceDraw = new NativeCallback((x, y, width, height, pixels) => {
  event("surface-draw:x=" + hex32(x) + ":y=" + hex32(y));
}, "void", ["int32", "int32", "uint", "int32", "pointer"], "mscdecl");

const copy = new NativeCallback((source, destination, bytes) => {
  event("copy:bytes=" + hex32(bytes));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

keepAlive.push(lookup, clear, magnify, sound, retain, release, configure,
               surfaceDraw, copy);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x480b30), clear);
Interceptor.replace(address(0x430a76), magnify);
install(0x47467a, sound, 2);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x41e5f6), release);
Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x47e09b), surfaceDraw);
Interceptor.replace(address(0x47fcfd), copy);
Interceptor.flush();

const drawEmpty = new NativeFunction(
    address(0x443d8d), "void", ["pointer", "pointer", "pointer"], "thiscall");
const drawVariantZero = new NativeFunction(
    address(0x443ce6), "void", ["pointer", "pointer", "pointer"], "thiscall");
const drawVariantEleven = new NativeFunction(
    address(0x444243), "void", ["pointer", "pointer", "pointer"], "thiscall");
keepAlive.push(drawEmpty, drawVariantZero, drawVariantEleven);

function snapshot(vector) {
  events = "";
  const receiver = Memory.alloc(0x84);
  const header = Memory.alloc(0x28);
  const overlay = Memory.alloc(0x28);
  receiver.writeByteArray(new Array(0x84).fill(0xa5));
  header.writeByteArray(new Array(0x28).fill(0xa5));
  overlay.writeByteArray(new Array(0x28).fill(0xa5));
  receiver.add(0x80).writeU32(vector.receiver_y);
  header.add(0x20).writeU32(vector.bitmap_x);
  header.add(0x0d).writeU8(vector.unit);
  iconAddress = Memory.alloc(0x4000);
  iconAddress.writeByteArray(new Array(0x4000).fill(0xa5));
  sourceAddress = ptr("0x10004000");

  if (vector.function === "43D8D") {
    drawEmpty(receiver, header, overlay);
  } else if (vector.function === "43CE6") {
    drawVariantZero(receiver, header, overlay);
  } else {
    drawVariantEleven(receiver, header, overlay);
  }
  iconAddress = null;
  sourceAddress = null;
  return "case=" + vector.name + "|result=00000000|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack + "\nevents=" + events});
}
