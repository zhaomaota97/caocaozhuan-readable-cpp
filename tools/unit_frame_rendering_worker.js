const vectors = __VECTORS__;
const objectSize = 0x4000;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function objectOffsetValue(value) {
  const base = object.toUInt32();
  value = value >>> 0;
  if (value >= base && value < base + objectSize)
    return hex32(value - base);
  return hex32(value);
}
function objectOffset(pointer) {
  return objectOffsetValue(pointer.toUInt32());
}

const lookup = new NativeCallback((container, offset, first, count) => {
  trace += "lookup=container:" + hex32(container.toUInt32()) +
      " offset:" + hex32(offset) + " first:" + hex32(first) +
      " count:" + hex32(count) + ";";
  return object.add(0x2000);
}, "pointer", ["pointer", "uint32", "uint32", "uint32"], "thiscall");
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "draw=x:" + objectOffsetValue(x) + " y:" + hex32(y) +
      " width:" + hex32(width) + " height:" + hex32(height) +
      " bitmap:" + objectOffset(bitmap) + ";";
}, "void", ["uint32", "uint32", "uint32", "int32", "pointer"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "capture=x:" + objectOffsetValue(x) + " y:" + hex32(y) +
      " width:" + hex32(width) + " height:" + hex32(height) +
      " bitmap:" + objectOffset(bitmap) + ";";
}, "void", ["uint32", "uint32", "uint32", "int32", "pointer"], "mscdecl");
keepAlive.push(lookup, draw, capture);
Interceptor.replace(address(0x0047FA40), lookup);
Interceptor.replace(address(0x0047E09B), draw);
Interceptor.replace(address(0x0047E251), capture);

const functions = {
  0x00432E21: new NativeFunction(
      address(0x00432E21), "void", ["pointer", "uint32"], "thiscall"),
  0x00432E7D: new NativeFunction(
      address(0x00432E7D), "void", ["pointer", "uint32"], "thiscall"),
};
keepAlive.push(...Object.values(functions));

function seedObject() {
  for (let index = 0; index < objectSize; index++) {
    object.add(index).writeU8((index * 29 + 17) & 0xff);
  }
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  let text = "";
  for (let index = 0; index < bytes.length; index++)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function normalizeObjectPointer(vector) {
  const fieldOffset = (vector.index & 0xff) * 0x0c + 4;
  const value = object.add(fieldOffset).readU32();
  const base = object.toUInt32();
  if (value >= base && value < base + objectSize)
    object.add(fieldOffset).writeU32(value - base);
}

function snapshot(vector) {
  trace = "";
  seedObject();
  const lowIndex = vector.index & 0xff;
  const entryOffset = lowIndex * 0x0c;
  object.add(entryOffset + 4).writePointer(object.add(vector.pointerOffset));
  object.add(entryOffset + 8).writeU32(vector.y);
  address(0x0048C950 + lowIndex * 4).writeU32(vector.tableOffset);
  const operation = functions[vector.address];
  if (!operation) throw new Error("unsupported operation: " + vector.name);
  operation(object, vector.index);
  normalizeObjectPointer(vector);
  return "name=" + vector.name + " object=" + encode() +
      " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
