"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let bitmapAddress = null;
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

function hexPointer(pointer) {
  return hex32(pointer.toUInt32());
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

function resourcePointer(offset) {
  return ptr("0x10000000").add(offset);
}

const configure = new NativeCallback((surface, color, mode) => {
  event("configure:" + hex32(surface) + ":" + hex32(color) + ":" +
        hex32(mode));
}, "void", ["uint", "uint", "uint"], "mscdecl");

const lookup = new NativeCallback((container, offset, first, count) => {
  event("lookup:container=" +
        (address32(container) === 0x004ae4c8 ? "image" : "bad") +
        ":offset=" + hex32(offset) + ":first=" + hex32(first) +
        ":count=" + hex32(count));
  return resourcePointer(offset);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");

const draw = new NativeCallback((x, y, width, height, pixels) => {
  event("draw:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
        hex32(width) + ":height=" + hex32(height) + ":pixels=" +
        (bitmapAddress !== null && pixels.equals(bitmapAddress)
             ? "image" : hexPointer(pixels)));
}, "void", ["int32", "int32", "uint", "int32", "pointer"], "mscdecl");

const copy = new NativeCallback((source, destination, bytes) => {
  event("copy:source=" +
        (bitmapAddress !== null && source.equals(bitmapAddress)
             ? "image" : "bad") +
        ":destination=" + hexPointer(destination) + ":bytes=" + hex32(bytes));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

keepAlive.push(configure, lookup, draw, copy);
Interceptor.replace(address(0x47d1f1), configure);
install(0x47fa40, lookup, 3);
Interceptor.replace(address(0x47e09b), draw);
Interceptor.replace(address(0x47fcfd), copy);
Interceptor.flush();

const drawDialogBitmap = new NativeFunction(
    address(0x443aed), "void", ["pointer", "pointer", "uint"], "thiscall");
const blitClampedBitmap = new NativeFunction(
    address(0x443c1d), "void",
    ["pointer", "int32", "int32", "uint", "int32", "pointer", "pointer"],
    "thiscall");
keepAlive.push(drawDialogBitmap, blitClampedBitmap);

function snapshot(vector) {
  current = vector;
  events = "";
  const receiver = Memory.alloc(0x84);
  receiver.writeByteArray(new Array(0x84).fill(0xa5));
  receiver.add(0x78).writeU32(vector.receiver_min);
  receiver.add(0x7c).writeU32(vector.receiver_max);
  receiver.add(0x80).writeU32(vector.receiver_y);

  let header = null;
  if (vector.function === "43C1D" || vector.bitmap_present !== 0) {
    header = Memory.alloc(0x28);
    header.writeByteArray(new Array(0x28).fill(0xa5));
    header.add(0x0c).writeU8(
        vector.bitmap_ff !== 0 ? 0xff : vector.bitmap_kind);
    header.add(0x20).writeU32(vector.bitmap_x);
    header.add(0x24).writeU32(vector.bitmap_extent);
  }
  const image = Memory.alloc(0x4000);
  image.writeByteArray(new Array(0x4000).fill(0xa5));
  bitmapAddress = image;
  const headerArgument = header === null ? ptr("0x0") : header;
  if (vector.function === "43AED") {
    drawDialogBitmap(receiver, headerArgument, vector.include_backdrop);
  } else {
    blitClampedBitmap(receiver, vector.x, vector.y, vector.width,
                      vector.height, image, header);
  }
  bitmapAddress = null;
  return "case=" + vector.name + "|result=00000000|events=" + events +
      "|bitmap-width=" + hex32(header !== null ? header.add(0x24).readU32() : 0);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack + "\nevents=" + events});
}
