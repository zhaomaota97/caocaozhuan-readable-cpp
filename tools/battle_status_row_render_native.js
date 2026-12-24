const vectors = __VECTORS__;
const imports = __IMPORTS__;
const moduleBase = Process.getModuleByName("Ekd5.exe").base;
const keepAlive = [];
const heroSource = Memory.allocUtf8String("Hero");
const classSource = Memory.allocUtf8String("Caval");
let current = null;
let events = "";

function address(rva) {
  return moduleBase.add(rva - 0x400000);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, "0");
}

function event(value) {
  events += value;
}

function lookup(map, key, fallback) {
  const text = String(key >>> 0);
  return Object.prototype.hasOwnProperty.call(map, text) ? map[text] : fallback;
}

function copyOutput(output, text) {
  const bytes = [];
  for (let index = 0; index < text.length && index < 31; index += 1) {
    bytes.push(text.charCodeAt(index) & 0xff);
  }
  const target = ptr(output);
  for (let index = 0; index < bytes.length; index += 1) {
    target.add(index).writeU8(bytes[index]);
  }
  target.add(bytes.length).writeU8(0);
  return bytes.length;
}

const resolveRecord = new NativeCallback((object, actionIndex) => {
  event("r:" + hex8(actionIndex) + "/");
  return current.recordIndex >>> 0;
}, "uint", ["pointer", "int"], "thiscall");

const prepareRow = new NativeCallback((object, row) => {
  event("p/");
}, "void", ["pointer", "pointer"], "thiscall");

const unitName = new NativeCallback(record => {
  const offset = record.sub(address(0x004af4c0)).toUInt32();
  event("n:" + hex8(offset) + "/");
  return heroSource;
}, "pointer", ["pointer"], "thiscall");

const iconIndex = new NativeCallback(record => {
  event("i/");
  return current.icon & 0xff;
}, "uchar", ["pointer"], "thiscall");

const classIndex = new NativeCallback(record => {
  event("c/");
  return current.classIndex & 0xff;
}, "uchar", ["pointer"], "thiscall");

const virtual54 = new NativeCallback(object => {
  event("v54/");
  return current.virtual54 >>> 0;
}, "uint", ["pointer"], "thiscall");

const virtual20 = new NativeCallback((object, argument) => {
  event("v20:" + hex8(argument) + "/");
  return current.virtual20 >>> 0;
}, "uint", ["pointer", "uint"], "thiscall");

const statusValue = new NativeCallback(record => {
  event("s/");
  return current.status & 0xff;
}, "uchar", ["pointer"], "thiscall");

const setTextColor = new NativeCallback((deviceContext, color) => {
  event("tc:" + hex8(color) + "/");
  return 0x00112233;
}, "uint", ["pointer", "uint"], "stdcall");

const imageListDraw = new NativeCallback((imageList, index, deviceContext,
    x, y, flags) => {
  event("id:" + hex8(imageList.toUInt32()) + ":" + hex8(index) + ":" +
        hex8(deviceContext.toUInt32()) + ":" + hex8(x) + ":" +
        hex8(y) + ":" + hex8(flags) + "/");
  return 1;
}, "int", ["pointer", "int", "pointer", "int", "int", "uint"], "stdcall");

const drawText = new NativeCallback((object, row, text, rectangle, flags) => {
  const textValue = ptr(text).readCString();
  let encoded = "";
  for (let index = 0; index < textValue.length; index += 1) {
    encoded += (textValue.charCodeAt(index) & 0xff).toString(16).padStart(2, "0");
  }
  const rect = ptr(rectangle);
  event("d:" + encoded + ":" + hex8(flags) + ":" +
        hex8(rect.readS32()) + ":" + hex8(rect.add(4).readS32()) + ":" +
        hex8(rect.add(8).readS32()) + ":" + hex8(rect.add(12).readS32()) + "/");
}, "void", ["pointer", "pointer", "pointer", "pointer", "uint"], "thiscall");

const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  if (message === 0x1019) {
    const row = wparam >>> 0;
    const state = ptr(lparam);
    const style = lookup(current.styles, row, 0);
    event("q:" + hex8(row) + ":" + hex8(state.readU32()) + "/");
    state.add(4).writeU32(style);
    return 1;
  }
  if (message === 0x101d) {
    const row = wparam >>> 0;
    event("w:" + hex8(row) + "/");
    return lookup(current.widths, row, 0) | 0;
  }
  if (message === 0x1002) {
    event("il/");
    return current.nullImageList ? 0 : 0x9000;
  }
  throw new Error("unexpected battle-status message " + hex8(message));
}, "int", ["pointer", "uint", "uint", "int"], "stdcall");

keepAlive.push(resolveRecord, prepareRow, unitName, iconIndex, classIndex,
    virtual54, virtual20, statusValue, setTextColor,
    imageListDraw, drawText, sendMessage);

for (const [rva, callback] of [
  [0x00463f9c, resolveRecord],
  [0x0045f710, unitName],
  [0x0041c330, iconIndex],
  [0x0043e320, classIndex],
  [0x00425ad0, statusValue],
  [0x00464d62, drawText],
]) {
  Interceptor.replace(address(rva), callback);
}

function replaceImport(name, callback) {
  const slot = moduleBase.add(imports[name]);
  Memory.protect(slot, Process.pointerSize, "rw-");
  slot.writePointer(callback);
}

replaceImport("SendMessageA", sendMessage);
replaceImport("SetTextColor", setTextColor);
replaceImport("ImageList_Draw", imageListDraw);

const classTable = address(0x0048bd40);
Memory.protect(classTable, 0x400, "rw-");
for (let index = 0; index < 0x100; index += 1) {
  classTable.add(index * 4).writePointer(classSource);
}

const renderRow = new NativeFunction(
    address(0x004655e5), "void", ["pointer", "pointer"], "thiscall");
keepAlive.push(renderRow);

function snapshot(vector) {
  current = Object.assign({}, vector, {
    styles: vector.styles || {},
    widths: vector.widths || {},
  });
  events = "";
  const object = Memory.alloc(0x40);
  const row = Memory.alloc(0x60);
  const vtable = Memory.alloc(0x60);
  const entries = Memory.alloc(0x100);
  for (let index = 0; index < vector.rowCount; index += 1) {
    entries.add(index * 4).writeS32(lookup(vector.kinds, index, 0));
  }
  vtable.add(0x18).writePointer(prepareRow);
  vtable.add(0x20).writePointer(virtual20);
  vtable.add(0x54).writePointer(virtual54);
  object.writePointer(vtable);
  object.add(0x10).writePointer(ptr(0x7000));
  object.add(0x14).writeU8(vector.rowCount & 0xff);
  object.add(0x18).writePointer(entries);
  row.add(0x08).writeS32(vector.actionIndex | 0);
  row.add(0x18).writePointer(ptr(0x6000));
  row.add(0x1c).writeS32(vector.left | 0);
  row.add(0x20).writeS32(vector.top | 0);
  row.add(0x24).writeS32(vector.right | 0);
  row.add(0x28).writeS32(vector.bottom | 0);
  renderRow(object, row);
  return "name=" + vector.name + " events=" + events;
}

send({ done: true, rows: vectors.map(snapshot) });
