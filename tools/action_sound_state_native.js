"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(va) {
  return moduleBase.add(va - 0x400000);
}

function virtualAddress(pointer) {
  return pointer.sub(moduleBase).add(0x400000);
}

function address32(pointer) {
  return Number(virtualAddress(pointer)) >>> 0;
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

const definitionCode = new NativeCallback(record => {
  const relative = address32(record) - 0x4a1140;
  const index = Math.floor(relative / 0x19) & 0xff;
  event("definition:" + hex8(index) + ":" +
        hex8(current.definition_code));
  return current.definition_code;
}, "uint8", ["pointer"], "mscdecl");

const actionClass = new NativeCallback(record => {
  const relative = address32(record) - 0x4b2c50;
  const index = Math.floor(relative / 0x24) >>> 0;
  event("class:" + hex32(index) + ":" + hex32(current.action_class));
  return current.action_class;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(definitionCode, actionClass);
install(0x409540, definitionCode, 0);
install(0x45f670, actionClass, 0);
Interceptor.flush();

const initialize = new NativeFunction(
    address(0x41dbbc), "void", ["pointer", "uint8", "uint8"], "thiscall");
keepAlive.push(initialize);

function snapshot(vector) {
  current = vector;
  events = "";
  const state = Memory.alloc(0x20);
  state.writeByteArray(new Array(0x20).fill(0xa5));
  initialize(state, vector.sound, vector.unit);
  return "name=" + vector.name +
      " sound=" + hex8(state.readU8()) +
      " code=" + hex8(state.add(1).readU8()) +
      " unit=" + hex8(state.add(2).readU8()) +
      " unit_record=" + hex32(address32(state.add(4).readPointer())) +
      " action_record=" + hex32(address32(state.add(0x0c).readPointer())) +
      " definition=" + hex32(address32(state.add(0x14).readPointer())) +
      " c18=" + hex8(state.add(0x18).readU8()) +
      " c1c=" + hex32(state.add(0x1c).readU32()) +
      " events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
