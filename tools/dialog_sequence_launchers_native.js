"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
const instance = Memory.alloc(4);
const parent = Memory.alloc(4);
let current = null;
let currentObject = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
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

function objectIdentity(object) {
  if (currentObject === null) return "unset";
  return object.equals(currentObject) ? "ok" : "bad";
}

function identitySuffix(object, instanceArgument, parentArgument) {
  return ":object:" + objectIdentity(object) +
      ":instance:" + (instanceArgument.equals(instance) ? "ok" : "bad") +
      ":parent:" + (parentArgument.equals(parent) ? "ok" : "bad");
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

const constructPrimary = new NativeCallback(object => {
  currentObject = object;
  event("construct:primary");
  return object;
}, "pointer", ["pointer"], "mscdecl");
const openPrimary = new NativeCallback((object, instanceArgument, parentArgument) => {
  event("open:148" + identitySuffix(object, instanceArgument, parentArgument));
  return current.dialog_result;
}, "int", ["pointer", "pointer", "pointer"], "mscdecl");
const destroyPrimary = new NativeCallback(object => {
  event("destroy:primary" +
        identitySuffix(object, instance, parent));
}, "void", ["pointer"], "mscdecl");

const constructLow = new NativeCallback(object => {
  currentObject = object;
  event("construct:low-mode");
  return object;
}, "pointer", ["pointer"], "mscdecl");
const openLow = new NativeCallback((object, instanceArgument, parentArgument) => {
  event("open:147" + identitySuffix(object, instanceArgument, parentArgument));
  return current.dialog_result;
}, "int", ["pointer", "pointer", "pointer"], "mscdecl");
const destroyLow = new NativeCallback(object => {
  event("destroy:low-mode" + identitySuffix(object, instance, parent));
}, "void", ["pointer"], "mscdecl");

const constructHigh = new NativeCallback(object => {
  currentObject = object;
  event("construct:high-mode");
  return object;
}, "pointer", ["pointer"], "mscdecl");
const openHigh = new NativeCallback((object, instanceArgument, parentArgument) => {
  event("open:149" + identitySuffix(object, instanceArgument, parentArgument));
  return current.dialog_result;
}, "int", ["pointer", "pointer", "pointer"], "mscdecl");
const destroyHigh = new NativeCallback(object => {
  event("destroy:high-mode" + identitySuffix(object, instance, parent));
}, "void", ["pointer"], "mscdecl");

keepAlive.push(constructPrimary, openPrimary, destroyPrimary,
               constructLow, openLow, destroyLow,
               constructHigh, openHigh, destroyHigh);
install(0x46bfa5, constructPrimary, 0);
install(0x46c030, openPrimary, 2);
install(0x472600, destroyPrimary, 0);
install(0x46a917, constructLow, 0);
install(0x46a9cd, openLow, 2);
install(0x4726d0, destroyLow, 0);
install(0x4728c0, constructHigh, 0);
install(0x46b799, openHigh, 2);
install(0x472750, destroyHigh, 0);
Interceptor.flush();

const showPrimary = new NativeFunction(
    address(0x461cb0), "void", [], "mscdecl");
const showMode = new NativeFunction(
    address(0x461d18), "void", ["int"], "mscdecl");
keepAlive.push(showPrimary, showMode);

function snapshot(vector) {
  current = vector;
  currentObject = null;
  events = "";
  address(0x4b6a60).writePointer(instance);
  address(0x4b6a68).writePointer(parent);
  let result = 0;
  if (vector.operation === "primary") showPrimary();
  else if (vector.operation === "mode") showMode(vector.mode);
  else events = "bad-operation";
  address(0x4b6a60).writePointer(ptr(0));
  address(0x4b6a68).writePointer(ptr(0));
  return "case=" + vector.name + "|result=" +
      (result >>> 0).toString(16).padStart(8, "0") + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
