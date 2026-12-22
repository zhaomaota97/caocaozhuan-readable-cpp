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

const notify = new NativeCallback((state, sound, unit) => {
  event("notify:" + hex8(sound) + ":" + hex8(unit));
}, "void", ["pointer", "uint8", "uint8"], "mscdecl");

const attack = new NativeCallback((state, mode) => {
  event("attack:" + hex32(mode));
}, "void", ["pointer", "int"], "mscdecl");

const movement = new NativeCallback(() => event("movement"),
                                    "void", [], "mscdecl");
const property = new NativeCallback(() => event("property"),
                                    "void", [], "mscdecl");
const classChange = new NativeCallback(() => event("class-change"),
                                       "void", [], "mscdecl");
const slot = new NativeCallback(() => event("slot"), "void", [], "mscdecl");
const item = new NativeCallback(() => event("item"), "void", [], "mscdecl");

const decrement = new NativeCallback((record, sound) => {
  event("decrement:" + hex8(sound));
}, "void", ["pointer", "uint"], "mscdecl");

const classId = new NativeCallback(record => {
  const value = Number(record);
  if (value === 0x500010) {
    event("class:first");
    return current.first_class;
  }
  event("class:second");
  return current.second_class;
}, "uint", ["pointer"], "mscdecl");

const toggle = new NativeCallback(value => {
  event("toggle:" + hex32(value));
}, "void", ["uint"], "mscdecl");

keepAlive.push(notify, attack, movement, property, classChange, slot, item,
               decrement, classId, toggle);
install(0x41dbbc, notify, 2);
install(0x41ccdf, attack, 1);
install(0x41ce3d, movement, 0);
install(0x41cf61, property, 0);
install(0x41d080, classChange, 0);
install(0x41d3d9, slot, 0);
install(0x41d4db, item, 0);
install(0x40d955, decrement, 1);
install(0x45f670, classId, 0);
Interceptor.replace(address(0x479a01), toggle);
Interceptor.flush();

const dispatch = new NativeFunction(
    address(0x41dc43), "uint",
    ["pointer", "uint8", "uint8", "int", "int"], "thiscall");
keepAlive.push(dispatch);

function storeU32(object, offset, value) {
  object.add(offset).writeU32(value >>> 0);
}

function snapshot(vector) {
  current = vector;
  events = "";
  const object = Memory.alloc(0x30);
  object.writeByteArray(new Array(0x30).fill(0));
  object.writeU8(vector.sound);
  object.add(1).writeU8(vector.dispatch);
  storeU32(object, 4, 0x00500020);
  storeU32(object, 8, 0x00500010);
  storeU32(object, 0x1c, vector.result);
  const result = dispatch(object, vector.sound, vector.unit,
                          vector.mode, vector.restart);
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
