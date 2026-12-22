const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';
let receiver = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function itemValue(index) {
  const base = (current.item_base + (index === 0 ? 0x58e : 0x58f)) >>> 0;
  if (current.item_mode === 1) return (current.item_base + 0x58e) >>> 0;
  if (current.item_mode === 2 && index === 0) return 0;
  if (current.item_mode === 3 && index === 1) return 0;
  return base;
}

function itemName(pointer) {
  if (pointer.isNull()) return 'null';
  const value = u32(pointer);
  if (value === ((current.item_base + 0x58e) >>> 0)) return '58e';
  if (value === ((current.item_base + 0x58f) >>> 0)) return '58f';
  if (value === (current.device_context >>> 0)) return 'dc';
  return hex32(value);
}

function makeThiscallReplacement(callback, externalArguments) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = externalArguments - 1; index >= 0; index -= 1)
    code.push(0xff, 0x75, 8 + index * 4);
  code.push(0x51, 0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (externalArguments + 1) * 4, 0xc9);
  if (externalArguments === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}

function replaceImport(name, callback) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const getItem = new NativeCallback((dialog, control) => {
  event('get=' + (u32(dialog) === 0x12345678 ? 'dialog' : 'other') + ':' +
        hex32(control));
  return ptr(itemValue(control === 0x58e ? 0 : 1));
}, 'pointer', ['pointer', 'int'], 'stdcall');
const enabled = new NativeCallback(() => {
  event('enabled=' + hex32(current.enabled));
  return current.enabled | 0;
}, 'int', ['pointer'], 'stdcall');
const clientRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(current.top);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(current.bottom);
  event('client=' + itemName(window) + ':' + hex32(current.left) + ':' +
        hex32(current.top) + ':' + hex32(current.right) + ':' +
        hex32(current.bottom));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const render = new NativeCallback((block, dc, rectangle, text, mode) => {
  event('render=' + hex32(u32(block) - u32(receiver)) + ':' + itemName(dc) +
        ':' + hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + itemName(text) + ':' +
        hex32(mode));
}, 'void', ['pointer', 'pointer', 'pointer', 'pointer', 'uint'], 'mscdecl');

keepAlive.push(getItem, enabled, clientRectangle, render);
replaceImport('GetDlgItem', getItem);
replaceImport('IsWindowEnabled', enabled);
replaceImport('GetClientRect', clientRectangle);
Interceptor.replace(address(0x46146f), makeThiscallReplacement(render, 4));
Interceptor.flush();

const drawDetail = new NativeFunction(
    address(0x46a6ae), 'void', ['pointer', 'pointer', 'pointer'], 'thiscall');
keepAlive.push(drawDetail);

function selectedWindow() {
  if (current.window_mode === 1) return ptr(itemValue(1));
  if (current.window_mode === 2) return ptr(0x44440000);
  return ptr(itemValue(0));
}

function snapshot(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x100);
  receiver.writeByteArray(new Array(0x100).fill(0xa5));
  receiver.add(4).writeU32(0x12345678);
  drawDetail(receiver, ptr(current.device_context), selectedWindow());
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
