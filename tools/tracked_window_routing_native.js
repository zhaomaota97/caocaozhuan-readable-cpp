"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
const map = Memory.alloc(16);
const vtable = Memory.alloc(8);
const tracker = Memory.alloc(16);
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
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

const lookupTracker = new NativeCallback((mapArgument, key, output) => {
  event("lookup:" + (mapArgument.equals(map) ? "map" : "bad-map") + ":" +
        hex32(key));
  output.writePointer(tracker);
  return 1;
}, "uint", ["pointer", "uint", "pointer"], "mscdecl");

const dispatchMessage = new NativeCallback((trackerArgument, message, wparam,
                                            lparam) => {
  event("dispatch:" +
        (trackerArgument.equals(tracker) ? "tracker" : "bad-tracker") + ":" +
        hex32(message) + ":" + hex32(wparam) + ":" + hex32(lparam));
  return current.result;
}, "int", ["pointer", "uint", "uint", "uint"], "mscdecl");

const destroyTracker = new NativeCallback(trackerArgument => {
  event("destroy:" +
        (trackerArgument.equals(tracker) ? "tracker" : "bad-tracker"));
}, "void", ["pointer"], "mscdecl");

keepAlive.push(lookupTracker, dispatchMessage, destroyTracker);
const dispatchThunk = makeThiscallCallbackWrapper(dispatchMessage, 3);
vtable.writePointer(dispatchThunk);
install(0x462650, lookupTracker, 2);
install(0x4628be, destroyTracker, 0);
Interceptor.flush();

const routeMessage = new NativeFunction(
    address(0x462934), "int", ["pointer", "uint", "uint", "uint"],
    "stdcall");
keepAlive.push(routeMessage);
const window = ptr(0xa1b2c3d4);

function snapshot(vector) {
  current = vector;
  events = "";
  map.writeByteArray(new Array(16).fill(0));
  tracker.writeByteArray(new Array(16).fill(0));
  tracker.writePointer(vtable);
  tracker.add(4).writeU32(0x12345678);
  tracker.add(8).writeU32(vector.window_field);
  address(0x4b68cc).writePointer(map);
  const result = routeMessage(window, vector.message, vector.wparam,
                              vector.lparam);
  address(0x4b68cc).writePointer(ptr(0));
  return "case=" + vector.name + "|result=" + hex32(result) +
      "|window=" + hex32(tracker.add(8).readU32()) + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
