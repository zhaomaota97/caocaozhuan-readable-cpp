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

function definitionIndex(pointer) {
  return Number(pointer.sub(address(0x4a1140))) / 0x19 & 0xff;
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

const active = new NativeCallback(record => {
  event("active:" + hex8(definitionIndex(record)) + ":" +
        hex8(current.active));
  return current.active;
}, "uint", ["pointer"], "mscdecl");

const formatLabel = new NativeCallback((output, unit) => {
  event("format:" + hex32(unit));
  output.writeU8(0x55);
  output.add(1).writeU8(0x30 | (unit >>> 4 & 0x0f));
  output.add(2).writeU8(0x30 | (unit & 0x0f));
  output.add(3).writeU8(0);
}, "void", ["pointer", "int"], "mscdecl");

keepAlive.push(active, formatLabel);
Interceptor.replace(address(0x40c76e),
                    makeThiscallCallbackWrapper(active, 0));
Interceptor.replace(address(0x461ef3), formatLabel);
Interceptor.flush();

const formatActionLabel = new NativeFunction(
    address(0x462174), "void", ["pointer", "int"], "mscdecl");
keepAlive.push(formatActionLabel);

function snapshot(vector) {
  current = vector;
  events = "";
  const output = Memory.alloc(32);
  output.writeByteArray(new Array(32).fill(0xa5));
  formatActionLabel(output, vector.unit);
  const text = [];
  for (let index = 0; index < 32; index += 1) {
    const value = output.add(index).readU8();
    if (value === 0) break;
    text.push(hex8(value));
  }
  return "name=" + vector.name + " events=" + events + "text=" + text.join("");
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
