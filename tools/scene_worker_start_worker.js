const vectors = __VECTORS__;
const objectSize = 0x200;
const oldTableOffset = 0x100;
const newTableOffset = 0x80;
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

const restoreHeader = new NativeCallback(() => {
  trace += "restore=" + hex32(current.header_result) + ";";
  return current.header_result;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x402805), restoreHeader);

const destroyTable = new NativeCallback((table, deleteFlag) => {
  trace += "destroy=" + normalizePointer(table) +
      ",flag:" + hex32(deleteFlag) + ";";
  return table;
}, "pointer", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x4032f0), destroyTable);

const swapHeapFlag = new NativeCallback(value => {
  trace += "heap=" + hex32(value) + ";";
  return current.heap_previous;
}, "uint", ["uint"], "default");
Interceptor.replace(address(0x480ff0), swapHeapFlag);

const allocateHeap = new NativeCallback(size => {
  trace += "alloc=" + hex32(size) + ";";
  if ((current.allocation_result >>> 0) === 0) return ptr(0);
  return object.add(newTableOffset);
}, "pointer", ["uint"], "default");
Interceptor.replace(address(0x480fe0), allocateHeap);

const populateResources = new NativeCallback(() => {
  trace += "populate=" + hex32(current.populate_result) + ";";
  return current.populate_result;
}, "uint", ["pointer"], "thiscall");
Interceptor.replace(address(0x4028a6), populateResources);

const beginLoad = new NativeCallback(() => {
  trace += "begin=" + hex32(current.begin_result) + ";";
  return current.begin_result;
}, "uint", ["pointer"], "thiscall");
const storeState = new NativeCallback((target, value) => {
  trace += "state=" + hex32(value) + ";";
  target.writeU32(value >>> 0);
}, "void", ["pointer", "uint"], "thiscall");
const resetScene = new NativeCallback((target, wait) => {
  trace += "reset=wait:" + hex32(wait) + ";";
}, "void", ["pointer", "uint"], "thiscall");
const exitThread = new NativeCallback(value => {
  trace += "exit=" + hex32(value) + ";";
}, "void", ["uint"], "stdcall");
keepAlive.push(restoreHeader, destroyTable, swapHeapFlag, allocateHeap,
    populateResources, beginLoad, storeState, resetScene, exitThread);

const beginLoadFunction = new NativeFunction(
    address(0x4026ba), "uint", ["pointer"], "thiscall");
const workerFunction = new NativeFunction(
    address(0x402574), "uint", ["pointer"], "stdcall");
keepAlive.push(beginLoadFunction, workerFunction);

function seedObject(vector) {
  if (vector.seed === "pattern") {
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8((index * 37 + 11) & 0xff);
  } else {
    const value = parseInt(vector.seed, 16) >>> 0;
    for (let index = 0; index < objectSize; index += 1)
      object.add(index).writeU8(value);
  }
  object.writeByteArray(new Uint8Array(0x60).fill(0), 0, 0x60);
  object.add(0).writeU32(vector.initial_state >>> 0);
  object.add(0x10).writeU32(0x12345678);
  object.add(0x18).writeU32(0x50);
  object.add(0x24).writeU32(0x10);
  object.add(0x28).writeU32(0x20);
  if ((vector.table_present >>> 0) !== 0)
    object.add(0x0c).writeU32(object.add(oldTableOffset).toUInt32());
  object.add(newTableOffset).writeByteArray(
      new Uint8Array(0x140).fill(0), 0, 0x140);
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  const table = object.add(0x0c).readU32();
  const base = object.toUInt32();
  if (table >= base && table < base + objectSize) {
    const offset = table - base;
    bytes[0x0c] = offset & 0xff;
    bytes[0x0d] = (offset >>> 8) & 0xff;
    bytes[0x0e] = (offset >>> 16) & 0xff;
    bytes[0x0f] = (offset >>> 24) & 0xff;
  }
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  current = vector;
  trace = "";
  seedObject(vector);
  let result = 0;
  if ((vector.operation >>> 0) === 0x004026ba) {
    result = beginLoadFunction(object) >>> 0;
  } else {
    Interceptor.replace(address(0x4026ba), beginLoad);
    Interceptor.replace(address(0x4036a0), storeState);
    Interceptor.replace(address(0x4025ae), resetScene);
    Interceptor.replace(address(0x486140).readPointer(), exitThread);
    result = workerFunction(object) >>> 0;
    Interceptor.revert(address(0x4026ba));
    Interceptor.revert(address(0x4036a0));
    Interceptor.revert(address(0x4025ae));
    Interceptor.revert(address(0x486140).readPointer());
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " object=" + encode() + " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
