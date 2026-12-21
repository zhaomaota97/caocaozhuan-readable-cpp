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
    if (current.resource !== null && pointer.equals(current.resource))
      return "resource";
    if (current.relative !== null && pointer.equals(current.relative))
      return "relative";
    if (pointer.equals(current.animationZero)) return "animation0";
    if (pointer.equals(current.animation900)) return "animation900";
    if (pointer.equals(current.animation6900)) return "animation6900";
    if (pointer.equals(current.sprite3600)) return "sprite3600";
    if (pointer.equals(current.sprite5100)) return "sprite5100";
  }
  const value = pointer.toUInt32();
  if (value === 0x004b4250) return "map";
  if (value === 0x004b69b0) return "sound";
  if (value === 0x004b1b18) return "timing";
  return hex32(value);
}

muteNativeAudioImports();

const tileOriginCallback = new NativeCallback(coordinates => {
  const objectHigh = current.object.toUInt32() >>> 16;
  event("tile-origin:coordinate=" + hex32(coordinates & 0xffff) +
        ":object-high=" + hex32((coordinates >>> 16) === objectHigh ? 1 : 0) +
        ":result=" + hex64(current.origin));
  return current.origin;
}, "uint64", ["uint"], "mscdecl");
const relativeTileCallback = new NativeCallback((output, packed) => {
  output.writeU16(current.relativeValue & 0xffff);
  current.relative = output;
  event("relative-tile:packed=" + hex32(packed) + ":result=" +
        hex32(output.readU16()));
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");
const actionIconCallback = new NativeCallback((record, unitClass) => {
  event("action-icon:" + label(record) + ":class=" + hex8(unitClass) +
        ":result=" + hex8(current.actionIcon));
  return current.actionIcon & 0xff;
}, "uchar", ["pointer", "uint"], "mscdecl");
const resetResourceCallback = new NativeCallback(resource => {
  current.resource = resource;
  resource.writeU32(0x5a5a5a5a);
  event("reset-resource:" + label(resource));
}, "void", ["pointer"], "mscdecl");
const destroyResourceCallback = new NativeCallback(resource => {
  event("destroy-resource:" + label(resource));
  return 0x11223344;
}, "uint", ["pointer"], "mscdecl");
const refreshCallback = new NativeCallback(object => {
  event("refresh-map:" + label(object));
  return 0xaabbccdd;
}, "uint", ["pointer"], "mscdecl");
const refreshActionCallback = new NativeCallback(object => {
  event("refresh-action-map:" + label(object));
}, "void", ["pointer"], "mscdecl");
const deadlineCallback = new NativeCallback((timing, amount) => {
  event("deadline:" + label(timing) + ":amount=" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const waitCallback = new NativeCallback(() => {
  event("wait");
}, "void", [], "mscdecl");
const forwardedRefreshCallback = new NativeCallback(object => {
  event("refresh-forwarded-map:" + label(object));
  return 0x55667788;
}, "uint", ["pointer"], "mscdecl");
const openResourceCallback = new NativeCallback((resource, path) => {
  event("open-resource:" + label(resource) + ":path=" + path.readUtf8String());
  return 1;
}, "int", ["pointer", "pointer"], "mscdecl");
const lookupCallback = new NativeCallback((object, offset, first, count) => {
  let container = "animation";
  let result;
  if (object.toUInt32() === 0x004ae4c8) {
    result = offset === 0 ? current.animationZero :
        (offset === 0x900 ? current.animation900 : current.animation6900);
  } else {
    container = "sprite";
    result = offset >= 0x5100 && (offset - 0x5100) % 0x6300 === 0 ?
        current.sprite5100 : current.sprite3600;
  }
  event("lookup:" + container + ":offset=" + hex32(offset) + ":first=" +
        hex32(first) + ":count=" + hex32(count) + ":result=" + label(result));
  return result;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const decodeCallback = new NativeCallback((resource, index, output) => {
  event("decode:" + label(resource) + ":index=" + hex32(index) +
        ":output=" + label(output));
  return 0x1234;
}, "uint", ["pointer", "int", "pointer"], "mscdecl");
const closeResourceCallback = new NativeCallback(resource => {
  event("close-resource:" + label(resource));
  return 0x5678;
}, "uint", ["pointer"], "mscdecl");
const soundCallback = new NativeCallback((state, sound, restart) => {
  event("sound:" + label(state) + ":sound=" + hex32(sound) +
        ":restart=" + hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const retainCallback = new NativeCallback(() => {
  event("retain");
}, "void", [], "mscdecl");
const releaseCallback = new NativeCallback(() => {
  event("release");
}, "void", [], "mscdecl");
const drawTileCallback = new NativeCallback((x, y) => {
  event("draw-tile:x=" + hex32(x) + ":y=" + hex32(y));
}, "void", ["int", "int"], "mscdecl");
const renderCallback = new NativeCallback(
    (x, y, width, height, unitClass, pixels) => {
  event("render:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
        hex32(width) + ":height=" + hex32(height) + ":class=" +
        hex8(unitClass) + ":pixels=" + label(pixels));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");
const copyCallback = new NativeCallback((destination, source, bytes) => {
  event("copy:source=" + label(source) + ":destination=" +
        label(destination) + ":bytes=" + hex32(bytes));
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const setBitsCallback = new NativeCallback((object, bits) => {
  const value = object.add(0x0d).readU8();
  object.add(0x0d).writeU8(value | (bits & 0xff));
  event("set-bits:" + label(object) + ":bits=" + hex8(bits));
}, "void", ["pointer", "uint"], "mscdecl");
const clearBitsCallback = new NativeCallback((object, bits) => {
  const value = object.add(0x0d).readU8();
  object.add(0x0d).writeU8(value & ~(bits & 0xff));
  event("clear-bits:" + label(object) + ":bits=" + hex8(bits));
}, "void", ["pointer", "uint"], "mscdecl");
const tintCallback = new NativeCallback((pixels, width, height, tint) => {
  event("tint:pixels=" + label(pixels) + ":width=" + hex32(width) +
        ":height=" + hex32(height) + ":tint=" + hex8(tint));
}, "void", ["pointer", "int", "int", "uint"], "mscdecl");
const captureCallback = new NativeCallback((x, y, width, height, bitmap) => {
  event("capture:x=" + hex32(x) + ":y=" + hex32(y) + ":width=" +
        hex32(width) + ":height=" + hex32(height) + ":bitmap=" +
        label(bitmap));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const blendCallback = new NativeCallback(
    (width, height, mask, source, destination, amount, mode, palette, factor) => {
  event("blend:width=" + hex32(width) + ":height=" + hex32(height) +
        ":mask=" + label(mask) + ":source=" + label(source) +
        ":destination=" + label(destination) + ":amount=" + hex8(amount) +
        ":mode=" + hex32(mode) + ":palette=" + label(palette) +
        ":factor=" + hex8(factor));
}, "void", ["int", "int", "pointer", "pointer", "pointer", "uint", "int",
            "pointer", "uint"], "mscdecl");

Interceptor.replace(address(0x44fa7e),
                    makeCdeclCallbackWrapper(tileOriginCallback, 1, 0));
Interceptor.replace(address(0x44fa1f),
                    makeCdeclCallbackWrapper(relativeTileCallback, 2, 0));
Interceptor.replace(address(0x43fc48),
                    makeThiscallCallbackWrapper(actionIconCallback, 1, 1));
Interceptor.replace(address(0x4032b0),
                    makeThiscallCallbackWrapper(resetResourceCallback, 0, 0));
Interceptor.replace(address(0x4032d0),
                    makeThiscallCallbackWrapper(destroyResourceCallback, 0, 0));
Interceptor.replace(address(0x442ae4),
                    makeThiscallCallbackWrapper(refreshCallback, 0, 0));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallCallbackWrapper(refreshActionCallback, 0, 0));
Interceptor.replace(address(0x403340),
                    makeThiscallCallbackWrapper(deadlineCallback, 1, 1));
Interceptor.replace(address(0x42c4e0),
                    makeCdeclCallbackWrapper(waitCallback, 0, 0));
Interceptor.replace(address(0x442abb),
                    makeThiscallCallbackWrapper(forwardedRefreshCallback, 0, 0));
Interceptor.replace(address(0x41fb35),
                    makeThiscallCallbackWrapper(openResourceCallback, 1, 1));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookupCallback, 3, 3));
Interceptor.replace(address(0x41fc89),
                    makeThiscallCallbackWrapper(decodeCallback, 2, 2));
Interceptor.replace(address(0x4192c5),
                    makeThiscallCallbackWrapper(closeResourceCallback, 0, 0));
Interceptor.replace(address(0x47467a),
                    makeThiscallCallbackWrapper(soundCallback, 2, 2));
Interceptor.replace(address(0x41e5db),
                    makeCdeclCallbackWrapper(retainCallback, 0, 0));
Interceptor.replace(address(0x4036f9),
                    makeCdeclCallbackWrapper(drawTileCallback, 2, 0));
Interceptor.replace(address(0x45137c),
                    makeCdeclCallbackWrapper(renderCallback, 6, 0));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclCallbackWrapper(releaseCallback, 0, 0));
Interceptor.replace(address(0x47fcfd),
                    makeCdeclCallbackWrapper(copyCallback, 3, 0));
Interceptor.replace(address(0x442718),
                    makeThiscallCallbackWrapper(setBitsCallback, 1, 1));
Interceptor.replace(address(0x406690),
                    makeThiscallCallbackWrapper(clearBitsCallback, 1, 1));
Interceptor.replace(address(0x4303c0),
                    makeCdeclCallbackWrapper(tintCallback, 4, 0));
Interceptor.replace(address(0x47e251),
                    makeCdeclCallbackWrapper(captureCallback, 5, 0));
Interceptor.replace(address(0x42fd5a),
                    makeCdeclCallbackWrapper(blendCallback, 9, 0));

const callForm = new NativeFunction(
    address(0x4419b6), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(callForm);
Interceptor.flush();

function snapshot(vector) {
  const object = Memory.alloc(32);
  object.writeByteArray(new Array(32).fill(0xcc));
  object.add(4).writeU8(vector.selectedClass & 0xff);
  object.add(6).writeU8(vector.coordinateX & 0xff);
  object.add(7).writeU8(vector.coordinateY & 0xff);
  object.add(0x0d).writeU8(vector.bitInitial & 0xff);
  current = Object.assign({}, vector, {
    object: object,
    resource: null,
    relative: null,
    animationZero: Memory.alloc(0x1000),
    animation900: Memory.alloc(0x1000),
    animation6900: Memory.alloc(0x1000),
    sprite3600: Memory.alloc(0x1000),
    sprite5100: Memory.alloc(0x1000),
    origin: (BigInt(vector.originHigh) << 32n) | BigInt(vector.originLow),
  });
  events = "";
  try {
    callForm(object, vector.mode);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + " events=" + events + "object=" +
      Array.from(new Uint8Array(object.readByteArray(32)),
                 byte => hex8(byte)).join("");
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
