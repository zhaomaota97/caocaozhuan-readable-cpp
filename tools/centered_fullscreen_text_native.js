const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let trace = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) {
  return u32(value).toString(16).padStart(8, "0");
}
function log(name, values) {
  trace += name;
  for (const value of (values || [])) trace += ":" + hex32(value);
  trace += ";";
}
function textHex(pointer) {
  if (pointer.isNull()) return "";
  let result = "";
  for (let index = 0; ; index += 1) {
    const byte = pointer.add(index).readU8();
    if (byte === 0) break;
    result += byte.toString(16).padStart(2, "0");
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

const selectSurface = new NativeCallback(surface => {
  log("surface", [surface]);
}, "void", ["int"], "mscdecl");
Interceptor.replace(address(0x47cae3), selectSurface);
keepAlive.push(selectSurface);

const retainFrame = new NativeCallback(() => {
  trace += "frame+;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x41e5db), retainFrame);
keepAlive.push(retainFrame);

const releaseFrame = new NativeCallback(() => {
  trace += "frame-;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x41e5f6), releaseFrame);
keepAlive.push(releaseFrame);

const surfaceMode = new NativeCallback(mode => {
  log("surface-mode", [mode]);
}, "void", ["uint"], "mscdecl");
Interceptor.replace(address(0x47d1ca), surfaceMode);
keepAlive.push(surfaceMode);

const lookupPalette = new NativeCallback((object, offset, firstIndex, count) => {
  log("lookup", [u32(object), offset, firstIndex, count]);
  return current.paletteAddress;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x47fa40), lookupPalette);
keepAlive.push(lookupPalette);

const expandPalette = new NativeCallback((first, count, source) => {
  log("palette", [first, count, u32(source)]);
}, "void", ["uint", "int", "pointer"], "mscdecl");
Interceptor.replace(address(0x47d38d), expandPalette);
keepAlive.push(expandPalette);

const rectangle = new NativeCallback((left, top, right, bottom, mode) => {
  log("rect", [left, top, right, bottom, mode]);
}, "void", ["int", "int", "int", "int", "int"], "mscdecl");
Interceptor.replace(address(0x47dbc3), rectangle);
keepAlive.push(rectangle);

const configure = new NativeCallback((state, color, tail) => {
  log("configure", [state, color, tail]);
}, "void", ["uint", "uint", "uint"], "mscdecl");
Interceptor.replace(address(0x47d1f1), configure);
keepAlive.push(configure);

const stringLength = new NativeCallback(text => {
  trace += "length:" + hex32(current.textLength) + ":" +
      textHex(ptr(text)) + ";";
  return current.textLength;
}, "uint", ["pointer"], "mscdecl");
Interceptor.replace(address(0x47fc5a), stringLength);
keepAlive.push(stringLength);

const setState = new NativeCallback((textLayout, value) => {
  log("state", [u32(textLayout), value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ed36), setState);
keepAlive.push(setState);

const moveText = new NativeCallback((textLayout, x, y) => {
  log("move", [u32(textLayout), x, y]);
}, "void", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x40ebd7), moveText);
keepAlive.push(moveText);

const setColor = new NativeCallback((textLayout, value) => {
  log("color", [u32(textLayout), value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ec84), setColor);
keepAlive.push(setColor);

const setTail = new NativeCallback((textLayout, value) => {
  log("tail", [u32(textLayout), value]);
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x40ecbc), setTail);
keepAlive.push(setTail);

const drawText = new NativeCallback((textLayout, text) => {
  trace += "draw:" + hex32(textLayout) + ":" + textHex(text) + ";";
}, "void", ["pointer", "pointer"], "mscdecl");
Interceptor.replace(address(0x40faa0), drawText);
keepAlive.push(drawText);

const renderCentered = new NativeFunction(
    address(0x47622d), "void", ["pointer"], "mscdecl");
const renderFixed = new NativeFunction(
    address(0x449ea4), "void", ["pointer"], "thiscall");

function snapshot(vector) {
  current = vector;
  trace = "";
  address(0x486908).writeU32(vector.width);
  address(0x48690c).writeU32(vector.height);
  const fixed = address(0x4b0758);
  fixed.writeByteArray(new Array(0x16).fill(0));
  const bytes = Array.from(vector.text, character => character.charCodeAt(0));
  fixed.writeByteArray(bytes.concat([0]));
  if (vector.function === 0x47622d) {
    renderCentered(Memory.allocUtf8String(vector.text));
  } else if (vector.function === 0x449ea4) {
    renderFixed(ptr(0x00123456));
  } else {
    throw new Error("unsupported function " + hex32(vector.function));
  }
  return "name=" + vector.name + " trace=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
