const vectors = __VECTORS__;
const objectSize = 0x400;
const tableOffset = 0x100;
const allocationOffset = 0x240;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let current = null;
let trace = "";
let allocationIndex = 0;
let readIndex = 0;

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

const seek = new NativeCallback((receiver, first, second) => {
  trace += "seek=" + normalizePointer(receiver) + "," +
      hex32(first) + "," + hex32(second) + ";";
  return 0;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x41921f), seek);

const read = new NativeCallback((receiver, block, size) => {
  const index = readIndex;
  readIndex += 1;
  trace += "read=" + normalizePointer(receiver) + "," +
      normalizePointer(ptr(block >>> 0)) + "," + hex32(size) + ";";
  if ((current.change_state_on_read >>> 0) !== 0)
    object.writeU32(0);
  return (index >>> 0) === (current.short_read >>> 0) ? size - 1 : size;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x419167), read);

const swapHeapFlag = new NativeCallback(value => {
  trace += "heap=" + hex32(value) + ";";
  return current.heap_previous;
}, "uint", ["uint"], "default");
Interceptor.replace(address(0x480ff0), swapHeapFlag);

const allocateHeap = new NativeCallback(size => {
  const index = allocationIndex;
  allocationIndex += 1;
  trace += "alloc=" + hex32(size) + "," + hex32(index) + ";";
  if ((index >>> 0) === (current.allocation_fail >>> 0)) return ptr(0);
  return object.add(allocationOffset);
}, "pointer", ["uint"], "default");
Interceptor.replace(address(0x480fe0), allocateHeap);
keepAlive.push(seek, read, swapHeapFlag, allocateHeap);

const populate = new NativeFunction(
    address(0x4028a6), "uint", ["pointer"], "thiscall");
keepAlive.push(populate);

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
  object.add(0).writeU32(vector.state >>> 0);
  object.add(0x1c).writeU8(vector.header_rows & 0xff);
  object.add(0x1d).writeU8(vector.primary_count & 0xff);
  object.add(0x1e).writeU8(vector.secondary_count & 0xff);
  object.add(0x24).writeU32(3);
  object.add(0x28).writeU32(2);
  object.add(0x0c).writeU32(object.add(tableOffset).toUInt32());
  object.add(tableOffset).writeByteArray(
      new Uint8Array(0x140).fill(0), 0, 0x140);
}

function normalizeField(bytes, absoluteAddress) {
  const numeric = absoluteAddress >>> 0;
  const base = object.toUInt32();
  if (numeric < base || numeric >= base + objectSize) return;
  const offset = numeric - base;
  bytes[offset] = (absoluteAddress - base) & 0xff;
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  const base = object.toUInt32();
  const table = object.add(0x0c).readU32();
  if (table >= base && table < base + objectSize) {
    const tableRelative = table - base;
    const tableBytes = [
      tableRelative & 0xff,
      (tableRelative >>> 8) & 0xff,
      (tableRelative >>> 16) & 0xff,
      (tableRelative >>> 24) & 0xff,
    ];
    bytes.set(tableBytes, 0x0c);
    const tableObject = object.add(tableRelative);
    for (let slot = 0; slot < 0x28; slot += 1) {
      for (const tableBase of [0, 0xa0]) {
        const fieldOffset = tableRelative + tableBase + slot * 4;
        const value = tableObject.add(tableBase + slot * 4).readU32();
        if (value >= base && value < base + objectSize) {
          const relative = value - base;
          bytes[fieldOffset] = relative & 0xff;
          bytes[fieldOffset + 1] = (relative >>> 8) & 0xff;
          bytes[fieldOffset + 2] = (relative >>> 16) & 0xff;
          bytes[fieldOffset + 3] = (relative >>> 24) & 0xff;
        }
      }
    }
  }
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function snapshot(vector) {
  current = vector;
  trace = "";
  allocationIndex = 0;
  readIndex = 0;
  seedObject(vector);
  const result = populate(object) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " object=" + encode() + " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
