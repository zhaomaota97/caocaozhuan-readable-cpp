const vectors = __VECTORS__;
const objectSize = 0x80;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let current = null;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function normalizePointer(pointer) {
  const numeric = pointer.toUInt32();
  const base = object.toUInt32();
  if (numeric >= base && numeric < base + objectSize)
    return hex32(numeric - base);
  return hex32(numeric);
}

const openFile = new NativeCallback((file, path, mode) => {
  trace += "open=handle:" + normalizePointer(file) +
      ",path:" + normalizePointer(path) +
      ",mode:" + hex32(mode >>> 0) + ";";
  return current.openResult;
}, "uint", ["pointer", "pointer", "uint"], "thiscall");
Interceptor.replace(address(0x418f5c), openFile);

const createThread = new NativeCallback(
    (security, stackSize, startAddress, parameter, flags, threadId) => {
      trace += "thread=start:" + normalizePointer(startAddress) +
          ",parameter:" + normalizePointer(parameter) +
          ",flags:" + hex32(flags >>> 0) + ";";
      return ptr(current.threadHandle >>> 0);
    }, "pointer",
    ["pointer", "uint", "pointer", "pointer", "uint", "pointer"], "stdcall");
Interceptor.replace(address(0x48613c).readPointer(), createThread);

const setThreadPriority = new NativeCallback((thread, priority) => {
  trace += "priority=handle:" + normalizePointer(thread) +
      ",value:" + hex32(priority >>> 0) + ";";
  return 1;
}, "int", ["pointer", "int"], "stdcall");
Interceptor.replace(address(0x486134).readPointer(), setThreadPriority);
keepAlive.push(openFile, createThread, setThreadPriority);

const start = new NativeFunction(
    address(0x402f7f), "uint",
    ["pointer", "pointer", "uint", "uint"], "thiscall");
keepAlive.push(start);

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseInt(vector.seed, 16) >>> 0;
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
  for (let offset = 0; offset < 0x10; offset += 4)
    object.add(offset).writeU32(0);
  object.add(0x68).writeByteArray([0x53, 0x43, 0x45, 0x4e, 0x45, 0x2e, 0x44, 0x41]);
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
  const result = start(
      object, object.add(0x68), vector.first >>> 0,
      vector.second >>> 0) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " object=" + encode() + " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
