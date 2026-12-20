const vectors = __VECTORS__;
const objectSize = 0x80;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function objectOffset(pointer) {
  const value = pointer.toUInt32();
  const base = object.toUInt32();
  if (value >= base && value < base + objectSize)
    return hex32(value - base);
  return hex32(value);
}

const destroySmall = new NativeCallback(target => {
  trace += "small=" + objectOffset(target) + ";";
  return 0;
}, "uint", ["pointer"], "thiscall");
const destroyBase = new NativeCallback(target => {
  trace += "base=" + objectOffset(target) + ";";
}, "void", ["pointer"], "thiscall");
keepAlive.push(destroySmall, destroyBase);
Interceptor.replace(address(0x0040DF90), destroySmall);
Interceptor.replace(address(0x0040E1F0), destroyBase);

const functions = {
  0x00472EF0: new NativeFunction(
      address(0x00472EF0), "void", ["pointer"], "thiscall"),
  0x00472F10: new NativeFunction(
      address(0x00472F10), "void", ["pointer"], "thiscall"),
  0x00475880: new NativeFunction(
      address(0x00475880), "void", ["pointer"], "thiscall"),
};
keepAlive.push(...Object.values(functions));

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseInt(vector.seed, 16) >>> 0;
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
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
  trace = "";
  seedObject(vector);
  const operation = functions[vector.operation];
  if (!operation) throw new Error("unsupported operation: " + vector.name);
  operation(object);
  return "name=" + vector.name + " object=" + encode() +
      " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
