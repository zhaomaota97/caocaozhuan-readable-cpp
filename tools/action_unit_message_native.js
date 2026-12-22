"use strict";

const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let sourceBlock = null;
let outputBlock = null;
const keepAlive = [];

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

function unitIndex(pointer) {
  return Number(pointer.sub(address(0x4a1b68))) / 0x48 & 0xff;
}

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function installThiscall(va, callback, argumentCount) {
  Interceptor.replace(
      address(va), makeThiscallCallbackWrapper(callback, argumentCount));
}

const classByte = new NativeCallback(record => {
  event("class:" + hex8(unitIndex(record)) + ":" +
        hex8(current.class_value));
  return current.class_value;
}, "uint8", ["pointer"], "mscdecl");

const randomModulo = new NativeCallback(limit => {
  event("random:" + hex32(limit));
  return current.random_value;
}, "uint", ["uint"], "mscdecl");

const loadRecord = new NativeCallback((destination, index) => {
  event("record:" + hex32(index));
  destination.writeByteArray(sourceBlock.readByteArray(sourceBlockSize));
}, "void", ["pointer", "uint"], "mscdecl");

keepAlive.push(classByte, randomModulo, loadRecord);
installThiscall(0x40dfd0, classByte, 0);
Interceptor.replace(address(0x47fb13), randomModulo);
Interceptor.replace(address(0x40bf56), loadRecord);
Interceptor.flush();

const formatMessage = new NativeFunction(
    address(0x40c02f), "void", ["pointer", "int"], "mscdecl");
keepAlive.push(formatMessage);

let sourceBlockSize = 0;

function decodeHex(text) {
  const result = [];
  for (let index = 0; index + 1 < text.length; index += 2)
    result.push(parseInt(text.slice(index, index + 2), 16));
  return result;
}

function snapshot(vector) {
  current = vector;
  events = "";
  const payload = decodeHex(vector.payload);
  sourceBlockSize = 0xcc;
  sourceBlock = Memory.alloc(sourceBlockSize);
  sourceBlock.writeByteArray(new Array(sourceBlockSize).fill(0));
  if (payload.length) sourceBlock.writeByteArray(payload);
  outputBlock = Memory.alloc(0x400);
  outputBlock.writeByteArray(new Array(0x400).fill(0xa5));
  formatMessage(outputBlock, vector.unit);

  const output = [];
  for (let index = 0; index < 0x400; index += 1) {
    const value = outputBlock.add(index).readU8();
    if (value === 0) break;
    output.push(hex8(value));
  }
  return "name=" + vector.name + " events=" + events + "text=" +
      output.join("");
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
