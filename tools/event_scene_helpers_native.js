const vectors = __VECTORS__;
const iat = __IAT__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const thiscallStubs = Memory.alloc(Process.pageSize);
let thiscallStubSlot = 0;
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
function byteList(pointer, count) {
  let text = "";
  for (let index = 0; index < count; index += 1) {
    text += pointer.add(index).readU8().toString(16).padStart(2, "0");
  }
  return text;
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

const formatMcall = new NativeCallback((output, format, index) => {
  const template = byteList(output, 11);
  const name = "MCALL" + String(index).padStart(2, "0") + ".E5";
  output.writeUtf8String(name + "\0");
  events += "format:" + template + ":" + hex32(index) + ":" + name + ";";
  return name.length;
}, "int", ["pointer", "pointer", "uint"], "mscdecl");
replaceIat("wsprintfA", formatMcall);
keepAlive.push(formatMcall);

const lookupPalette = new NativeCallback((container, offset, first, count) => {
  events += "palette:" + hex32(container) + ":" + hex32(offset) + ":" +
      hex32(first) + ":" + hex32(count) + ":" + hex32(current.palette) + ";";
  return current.palette;
}, "uint", ["pointer", "uint", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x47fa40), lookupPalette);
keepAlive.push(lookupPalette);

const loadScene = new NativeCallback((scene, path, palette, limit) => {
  events += "scene:" + hex32(scene) + ":" + path.readUtf8String() + ":" +
      hex32(palette) + ":" + hex32(limit) + ":" +
      hex32(current.load_result) + ";";
  return current.load_result;
}, "uint", ["pointer", "pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x402f7f), loadScene);
keepAlive.push(loadScene);

const renderScene = new NativeCallback((scene, centerX, centerY) => {
  events += "render:" + hex32(scene) + ":" + hex32(centerX) + ":" +
      hex32(centerY) + ";";
}, "void", ["pointer", "int", "int"], "thiscall");
Interceptor.replace(address(0x403014), renderScene);
keepAlive.push(renderScene);

const setDeadline = new NativeCallback((timing, amount) => {
  events += "deadline:" + hex32(timing) + ":" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x403340), setDeadline);
keepAlive.push(setDeadline);

const pump = new NativeCallback(() => {
  events += "pump;";
}, "void", [], "mscdecl");
Interceptor.replace(address(0x42c4e0), pump);
keepAlive.push(pump);

function makeThiscallStub(target, argumentCount) {
  const code = thiscallStubs.add(thiscallStubSlot * 64);
  thiscallStubSlot += 1;
  const bytes = [0x55, 0x8b, 0xec];
  for (let index = argumentCount; index >= 1; index -= 1) {
    bytes.push(0xff, 0x75, 8 + index * 4);
  }
  bytes.push(0x8b, 0x4d, 0x08);
  const callOffset = bytes.length;
  bytes.push(0xe8, 0x00, 0x00, 0x00, 0x00, 0x5d, 0xc3);
  const targetOffset = target.sub(code.add(callOffset + 5)).toInt32();
  bytes[callOffset + 1] = targetOffset & 0xff;
  bytes[callOffset + 2] = (targetOffset >>> 8) & 0xff;
  bytes[callOffset + 3] = (targetOffset >>> 16) & 0xff;
  bytes[callOffset + 4] = (targetOffset >>> 24) & 0xff;
  Memory.patchCode(code, bytes.length,
                   writable => writable.writeByteArray(bytes));
  const argumentTypes = new Array(argumentCount + 1).fill("pointer");
  return new NativeFunction(code, "uint", argumentTypes, "mscdecl");
}

const loadEventScene = makeThiscallStub(address(0x4217ff), 1);
const conditionalEventSceneRaw = makeThiscallStub(address(0x4218a9), 3);

function conditionalEventScene(receiver, centerX, centerY, mode) {
  conditionalEventSceneRaw(receiver, centerX, centerY, mode);
}

function snapshot(vector) {
  current = vector;
  events = "";
  let result = 0;
  switch (vector.function) {
    case 0x004217ff:
      events += "entry:load:" + hex32(vector.request) + ";";
      result = loadEventScene(ptr(0), ptr(vector.request));
      break;
    case 0x004218a9:
      events += "entry:conditional:" + hex32(vector.request) + ":" +
          hex32(vector.center_x) + ":" + hex32(vector.center_y) + ";";
      conditionalEventScene(ptr(0), ptr(vector.center_x | 0),
                            ptr(vector.center_y | 0), ptr(vector.request));
      break;
    default:
      events += "invalid;";
      break;
  }
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      events;
}

send({rows: vectors.map(snapshot), done: true});
