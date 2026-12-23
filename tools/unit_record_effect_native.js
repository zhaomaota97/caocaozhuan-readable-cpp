const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const imageMarkers = [Memory.alloc(0x10), Memory.alloc(0x10)];
let current = null;
let trace = "";
let imageCall = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function hex(value, width) { return (value >>> 0).toString(16).padStart(width, "0"); }
function yes(value) { return value ? "1" : "0"; }
function event(text) { if (trace.length) trace += "/"; trace += text; }
function same(pointer, expected) { return pointer.equals(address(expected)); }
function install(va, callback) {
  keepAlive.push(callback);
  Interceptor.replace(address(va), callback);
}

const configurationIsClear = new NativeCallback(function(index) {
  const record = address(0x4a1b68).add(index * 0x48);
  event("clear:" + yes(record.equals(current.record)) + ":" + yes(current.v[3]));
  return current.v[3] ? 1 : 0;
}, "int", ["uint"], "mscdecl");

const readCoordinate = new NativeCallback(function(output, selector) {
  const packed = current.v[8 + selector];
  output.writeU8(packed & 0xff);
  output.add(1).writeU8((packed >>> 8) & 0xff);
  output.add(2).writeU8((packed >>> 16) & 0xff);
  event("coord:" + yes(this.context.ecx.equals(current.record)) + ":" +
      hex(selector, 8) + ":" + hex(packed & 0xffffff, 6));
  return output;
}, "pointer", ["pointer", "uint"], "stdcall");

const clearDirection = new NativeCallback(function(selector) {
  event("direction:" + yes(this.context.ecx.equals(current.record)) + ":" +
      hex(selector & 0xff, 2));
}, "void", ["uint"], "stdcall");

const updateGauge = new NativeCallback(function(packed) {
  const argument = this.context.esp.add(4).readU32();
  event("gauge:" + yes(same(this.context.ecx, 0x4b0770)) + ":" +
      hex(argument & 0xffffff, 6));
}, "void", ["uint"], "stdcall");

const setConfiguration = new NativeCallback(function(value) {
  event("config:" + yes(this.context.ecx.equals(current.record)) + ":" +
      hex(value & 0xff, 2));
}, "void", ["uint"], "stdcall");

const readAmount = new NativeCallback(function() {
  event("amount:" + hex(current.v[4] & 0xff, 2));
  return current.v[4];
}, "uint", [], "mscdecl");

const addClamped = new NativeCallback(function(value, amount, limit) {
  event("add:" + hex(value, 8) + ":" + hex(amount, 8) + ":" +
      hex(limit, 8) + ":" + hex(current.v[5] & 0xff, 2));
  return current.v[5];
}, "uint", ["uint", "uint", "uint"], "mscdecl");

const subtractClamped = new NativeCallback(function(value, amount) {
  event("subtract:" + hex(value, 8) + ":" + hex(amount, 8) + ":" +
      hex(current.v[6] & 0xff, 2));
  return current.v[6];
}, "uint", ["uint", "uint"], "mscdecl");

const selectImage = new NativeCallback(function() {
  const index = imageCall++ & 1;
  event("image:" + yes(same(this.context.ecx, 0x4ae4c8)) + ":" + index);
  return imageMarkers[index];
}, "pointer", [], "stdcall");

function imageIdentity(pointer) {
  if (pointer.equals(imageMarkers[0])) return "0";
  if (pointer.equals(imageMarkers[1])) return "1";
  return "other";
}

const formatText = new NativeCallback(function(format, zero, output) {
  event("format:" + yes(same(format, 0x48bb60)) + ":" + hex(zero, 8) +
      ":" + imageIdentity(output));
}, "void", ["pointer", "uint", "pointer"], "mscdecl");

const appendIdentifier = new NativeCallback(function(output, index, zero) {
  event("identifier:" + imageIdentity(output) + ":" + hex(index, 8) + ":" +
      hex(zero, 8));
}, "void", ["pointer", "uint", "uint"], "mscdecl");

const readClass = new NativeCallback(function() {
  event("class:" + yes(this.context.ecx.equals(current.record)) + ":" +
      hex(current.v[7] & 0xff, 2));
  return current.v[7] & 0xff;
}, "uint", [], "stdcall");

function mutation(label) {
  return new NativeCallback(function(value) {
    event(label + ":" + yes(this.context.ecx.equals(current.record)) + ":" +
        hex(value & 0xff, 2));
  }, "void", ["uint"], "stdcall");
}

const resetStatus = mutation("reset");
const storeAmount = mutation("store-amount");
const storeClass = mutation("store-class");

const setGrowth = new NativeCallback(function(selector, enabled) {
  event("growth:" + yes(this.context.ecx.equals(current.record)) + ":" +
      hex(selector, 8) + ":" + hex(enabled, 8));
}, "void", ["uint", "uint"], "stdcall");

install(0x41a190, configurationIsClear);
install(0x40e030, readCoordinate);
install(0x407dc4, clearDirection);
install(0x40d910, updateGauge);
install(0x40dfb0, setConfiguration);
install(0x40c14f, readAmount);
install(0x47fa89, addClamped);
install(0x47fa9e, subtractClamped);
install(0x40e090, selectImage);
install(0x41b51e, formatText);
install(0x41b606, appendIdentifier);
install(0x406610, readClass);
install(0x40e010, resetStatus);
install(0x4073b8, storeAmount);
install(0x40dff0, storeClass);
install(0x407fe7, setGrowth);

const target = new NativeFunction(address(0x40c28c), "void",
    ["uint", "int", "uint"], "mscdecl");

try {
  const rows = [];
  for (const row of vectors) {
    current = row;
    trace = "";
    imageCall = 0;
    current.record = address(0x4a1b68).add(current.v[0] * 0x48);
    target(current.v[0], current.v[1] | 0, current.v[2]);
    rows.push("case=" + current.name + "|calls=" + trace);
  }
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
