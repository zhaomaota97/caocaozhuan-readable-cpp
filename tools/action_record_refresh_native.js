const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
let current = null;
let events = "";
let receiver = null;
let selectedRecord = null;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, "0"); }
function pointerValue(pointer) {
  return pointer.isNull() ? 0 : parseInt(pointer.toString(), 16) >>> 0;
}
function event(text) { events += text + ";"; }

function makeThiscallCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = argumentCount - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x83, 0xc4, (argumentCount + 1) * 4, 0xc9);
  if (argumentCount === 0) code.push(0xc3);
  else code.push(0xc2, argumentCount * 4, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + argumentCount * 3).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

function install(va, callback, argumentCount) {
  Interceptor.replace(address(va),
                      makeThiscallCallbackWrapper(callback, argumentCount));
}

const controllerField = new NativeCallback(nested => {
  event("field20:" + (pointerValue(nested) === 0x60606060 ? "1" : "0") +
        ":33333333");
  return 0x33333333;
}, "uint", ["pointer"], "mscdecl");

const evaluate = new NativeCallback((controller, action) => {
  const value = (current.evaluateBias + action) >>> 0;
  event("evaluate:" + hex32(pointerValue(controller)) + ":" + hex32(action) +
        ":" + hex32(value));
  return value;
}, "uint", ["pointer", "uint"], "mscdecl");

const notify = new NativeCallback(object => {
  event("notify:" + (object.equals(receiver) ? "1" : "0"));
}, "void", ["pointer"], "mscdecl");

const select = new NativeCallback((object, index) => {
  selectedRecord.writeU8(current.slots[0] & 0xff);
  event("select:" + (object.equals(receiver) ? "1" : "0") + ":" +
        hex32(index) + ":" + hex32(current.slots[0]));
  return selectedRecord;
}, "pointer", ["pointer", "int"], "mscdecl");

const predicate = new NativeCallback((object, index) => {
  event("predicate:" + (object.equals(receiver) ? "1" : "0") + ":" +
        hex32(index) + ":" + hex32(current.predicateResult));
  return current.predicateResult;
}, "uint", ["pointer", "int"], "mscdecl");

const measure = new NativeCallback(entry => {
  const expected = address(0x4a1140 + (current.slots[0] & 0xff) * 0x19);
  event("measure:" + (entry.equals(expected) ? "1" : "0") + ":" +
        hex32(current.measure));
  return current.measure;
}, "uint", ["pointer"], "mscdecl");

const currentValue = new NativeCallback(object => {
  event("current:" + (object.equals(address(0x4b0770)) ? "1" : "0") + ":" +
        hex32(current.currentValue));
  return current.currentValue;
}, "uint", ["pointer"], "mscdecl");

keepAlive.push(controllerField, evaluate, notify, select, predicate, measure,
               currentValue);
install(0x472f30, controllerField, 0);
install(0x407907, evaluate, 1);
install(0x46403f, notify, 0);
install(0x463f9c, select, 1);
install(0x467146, predicate, 1);
install(0x40e070, measure, 0);
install(0x40e1d0, currentValue, 0);
Interceptor.flush();

const refresh = new NativeFunction(
    address(0x46871c), "void", ["pointer"], "thiscall");
const affordable = new NativeFunction(
    address(0x468877), "uint", ["pointer", "int"], "thiscall");
keepAlive.push(refresh, affordable);
selectedRecord = Memory.alloc(4);

function snapshot(vector) {
  current = vector;
  events = "";
  receiver = Memory.alloc(0x100);
  receiver.writeByteArray(Array(0x100).fill(0));
  receiver.add(0x50).writeU32(0x60606060);
  for (let index = 0; index < 16; index += 1) {
    const offset = 0x54 + index * 8;
    receiver.add(offset).writeU8(vector.slots[index] & 0xff);
    receiver.add(offset + 4).writeU32((0xa1000000 + index) >>> 0);
  }
  let result = 0;
  if (vector.function === 0x46871c) refresh(receiver);
  else result = affordable(receiver, vector.index | 0);
  let cache = "";
  if (vector.function === 0x46871c) {
    cache = vector.slots.map((_slot, index) =>
        hex32(receiver.add(0x54 + index * 8 + 4).readU32())).join(",");
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events + " cache=" + cache;
}

send({done: true, rows: vectors.map(snapshot)});
