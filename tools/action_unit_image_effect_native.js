const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function hex64(value) { return value.toString(16).padStart(16, "0"); }
function event(text) { events += text + ";"; }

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
  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== "winmm.dll" && dllName !== "koeicda.dll") continue;
    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const table = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      if ((thunk & 0x80000000) !== 0) continue;
      const name = moduleBase.add(thunk + 2).readUtf8String().toLowerCase();
      const replacement = name.startsWith("mci") ? noMci :
          (name.includes("sound") ? noSound : noAudio);
      Memory.protect(table.add(index * 4), 4, "rw-");
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount,
                                  cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function label(pointer) {
  if (pointer === null || pointer.isNull()) return "null";
  if (current !== null) {
    if (pointer.equals(current.object)) return "object";
    if (pointer.equals(current.recordA)) return "record-a";
    if (pointer.equals(current.recordB)) return "record-b";
    if (current.resource !== null && pointer.equals(current.resource))
      return "resource";
    if (pointer.equals(current.image0)) return "image0";
    if (pointer.equals(current.image900)) return "image900";
    if (pointer.equals(current.image6900)) return "image6900";
    if (pointer.equals(current.image7200)) return "image7200";
    if (pointer.equals(current.image8d00)) return "image8d00";
    if (pointer.equals(current.sprite)) return "sprite";
  }
  const value = pointer.toUInt32();
  if (value === 0x004ae4c8) return "image-container";
  if (value === 0x004aab80) return "sprite-container";
  if (value === 0x004917b0) return "effect-scene";
  if (value === 0x004b69b0) return "sound";
  if (value === 0x004b1b18) return "timing";
  return hex32(value);
}

muteNativeAudioImports();

const resetCallback = new NativeCallback(resource => {
  current.resource = resource;
  event("reset:" + label(resource));
}, "void", ["pointer"], "mscdecl");
const openCallback = new NativeCallback((resource, path) => {
  event("open:" + label(resource) + ":path=" + path.readUtf8String());
  return 1;
}, "int", ["pointer", "pointer"], "mscdecl");
const decodeCallback = new NativeCallback((resource, index, output) => {
  event("decode:" + label(resource) + ":index=" + hex32(index) +
        ":output=" + label(output));
  return 1;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");
const closeCallback = new NativeCallback(resource => {
  event("close:" + label(resource));
  return 1;
}, "uint", ["pointer"], "mscdecl");
const lookupCallback = new NativeCallback((container, offset, first, count) => {
  let result;
  if (container.toUInt32() === 0x004aab80) result = current.sprite;
  else if (offset === 0) result = current.image0;
  else if (offset === 0x900) result = current.image900;
  else if (offset === 0x6900) result = current.image6900;
  else if (offset === 0x7200) result = current.image7200;
  else if (offset === 0x8d00) result = current.image8d00;
  else result = ptr(0);
  event("lookup:container=" + label(container) + ":offset=" + hex32(offset) +
        ":first=" + hex32(first) + ":count=" + hex32(count) + ":result=" +
        label(result));
  return result;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const iconCallback = new NativeCallback((record, unitClass) => {
  event("icon:" + label(record) + ":class=" + hex8(unitClass) + ":result=" +
        hex8(current.actionIcon));
  return current.actionIcon & 0xff;
}, "uchar", ["pointer", "uint"], "mscdecl");
const coordinatesCallback = new NativeCallback(record => {
  const result = record.add(6);
  event("coordinates:" + label(record) + ":value=" + hex8(result.readU8()) +
        hex8(result.add(1).readU8()));
  return result;
}, "pointer", ["pointer"], "mscdecl");
const originCallback = new NativeCallback(coordinate => {
  const value = coordinate & 0xffff;
  const result = value === (current.coordinateA & 0xffff)
      ? current.originA : current.originB;
  event("origin:coordinate=" + hex32(value) + ":result=" + hex64(result));
  return result;
}, "uint64", ["uint"], "mscdecl");
const relativeCallback = new NativeCallback((output, packed) => {
  const value = current.relativeIndex++ === 0
      ? current.relativeA : current.relativeB;
  output.writeU16(value & 0xffff);
  event("relative:coordinate=" + hex32(packed & 0xffff) + ":result=" +
        hex32(output.readU16()));
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");
const copyPrefixCallback = new NativeCallback((destination, source) => {
  destination.writeU8(source.readU8());
  destination.add(1).writeU8(source.add(1).readU8());
  event("copy-prefix:value=" + hex8(destination.readU8()) +
        hex8(destination.add(1).readU8()));
  return destination;
}, "pointer", ["pointer", "pointer"], "mscdecl");
const refreshCallback = new NativeCallback(record => {
  event("refresh:" + label(record));
}, "void", ["pointer"], "mscdecl");
const retainCallback = new NativeCallback(() => event("retain"),
                                           "void", [], "mscdecl");
const releaseCallback = new NativeCallback(() => event("release"),
                                            "void", [], "mscdecl");
const drawTileCallback = new NativeCallback((x, y) => {
  event("draw-tile:x=" + hex32(x) + ":y=" + hex32(y));
}, "void", ["int", "int"], "mscdecl");
const renderCallback = new NativeCallback(
    (x, y, width, height, unitClass, pixels) => {
  event("render:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":class=" + hex8(unitClass) +
        ":pixels=" + label(pixels));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");
const captureCallback = new NativeCallback((x, y, width, height, bitmap) => {
  event("capture:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":bitmap=" + label(bitmap));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const blendCallback = new NativeCallback(
    (width, height, mask, source, destination, amount, mode, palette, factor) => {
  event("blend:width=" + hex32(width) + ":height=" + hex32(height) + ":mask=" +
        label(mask) + ":source=" + label(source) + ":destination=" +
        label(destination) + ":amount=" + hex8(amount) + ":mode=" +
        hex32(mode) + ":palette=" + label(palette) + ":factor=" + hex8(factor));
}, "void", ["int", "int", "pointer", "pointer", "pointer", "uint", "int",
            "pointer", "uint"], "mscdecl");
const offsetCallback = new NativeCallback(
    (x, y, width, height, bitmap, state) => {
  event("offset:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":bitmap=" + label(bitmap) + ":state=" +
        hex32(state));
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const deadlineCallback = new NativeCallback((timing, amount) => {
  event("deadline:" + label(timing) + ":amount=" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const waitCallback = new NativeCallback(() => event("wait"),
                                         "void", [], "mscdecl");
const soundCallback = new NativeCallback((state, sound, restart) => {
  event("sound:" + label(state) + ":sound=" + hex32(sound) + ":restart=" +
        hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const loadCallback = new NativeCallback((scene, path, index, output, limit) => {
  event("load:" + label(scene) + ":path=" + path.readUtf8String() + ":index=" +
        hex8(index) + ":output=" + label(ptr(output)) + ":limit=" +
        hex32(limit));
  return 1;
}, "uint", ["pointer", "pointer", "uint", "uint", "uint"], "mscdecl");
const addCallback = new NativeCallback((scene, unit) => {
  event("add:" + label(scene) + ":unit=" + hex8(unit));
  return 1;
}, "uchar", ["pointer", "uint"], "mscdecl");
const presentCallback = new NativeCallback((scene, context, finalize) => {
  event("present:" + label(scene) + ":context=" + hex32(context) + ":finalize=" +
        hex32(finalize));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const destroyCallback = new NativeCallback(scene => {
  event("destroy:" + label(scene));
}, "void", ["pointer"], "mscdecl");

Interceptor.replace(address(0x4032b0),
                    makeThiscallCallbackWrapper(resetCallback, 0, 0));
Interceptor.replace(address(0x4032d0),
                    makeThiscallCallbackWrapper(resetCallback, 0, 0));
Interceptor.replace(address(0x41fb35),
                    makeThiscallCallbackWrapper(openCallback, 1, 1));
Interceptor.replace(address(0x41fc89),
                    makeThiscallCallbackWrapper(decodeCallback, 2, 2));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeCallback, 0, 0));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookupCallback, 3, 3));
Interceptor.replace(address(0x43fc48),
                    makeThiscallCallbackWrapper(iconCallback, 1, 1));
Interceptor.replace(address(0x403360),
                    makeThiscallCallbackWrapper(coordinatesCallback, 0, 0));
Interceptor.replace(address(0x44fa7e),
                    makeCdeclCallbackWrapper(originCallback, 1, 0));
Interceptor.replace(address(0x44fa1f),
                    makeCdeclCallbackWrapper(relativeCallback, 2, 0));
Interceptor.replace(address(0x4065a0),
                    makeThiscallCallbackWrapper(copyPrefixCallback, 1, 1));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallCallbackWrapper(refreshCallback, 0, 0));
Interceptor.replace(address(0x41e5db),
                    makeCdeclCallbackWrapper(retainCallback, 0, 0));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclCallbackWrapper(releaseCallback, 0, 0));
Interceptor.replace(address(0x4036f9),
                    makeCdeclCallbackWrapper(drawTileCallback, 2, 0));
Interceptor.replace(address(0x45137c),
                    makeCdeclCallbackWrapper(renderCallback, 6, 0));
Interceptor.replace(address(0x47e251),
                    makeCdeclCallbackWrapper(captureCallback, 5, 0));
Interceptor.replace(address(0x42fd5a),
                    makeCdeclCallbackWrapper(blendCallback, 9, 0));
Interceptor.replace(address(0x451913),
                    makeCdeclCallbackWrapper(offsetCallback, 6, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(deadlineCallback, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclCallbackWrapper(waitCallback, 0, 0));
Interceptor.replace(address(0x47467a),
                    makeThiscallCallbackWrapper(soundCallback, 2, 2));
Interceptor.replace(address(0x4014f8),
                    makeThiscallCallbackWrapper(loadCallback, 4, 4));
Interceptor.replace(address(0x401e3c),
                    makeThiscallCallbackWrapper(addCallback, 1, 1));
Interceptor.replace(address(0x401e5c),
                    makeThiscallCallbackWrapper(presentCallback, 2, 2));
Interceptor.replace(address(0x4016ab),
                    makeThiscallCallbackWrapper(destroyCallback, 0, 0));

const invoke = new NativeFunction(
    address(0x41c762), "void", ["pointer", "uchar"], "thiscall");
keepAlive.push(invoke);
Interceptor.flush();

function snapshot(vector) {
  const object = Memory.alloc(0x20);
  object.writeByteArray(new Array(0x20).fill(0xcc));
  const recordA = Memory.alloc(16);
  const recordB = Memory.alloc(16);
  recordA.writeByteArray(new Array(16).fill(0xaa));
  recordB.writeByteArray(new Array(16).fill(0xbb));
  recordA.add(6).writeU16(vector.coordinateA & 0xffff);
  recordB.add(6).writeU16(vector.coordinateB & 0xffff);
  object.add(4).writePointer(recordA);
  object.add(8).writePointer(recordB);
  object.add(0).writeU8(vector.itemImage & 0xff);
  object.add(2).writeU8(vector.actionClass & 0xff);
  object.add(3).writeU8(vector.appendedUnit & 0xff);
  current = Object.assign({}, vector, {
    object: object,
    recordA: recordA,
    recordB: recordB,
    resource: null,
    image0: Memory.alloc(0x1000),
    image900: Memory.alloc(0x1000),
    image6900: Memory.alloc(0x1000),
    image7200: Memory.alloc(0x1000),
    image8d00: Memory.alloc(0x1000),
    sprite: Memory.alloc(0x1000),
    relativeIndex: 0,
    originA: (BigInt(vector.originAHigh) << 32n) | BigInt(vector.originALow),
    originB: (BigInt(vector.originBHigh) << 32n) | BigInt(vector.originBLow),
  });
  events = "";
  try {
    invoke(object, vector.effect & 0xff);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  object.add(4).writeByteArray(new Array(8).fill(0));
  return "name=" + vector.name + " events=" + events + "object=" +
      Array.from(new Uint8Array(object.readByteArray(0x20)),
                 byte => hex8(byte)).join("");
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
