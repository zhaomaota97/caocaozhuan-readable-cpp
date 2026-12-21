const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x2000);
const position = Memory.alloc(2);
const image = Memory.alloc(1);
const texture = Memory.alloc(1);
const recordFormat = Memory.alloc(1);
const playerFormat = Memory.alloc(1);
const commandFormat = Memory.alloc(1);
const cursor = Memory.alloc(0x4a);
const unitNames = Memory.alloc(0x400);
keepAlive.push(object, position, image, texture, recordFormat, playerFormat,
               commandFormat, cursor, unitNames);
let current = null;
let trace = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function makeThiscallCallbackWrapper(
    callback, stackArgumentCount, cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51);
  const callOffset = code.length;
  code.push(0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursorWriter =>
      cursorWriter.writeByteArray(code));
  stub.add(callOffset + 1).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  keepAlive.push(stub);
  return stub;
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
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const imported = moduleBase.add((thunk & 0x7fffffff) + 2)
            .readUtf8String();
        replacement = imported === "sndPlaySoundA" ? noSound : noMci;
      }
      table.add(index * 4).writePointer(replacement);
    }
  }
}

function inSet(value, values) { return values.includes(value & 0xff) ? 1 : 0; }

const actionCode = new NativeCallback(_position => {
  trace += "unit:" + (current.unit & 0xff) + ";";
  return current.unit & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const prepare = new NativeCallback(_object => {
  trace += "prepare;";
}, "void", ["pointer"], "mscdecl");
const region = new NativeCallback((_object, x, y, width, height) => {
  trace += "region:" + (x & 0xff) + ":" + (y & 0xff) + ":" +
      (width >>> 0) + ":" + (height >>> 0) + ";";
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const probeImage = new NativeCallback(_container => {
  trace += "image;";
  return image;
}, "pointer", ["pointer"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, _bitmap) => {
  trace += "capture:" + x + ":" + y + ":" + (width >>> 0) + ":" + height + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const resolve = new NativeCallback((_object, point) => {
  trace += "cursor:" + point.readU8() + ":" + point.add(1).readU8() + ";";
}, "void", ["pointer", "pointer"], "mscdecl");
const retain = new NativeCallback(() => { trace += "retain;"; },
                                  "void", [], "mscdecl");
const release = new NativeCallback(() => { trace += "release;"; },
                                   "void", [], "mscdecl");
const pump = new NativeCallback(() => { trace += "pump;"; },
                                "void", [], "mscdecl");
const configure = new NativeCallback((_object, x, y, width, height) => {
  trace += "configure:" + (x & 0xff) + ":" + (y & 0xff) + ":" +
      (width >>> 0) + ":" + (height >>> 0) + ";";
}, "void", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const bitmap = new NativeCallback((x, y, width, height, _pixels, state) => {
  trace += "bitmap:" + x + ":" + y + ":" + (width >>> 0) + ":" + height +
      ":" + (state >>> 0) + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const setText = new NativeCallback((_object, value) => {
  trace += "text-set:" + (value >>> 0) + ";";
}, "void", ["pointer", "uint"], "mscdecl");
const moveText = new NativeCallback((_object, x, y) => {
  trace += "text-move:" + (x >>> 0) + ":" + (y >>> 0) + ";";
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const drawText = new NativeCallback((_surface, format) => {
  if (format.equals(address(0x48e360))) trace += "text:record;";
  else if (format.equals(address(0x48e364))) trace += "text:player;";
  else if (format.equals(address(0x48e370))) trace += "text:command;";
  else trace += "text:other;";
}, "void", ["pointer", "pointer", "pointer"], "mscdecl");
const typeRange = new NativeCallback(value => {
  value &= 0xff;
  const result = value >= 0x12 && value <= 0x16 ? 1 : 0;
  trace += "type:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const commandType = new NativeCallback(value => {
  const result = inSet(value, [5, 6, 0x0b, 0x0c, 0x0e, 0x0f, 0x11,
                               0x19, 0x1a, 0x1b, 0x1c, 0x1d]);
  trace += "command:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const firstRange = new NativeCallback(value => {
  value &= 0xff;
  const result = inSet(value, [0, 1, 2, 8, 0x10, 0x12, 0x13, 0x14,
                               0x15, 0x16, 0x17, 0x18]);
  trace += "first:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const editable = new NativeCallback(value => {
  const byte = value & 0xff;
  const result = (byte >= 7 && byte <= 10) || byte === 13 ? 1 : 0;
  trace += "editable:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const selection = new NativeCallback(value => {
  const byte = value & 0xff;
  const result = byte >= 3 && byte <= 4 ? 1 : 0;
  trace += "selection:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const fourthRange = new NativeCallback(value => {
  value &= 0xff;
  const result = inSet(value, [0, 1, 3, 4, 7, 8, 9, 10, 13]);
  trace += "fourth:" + result + ";";
  return result;
}, "uint", ["uint"], "mscdecl");
const lookup = new NativeCallback((_container, offset, _first, _count) => {
  trace += "lookup:" + (offset >>> 0) + ";";
  return texture;
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const copy = new NativeCallback((_source, destination, count) => {
  trace += "copy:" + (count >>> 0) + ";";
  const bytes = [];
  for (let index = 0; index < (count >>> 0); index += 1) bytes.push(0x5a);
  destination.writeByteArray(bytes);
}, "void", ["pointer", "pointer", "uint"], "mscdecl");
const grayscale = new NativeCallback((_pixels, width, height) => {
  trace += "gray:" + width + ":" + height + ";";
}, "void", ["pointer", "int", "int"], "mscdecl");
const scroll = new NativeCallback(_object => { trace += "scroll;"; },
                                  "void", ["pointer"], "mscdecl");
const storeState = new NativeCallback((target, value) => {
  trace += "state:" + (value >>> 0) + ";";
  target.add(0x1b78).writeU32(value >>> 0);
}, "void", ["pointer", "uint"], "mscdecl");
const refreshState = new NativeCallback(_object => {
  trace += "refresh-state;";
}, "void", ["pointer"], "mscdecl");

const prepareWrapper = makeThiscallCallbackWrapper(prepare, 0, 0);
const regionWrapper = makeThiscallCallbackWrapper(region, 4, 4);
const probeWrapper = makeThiscallCallbackWrapper(probeImage, 0, 0);
const resolveWrapper = makeThiscallCallbackWrapper(resolve, 1, 1);
const configureWrapper = makeThiscallCallbackWrapper(configure, 4, 4);
const setTextWrapper = makeThiscallCallbackWrapper(setText, 1, 1);
const moveTextWrapper = makeThiscallCallbackWrapper(moveText, 2, 2);
const lookupWrapper = makeThiscallCallbackWrapper(lookup, 3, 3);
const scrollWrapper = makeThiscallCallbackWrapper(scroll, 0, 0);
const storeStateWrapper = makeThiscallCallbackWrapper(storeState, 1, 1);
const refreshStateWrapper = makeThiscallCallbackWrapper(refreshState, 0, 0);
keepAlive.push(actionCode, prepare, region, probeImage, capture, resolve,
               retain, release, pump, configure, bitmap, setText, moveText,
               drawText, typeRange, commandType, firstRange, editable,
               selection, fourthRange, lookup, copy, grayscale, scroll,
               storeState, refreshState, prepareWrapper, regionWrapper,
               probeWrapper, resolveWrapper, configureWrapper, setTextWrapper,
               moveTextWrapper, lookupWrapper, scrollWrapper,
               storeStateWrapper, refreshStateWrapper);

muteNativeAudioImports();
Interceptor.replace(address(0x435991), actionCode);
Interceptor.replace(address(0x45461c), prepareWrapper);
Interceptor.replace(address(0x45218f), regionWrapper);
Interceptor.replace(address(0x40e090), probeWrapper);
Interceptor.replace(address(0x47e251), capture);
Interceptor.replace(address(0x4544d3), resolveWrapper);
Interceptor.replace(address(0x41e5db), retain);
Interceptor.replace(address(0x453c17), configureWrapper);
Interceptor.replace(address(0x451913), bitmap);
Interceptor.replace(address(0x40ed36), setTextWrapper);
Interceptor.replace(address(0x40ec84), setTextWrapper);
Interceptor.replace(address(0x40ecbc), setTextWrapper);
Interceptor.replace(address(0x40ebd7), moveTextWrapper);
Interceptor.replace(address(0x40faa0), drawText);
Interceptor.replace(address(0x435182), typeRange);
Interceptor.replace(address(0x455c3a), commandType);
Interceptor.replace(address(0x420ab6), firstRange);
Interceptor.replace(address(0x420b17), editable);
Interceptor.replace(address(0x420b98), selection);
Interceptor.replace(address(0x420b42), fourthRange);
Interceptor.replace(address(0x47fa40), lookupWrapper);
Interceptor.replace(address(0x47fcfd), copy);
Interceptor.replace(address(0x43087a), grayscale);
Interceptor.replace(address(0x42c600), pump);
Interceptor.replace(address(0x455cb2), scrollWrapper);
Interceptor.replace(address(0x453e81), storeStateWrapper);
Interceptor.replace(address(0x453e32), refreshStateWrapper);
Interceptor.replace(address(0x41e5f6), release);

const renderHover = new NativeFunction(
    address(0x45576d), "void", ["pointer", "pointer", "int"], "thiscall");
keepAlive.push(renderHover);
Interceptor.flush();

function snapshot(vector) {
  current = vector;
  trace = "";
  object.writeByteArray(new Array(0x2000).fill(0));
  object.add(0x04).writeU32(vector.originX >>> 0);
  object.add(0x08).writeU32(vector.originY >>> 0);
  object.add(0x14).writeU32(vector.extent >>> 0);
  object.add(0x3c).writeU32(vector.baseX >>> 0);
  object.add(0x40).writeU32(vector.baseY >>> 0);
  position.writeU8(vector.positionX & 0xff);
  position.add(1).writeU8(vector.positionY & 0xff);
  for (let index = 0; index < 256; index += 1)
    unitNames.add(index * 4).writeU32((0x10000000 + index * 0x10) >>> 0);
  image.writeU8(0x6a);
  texture.writeU8(0x7b);
  recordFormat.writeU8(1);
  playerFormat.writeU8(2);
  commandFormat.writeU8(3);
  try {
    renderHover(object, position, vector.scrollInteraction | 0);
  } catch (error) {
    throw new Error(vector.name + ": " + error + " trace=" + trace);
  }
  return "name=" + vector.name + " trace=" + trace;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
