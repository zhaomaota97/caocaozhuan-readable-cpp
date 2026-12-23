const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const record = Memory.alloc(0x40);
const classTexts = [];
let current = null;
let events = "";
let bandCalls = 0;

function address(va) { return moduleBase.add(va - 0x400000); }
function u32(value) {
  return typeof value === "number" ? value >>> 0 : value.toUInt32();
}
function h8(value) { return (u32(value) & 0xff).toString(16).padStart(2, "0"); }
function h32(value) { return u32(value).toString(16).padStart(8, "0"); }
function event(value) {
  if (events.length !== 0) events += "|";
  events += value;
}
function writeText(target, text) {
  const bytes = [];
  for (let index = 0; index < text.length; index++) {
    bytes.push(text.charCodeAt(index) & 0xff);
  }
  bytes.push(0);
  target.writeByteArray(bytes);
}
function fakeWindow(control) { return ptr(0x70000000 + (control & 0xffff)); }
function fakeControl(window) { return (u32(window) - 0x70000000) >>> 0; }

function loadRecord(destination, unitIndex) {
  event("L:" + h32(unitIndex));
  writeText(destination, "resource-" + h32(unitIndex));
}
function setText(_dialog, control, text) {
  event("T:" + h32(control) + ":" +
        (u32(text) === 0 ? "<null>" : text.readUtf8String()));
  return 1;
}
function getItem(_dialog, control) {
  event("G:" + h32(control));
  return fakeWindow(control);
}
function showWindow(window, command) {
  event("W:" + h32(fakeControl(window)) + ":" + (command | 0));
  return 1;
}
function setInteger(_dialog, control, value, signedValue) {
  event("I:" + h32(control) + ":" + h32(value) + ":" + (signedValue | 0));
  return 1;
}
function enableWindow(window, enabled) {
  event("E:" + h32(fakeControl(window)) + ":" + (enabled | 0));
  return 1;
}
function nestedBand(_record) {
  event("B:" + bandCalls + ":" + h32(current.nested_band));
  bandCalls += 1;
  return current.nested_band >>> 0;
}
function stateClass(_record) {
  event("C:" + h8(current.class_index));
  return current.class_index & 0xff;
}
function actionCost(_record) {
  event("M:" + h32(current.measured_cost));
  return current.measured_cost >>> 0;
}
function formatDetail(output, unitIndex, quantity) {
  const text = "detail-" + h32(unitIndex) + "-" + h8(quantity);
  event("D:" + text);
  writeText(output, text);
}
function formatUnit(output, unitIndex) {
  const text = "unit-label-" + h32(unitIndex);
  event("U:" + text);
  writeText(output, text);
}
function availability(_record) {
  event("A:" + h8(current.availability));
  return current.availability & 0xff;
}
function skillAvailable(row, level) {
  const index = ((u32(row) - u32(address(0x4abfa0))) / 0x1b) >>> 0;
  const enabled = (current.skill_pattern + index * 17) & 1;
  event("P:" + h8(index) + ":" + h8(level) + ":" + h8(enabled));
  return enabled & 0xff;
}

const callbacks = [
  new NativeCallback(loadRecord, "void", ["pointer", "uint"], "mscdecl"),
  new NativeCallback(setText, "int", ["pointer", "int", "pointer"], "stdcall"),
  new NativeCallback(getItem, "pointer", ["pointer", "int"], "stdcall"),
  new NativeCallback(showWindow, "int", ["pointer", "int"], "stdcall"),
  new NativeCallback(setInteger, "int",
                     ["pointer", "int", "uint", "int"], "stdcall"),
  new NativeCallback(enableWindow, "int", ["pointer", "int"], "stdcall"),
  new NativeCallback(nestedBand, "uint", ["pointer"], "thiscall"),
  new NativeCallback(stateClass, "uchar", ["pointer"], "thiscall"),
  new NativeCallback(actionCost, "uint", ["pointer"], "thiscall"),
  new NativeCallback(formatDetail, "void",
                     ["pointer", "uint", "uchar"], "mscdecl"),
  new NativeCallback(formatUnit, "void", ["pointer", "uint"], "mscdecl"),
  new NativeCallback(availability, "uchar", ["pointer"], "thiscall"),
  new NativeCallback(skillAvailable, "uchar",
                     ["pointer", "uint"], "thiscall")
];
keepAlive.push(...callbacks);

function replaceImport(rva, replacement) {
  moduleBase.add(rva).writePointer(replacement);
}
replaceImport(__SET_TEXT_IAT__, callbacks[1]);
replaceImport(__GET_ITEM_IAT__, callbacks[2]);
replaceImport(__SHOW_WINDOW_IAT__, callbacks[3]);
replaceImport(__SET_INT_IAT__, callbacks[4]);
replaceImport(__ENABLE_WINDOW_IAT__, callbacks[5]);
Interceptor.replace(address(0x40bf56), callbacks[0]);
Interceptor.replace(address(0x40c74c), callbacks[6]);
Interceptor.replace(address(0x40c63a), callbacks[7]);
Interceptor.replace(address(0x40e070), callbacks[8]);
Interceptor.replace(address(0x462005), callbacks[9]);
Interceptor.replace(address(0x462174), callbacks[10]);
Interceptor.replace(address(0x41ddf0), callbacks[11]);
Interceptor.replace(address(0x4095c0), callbacks[12]);
Interceptor.flush();

const fill = new NativeFunction(
    address(0x40c843), "void",
    ["pointer", "pointer", "uint", "uint", "uint"], "thiscall");
keepAlive.push(fill);

for (let index = 0; index < 11; index++) {
  const text = Memory.alloc(16);
  writeText(text, "class-" + index);
  classTexts.push(text);
  address(0x48bc20 + index * 4).writePointer(text);
}

function snapshot(vector) {
  current = vector;
  events = "";
  bandCalls = 0;
  address(0x492e28).writeU8(0);
  address(0x492e2c).writeU8(0);
  writeText(address(0x48b284), "---");

  record.writeByteArray(new Uint8Array(0x40));
  writeText(record, "unit-" + h32(vector.unit_index));
  record.add(0x11).writeU8(vector.level);
  record.add(0x12).writeU8(vector.cost_byte);
  record.add(0x17).writeU8(vector.availability);

  fill(record, fakeWindow(0), vector.unit_index, vector.quantity,
       0xdeadbeef);
  return vector.name + "|" + events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: String(error.stack || error) + " vector=" +
        (current && current.name) + " events=" + events});
}
