"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex16(value) {
  return (value & 0xffff).toString(16).padStart(4, "0");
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

const processStatus = new NativeCallback((scene, value) => {
  event("process:" +
        (scene.equals(address(0x492f90)) ? "scene" : "bad-scene") + ":" +
        hex16(value));
  return 0;
}, "uint", ["pointer", "uint"], "mscdecl");

const setStatus = new NativeCallback((scene, value) => {
  event("set:" +
        (scene.equals(address(0x492f90)) ? "scene" : "bad-scene") + ":" +
        hex16(value));
  return 0;
}, "uint", ["pointer", "uint"], "mscdecl");

keepAlive.push(processStatus, setStatus);
install(0x4182a4, processStatus, 1);
install(0x4181dd, setStatus, 1);
Interceptor.flush();

const dispatchUpdate = new NativeFunction(
    address(0x429733), "uint", ["uint", "uint"], "mscdecl");
keepAlive.push(dispatchUpdate);

function snapshot(vector) {
  current = vector;
  events = "";
  address(0x49efa8).writeU16(vector.sentinel);
  address(0x4abf9c).writeU32(vector.state);
  event("sentinel:" + hex16(vector.sentinel));
  if (vector.sentinel === 0) event("state:" + hex32(vector.state));
  const result = dispatchUpdate(vector.mode, vector.value) >>> 0;
  return "case=" + vector.name + "|result=" + result + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
