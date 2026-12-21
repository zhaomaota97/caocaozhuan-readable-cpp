const vectors = __VECTORS__;
const objectSize = 0xa00;
const tableOffset = 0x200;
const allocationOffsets = [0x400, 0x500, 0x600];
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(objectSize);
let current = null;
let trace = "";
let productReads = 0;
let allocationIndex = 0;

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

const seek = new NativeCallback((receiver, offset, method) => {
  trace += "seek=" + normalizePointer(receiver) + "," +
      hex32(offset) + "," + hex32(method) + ";";
  return 0;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x41921f), seek);

const read = new NativeCallback((receiver, destination, size) => {
  const destinationPointer = ptr(destination >>> 0);
  trace += "read=" + normalizePointer(receiver) + "," +
      normalizePointer(destinationPointer) + "," + hex32(size) + ";";
  if ((size >>> 0) === 0x14) {
    destinationPointer.writeByteArray(new Uint8Array(0x14));
    destinationPointer.writeU8(current.header_row & 0xff);
    destinationPointer.add(1).writeU8(current.terrain_index & 0xff);
    destinationPointer.add(2).writeU8(current.secondary_row & 0xff);
    destinationPointer.add(4).writeU8(current.secondary_present & 0xff);
    return current.header_read;
  }
  if ((size >>> 0) === 0x300) {
    destinationPointer.writeByteArray(new Uint8Array(0x300).fill(0x6b));
    return current.terrain_read;
  }
  destinationPointer.writeByteArray(new Uint8Array(size >>> 0).fill(0x3c));
  const index = productReads;
  productReads += 1;
  return index === 0 ? current.primary_read : current.secondary_read;
}, "uint", ["pointer", "uint", "uint"], "thiscall");
Interceptor.replace(address(0x419167), read);

const advance = new NativeCallback((target, amount) => {
  const index = allocationIndex;
  allocationIndex += 1;
  trace += "advance=" + hex32(amount) + "," + hex32(index) + ";";
  return object.add(allocationOffsets[index]).toUInt32();
}, "uint", ["pointer", "uint"], "thiscall");
Interceptor.replace(address(0x402544), advance);
keepAlive.push(seek, read, advance);

const loadLayer = new NativeFunction(
    address(0x402a2e), "uint", ["pointer", "uint"], "thiscall");
keepAlive.push(loadLayer);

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
  object.add(0x1c).writeU8(vector.header_rows & 0xff);
  object.add(0x1d).writeU8(1);
  object.add(0x1e).writeU8(2);
  object.add(0x34).writeU8(vector.secondary_present & 0xff);
  object.add(0x24).writeU32(2);
  object.add(0x28).writeU32(2);
  object.add(tableOffset).writeByteArray(
      new Uint8Array(0x140).fill(0), 0, 0x140);
  if ((vector.table_present >>> 0) !== 0) {
    object.add(0x0c).writeU32(object.add(tableOffset).toUInt32());
    object.add(tableOffset + (vector.header_row & 0xff) * 4)
        .writeU32(object.add(allocationOffsets[0]).toUInt32());
    object.add(tableOffset + 0xa0 + (vector.secondary_row & 0xff) * 4)
        .writeU32(object.add(allocationOffsets[1]).toUInt32());
  }
}

function normalizeValue(bytes, fieldOffset, value) {
  const numeric = value >>> 0;
  const base = object.toUInt32();
  if (numeric < base || numeric >= base + objectSize) return;
  const relative = numeric - base;
  bytes[fieldOffset] = relative & 0xff;
  bytes[fieldOffset + 1] = (relative >>> 8) & 0xff;
  bytes[fieldOffset + 2] = (relative >>> 16) & 0xff;
  bytes[fieldOffset + 3] = (relative >>> 24) & 0xff;
}

function encode() {
  const bytes = new Uint8Array(object.readByteArray(objectSize));
  const base = object.toUInt32();
  for (const fieldOffset of [0x0c, 0x44, 0x48, 0x4c])
    normalizeValue(bytes, fieldOffset, object.add(fieldOffset).readU32());
  const table = object.add(0x0c).readU32();
  if (table >= base && table < base + objectSize) {
    const relative = table - base;
    const tableObject = object.add(relative);
    for (let slot = 0; slot < 0x28; slot += 1) {
      for (const tableBase of [0, 0xa0]) {
        const fieldOffset = relative + tableBase + slot * 4;
        normalizeValue(bytes, fieldOffset,
            tableObject.add(tableBase + slot * 4).readU32());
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
  productReads = 0;
  allocationIndex = 0;
  seedObject(vector);
  const result = loadLayer(object, vector.argument >>> 0) >>> 0;
  return "name=" + vector.name + " result=" + hex32(result) +
      " object=" + encode() + " events=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
