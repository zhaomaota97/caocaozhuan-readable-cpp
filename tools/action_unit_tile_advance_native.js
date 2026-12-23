const vectors = __VECTORS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
let current = null;
let events = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex8(value) {
  return (u32(value) >>> 0).toString(16).padStart(8, "0");
}
function event(value) {
  if (events.length !== 0) events += "|";
  events += value;
}
function offset(value, base) {
  return hex8(u32(value) - base);
}
function makeThiscallCallbackWrapper(callback, externalArguments) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0) stub.add(code.length - 2)
      .writeU16(externalArguments * 4);
  keepAlive.push(stub, callback);
  return stub;
}
function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub, callback);
  return stub;
}

const cameraX = new NativeCallback(() => {
  event("A" + hex8(current.cameraX));
  return current.cameraX;
}, "uint", ["pointer"], "mscdecl");
const cameraY = new NativeCallback(() => {
  event("B" + hex8(current.cameraY));
  return current.cameraY;
}, "uint", ["pointer"], "mscdecl");
const viewportWidth = new NativeCallback(() => {
  event("W" + hex8(current.viewportWidth));
  return current.viewportWidth;
}, "uint", ["pointer"], "mscdecl");
const viewportHeight = new NativeCallback(() => {
  event("H" + hex8(current.viewportHeight));
  return current.viewportHeight;
}, "uint", ["pointer"], "mscdecl");
const neighbor = new NativeCallback((coordinates, direction) => {
  const result = address(0x004b2c3c);
  result.writeU8(current.neighborX);
  result.add(1).writeU8(current.neighborY);
  event("N" + hex8(coordinates.readU8()) + "," +
        hex8(coordinates.add(1).readU8()) + "," + hex8(direction) + "," +
        hex8(current.neighborX) + "," + hex8(current.neighborY));
  return result;
}, "pointer", ["pointer", "uint"], "mscdecl");
const occupant = new NativeCallback(coordinates => {
  let value = current.destinationOccupant;
  if (coordinates.readU8() === current.unitX &&
      coordinates.add(1).readU8() === current.unitY) {
    value = current.sourceOccupant;
  }
  event("Q" + hex8(coordinates.readU8()) + "," +
        hex8(coordinates.add(1).readU8()) + "," + hex8(value));
  return value;
}, "uint", ["pointer"], "mscdecl");
const classCode = new NativeCallback(input => {
  event("K" + hex8(input) + "," + hex8(current.classCode));
  return current.classCode;
}, "uint", ["uint"], "mscdecl");
const refreshImage = new NativeCallback((receiver, requestedState) => {
  event("I" + hex8(requestedState));
}, "void", ["pointer", "uint"], "mscdecl");
const container = new NativeCallback((receiver, containerOffset, first, count) => {
  event("E" + hex8(containerOffset) + "," + hex8(first) + "," + hex8(count));
  return (0x00200000 + u32(containerOffset)) >>> 0;
}, "uint", ["pointer", "uint", "uint", "uint"], "mscdecl");
const surface = new NativeCallback(receiver => {
  event("S");
  return 0x00500000;
}, "uint", ["pointer"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  event("C" + (x | 0) + "," + (y | 0) + "," + (width | 0) + "," +
        (height | 0) + "," + offset(bitmap, 0x00500000));
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const moveCamera = new NativeCallback((receiver, x, y, mode) => {
  event("M" + (x | 0) + "," + (y | 0) + "," + hex8(mode));
}, "void", ["pointer", "int", "int", "uint"], "mscdecl");
const deadline = new NativeCallback((receiver, amount) => {
  event("D" + hex8(amount));
}, "void", ["pointer", "uint"], "mscdecl");
const drawTile = new NativeCallback((x, y) => {
  event("T" + (x | 0) + "," + (y | 0));
}, "void", ["int", "int"], "mscdecl");
const drawUnit = new NativeCallback((x, y, unitIndex) => {
  event("U" + (x | 0) + "," + (y | 0) + "," + hex8(unitIndex));
}, "void", ["int", "int", "uint"], "mscdecl");
const renderUnit = new NativeCallback((x, y, width, height, unitClass, pixels) => {
  event("P" + (x | 0) + "," + (y | 0) + "," + (width | 0) + "," +
        (height | 0) + "," + hex8(unitClass) + "," +
        offset(pixels, 0x00200000));
}, "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");
const drawBitmap = new NativeCallback((x, y, width, height, pixels, state) => {
  event("G" + (x | 0) + "," + (y | 0) + "," + (width | 0) + "," +
        (height | 0) + "," + offset(pixels, 0x00500000) + "," +
        hex8(state));
}, "void", ["int", "int", "uint", "int", "pointer", "uint"], "mscdecl");
const physical = new NativeCallback(receiver => {
  event("Y" + hex8(current.physical));
  return current.physical;
}, "uint", ["pointer"], "mscdecl");
const stepSelector = new NativeCallback(receiver => {
  return current.stepSelector;
}, "uint", ["pointer"], "mscdecl");
const actionClass = new NativeCallback(receiver => {
  event("J" + hex8(current.actionClass));
  return current.actionClass;
}, "uint", ["pointer"], "mscdecl");
const playSound = new NativeCallback((selector, packed) => {
  event("O" + hex8(selector) + "," + hex8(packed));
}, "void", ["uint", "uint"], "mscdecl");

keepAlive.push(cameraX, cameraY, viewportWidth, viewportHeight, neighbor,
               occupant, classCode, refreshImage, container, surface, capture,
               moveCamera, deadline, drawTile, drawUnit, renderUnit,
               drawBitmap, physical, stepSelector, actionClass, playSound);

Interceptor.replace(address(0x00451a93), makeThiscallCallbackWrapper(cameraX, 0));
Interceptor.replace(address(0x00451aa4), makeThiscallCallbackWrapper(cameraY, 0));
Interceptor.replace(address(0x00455e44), makeThiscallCallbackWrapper(viewportWidth, 0));
Interceptor.replace(address(0x00455e6b), makeThiscallCallbackWrapper(viewportHeight, 0));
Interceptor.replace(address(0x004359f5), makeCdeclCallbackWrapper(neighbor, 2));
Interceptor.replace(address(0x00435884), makeCdeclCallbackWrapper(occupant, 1));
Interceptor.replace(address(0x0043e515), makeCdeclCallbackWrapper(classCode, 1));
Interceptor.replace(address(0x0043fd34), makeThiscallCallbackWrapper(refreshImage, 1));
Interceptor.replace(address(0x0047fa40), makeThiscallCallbackWrapper(container, 3));
Interceptor.replace(address(0x0040e090), makeThiscallCallbackWrapper(surface, 0));
Interceptor.replace(address(0x0047e251), makeCdeclCallbackWrapper(capture, 5));
Interceptor.replace(address(0x00454b7e), makeThiscallCallbackWrapper(moveCamera, 3));
Interceptor.replace(address(0x00403340), makeThiscallCallbackWrapper(deadline, 1));
Interceptor.replace(address(0x004036f9), makeCdeclCallbackWrapper(drawTile, 2));
Interceptor.replace(address(0x0043eb1f), makeCdeclCallbackWrapper(drawUnit, 3));
Interceptor.replace(address(0x0045137c), makeCdeclCallbackWrapper(renderUnit, 6));
Interceptor.replace(address(0x00451913), makeCdeclCallbackWrapper(drawBitmap, 6));
Interceptor.replace(address(0x0043ff6e), makeThiscallCallbackWrapper(physical, 0));
Interceptor.replace(address(0x0041c310), makeThiscallCallbackWrapper(stepSelector, 0));
Interceptor.replace(address(0x0043b470), makeThiscallCallbackWrapper(actionClass, 0));
Interceptor.replace(address(0x0043f38b), makeCdeclCallbackWrapper(playSound, 2));
const retain = new NativeCallback(() => { event("R"); }, "void", [], "mscdecl");
const release = new NativeCallback(() => { event("L"); }, "void", [], "mscdecl");
const wait = new NativeCallback(() => { event("F"); }, "void", [], "mscdecl");
keepAlive.push(retain, release, wait);
Interceptor.replace(address(0x0041e5db), makeCdeclCallbackWrapper(retain, 0));
Interceptor.replace(address(0x0041e5f6), makeCdeclCallbackWrapper(release, 0));
Interceptor.replace(address(0x0042c4e0), makeCdeclCallbackWrapper(wait, 0));
Interceptor.flush();

function writeByte(rva, value) {
  const target = address(rva);
  Memory.protect(target.and(ptr(0xfff).not()), 0x1000, "rw-");
  target.writeU8(value & 0xff);
}

const transition = new NativeFunction(
    address(0x0044201b), "void", ["pointer", "uint"], "thiscall");
keepAlive.push(transition);

function run(vector) {
  current = vector;
  events = "";
  writeByte(0x004b422c, vector.mapWidth);
  writeByte(0x004b422d, vector.mapHeight);
  const unit = Memory.alloc(0x24);
  unit.writeByteArray(new Uint8Array(0x24));
  unit.add(4).writeU8(vector.unitClass & 0xff);
  unit.add(6).writeU8(vector.unitX & 0xff);
  unit.add(7).writeU8(vector.unitY & 0xff);
  unit.add(0x0f).writeU8(vector.facing & 0xff);
  transition(unit, vector.direction >>> 0);
  return vector.name + "|" + events + "|V" +
      hex8(unit.add(0x0f).readU8());
}

try {
  send({rows: vectors.map(run), done: true});
} catch (error) {
  send({error: String(error) + "\n" + error.stack});
}
