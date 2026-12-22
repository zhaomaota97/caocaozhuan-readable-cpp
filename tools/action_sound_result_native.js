"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function hex8(value) {
  return (value & 0xff).toString(16).padStart(2, "0");
}

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function event(text) {
  events += text + ";";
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

const dispatch = new NativeCallback((state, sound, unit, mode, restart) => {
  event("state:" + (state.equals(address(0x497750)) ? "1" : "0"));
  event("dispatch:" + hex8(sound) + ":" + hex8(unit) + ":" +
        hex32(mode) + ":" + hex32(restart));
  return current.result;
}, "uint", ["pointer", "uint8", "uint8", "int", "int"], "mscdecl");

const setBits = new NativeCallback((object, bits) => {
  event("bits:object:" + hex32(bits));
  object.add(0x0d).writeU8(object.add(0x0d).readU8() | (bits & 0xff));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(dispatch, setBits);
install(0x41dc43, dispatch, 4);
install(0x442718, setBits, 1);
Interceptor.flush();

const markResult = new NativeFunction(
    address(0x43dda8), "void", ["pointer", "uint8"], "thiscall");
keepAlive.push(markResult);

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x20);
  object.writeByteArray(new Array(0x20).fill(0));
  object.add(4).writeU8(vector.unit);
  object.add(0x0d).writeU8(vector.initial_bits);
  markResult(object, vector.sound);
  return "name=" + vector.name + " bits=" +
      hex8(object.add(0x0d).readU8()) + " events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
