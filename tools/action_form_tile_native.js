const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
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

function makeCdeclCallbackWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, stackArgumentCount * 4, 0xc9, 0xc3);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + stackArgumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

const cameraXCallback = new NativeCallback(() => {
  event("camera-x:result=" + hex32(current.cameraX));
  return current.cameraX;
}, "uint", [], "mscdecl");
const cameraYCallback = new NativeCallback(() => {
  event("camera-y:result=" + hex32(current.cameraY));
  return current.cameraY;
}, "uint", [], "mscdecl");
const lookupCallback = new NativeCallback((object, offset, first, count) => {
  event("lookup:object=" + hex32(object) + ":offset=" + hex32(offset) +
        ":first=" + hex32(first) + ":count=" + hex32(count) +
        ":result=" + hex32(current.lookupResult));
  return ptr(current.lookupResult);
}, "pointer", ["pointer", "uint", "uint", "uint"], "mscdecl");
const retainCallback = new NativeCallback(() => {
  event("retain");
}, "void", [], "mscdecl");
const drawCallback = new NativeCallback(
    (x, y, width, height, pixels, state) => {
  event("draw:x=" + hex32(x) + ":y=" + hex32(y) +
        ":width=" + hex32(width) + ":height=" + hex32(height) +
        ":pixels=" + hex32(pixels) + ":state=" + hex32(state));
}, "void", ["int", "int", "uint", "uint", "pointer", "uint"], "mscdecl");
const releaseCallback = new NativeCallback(() => {
  event("release");
}, "void", [], "mscdecl");

Interceptor.replace(address(0x451a93),
                    makeThiscallCallbackWrapper(cameraXCallback, 0, 0));
Interceptor.replace(address(0x451aa4),
                    makeThiscallCallbackWrapper(cameraYCallback, 0, 0));
Interceptor.replace(address(0x47fa40),
                    makeThiscallCallbackWrapper(lookupCallback, 3, 3));
Interceptor.replace(address(0x41e5db),
                    makeCdeclCallbackWrapper(retainCallback, 0));
Interceptor.replace(address(0x451913),
                    makeCdeclCallbackWrapper(drawCallback, 6));
Interceptor.replace(address(0x41e5f6),
                    makeCdeclCallbackWrapper(releaseCallback, 0));

const callTile = new NativeFunction(
    address(0x4036f9), "void", ["int", "int"], "mscdecl");
keepAlive.push(callTile);
Interceptor.flush();

const rows = [];
for (const vector of vectors) {
  current = vector;
  events = "";
  address(0x4b422c).writeU8(vector.mapWidth & 0xff);
  try {
    callTile(vector.x, vector.y);
  } catch (error) {
    throw new Error(String(error) + " events=" + events);
  }
  rows.push("name=" + vector.name + " events=" + events);
}
send({done: true, rows: rows});
