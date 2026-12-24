const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) & 0xff).toString(16).padStart(2, "0");
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function original(value) {
  return (u32(value) - u32(moduleBase) + 0x400000) >>> 0;
}
function tag(value) {
  if (value !== null && value.equals(current.state)) return "object";
  return hex32(original(value));
}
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
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === "winmm.dll") {
        const name = moduleBase.add((thunk & 0x7fffffff) + 2).
            readUtf8String();
        replacement = name === "sndPlaySoundA" ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function makeThiscallWrapper(callback, argumentCount) {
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
  keepAlive.push(stub, callback);
  return stub;
}
function installThis(va, callback, argumentCount) {
  Interceptor.replace(address(va),
      makeThiscallWrapper(callback, argumentCount));
}

const directionIndex = new NativeCallback((object, requested) => {
  const value = current.vector.direction_result;
  event("direction-index:" + hex32(original(object)) + ":" +
        hex32(requested) + ":" + hex8(value));
  return value;
}, "uint8", ["pointer", "uint"], "mscdecl");
const currentDirection = new NativeCallback(object => {
  const value = current.vector.current_direction;
  event("current-direction:" + hex32(original(object)) + ":" + hex8(value));
  return value;
}, "uint8", ["pointer"], "mscdecl");
const prepareVisual = new NativeCallback(object => {
  event("prepare-visual:" + tag(object));
}, "void", ["pointer"], "mscdecl");
const resourceHandle = new NativeCallback((object, offset, firstIndex,
                                           count) => {
  const value = current.vector.resource_handle | 0;
  event("resource-handle:" + hex32(original(object)) + ":" + hex32(offset) +
        ":" + hex32(firstIndex) + ":" + hex32(count) + ":" + hex32(value));
  return value;
}, "int", ["pointer", "uint", "uint", "uint"], "mscdecl");
const loadResource = new NativeCallback((scene, path, index, output, limit) => {
  event("load-resource:" + hex32(original(scene)) + ":" + hex32(path) + ":" +
        hex32(index) + ":" + hex32(output) + ":" + hex32(limit));
  return 0;
}, "uint", ["pointer", "uint", "uint", "uint", "uint"], "mscdecl");
const addRecord = new NativeCallback((scene, id) => {
  const value = current.vector.record_ready;
  event("add-record:" + hex32(original(scene)) + ":" + hex8(id) + ":" +
        hex8(value));
  return value;
}, "uint8", ["pointer", "uint"], "mscdecl");
const renderScene = new NativeCallback((scene, contextValue,
                                        finalizePresentation) => {
  event("render-scene:" + hex32(original(scene)) + ":" +
        hex32(contextValue) + ":" + hex32(finalizePresentation));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const destroyScene = new NativeCallback(scene => {
  event("destroy-scene:" + hex32(original(scene)));
}, "void", ["pointer"], "mscdecl");
const playSound = new NativeCallback((state, sound, restart) => {
  event("play-sound:" + hex32(original(state)) + ":" + hex32(sound) + ":" +
        hex32(restart));
}, "void", ["pointer", "int", "int"], "mscdecl");
const setDeadline = new NativeCallback((deadline, amount) => {
  event("deadline:" + hex32(original(deadline)) + ":" + hex32(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const waitForTiming = new NativeCallback(() => {
  event("wait");
}, "void", [], "mscdecl");
const updateWeather = new NativeCallback((state, requested) => {
  event("weather:" + hex32(original(state)) + ":" + hex8(requested));
}, "void", ["pointer", "uint"], "mscdecl");
const effectScore = new NativeCallback((object, candidate) => {
  event("effect:" + tag(object) + ":" + hex8(candidate));
  return current.vector.effect >>> 0;
}, "uint", ["pointer", "uint"], "mscdecl");
const conditionWeight = new NativeCallback(object => {
  event("condition:" + tag(object));
  return current.vector.condition >>> 0;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(directionIndex, currentDirection, prepareVisual, resourceHandle,
               loadResource, addRecord, renderScene, destroyScene, playSound,
               setDeadline, waitForTiming, updateWeather, effectScore,
               conditionWeight);
installThis(0x44a1f9, directionIndex, 1);
installThis(0x41c2b0, currentDirection, 0);
installThis(0x4214bf, prepareVisual, 0);
installThis(0x47fa40, resourceHandle, 3);
installThis(0x4014f8, loadResource, 4);
installThis(0x401e3c, addRecord, 1);
installThis(0x401e5c, renderScene, 2);
installThis(0x4016ab, destroyScene, 0);
installThis(0x47467a, playSound, 2);
installThis(0x403340, setDeadline, 1);
Interceptor.replace(address(0x42c4e0), waitForTiming);
installThis(0x449f91, updateWeather, 1);
installThis(0x420efb, effectScore, 1);
installThis(0x42128b, conditionWeight, 0);
Interceptor.flush();
muteNativeAudioImports();

const initializeDisplay = new NativeFunction(
    address(0x423b2f), "void", ["pointer"], "thiscall");
keepAlive.push(initializeDisplay);

function run(vector) {
  const state = Memory.alloc(0x4b4);
  state.writeByteArray(new Uint8Array(0x4b4).fill(0xa5));
  state.writeU8(vector.action);
  state.add(1).writeU8(vector.source);
  state.add(0x84).writeU32(0xcccccccc);
  state.add(0x255).writeU8(0xee);
  state.add(0x2d0).writeU32(0xdddddddd);
  state.add(0x2d4).writeU32(0xbbbbbbbb);
  state.add(0x4ac).writeU32(0x99999999);
  current = {vector, state};
  events = "";
  initializeDisplay(state);
  return "name=" + vector.name + " events=" + events +
      "state:display=" + hex32(state.add(0x84).readU32()) +
      " class=" + hex8(state.add(0x255).readU8()) +
      " effect=" + hex32(state.add(0x2d0).readU32()) +
      " condition=" + hex32(state.add(0x2d4).readU32()) +
      " enabled=" + hex32(state.add(0x4ac).readU32());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "|" + events});
}
