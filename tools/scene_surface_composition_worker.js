const vectors = __VECTORS__;
const objectSize = 0x80;
const memorySize = 0xa00;
const maskOffset = 0x200;
const secondaryOffset = 0x300;
const sourceOffset = 0x400;
const destinationOffset = 0x500;
const paletteOffset = 0x600;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const memory = Memory.alloc(memorySize);
const keepAlive = [];
let trace = "";
let currentOperation = "";

function address(rva) { return moduleBase.add(rva - 0x400000); }
function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}
function parseHex(text) { return parseInt(text, 16) >>> 0; }
function generated(seed, index, stride, addend) {
  return (seed + index * stride + addend) & 0xff;
}

function pointerOffset(pointer) {
  const value = pointer.toUInt32();
  const base = memory.toUInt32();
  if (value >= base && value < base + memorySize)
    return value - base;
  return value;
}

function encode(addressValue, size) {
  const bytes = new Uint8Array(addressValue.readByteArray(size));
  let text = "";
  for (let index = 0; index < bytes.length; index += 1)
    text += bytes[index].toString(16).padStart(2, "0");
  return text;
}

function fillPalette(pointer, seed) {
  for (let index = 0; index < 0x300; index += 1)
    pointer.add(index).writeU8(
        generated(seed, index, 7, 3) & 0x0f);
}

function fillLookup(pointer, seed) {
  for (let index = 0; index < 0x1000; index += 1)
    pointer.add(index).writeU8(generated(seed, index, 37, 11));
}

function maskByte(vector, index) {
  if (vector.mask_pattern === 0) return 0;
  if (vector.mask_pattern === 1 && index % 3 === 0) return 0;
  return generated(vector.source_seed, index, 13, 0);
}

function alphaByte(vector, index) {
  if (vector.mask_pattern === 0 || vector.mask_pattern === 2) return 0;
  if (vector.mask_pattern === 3) return 0xff;
  return generated(vector.source_seed, index, 17, vector.factor);
}

function seedMemory(vector) {
  for (let index = 0; index < memorySize; index += 1)
    memory.add(index).writeU8(0xcc);
  for (let index = 0; index < objectSize; index += 1)
    memory.add(index).writeU8(0);
  const palette = address(0x497770);
  const lookup = address(0x4b1b28);
  fillPalette(palette, vector.palette_seed);
  fillLookup(lookup, vector.lookup_seed);
  fillPalette(memory.add(paletteOffset), vector.palette_seed ^ 0x5a);
  const count = vector.width * vector.height;
  for (let index = 0; index < count; index += 1) {
    memory.add(maskOffset + index).writeU8(maskByte(vector, index));
    memory.add(secondaryOffset + index).writeU8(alphaByte(vector, index));
    memory.add(sourceOffset + index).writeU8(
        generated(vector.source_seed, index, 29, 5));
    memory.add(destinationOffset + index).writeU8(
        vector.palette_seed ^ vector.lookup_seed ^
        ((index * 31) & 0xff) ^ 0xa5);
  }
}

const configure = new NativeCallback((state, color, tail) => {
  trace += "config=" + hex32(state) + "," + hex32(color) + "," +
      hex32(tail) + ";";
}, "void", ["uint", "uint", "uint"], "mscdecl");
const advanceFrame = new NativeCallback((operation) => {
  trace += "frame=" + hex32(operation) + ";";
  return 0;
}, "int", ["int"], "mscdecl");
const draw = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "draw=" + hex32(x) + "," + hex32(y) + "," + hex32(width) + "," +
      hex32(height) + "," + hex32(pointerOffset(bitmap)) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const capture = new NativeCallback((x, y, width, height, bitmap) => {
  trace += "capture=" + hex32(x) + "," + hex32(y) + "," + hex32(width) +
      "," + hex32(height) + "," + hex32(pointerOffset(bitmap)) + ";";
}, "void", ["int", "int", "uint", "int", "pointer"], "mscdecl");
const shade = new NativeCallback(
    (x, y, width, height, mask, source, destination, ignored, amount, mode,
     palette, factor) => {
  trace += "shade=" + hex32(x) + "," + hex32(y) + "," + hex32(width) + "," +
      hex32(height) + "," + hex32(pointerOffset(mask)) + "," +
      hex32(pointerOffset(source)) + "," + hex32(pointerOffset(destination)) +
      "," + hex32(ignored) + "," + hex32(amount) + "," + hex32(mode) + "," +
      hex32(pointerOffset(palette)) + "," + hex32(factor) + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "pointer", "pointer",
            "uint", "uint8", "int", "pointer", "uint8"], "mscdecl");
const layers = new NativeCallback(
    (x, y, width, height, mask, blendMask, source, destination, ignored,
     palette, factor) => {
  trace += "layers=" + hex32(x) + "," + hex32(y) + "," + hex32(width) + "," +
      hex32(height) + "," + hex32(pointerOffset(mask)) + "," +
      hex32(pointerOffset(blendMask)) + "," + hex32(pointerOffset(source)) +
      "," + hex32(pointerOffset(destination)) + "," + hex32(ignored) + "," +
      hex32(pointerOffset(palette)) + "," + hex32(factor) + ";";
}, "void", ["int", "int", "uint", "int", "pointer", "pointer", "pointer",
            "pointer", "uint", "pointer", "uint8"], "mscdecl");
keepAlive.push(configure, advanceFrame, draw, capture, shade, layers);

Interceptor.replace(address(0x47d1f1), configure);
Interceptor.replace(address(0x47eba5), advanceFrame);
Interceptor.replace(address(0x47e09b), draw);
Interceptor.replace(address(0x47e251), capture);
Interceptor.replace(address(0x43030e), shade);
Interceptor.attach(address(0x430369), {
  onEnter(args) {
    if (currentOperation !== "render") return;
    trace += "layers=" + hex32(args[0].toInt32()) + "," +
        hex32(args[1].toInt32()) + "," + hex32(args[2].toUInt32()) + "," +
        hex32(args[3].toInt32()) + "," + hex32(pointerOffset(args[4])) +
        "," + hex32(pointerOffset(args[5])) + "," +
        hex32(pointerOffset(args[6])) + "," +
        hex32(pointerOffset(args[7])) + "," + hex32(args[8].toUInt32()) +
        "," + hex32(pointerOffset(args[9])) + "," +
        hex32(args[10].toUInt32() & 0xff) + ";";
  }
});

const blend = new NativeFunction(
    address(0x4300c8), "void",
    ["int", "int", "pointer", "pointer", "pointer", "pointer", "pointer",
     "uint8"], "mscdecl");
const drawLayer = new NativeFunction(
    address(0x430369), "void",
    ["int", "int", "uint", "int", "pointer", "pointer", "pointer", "pointer",
     "uint", "pointer", "uint8"], "mscdecl");
const renderSurface = new NativeFunction(
    address(0x402cb5), "void",
    ["pointer", "pointer", "int", "int", "uint"], "fastcall");
keepAlive.push(blend, drawLayer, renderSurface);

function seedObject(vector) {
  memory.add(0x24).writeU32(vector.width >>> 0);
  memory.add(0x28).writeU32(vector.height >>> 0);
  memory.add(0x38).writeU32(7);
  memory.add(0x3c).writeU32(9);
  memory.add(0x44).writeU32(memory.add(maskOffset).toUInt32());
  memory.add(0x48).writeU32(memory.add(secondaryOffset).toUInt32());
  memory.add(0x4c).writeU32(memory.add(paletteOffset).toUInt32());
  memory.add(0x50).writeU32(memory.add(sourceOffset).toUInt32());
  memory.add(0x54).writeU32(vector.destination_present ?
      memory.add(destinationOffset).toUInt32() : 0);
  memory.add(0x5c).writeU32(vector.old_x >>> 0);
  memory.add(0x60).writeU32(vector.old_y >>> 0);
  memory.add(0x10).writeU32(memory.add(destinationOffset).toUInt32());
  memory.add(0x18).writeU32(0);
  memory.add(0x0c).writeU32(vector.render_c);
  memory.add(0x34).writeU32(vector.layer_count);
  memory.add(0x31).writeU8(vector.terrain_index & 0xff);
  memory.add(0x32).writeU8(vector.factor);
  memory.add(0x33).writeU8(vector.source_seed & 0x0f);
}

function normalizedObject() {
  const normalized = memory.readByteArray(objectSize);
  const copy = Memory.alloc(objectSize);
  copy.writeByteArray(normalized);
  const base = memory.toUInt32();
  for (const offset of [0x10, 0x44, 0x48, 0x4c, 0x50, 0x54]) {
    const value = copy.add(offset).readU32();
    if (value >= base && value < base + memorySize)
      copy.add(offset).writeU32(value - base);
  }
  return encode(copy, objectSize);
}

function snapshot(vector) {
  seedMemory(vector);
  currentOperation = vector.operation;
  trace = "";
  const count = vector.width * vector.height;
  const mask = memory.add(maskOffset);
  const secondary = memory.add(secondaryOffset);
  const source = memory.add(sourceOffset);
  const destination = memory.add(destinationOffset);
  const palette = vector.optional_palette ? memory.add(paletteOffset) : ptr(0);
  if (vector.operation === "blend") {
    blend(vector.width, vector.height, mask, secondary, source, destination,
          palette, vector.factor);
  } else if (vector.operation === "layer") {
    drawLayer(vector.x, vector.y, vector.width >>> 0, vector.height, mask,
              secondary, source, destination, 4, palette, vector.factor);
  } else {
    seedObject(vector);
    renderSurface(memory, ptr(0), vector.x, vector.y, vector.force);
  }
  return "name=" + vector.name + " dest=" + encode(destination, count) +
      " object=" + normalizedObject() + " trace=" + trace;
}

send({rows: vectors.map(snapshot), done: true});
