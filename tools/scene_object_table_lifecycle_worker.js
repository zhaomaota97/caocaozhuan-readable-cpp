const vectors = __VECTORS__;
const objectSize = 0x140;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function parseHex(text) { return parseInt(text, 16) >>> 0; }
function objectOffset(pointer) {
  const value = pointer.toUInt32();
  const base = object.toUInt32();
  if (value === 0) return "null";
  if (value >= base && value < base + objectSize)
    return "offset=" + hex32(value - base);
  return "raw=" + hex32(value);
}

const releaseObject = new NativeCallback((pointer) => {
  trace += objectOffset(pointer) + ";";
}, "void", ["pointer"], "mscdecl");
keepAlive.push(releaseObject);
Interceptor.replace(address(0x481020), releaseObject);

const functions = {
  0x403470: new NativeFunction(
      address(0x403470), "pointer", ["pointer", "pointer"], "fastcall"),
  0x4034b0: new NativeFunction(
      address(0x4034b0), "void", ["pointer", "pointer"], "fastcall"),
  0x4032f0: new NativeFunction(
      address(0x4032f0), "pointer", ["pointer", "pointer", "uint"], "fastcall"),
};
keepAlive.push(...Object.values(functions));

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseHex(vector.seed);
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
}

function buildTables(vector) {
  for (let index = 0; index < 0x28; index += 1) {
    let first = 0;
    let second = 0;
    if (vector.table === "pattern") {
      first = object.add(index * 4).toUInt32();
      second = object.add(0xa0 + index * 4).toUInt32();
    } else if (vector.table === "duplicates") {
      first = object.add(4).toUInt32();
      second = object.add(0xb0).toUInt32();
    }
    object.add(index * 4).writeU32(first);
    object.add(0xa0 + index * 4).writeU32(second);
  }
}

function normalizeTables() {
  const base = object.toUInt32();
  for (let index = 0; index < 0x28; index += 1) {
    for (const offset of [index * 4, 0xa0 + index * 4]) {
      const value = object.add(offset).readU32();
      if (value >= base && value < base + objectSize)
        object.add(offset).writeU32(
            (0x80000000 | ((value - base) >>> 0)) >>> 0);
    }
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
  seedObject(vector);
  buildTables(vector);
  trace = "";
  let result = "void";
  if (vector.operation === 0x403470) {
    const returned = functions[0x403470](object, ptr(0));
    result = returned.equals(object) ? "object" : "null";
  } else if (vector.operation === 0x4034b0) {
    functions[0x4034b0](object, ptr(0));
  } else if (vector.operation === 0x4032f0) {
    const returned = functions[0x4032f0](
        object, ptr(0), vector.flag >>> 0);
    result = returned.equals(object) ? "object" : "null";
  }
  normalizeTables();
  return "name=" + vector.name + " result=" + result +
      " buffer=" + encode() + " trace=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
