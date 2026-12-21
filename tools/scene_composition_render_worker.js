const vectors = __VECTORS__;
const objectSize = 0x80;
const bitmapOffset = 0x70;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const memory = Memory.alloc(objectSize);
const keepAlive = [];
let current = null;
let currentLayer = 0;
let trace = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function pointerOffset(pointer) {
  if (pointer.isNull()) return "00000000";
  return hex32((pointer.toUInt32() - memory.toUInt32()) >>> 0);
}
function encode(buffer, size) {
  const bytes = new Uint8Array(buffer.readByteArray(size));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

const waitForThread = new NativeCallback((object, _edx) => {
  const result = current.thread_result;
  trace += "thread=" + hex32(result) + ";";
  return result;
}, "uint", ["pointer"], "thiscall");
const retainFrame = new NativeCallback(() => {
  trace += "retain;";
}, "void", [], "mscdecl");
const loadLayer = new NativeCallback((_object, row) => {
  currentLayer = row & 0xff;
  trace += "load:row=" + hex32(currentLayer) + ";";
  return 1;
}, "uint", ["pointer", "uint"], "thiscall");
const renderSurface = new NativeCallback((_object, x, y, force) => {
  trace += "surface:x=" + hex32(x) + ":y=" + hex32(y) +
      ":force=" + hex32(force) + ";";
}, "void", ["pointer", "int", "int", "uint"], "thiscall");
const waitForTiming = new NativeCallback(() => {
  trace += "wait;";
}, "void", [], "mscdecl");
const stateAllowsAction = new NativeCallback((_object) => {
  const result = (current.available_mask >>> currentLayer) & 1;
  trace += "available:layer=" + hex32(currentLayer) +
      ":result=" + hex32(result) + ";";
  return result;
}, "uint", ["pointer"], "thiscall");
const restartSound = new NativeCallback((_object) => {
  trace += "sound;";
}, "void", ["pointer"], "thiscall");
const releaseFrame = new NativeCallback(() => {
  trace += "release;";
}, "void", [], "mscdecl");
const setDeadline = new NativeCallback((timing, amount) => {
  trace += "deadline:timing=" + hex32(timing.toUInt32()) +
      ":amount=" + hex32(amount) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const drawBitmap = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "draw:x=" + hex32(x) + ":y=" + hex32(y) +
      ":width=" + hex32(width) + ":height=" + hex32(height) +
      ":bitmap=" + pointerOffset(bitmap) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const resetScene = new NativeCallback((_object, wait) => {
  trace += "reset:wait=" + hex32(wait) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const raiseException = new NativeCallback((object, typeInfo) => {
  trace += "raise=" + hex32(object) + ":" + hex32(typeInfo) + ";";
}, "void", ["uint", "uint"], "stdcall");

keepAlive.push(waitForThread, retainFrame, loadLayer, renderSurface,
               waitForTiming, stateAllowsAction, restartSound, releaseFrame,
               setDeadline, drawBitmap, resetScene, raiseException);
Interceptor.replace(address(0x40284f), waitForThread);
Interceptor.replace(address(0x41e5db), retainFrame);
Interceptor.replace(address(0x402a2e), loadLayer);
Interceptor.replace(address(0x402cb5), renderSurface);
Interceptor.replace(address(0x42c4e0), waitForTiming);
Interceptor.replace(address(0x403262), stateAllowsAction);
Interceptor.replace(address(0x403147), restartSound);
Interceptor.replace(address(0x41e5f6), releaseFrame);
Interceptor.replace(address(0x403340), setDeadline);
Interceptor.replace(address(0x47e09b), drawBitmap);
Interceptor.replace(address(0x4025ae), resetScene);
Interceptor.replace(address(0x481030), raiseException);

const renderComposition = new NativeFunction(
    address(0x403014), "void", ["pointer", "int", "int"], "thiscall");
keepAlive.push(renderComposition);

const exceptionCleanupStub = Memory.alloc(0x80);
exceptionCleanupStub.writeByteArray([
  0x55, 0x8b, 0xec, 0x83, 0xec, 0x18,
  0x8b, 0x45, 0x08, 0x89, 0x45, 0xe8,
  0xb8, 0x00, 0x00, 0x00, 0x00, 0xff, 0xd0,
  0x8b, 0x55, 0x0c, 0x89, 0x02,
  0x8b, 0xe5, 0x5d, 0xc3]);
exceptionCleanupStub.add(13).writeU32(address(0x40310a).toUInt32());
const runExceptionCleanup = new NativeFunction(
    exceptionCleanupStub, "void", ["pointer", "pointer"], "mscdecl");

const finalCleanupStub = Memory.alloc(0x80);
finalCleanupStub.writeByteArray([
  0x55, 0x8b, 0xec, 0x83, 0xec, 0x24,
  0x8b, 0x45, 0x08, 0x89, 0x45, 0xe8,
  0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x89, 0x45, 0xf4,
  0xc7, 0x45, 0xfc, 0xff, 0xff, 0xff, 0xff,
  0xc7, 0x45, 0xe4, 0x11, 0x11, 0x11, 0x11,
  0xc7, 0x45, 0xe0, 0x22, 0x22, 0x22, 0x22,
  0xc7, 0x45, 0xdc, 0x33, 0x33, 0x33, 0x33,
  0x8d, 0x55, 0xdc, 0x8b, 0xe2,
  0xb8, 0x00, 0x00, 0x00, 0x00, 0xff, 0xd0]);
finalCleanupStub.add(55).writeU32(address(0x403123).toUInt32());
const runFinalCleanup = new NativeFunction(
    finalCleanupStub, "void", ["pointer", "pointer"], "stdcall");
keepAlive.push(runExceptionCleanup, runFinalCleanup);

function buildObject(vector) {
  memory.writeByteArray(new Array(objectSize).fill(vector.seed & 0xff));
  current = vector;
  currentLayer = 0;
  trace = "";
  memory.add(0x00).writeU32(vector.state);
  memory.add(0x1c).writeU32(vector.layers);
  memory.add(0x20).writeU32(vector.deadline);
  memory.add(0x24).writeU32(0x140);
  memory.add(0x28).writeU32(0xf0);
  memory.add(0x50).writeU32(
      vector.bitmap_present ? memory.add(bitmapOffset).toUInt32() : 0);
  memory.add(0x5c).writeU32(0xfffffffb);
  memory.add(0x60).writeU32(0x11);
}

function snapshot(vector) {
  buildObject(vector);
  renderComposition(memory, vector.center_x, vector.center_y);
  if (vector.bitmap_present)
    memory.add(0x50).writeU32(bitmapOffset);
  return "name=" + vector.name + " object=" + encode(memory, objectSize) +
      " trace=" + trace;
}

function handlerRows() {
  const rows = [];
  memory.writeByteArray(new Array(objectSize).fill(0xcc));
  trace = "";
  const continuation = Memory.alloc(4);
  continuation.writeU32(0);
  runExceptionCleanup(memory, continuation);
  rows.push("name=handler-exception object=" + encode(memory, objectSize) +
      " trace=" + trace + " continuation=" +
      hex32(continuation.readU32()));

  memory.writeByteArray(new Array(objectSize).fill(0xcc));
  trace = "";
  runFinalCleanup(memory, ptr(0));
  rows.push("name=handler-finalizer object=" + encode(memory, objectSize) +
      " trace=" + trace);
  return rows;
}

send({rows: vectors.map(snapshot).concat(handlerRows()), done: true});
