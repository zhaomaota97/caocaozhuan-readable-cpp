const vectors = __VECTORS__;
const objectSize = 0x40;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function normalizeArgument(value) {
  const numeric = value >>> 0;
  const base = object.toUInt32();
  if (numeric >= base && numeric < base + objectSize)
    return hex32(numeric - base);
  return hex32(numeric);
}
function normalizePointer(pointer) {
  const numeric = pointer.toUInt32();
  const base = object.toUInt32();
  if (numeric >= base && numeric < base + objectSize)
    return hex32(numeric - base);
  return hex32(numeric);
}

const seek = new NativeCallback((receiver, first, second) => {
  trace += "seek=" + normalizeArgument(first) + "," + hex32(second) + ";";
  return current.firstResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
const read = new NativeCallback((receiver, first, second) => {
  trace += "read=" + normalizeArgument(first) + "," + hex32(second) + ";";
  return current.secondResult;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
keepAlive.push(seek, read);
Interceptor.replace(address(0x4191af), seek);
Interceptor.replace(address(0x419102), read);

const wrapper = new NativeFunction(
    address(0x419184), "uint",
    ["pointer", "uint", "uint", "uint"], "thiscall");
const restoreHeader = new NativeFunction(
    address(0x402805), "uint", ["pointer"], "thiscall");
const sceneFileSize = new NativeFunction(
    address(0x402f21), "uint", ["pointer"], "thiscall");
keepAlive.push(wrapper, restoreHeader, sceneFileSize);

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseInt(vector.seed, 16) >>> 0;
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
  object.add(0x20).writeU32(vector.duration >>> 0);
  if (vector.operation === 0x402f21) {
    object.add(0x24).writeU32(vector.firstResult >>> 0);
    object.add(0x28).writeU32(vector.secondResult >>> 0);
  }
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  current = vector;
  trace = "";
  seedObject(vector);
  let result = 0;
  if (vector.operation === 0x419184)
    result = wrapper(
        object, vector.duration >>> 0,
        vector.firstResult >>> 0, vector.secondResult >>> 0) >>> 0;
  else if (vector.operation === 0x402805)
    result = restoreHeader(object) >>> 0;
  else if (vector.operation === 0x402f21)
    result = sceneFileSize(object) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " object=" + encode() + " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
