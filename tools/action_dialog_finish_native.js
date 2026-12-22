const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';
let receiver = null;
let receiversBase = null;

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function offset(pointer) { return u32(pointer) - receiversBase.toUInt32(); }

function itemName(pointer) {
  if (pointer.isNull()) return 'null';
  const value = u32(pointer);
  if (value === ((current.item_base + 0x434) >>> 0)) return '434';
  if (value === ((current.item_base + 0x44a) >>> 0)) return '44a';
  for (const control of [0x582, 0x583, 0x584]) {
    if (value === ((current.item_base + control) >>> 0))
      return hex32(control);
  }
  if (value === (current.overlay >>> 0)) return 'overlay';
  if (value === ((current.item_base + 0x1000) >>> 0)) return 'dc';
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

function recordIsClear(index) {
  if (current.predicate_mode === 0) return false;
  if (current.predicate_mode === 1) return index === 0;
  if (current.predicate_mode === 2) return index === 0xad;
  if (current.predicate_mode === 3) return (index & 15) === 0;
  return current.predicate_mode === 4;
}

const getItem = new NativeCallback((dialog, control) => {
  event('get=' + (u32(dialog) === 0x12345678 ? 'dialog' : 'other') + ':' +
        hex32(control));
  return ptr((current.item_base + u32(control)) >>> 0);
}, 'pointer', ['pointer', 'int'], 'stdcall');
const attach = new NativeCallback((holder, window) => {
  event('attach=' + hex32(offset(holder)) + ':' + itemName(window));
}, 'void', ['pointer', 'pointer'], 'mscdecl');
const state = new NativeCallback(() => {
  event('state=00492e14');
  return current.state >>> 0;
}, 'uint', ['pointer'], 'mscdecl');
const image = new NativeCallback((object, value) => {
  event('image=' + hex32(offset(object)) + ':' + hex32(value));
}, 'void', ['pointer', 'uint'], 'mscdecl');
const setParent = new NativeCallback((child, parent) => {
  event('parent=' + itemName(parent) + ':' + itemName(child));
  return ptr(0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const clientRectangle = new NativeCallback((window, rectangle) => {
  rectangle.writeS32(current.left);
  rectangle.add(4).writeS32(current.top);
  rectangle.add(8).writeS32(current.right);
  rectangle.add(12).writeS32(current.bottom);
  event('rect=' + itemName(window) + ':' + hex32(current.left) + ':' +
        hex32(current.top) + ':' + hex32(current.right) + ':' +
        hex32(current.bottom));
  return 1;
}, 'int', ['pointer', 'pointer'], 'mscdecl');
const setPosition = new NativeCallback((window, after, x, y, width, height,
    flags) => {
  event('pos=' + itemName(window) + ':' + itemName(after) + ':' + hex32(x) +
        ':' + hex32(y) + ':' + hex32(width) + ':' + hex32(height) + ':' +
        hex32(flags));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'int', 'int', 'int', 'uint'],
   'stdcall');
const move = new NativeCallback((window, x, y, width, height, repaint) => {
  event('move=' + itemName(window) + ':' + hex32(x) + ':' + hex32(y) + ':' +
        hex32(width) + ':' + hex32(height) + ':' + hex32(repaint));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'int', 'int', 'int'], 'stdcall');
const show = new NativeCallback((window, command) => {
  event('show=' + itemName(window) + ':' + hex32(command));
  return 1;
}, 'int', ['pointer', 'int'], 'stdcall');
const clear = new NativeCallback(index => {
  event('clear=' + hex32(index));
  return recordIsClear(u32(index)) ? 1 : 0;
}, 'uint8', ['uint'], 'mscdecl');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('message=' + itemName(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + (lparam.isNull() ? 'null' : hex32(lparam)));
  return 1;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const notify = new NativeCallback((object, code, window) => {
  event('notify=' + (u32(object) === u32(receiver) ? 'receiver' : 'other') +
        ':' + hex32(code) + ':' + itemName(window));
}, 'void', ['pointer', 'int', 'pointer'], 'mscdecl');
const getDc = new NativeCallback(window => {
  event('dc=' + itemName(window));
  return ptr((current.item_base + 0x1000) >>> 0);
}, 'pointer', ['pointer'], 'stdcall');
const caps = new NativeCallback((dc, index) => {
  event('caps=' + itemName(dc) + ':' + hex32(index));
  return current.caps | 0;
}, 'int', ['pointer', 'int'], 'stdcall');
const muldiv = new NativeCallback((number, numerator, denominator) => {
  event('muldiv=' + hex32(number) + ':' + hex32(numerator) + ':' +
        hex32(denominator));
  return current.row_height | 0;
}, 'int', ['int', 'int', 'int'], 'stdcall');
const releaseDc = new NativeCallback((window, dc) => {
  event('release=' + itemName(window) + ':' + itemName(dc));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');

keepAlive.push(getItem, attach, state, image, setParent, clientRectangle,
               setPosition, move, show, clear, sendMessage, notify, getDc, caps,
               muldiv, releaseDc);
replaceImport('GetDlgItem', getItem);
replaceImport('SetParent', setParent);
replaceImport('SetWindowPos', setPosition);
replaceImport('MoveWindow', move);
replaceImport('ShowWindow', show);
replaceImport('SendMessageA', sendMessage);
replaceImport('GetDC', getDc);
replaceImport('GetDeviceCaps', caps);
replaceImport('MulDiv', muldiv);
replaceImport('ReleaseDC', releaseDc);
Interceptor.replace(address(0x46280a), makeThiscallReplacement(attach, 1));
Interceptor.replace(address(0x45f670), makeThiscallReplacement(state, 0));
Interceptor.replace(address(0x46337d), makeThiscallReplacement(image, 1));
Interceptor.replace(address(0x461b6a), clientRectangle);
Interceptor.replace(address(0x41a190), clear);
Interceptor.replace(address(0x469ecb), makeThiscallReplacement(notify, 2));

const finish = new NativeFunction(address(0x469c60), 'void', ['pointer'],
                                  'thiscall');
keepAlive.push(finish);

function snapshot(vector) {
  current = vector;
  events = '';
  receiver = Memory.alloc(0x700);
  receiversBase = receiver;
  receiver.writeByteArray(new Array(0x700).fill(0xa5));
  receiver.add(4).writeU32(0x12345678);

  const overlayGlobal = address(0x4b600c);
  const widthGlobal = address(0x4868e8);
  const heightGlobal = address(0x4868ec);
  Memory.protect(overlayGlobal, 4, 'rw-');
  Memory.protect(widthGlobal, 8, 'rw-');
  overlayGlobal.writeU32(vector.overlay >>> 0);
  widthGlobal.writeU32(vector.width >>> 0);
  heightGlobal.writeU32(vector.height >>> 0);
  finish(receiver);
  return events;
}

try {
  send({done: true, rows: vectors.map(snapshot)});
} catch (error) {
  send({error: error.stack || String(error)});
}
