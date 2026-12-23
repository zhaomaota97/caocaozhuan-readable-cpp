const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const object = Memory.alloc(0x20, {lifeTime: "script"});
const itemMarker = Memory.alloc(0x20, {lifeTime: "script"});
const unitBase = address(0x4b2c50);
const actionBase = address(0x4a1b68);
let current = null;
let trace = "";

function address(va) { return moduleBase.add(va - 0x400000); }
function hex(value, width) { return (value >>> 0).toString(16).padStart(width, "0"); }
function yes(value) { return value ? "1" : "0"; }
function event(text) { if (trace.length) trace += "/"; trace += text; }
function identity(pointer, base, stride) {
  if (!pointer) return "none:0";
  const delta = pointer.sub(base).toUInt32();
  return hex(Math.floor(delta / stride), 8) + ":" + hex(delta % stride, 8);
}
function same(pointer, expected) { return pointer.equals(expected); }
function sameUpper(value, expected) {
  return ((value >>> 8) === (expected >>> 8));
}
function readRecord(pointer, offset, kind) {
  const value = pointer.add(offset).readU8();
  event("read:" + kind + ":" + hex(offset, 2) + ":" + hex(value, 2));
  return value;
}

const selectUnit = new NativeCallback(function(source, interaction, mode, classes) {
  const window = this.context.ecx;
  event("window:" + yes(window.equals(address(0x4b4250))));
  event("select-args:" + hex(source & 0xff, 2) + ":" +
      hex(interaction & 0xff, 2) + ":" + hex(mode, 2) + ":" +
      hex(classes & 0xff, 2));
  event("select-high:" + yes(sameUpper(source, object.toUInt32())) + ":" +
      yes(sameUpper(interaction, object.toUInt32())) + ":" +
      yes((classes >>> 8) === 0));
  event("select:" + hex(source & 0xff, 2) + ":" + hex(interaction & 0xff, 2) +
      ":" + hex(mode, 2) + ":" + hex(classes & 0xff, 2));
  return current.v[4];
}, "uint8", ["uint", "uint", "uint", "uint"], "stdcall");

const availability = new NativeCallback((item, unit, suppress) => {
  event("avail-args:" + hex(item & 0xff, 2) + ":" + hex(unit & 0xff, 2));
  event("avail-high:" + yes(sameUpper(item, object.toUInt32())) + ":" +
      yes(current.unit && sameUpper(unit, current.unit.toUInt32())));
  event("avail:" + hex(item & 0xff, 2) + ":" + hex(unit & 0xff, 2) + ":" + suppress);
  return current.v[6];
}, "uint", ["uint", "uint", "int"], "mscdecl");

function readCallback(offset, fixedKind) {
  return new NativeCallback(function() {
    const pointer = this.context.ecx;
    if (same(pointer, itemMarker)) return readRecord(pointer, offset, "item");
    if (current.action && same(pointer, current.action)) {
      return readRecord(pointer, offset, "action");
    }
    if (current.unit && same(pointer, current.unit)) {
      return readRecord(pointer, offset, "unit");
    }
    event("read:unknown:" + hex(offset, 2));
    return 0;
  }, "uint8", [], "stdcall");
}

function selectorCallback(offset) {
  return new NativeCallback(function(doubleValue) {
    const pointer = this.context.ecx;
    event("sel-parent:" + yes(current.action && same(pointer, current.action)));
    let value = pointer.add(offset).readU8();
    if (doubleValue) value = (value << 1) & 0xff;
    event("selector:" + hex(offset, 2) + ":" + hex(doubleValue, 8) + ":" +
        hex(value, 2));
    return value;
  }, "uint8", ["uint"], "stdcall");
}

function storeCallback(offset) {
  return new NativeCallback(function(value) {
    const pointer = this.context.ecx;
    event("store-parent:" + yes(current.action && same(pointer, current.action)));
    event("store:" + hex(offset, 2) + ":" + hex(value & 0xff, 2));
    if (current.action && same(pointer, current.action)) {
      pointer.add(offset).writeU8(value & 0xff);
    }
  }, "void", ["uint"], "stdcall");
}

const renderEffect = new NativeCallback(function(effect) {
  event("render-parent:" + yes(this.context.ecx.equals(object)));
  event("render:" + hex(effect & 0xff, 2));
}, "void", ["int"], "stdcall");

const sum = new NativeCallback((first, second, limit) => {
  const value = ((first & 0xff) + (second & 0xff)) < (limit & 0xff)
      ? (first & 0xff) + (second & 0xff) : (limit & 0xff);
  event("sum:" + hex(first & 0xff, 2) + ":" + hex(second & 0xff, 2) + ":" +
      hex(limit & 0xff, 2) + ":" + hex(value, 2));
  return value;
}, "uint", ["uint", "uint", "uint"], "mscdecl");

function setDirection(pointer, index, enabled) {
  const target = pointer.add(0x18 + index);
  const before = target.readU8();
  const mask = enabled ? 3 : 0;
  target.writeU8(before <= 3 ? (before === 3 ? (enabled ? 6 : 0) : mask) : mask + 3);
}
const direction = new NativeCallback(function(index, enabled) {
  const pointer = this.context.ecx;
  event("dir-parent:" + yes(current.unit && same(pointer, current.unit)));
  event("direction:" + hex(index, 2) + ":" + enabled);
  setDirection(pointer, index, enabled);
}, "void", ["uint", "int"], "stdcall");

const replacements = [
  [0x45533d, selectUnit], [0x41c4e9, availability],
  [0x41ddb0, readCallback(0x16)],
  [0x41ddf0, readCallback(0x17)], [0x41df90, readCallback(0x18)],
  [0x41dfb0, readCallback(0x19)], [0x41dfd0, readCallback(0x1a)],
  [0x41dff0, readCallback(0x1b)], [0x41e010, readCallback(0x1c)],
  [0x41de30, selectorCallback(0x21)], [0x41de70, selectorCallback(0x22)],
  [0x41deb0, selectorCallback(0x23)], [0x41df30, selectorCallback(0x24)],
  [0x41def0, selectorCallback(0x25)], [0x41dd90, storeCallback(0x15)],
  [0x41ddd0, storeCallback(0x16)], [0x41de10, storeCallback(0x17)],
  [0x45b850, storeCallback(0x18)], [0x45b870, storeCallback(0x19)],
  [0x41de50, storeCallback(0x21)], [0x41de90, storeCallback(0x22)],
  [0x41ded0, storeCallback(0x23)], [0x41df50, storeCallback(0x24)],
  [0x41df10, storeCallback(0x25)], [0x41c762, renderEffect], [0x47fab5, sum],
  [0x43f98e, direction],
];
for (const [rva, callback] of replacements) {
  keepAlive.push(callback);
  Interceptor.replace(address(rva), callback);
}
Interceptor.attach(address(0x41dd70), {
  onEnter() { this.pointer = this.context.ecx; },
  onLeave(retval) {
    if (same(this.pointer, itemMarker)) return;
    if (current.action && same(this.pointer, current.action)) {
      event("read:action:15:" + hex(retval.toUInt32() & 0xff, 2));
    } else if (current.unit && same(this.pointer, current.unit)) {
      event("read:unit:15:" + hex(retval.toUInt32() & 0xff, 2));
    } else {
      event("read:unknown:15");
    }
  },
});
const target = address(0x41d080).toUInt32();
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
  trace = "";
  const v = row.v;
  const bytes = [];
  for (let i = 0; i < 0x20; i++) bytes.push(0x5a + i * 3);
  bytes[0] = v[0]; bytes[1] = v[1]; bytes[2] = v[2]; bytes[0x18] = v[3];
  object.writeByteArray(bytes);
  object.add(0x14).writePointer(itemMarker);
  itemMarker.writeByteArray(new Array(0x20).fill(0));
  itemMarker.add(0x15).writeU8(v[7]);
  current.unit = v[4] === 0xff ? null : unitBase.add(v[4] * 0x24);
  current.action = actionBase.add(v[5] * 0x48);
  if (current.unit) {
    current.unit.writeU32(v[5]);
    current.unit.add(0x18).writeU8(v[18]); current.unit.add(0x19).writeU8(v[19]);
    current.unit.add(0x1a).writeU8(v[20]); current.unit.add(0x1b).writeU8(v[21]);
    current.unit.add(0x1c).writeU8(v[22]);
  }
  const actionOffsets = [[0x15,8],[0x16,9],[0x17,10],[0x18,11],[0x19,12],
      [0x21,13],[0x22,14],[0x23,15],[0x24,16],[0x25,17]];
  for (const [offset, index] of actionOffsets) current.action.add(offset).writeU8(v[index]);
  prepare(object);

  let head = "";
  for (let i = 0; i < 8; i++) head += hex(object.add(i).readU8(), 2);
  for (let i = 0x18; i < 0x20; i++) head += hex(object.add(i).readU8(), 2);
  let unitBytes = "";
  if (current.unit) for (let i = 0; i < 5; i++) {
    unitBytes += hex(current.unit.add(0x18 + i).readU8(), 2);
  }
  let actionBytes = "";
  for (let i = 0x15; i <= 0x25; i++) actionBytes += hex(current.action.add(i).readU8(), 2);
  return "case=" + row.name + "|object=" + head + "|unit=" +
      identity(current.unit, unitBase, 0x24) + ":" + unitBytes + "|action=" +
      identity(current.action, actionBase, 0x48) + ":" + actionBytes + "|trace=" + trace;
}

try { send({rows: vectors.map(snapshot), done: true}); }
catch (error) { send({error: String(error && error.stack || error)}); }
