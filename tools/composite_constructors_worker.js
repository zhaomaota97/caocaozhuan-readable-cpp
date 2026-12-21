const vectors = __VECTORS__;
const objectSize = 0x2400;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function objectOffset(pointer) {
  return objectOffsetValue(pointer.toUInt32());
}
function objectOffsetValue(value) {
  const base = object.toUInt32();
  if (value >= base && value < base + objectSize)
    return hex32(value - base);
  return hex32(value);
}

const traceSubobject = new NativeCallback(target => {
  trace += "small=" + objectOffset(target) + ";";
}, "void", ["pointer"], "thiscall");
const traceWindows = new NativeCallback(target => {
  trace += "windows=" + objectOffset(target) + ";";
}, "void", ["pointer"], "thiscall");
const traceVtable = new NativeCallback(target => {
  trace += "base=" + objectOffset(target) + ";";
}, "void", ["pointer"], "thiscall");
const traceCleanup = new NativeCallback(target => {
  trace += "cleanup=" + objectOffset(target) + ";";
}, "void", ["pointer"], "thiscall");
const traceBase = new NativeCallback(target => {
  trace += "base=" + objectOffset(target) + ";";
  return 0;
}, "uint32", ["pointer"], "thiscall");
keepAlive.push(traceSubobject, traceWindows, traceVtable, traceCleanup,
               traceBase);
const traceFree = new NativeCallback(target => {
  trace += "free=" + objectOffsetValue(target >>> 0) + ";";
}, "void", ["uint32"], "mscdecl");
keepAlive.push(traceFree);
Interceptor.replace(address(0x0040E1F0), traceSubobject);
Interceptor.replace(address(0x00475790), traceWindows);
Interceptor.replace(address(0x00475830), traceVtable);
Interceptor.replace(address(0x0046E377), traceCleanup);
Interceptor.replace(address(0x00481020), traceFree);
Interceptor.replace(address(0x0040DF90), traceBase);

const functions = {
  0x00472960: new NativeFunction(
      address(0x00472960), "pointer", ["pointer"], "thiscall"),
  0x00472A50: new NativeFunction(
      address(0x00472A50), "pointer", ["pointer"], "thiscall"),
  0x00472AB0: new NativeFunction(
      address(0x00472AB0), "pointer", ["pointer"], "thiscall"),
  0x00472CB0: new NativeFunction(
      address(0x00472CB0), "pointer", ["pointer"], "thiscall"),
  0x00472F50: new NativeFunction(
      address(0x00472F50), "pointer", ["pointer"], "thiscall"),
  0x00472B80: new NativeFunction(
      address(0x00472B80), "void", ["pointer"], "thiscall"),
  0x00472DE0: new NativeFunction(
      address(0x00472DE0), "void", ["pointer"], "thiscall"),
};
functions[0x0043E3A0] = new NativeFunction(
    address(0x0043E3A0), "void", ["pointer"], "thiscall");
functions[0x0045F6B0] = new NativeFunction(
    address(0x0045F6B0), "pointer", ["pointer"], "thiscall");
functions[0x0045F720] = new NativeFunction(
    address(0x0045F720), "void", ["pointer"], "thiscall");
functions[0x004726A0] = new NativeFunction(
    address(0x004726A0), "void", ["pointer"], "thiscall");
functions[0x00472600] = new NativeFunction(
    address(0x00472600), "void", ["pointer"], "thiscall");
functions[0x004726D0] = new NativeFunction(
    address(0x004726D0), "void", ["pointer"], "thiscall");
functions[0x00472750] = new NativeFunction(
    address(0x00472750), "void", ["pointer"], "thiscall");
functions[0x00473110] = new NativeFunction(
    address(0x00473110), "pointer", ["pointer", "uint32"], "thiscall");
functions[0x004728C0] = new NativeFunction(
    address(0x004728C0), "pointer", ["pointer"], "thiscall");
functions[0x004729C0] = new NativeFunction(
    address(0x004729C0), "void", ["pointer"], "thiscall");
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
  address(0x004b68c8).writeU32(0);
  const operation = functions[vector.operation];
  if (!operation) throw new Error("unsupported operation: " + vector.name);
  let result = "void";
  if (vector.operation === 0x00472B80 || vector.operation === 0x0043E3A0 ||
      vector.operation === 0x0045F720 ||
      vector.operation === 0x00472DE0 ||
      vector.operation === 0x004726A0 || vector.operation === 0x00472600 ||
      vector.operation === 0x004726D0 || vector.operation === 0x00472750 ||
      vector.operation === 0x004729C0) {
    operation(object);
  } else {
    const returned = vector.operation === 0x00473110
        ? operation(object, vector.flags)
        : operation(object);
    result = returned.equals(object) ? "object" : "other";
  }
  const count = address(0x004b68c8).readU32();
  return "name=" + vector.name + " count=" + hex32(count) +
      " result=" + result + " object=" + encode() +
      " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
