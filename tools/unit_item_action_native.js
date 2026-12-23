const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x20, {lifeTime: "script"});
const storage = Memory.alloc(0x10000, {lifeTime: "script"});
const requirements = Memory.alloc(0x3000, {lifeTime: "script"});
const coordinates = Memory.alloc(2, {lifeTime: "script"});
const unitBase = address(0x4b2c50);
const actionBase = address(0x4a1b68);
let current = null;
let trace = "";
let tints = "";
let actionClassReads = 0;
let unitClassReads = 0;
let requirementReads = 0;
let actionLevelReads = 0;
let retainCount = 0;
let releaseCount = 0;
let drawCount = 0;
let tintCount = 0;
let imageCount = 0;
let deadlineCount = 0;
let pumpCount = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex(value, width) {
  return (value >>> 0).toString(16).padStart(width, "0");
}
function event(text) {
  if (trace.length) trace += "/";
  trace += text;
}
function byte(index) { return current.v[index] & 0xff; }
function identity(pointer, base, stride) {
  if (pointer == null || pointer.isNull()) return "none:0";
  const delta = pointer.sub(base).toUInt32();
  return hex(Math.floor(delta / stride), 8) + ":" +
      hex(delta % stride, 8);
}
function reset() {
  trace = "";
  tints = "";
  actionClassReads = 0;
  unitClassReads = 0;
  requirementReads = 0;
  actionLevelReads = 0;
  retainCount = 0;
  releaseCount = 0;
  drawCount = 0;
  tintCount = 0;
  imageCount = 0;
  deadlineCount = 0;
  pumpCount = 0;
}

const resourceInit = new NativeCallback(function() {
  event("init");
}, "void", [], "stdcall");

const selectUnit = new NativeCallback(function(source, range, interaction, classes) {
  event("select:" + hex(source & 0xff, 2) + ":" + hex(range & 0xff, 2) +
      ":" + hex(interaction & 0xff, 2) + ":" + hex(classes & 0xff, 2));
  return current.v[3];
}, "uint8", ["uint", "uint", "uint", "uint"], "stdcall");

const recordIndex = new NativeCallback(function() {
  event("action-index");
  return current.v[4];
}, "uint", [], "stdcall");

const availability = new NativeCallback(function(item, unit) {
  event("availability:" + hex(item & 0xff, 2) + ":" + hex(unit & 0xff, 2));
  return current.v[5];
}, "uint", ["uint", "uint", "int"], "mscdecl");

const renderEffect = new NativeCallback(function(effect) {
  event("render:" + hex(effect & 0xff, 2));
}, "void", ["int"], "stdcall");

const actionClass = new NativeCallback(function() {
  actionClassReads++;
  return current.v[6];
}, "uint8", [], "stdcall");

const unitActionClass = new NativeCallback(function() {
  unitClassReads++;
  return current.v[7];
}, "uint8", [], "stdcall");

const classTableByte = new NativeCallback(function(index) {
  const value = index === 5 ? byte(8) : byte(9);
  event("class-byte:" + index + ":" + hex(value, 2));
  return value;
}, "uint8", ["int"], "stdcall");

const requirementByte = new NativeCallback(function(index) {
  requirementReads++;
  const pointer = this.context.ecx;
  const row = Math.floor(((pointer.toUInt32() - 0x4af4c0) >>> 0) / 0x46);
  if (row !== current.v[25]) return 0x7f;
  const family = byte(7);
  const value = index === family - 1 ? byte(23) :
      (index === family ? byte(24) : 0);
  event("requirement:" + row + ":" + index + ":" + hex(value, 2));
  return value;
}, "uint8", ["int"], "stdcall");

const actionLevel = new NativeCallback(function() {
  actionLevelReads++;
  return current.v[22];
}, "uint8", [], "stdcall");

const increment = new NativeCallback(function(field, amount) {
  event("increment:" + field + ":" + amount);
  const pointer = this.context.ecx;
  if (field < 5) {
    const offset = 0x15 + field;
    pointer.add(offset).writeU8(Math.min(0xff, pointer.add(offset).readU8() +
        (amount & 0xff)));
  } else if (field === 5) {
    pointer.add(0x1c).writeU32(Math.min(500,
        pointer.add(0x1c).readU32() + (amount & 0xff)));
  } else if (field === 6) {
    pointer.add(0x20).writeU8(Math.min(250,
        pointer.add(0x20).readU8() + (amount & 0xff)));
  }
}, "void", ["uint", "int"], "stdcall");

const score500 = new NativeCallback(function() {
  event("score-500");
  return current.v[12];
}, "uint", [], "stdcall");
const score250 = new NativeCallback(function() {
  event("score-250");
  return current.v[13];
}, "uint", [], "stdcall");

const apply500 = new NativeCallback(function(limit) {
  event("apply-500:" + hex(limit, 8));
  this.context.ecx.add(0x10).writeU32(Math.min(current.v[12], limit >>> 0));
}, "void", ["uint"], "stdcall");
const apply250 = new NativeCallback(function(limit) {
  event("apply-250:" + hex(limit, 8));
  this.context.ecx.add(0x14).writeU32(Math.min(current.v[13], limit >>> 0));
}, "void", ["uint"], "stdcall");

const actionWord = new NativeCallback(function() {
  event("word:" + hex(current.v[14], 4));
  return current.v[14] & 0xffff;
}, "uint16", [], "stdcall");

const transition = new NativeCallback(function(value, action, first, second) {
  event("transition:" + hex(value & 0xffff, 4) + ":" +
      hex(action & 0xff, 2) + ":" + hex(first, 8) + ":" + hex(second, 8));
}, "void", ["uint", "uint", "uint", "uint"], "stdcall");

const openResource = new NativeCallback(function() {
  event("open");
  return current.v[21] ? 1 : 0;
}, "uint8", ["pointer"], "stdcall");

const container = new NativeCallback(function(offset) {
  return storage.add(offset & 0xffff).toUInt32();
}, "uint", ["uint", "uint", "uint"], "stdcall");

const actionIcon = new NativeCallback(function() {
  event("icon:" + hex(byte(15), 2));
  return byte(15);
}, "uint8", ["uint"], "stdcall");

const decodeResource = new NativeCallback(function(index, output) {
  event("decode:" + hex(index & 0xff, 2));
  return 1;
}, "uint", ["int", "pointer"], "stdcall");

const copyBytes = new NativeCallback(function(destination, source, size) {
  event("copy:" + hex(size, 4));
  if (size > 0) Memory.copy(destination, source, size);
}, "void", ["pointer", "pointer", "uint"], "mscdecl");

const storeProgress = new NativeCallback(function(value) {
  event("progress:" + hex(value & 0xff, 2));
  this.context.ecx.add(0x2b).writeU8(value & 0xff);
}, "void", ["uint"], "stdcall");

const closeResource = new NativeCallback(function() {
  event("close");
  return 0;
}, "uint", [], "stdcall");
const destroyResource = new NativeCallback(function() {
  event("destroy");
  return 0;
}, "uint", [], "stdcall");

const unitCoordinates = new NativeCallback(function() {
  return coordinates.toUInt32();
}, "uint", [], "stdcall");
const tileOrigin = new NativeCallback(function(packed) {
  event("origin");
  return BigInt(current.v[17]) | (BigInt(current.v[18]) << 32n);
}, "uint64", ["uint16"], "mscdecl");
const cameraRelative = new NativeCallback(function(output, packed) {
  output.writeU16(current.v[19] & 0xffff);
  event("relative");
  return output;
}, "pointer", ["pointer", "uint"], "mscdecl");
const playSound = new NativeCallback(function(sound, restart) {
  event("sound:" + sound + ":" + restart);
}, "void", ["int", "int"], "stdcall");
const retainFrame = new NativeCallback(function() { retainCount++; },
    "void", [], "mscdecl");
const drawTile = new NativeCallback(function() { drawCount++; },
    "void", ["int", "int"], "mscdecl");
const tintImage = new NativeCallback(function(pixels, width, height, tint) {
  tintCount++;
  if (tints.length) tints += ",";
  tints += hex(tint & 0xff, 2);
}, "void", ["pointer", "int", "int", "uint"], "mscdecl");
const renderImage = new NativeCallback(function(
    x, y, width, height, unit, pixels) { imageCount++; },
    "void", ["int", "int", "uint", "uint", "uint", "pointer"], "mscdecl");
const releaseFrame = new NativeCallback(function() { releaseCount++; },
    "void", [], "mscdecl");
const setDeadline = new NativeCallback(function() {
  deadlineCount++;
  event("deadline");
},
    "void", ["uint"], "stdcall");
const pumpEntry = new NativeCallback(function() { pumpCount++; },
    "void", [], "mscdecl");
const actionName = new NativeCallback(function() {
  event("name");
  return this.context.ecx.add(0x37);
}, "pointer", [], "stdcall");
const titleAction = new NativeCallback(function(mode, format, text, detail) {
  if (format.equals(address(0x48b698))) {
    const delta = text.sub(current.action).toUInt32();
    event("title-main:" + hex(mode & 0xff, 2) + ":" +
        hex(delta, 8) + ":" + hex(byte(7), 2));
  } else {
    event("title-requirement:" + hex(mode & 0xff, 2));
  }
  return 1;
}, "uint", ["uint", "pointer", "pointer", "pointer"], "mscdecl");
const identityCallback = new NativeCallback(function() {
  return this.context.ecx.toUInt32();
}, "uint", [], "stdcall");
const prepareMovement = new NativeCallback(function() { event("movement-image"); },
    "void", [], "stdcall");
const refreshMap = new NativeCallback(function() { event("refresh-map"); },
    "void", [], "stdcall");

const replacements = [
  [0x4032b0, resourceInit], [0x45533d, selectUnit],
  [0x45f670, recordIndex], [0x41c4e9, availability],
  [0x41c762, renderEffect], [0x406610, actionClass],
  [0x41df70, unitActionClass], [0x4095a0, classTableByte],
  [0x406e17, increment], [0x40721b, score500],
  [0x43f6cd, apply500], [0x40724a, score250],
  [0x43f70e, apply250], [0x409500, actionWord],
  [0x45778f, transition], [0x41fb35, openResource],
  [0x47fa40, container], [0x43fc48, actionIcon],
  [0x41fc89, decodeResource], [0x47fcfd, copyBytes],
  [0x40dff0, storeProgress], [0x4192c5, closeResource],
  [0x4032d0, destroyResource], [0x403360, unitCoordinates],
  [0x44fa7e, tileOrigin], [0x44fa1f, cameraRelative],
  [0x47467a, playSound], [0x41e5db, retainFrame],
  [0x4036f9, drawTile], [0x4303c0, tintImage],
  [0x45137c, renderImage], [0x41e5f6, releaseFrame],
  [0x403340, setDeadline], [0x42c4e0, pumpEntry],
  [0x407757, actionName], [0x42f699, titleAction],
  [0x409580, requirementByte], [0x4065d0, actionLevel],
  [0x45f710, identityCallback], [0x43fe2c, prepareMovement],
  [0x43fcc9, refreshMap],
];
for (const [rva, callback] of replacements) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}
const target = address(0x41d4db).toUInt32();
const thunk = Memory.alloc(32, {lifeTime: "script"});
thunk.writeByteArray([
  0x31, 0xd2, 0x8b, 0x4c, 0x24, 0x04, 0xb8,
  target & 0xff, (target >>> 8) & 0xff, (target >>> 16) & 0xff,
  target >>> 24, 0xff, 0xd0, 0xc3,
]);
Memory.protect(thunk, 32, "rwx");
const prepare = new NativeFunction(thunk, "void", ["pointer"], "mscdecl");
keepAlive.push(prepare, thunk);

function snapshot(row) {
  current = row;
  reset();
  const v = row.v;
  object.writeByteArray(new Array(0x20).fill(0));
  object.add(0).writeU8(v[0] & 0xff);
  object.add(1).writeU8(v[1] & 0xff);
  object.add(2).writeU8(v[2] & 0xff);
  object.add(0x18).writeU8((v[1] >>> 8) & 0xff);
  const selected = v[3] & 0xff;
  current.unit = selected === 0xff ? null : unitBase.add(selected * 0x24);
  current.action = actionBase.add(v[4] * 0x48);
  if (current.unit) {
    current.unit.writeByteArray(new Array(0x24).fill(0));
    current.unit.writeU32(v[4]);
  }
  current.action.writeByteArray(new Array(0x48).fill(0));
  current.action.add(0x1c).writeU32(v[10]);
  current.action.add(0x20).writeU8(v[11] & 0xff);
  current.action.add(0x2b).writeU8(v[6] & 0xff);
  coordinates.writeU16(v[16] & 0xffff);
  prepare(object);

  let head = hex(object.readU8(), 2) + hex(object.add(1).readU8(), 2) +
      hex(object.add(2).readU8(), 2) + hex(object.add(3).readU8(), 2) +
      ":" + hex(object.add(0x18).readU8(), 2);
  let unitBytes = "";
  if (current.unit) {
    unitBytes = hex(current.unit.readU32(), 8) + ":" +
        hex(current.unit.add(8).readU32(), 8) + ":" +
        hex(current.unit.add(0x10).readU32(), 8) + ":" +
        hex(current.unit.add(0x14).readU32(), 8);
  }
  const reportedAction = current.unit ? current.action : null;
  const counts = [actionClassReads, unitClassReads, requirementReads,
      actionLevelReads, retainCount, releaseCount, drawCount, tintCount,
      imageCount, deadlineCount, pumpCount].join(",");
  return "case=" + row.name + "|object=" + head + "|unit=" +
      identity(current.unit, unitBase, 0x24) + ":" + unitBytes +
      "|action=" + identity(reportedAction, actionBase, 0x48) + ":" +
      hex(current.action.add(0x1c).readU32(), 8) + ":" +
      hex(current.action.add(0x20).readU8(), 2) + ":" +
      hex(current.action.add(0x2b).readU8(), 2) + "|counts=" + counts +
      "|tints=" + tints + "|trace=" + trace;
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error && error.stack || error) +
      " | case=" + (current && current.name) + " | trace=" + trace});
}
