const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let object = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function hex8(value) {
  return ((value >>> 0) & 0xff).toString(16).padStart(2, "0");
}
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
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
      if ((thunk & 0x80000000) !== 0) continue;
      const importedName = moduleBase.add((thunk & 0x7fffffff) + 2)
          .readUtf8String().toLowerCase();
      const replacement = importedName.startsWith("mci") ? noMci :
          (importedName.includes("sound") ? noSound : noAudio);
      target.add(index * 4).writePointer(replacement);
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

muteNativeAudioImports();

const subtract = new NativeCallback((first, second) => {
  event("subtract:" + hex8(first) + ":" + hex8(second));
  first &= 0xff;
  second &= 0xff;
  return second < first ? first - second : 0;
}, "uint8", ["uint", "uint"], "mscdecl");
const render = new NativeCallback(value => {
  event("render:" + hex8(value));
}, "void", ["uint"], "mscdecl");
const wait = new NativeCallback((timing, amount) => {
  const matches = timing.equals(address(0x4b1b18));
  event("wait:" + (matches ? "timing" : "other") + ":" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const window = new NativeCallback((windowObject, selector, mode) => {
  event("window:" + hex32(windowObject.toUInt32()) + ":" +
        hex32(selector) + ":" + hex32(mode));
}, "void", ["pointer", "uint", "int"], "mscdecl");
const pump = new NativeCallback(() => {
  event("pump");
}, "void", [], "mscdecl");
keepAlive.push(subtract, render, wait, window, pump);

Interceptor.replace(address(0x47fad0), subtract);
Interceptor.replace(address(0x476715), render);
Interceptor.replace(
    address(0x403340), makeThiscallCallbackWrapper(wait, 1, 1));
Interceptor.replace(
    address(0x476029), makeThiscallCallbackWrapper(window, 2, 2));
Interceptor.replace(address(0x42c4e0), pump);
Interceptor.flush();

const animate = new NativeFunction(
    address(0x40d2a9), "void", ["pointer", "uint8"], "thiscall");
const animateDecrease = new NativeFunction(
    address(0x40d3ae), "void", ["pointer", "uint8"], "thiscall");
keepAlive.push(animate, animateDecrease);

function run(vector) {
  current = vector;
  events = "";
  object = Memory.alloc(0x20);
  object.writeByteArray(Array(0x20).fill(0xa5));
  object.add(0x12).writeU8(vector.current & 0xff);
  if (vector.operation === "increase") {
    animate(object, vector.delta & 0xff);
  } else if (vector.operation === "decrease") {
    animateDecrease(object, vector.delta & 0xff);
  } else {
    throw new Error("unknown loyalty gauge operation: " + vector.operation);
  }
  return "name=" + vector.name + " current=" +
      hex8(object.add(0x12).readU8()) + " events=" + events;
}

try {
  send({done: true, rows: vectors.map(run)});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
