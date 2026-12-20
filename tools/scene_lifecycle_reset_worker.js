const vectors = __VECTORS__;
const objectSize = 0x80;
const nestedSize = 0x140;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
const nested = Memory.alloc(nestedSize);
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function parseHex(text) { return parseInt(text, 16) >>> 0; }

const pumpMessages = new NativeCallback(() => {
  trace += "pump;";
}, "void", [], "mscdecl");
const sleep50 = new NativeCallback((milliseconds) => {
  trace += "sleep=" + (milliseconds >>> 0) + ";";
}, "void", ["uint"], "stdcall");
const getThreadExitCode = new NativeCallback((thread, exitCode) => {
  trace += "exit=" + hex32(thread.toUInt32()) + ";";
  exitCode.writeU32(0x102);
  return 1;
}, "int", ["pointer", "pointer"], "stdcall");
const releaseObject = new NativeCallback((pointer) => {
  const value = pointer.toUInt32();
  const nestedBase = nested.toUInt32();
  const objectBase = object.toUInt32();
  if (value >= nestedBase && value < nestedBase + nestedSize)
    trace += "nested=" + hex32(value - nestedBase) + ";";
  else if (value >= objectBase && value < objectBase + objectSize)
    trace += "object=" + hex32(value - objectBase) + ";";
  else
    trace += "null;";
}, "void", ["pointer"], "mscdecl");
keepAlive.push(pumpMessages, sleep50, getThreadExitCode, releaseObject);
Interceptor.replace(address(0x47eac4), pumpMessages);
Interceptor.replace(address(0x486144).readPointer(), sleep50);
Interceptor.replace(address(0x486148).readPointer(), getThreadExitCode);
Interceptor.replace(address(0x481020), releaseObject);

const reset = new NativeFunction(
    address(0x4025ae), "void", ["pointer", "pointer", "uint"], "fastcall");
const terminate = new NativeFunction(
    address(0x40269b), "void", ["pointer", "pointer"], "fastcall");
const waitThread = new NativeFunction(
    address(0x40284f), "uint", ["pointer", "pointer"], "fastcall");
keepAlive.push(reset, terminate, waitThread);

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseHex(vector.seed);
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
  object.add(8).writeU32(0);
}

function buildNested(vector) {
  const value = vector.table === "pattern" ? 0x5a : 0;
  for (let index = 0; index < nestedSize; index += 1)
    nested.add(index).writeU8(value);
  for (let index = 0; index < 0x28; index += 1) {
    let first = 0;
    let second = 0;
    if (vector.table === "pattern") {
      first = nested.add(index * 4).toUInt32();
      second = nested.add(0xa0 + index * 4).toUInt32();
    }
    nested.add(index * 4).writeU32(first);
    nested.add(0xa0 + index * 4).writeU32(second);
  }
  object.add(0xc).writeU32(
      vector.table === "pattern" ? nested.toUInt32() : 0);
}

function normalizeNested() {
  const base = nested.toUInt32();
  for (let index = 0; index < 0x28; index += 1) {
    for (const offset of [index * 4, 0xa0 + index * 4]) {
      const value = nested.add(offset).readU32();
      if (value >= base && value < base + nestedSize)
        nested.add(offset).writeU32(
            (0x80000000 | ((value - base) >>> 0)) >>> 0);
    }
  }
}

function encode(memory, size) {
  const bytes = new Uint8Array(memory.readByteArray(size));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  seedObject(vector);
  buildNested(vector);
  trace = "";
  let result = "void";
  if (vector.operation === 0x40284f)
    result = hex32(waitThread(object, ptr(0)));
  else if (vector.operation === 0x4025ae)
    reset(object, ptr(0), vector.wait >>> 0);
  else if (vector.operation === 0x40269b)
    terminate(object, ptr(0));
  normalizeNested();
  return "name=" + vector.name + " result=" + result + " object=" +
      encode(object, objectSize) + " nested=" +
      encode(nested, nestedSize) + " trace=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
