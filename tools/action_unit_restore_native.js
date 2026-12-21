const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const unitBase = 0x004b2c50;
const unitStride = 0x24;
const mapBase = 0x004b4250;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(text) { events += text + ";"; }

function makeThiscallCallbackWrapper(callback, stackArgumentCount,
                                     cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, stackArgumentCount,
                                  cleanupArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9);
  if (cleanupArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, cleanupArgumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function unitIndex(pointer) {
  const value = pointer.toUInt32();
  if (value < unitBase || value >= unitBase + 0x73 * unitStride)
    return 0xffffffff;
  const delta = value - unitBase;
  return delta % unitStride === 0 ? delta / unitStride : 0xffffffff;
}

function label(pointer) {
  const index = unitIndex(pointer);
  if (index !== 0xffffffff) return "unit:" + hex8(index);
  const value = pointer.toUInt32();
  if (value === mapBase) return "map";
  if (current !== null && pointer.equals(current.text)) return "text";
  if (current !== null && pointer.equals(current.coordinatePointer))
    return "coordinate";
  return hex32(value);
}

function textPrefix() {
  let result = "";
  for (let index = 0; index < 8; index += 1)
    result += hex8(current.text.add(index).readU8());
  return result;
}

const actionIndexCallback = new NativeCallback(record => {
  const index = unitIndex(record);
  const result = index === current.matchIndex ? current.actionIndex :
      (0xdead0000 | index) >>> 0;
  event("action-index:unit=" + hex8(index) + ":result=" + hex32(result));
  return result;
}, "uint", ["pointer"], "mscdecl");
const stateCallback = new NativeCallback(record => {
  event("state:" + label(record) + ":result=" + hex8(current.state));
  return current.state & 0xff;
}, "uchar", ["pointer"], "mscdecl");
const coordinateCallback = new NativeCallback(record => {
  event("coordinate:" + label(record) + ":result=" +
        label(current.coordinatePointer));
  return current.coordinatePointer;
}, "pointer", ["pointer"], "mscdecl");
const originCallback = new NativeCallback((object, x, y) => {
  event("origin:" + label(object) + ":x=" + hex8(x) + ":y=" + hex8(y));
}, "void", ["pointer", "uint", "uint"], "mscdecl");
const maskCallback = new NativeCallback((record, mask) => {
  const result = (current.mask & mask) === mask ? 1 : 0;
  event("mask:" + label(record) + ":mask=" + hex8(mask) + ":result=" +
        hex32(result));
  return result;
}, "uint", ["pointer", "uint"], "mscdecl");
const clearBitsCallback = new NativeCallback((record, mask) => {
  const before = current.mask;
  current.mask = (current.mask & ~mask) & 0xff;
  event("clear-bits:" + label(record) + ":mask=" + hex8(mask) +
        ":before=" + hex8(before) + ":after=" + hex8(current.mask));
}, "void", ["pointer", "uint"], "mscdecl");
const setBitsCallback = new NativeCallback((record, mask) => {
  const before = current.mask;
  current.mask = (current.mask | mask) & 0xff;
  event("set-bits:" + label(record) + ":mask=" + hex8(mask) +
        ":before=" + hex8(before) + ":after=" + hex8(current.mask));
}, "void", ["pointer", "uint"], "mscdecl");
const refreshCallback = new NativeCallback(object => {
  event("refresh:" + label(object));
}, "void", ["pointer"], "mscdecl");
const waitCallback = new NativeCallback(() => {
  event("wait");
}, "void", [], "mscdecl");
const displayCallback = new NativeCallback((text, actionIndex, mode) => {
  event("display:text=" + label(text) + ":prefix=" + textPrefix() +
        ":index=" + hex32(actionIndex) + ":mode=" + hex32(mode));
  return 0x12345678;
}, "uint", ["pointer", "uint", "uint"], "mscdecl");

Interceptor.replace(address(0x45f670),
                    makeThiscallCallbackWrapper(actionIndexCallback, 0, 0));
Interceptor.replace(address(0x418c90),
                    makeThiscallCallbackWrapper(stateCallback, 0, 0));
Interceptor.replace(address(0x403360),
                    makeThiscallCallbackWrapper(coordinateCallback, 0, 0));
Interceptor.replace(address(0x45503f),
                    makeThiscallCallbackWrapper(originCallback, 2, 2));
Interceptor.replace(address(0x425af0),
                    makeThiscallCallbackWrapper(maskCallback, 1, 1));
Interceptor.replace(address(0x406690),
                    makeThiscallCallbackWrapper(clearBitsCallback, 1, 1));
Interceptor.replace(address(0x453b13),
                    makeThiscallCallbackWrapper(refreshCallback, 0, 0));
Interceptor.replace(address(0x42c557),
                    makeCdeclCallbackWrapper(waitCallback, 0, 0));
Interceptor.replace(address(0x42d5f1),
                    makeCdeclCallbackWrapper(displayCallback, 3, 0));
Interceptor.replace(address(0x442718),
                    makeThiscallCallbackWrapper(setBitsCallback, 1, 1));
Interceptor.replace(address(0x43fcc9),
                    makeThiscallCallbackWrapper(refreshCallback, 0, 0));

const callRestoreUnit = new NativeFunction(
    address(0x45965d), "void", ["pointer", "uint"], "mscdecl");
keepAlive.push(callRestoreUnit);
Interceptor.flush();

function snapshot(vector) {
  const text = Memory.alloc(32);
  for (let index = 0; index < 32; index += 1)
    text.add(index).writeU8((vector.textSeed + index * 7) & 0xff);
  const coordinatePointer = Memory.alloc(2);
  coordinatePointer.writeU16(vector.coordinate & 0xffff);
  current = Object.assign({}, vector, {
    text: text,
    coordinatePointer: coordinatePointer,
    mask: vector.maskValue & 0xff,
  });
  events = "";
  try {
    callRestoreUnit(text, vector.actionIndex);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  return "name=" + vector.name + " events=" + events + "mask=" +
      hex8(current.mask);
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error && error.stack || error)});
}
