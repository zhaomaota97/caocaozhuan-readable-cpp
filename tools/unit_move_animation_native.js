"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let record = null;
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

function install(va, callback) {
  Interceptor.replace(address(va), makeThiscallCallbackWrapper(callback, 0));
}

const identity = new NativeCallback(instance => {
  event("identity:" + (instance.equals(record) ? "record" : "bad-record"));
  return current.identity;
}, "uint", ["pointer"], "mscdecl");

const unitClass = new NativeCallback(instance => {
  event("class:" + (instance.equals(record) ? "record" : "bad-record"));
  return current.unit_class;
}, "uint8", ["pointer"], "mscdecl");

keepAlive.push(identity, unitClass);
install(0x45f670, identity);
install(0x41df70, unitClass);
Interceptor.flush();

const requiresAnimation = new NativeFunction(
    address(0x4573c1), "uint", ["pointer"], "mscdecl");
keepAlive.push(requiresAnimation);

function snapshot(vector) {
  current = vector;
  events = "";
  record = Memory.alloc(0x20);
  record.writeByteArray(new Array(0x20).fill(0));
  const result = requiresAnimation(record) >>> 0;
  return "case=" + vector.name + "|result=" + result + "|events=" + events;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
