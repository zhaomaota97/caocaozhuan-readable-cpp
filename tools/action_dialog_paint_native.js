const vectors = __VECTORS__;
const iat = __IAT__;
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
const keepAlive = [];
let current = null;
let events = '';

const receiver = Memory.alloc(0x100);
const dialog = Memory.alloc(0x40);
const list = Memory.alloc(0x40);
const deviceContext = Memory.alloc(0x40);
const record = Memory.alloc(0x80);
const recordText = Memory.alloc(0x20);
const drawItem = Memory.alloc(0x40);
const region = Memory.alloc(0x20);
const brush = Memory.alloc(0x20);
const whitePen = Memory.alloc(0x20);
const silverPen = Memory.alloc(0x20);
const originalObject = Memory.alloc(0x20);

function address(rva) { return moduleBase.add(rva - 0x400000); }
function u32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}
function hex32(value) { return u32(value).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }
function same(left, right) { return u32(left) === u32(right); }

function pointerName(pointer) {
  if (pointer.isNull()) return 'null';
  if (same(pointer, receiver)) return 'receiver';
  if (same(pointer, address(0x4b66a8))) return 'normal-resource';
  if (same(pointer, address(0x4b67b4))) return 'selected-resource';
  if (same(pointer, list)) return 'list';
  if (same(pointer, deviceContext)) return 'dc';
  if (same(pointer, record)) return 'record';
  if (same(pointer, recordText)) return 'record-text';
  if (same(pointer, region)) return 'region';
  if (same(pointer, brush)) return 'brush';
  if (same(pointer, whitePen)) return 'white-pen';
  if (same(pointer, silverPen)) return 'silver-pen';
  if (same(pointer, originalObject)) return 'other';
  if (same(pointer, dialog)) return 'dialog';
  return 'other';
}

function resourceName(pointer) {
  if (same(pointer, address(0x4b66a8))) return 'normal';
  if (same(pointer, address(0x4b67b4))) return 'selected';
  return 'other';
}

function makeMethodWrapper(callback, stackArgumentCount) {
  const code = [0x55, 0x89, 0xe5];
  for (let index = stackArgumentCount - 1; index >= 0; index -= 1) {
    code.push(0xff, 0x75, 8 + index * 4);
  }
  code.push(0x51, 0xe8, 0, 0, 0, 0);
  const nextOffset = code.length;
  code.push(0x83, 0xc4, (stackArgumentCount + 1) * 4, 0xc9);
  if (stackArgumentCount === 0) code.push(0xc3);
  else code.push(0xc2, 0, 0);
  const stub = Memory.alloc(64);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + stackArgumentCount * 3).writeS32(
      callback.sub(stub.add(nextOffset)).toInt32());
  if (stackArgumentCount !== 0) {
    stub.add(code.length - 2).writeU16(stackArgumentCount * 4);
  }
  keepAlive.push(stub);
  return stub;
}

function installMethod(rva, callback, stackArgumentCount) {
  Interceptor.replace(address(rva),
      makeMethodWrapper(callback, stackArgumentCount));
}

function replaceImport(name, callback) {
  const slot = moduleBase.add(iat[name]);
  Memory.protect(slot, Process.pointerSize, 'rw-');
  slot.writePointer(callback);
}

const initialize = new NativeCallback((resource, width, height) => {
  event('init=' + resourceName(resource) + ':' + hex32(width) + ':' + hex32(height));
  return resource;
}, 'pointer', ['pointer', 'uint', 'uint'], 'mscdecl');
const globalMode = new NativeCallback(object => {
  event('mode=' + hex32(object));
  return current.global_mode;
}, 'uint', ['pointer'], 'mscdecl');
const registerExit = new NativeCallback(callback => {
  event('register-exit');
  return 0;
}, 'int', ['uint'], 'mscdecl');
const getItem = new NativeCallback((owner, control) => {
  event('item=' + pointerName(owner) + ':' + hex32(control));
  return list;
}, 'pointer', ['pointer', 'int'], 'stdcall');
const sendMessage = new NativeCallback((window, message, wparam, lparam) => {
  event('message=' + pointerName(window) + ':' + hex32(message) + ':' +
        hex32(wparam) + ':' + (lparam.isNull() ? 'null' : 'pointer'));
  if (message === 0x152) {
    lparam.writeS32(current.list_left);
    lparam.add(4).writeS32(current.list_top);
    lparam.add(8).writeS32(current.right);
    lparam.add(12).writeS32(current.bottom);
    return 1;
  }
  if (message === 0x157) return current.hover_message | 0;
  if (message === 0x15b) return current.item_height | 0;
  if (message === 0x154) return current.header_height | 0;
  if (message === 0x148) {
    lparam.writePointer(record);
    return current.record_result | 0;
  }
  return 0;
}, 'int', ['pointer', 'uint', 'uint', 'pointer'], 'stdcall');
const getCursor = new NativeCallback(point => {
  point.writeS32(current.cursor_x);
  point.add(4).writeS32(current.cursor_y);
  event('cursor=' + hex32(current.cursor_x) + ':' + hex32(current.cursor_y));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const contains = new NativeCallback((rectangle, x, y) => {
  event('point=' + hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + hex32(x) + ':' + hex32(y));
  return current.inside | 0;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');
const enabled = new NativeCallback(() => {
  event('enabled=' + hex32(current.enabled));
  return current.enabled | 0;
}, 'int', ['pointer'], 'stdcall');
const palette = new NativeCallback((object, dc, foreground) => {
  event('palette=' + (same(object, address(0x492e08)) ? 'palette' : 'other') +
        ':' + pointerName(dc) + ':' + hex32(foreground));
}, 'void', ['pointer', 'pointer', 'int'], 'mscdecl');
const createRegion = new NativeCallback(rectangle => {
  event('region=' + hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()));
  return region;
}, 'pointer', ['pointer'], 'stdcall');
const selectClip = new NativeCallback((dc, object) => {
  event('clip=' + pointerName(dc) + ':' + pointerName(object));
  return 1;
}, 'int', ['pointer', 'pointer'], 'stdcall');
const drawTiled = new NativeCallback((resource, dc, color, rectangle, point, mode) => {
  event('tile=' + resourceName(resource) + ':' + hex32(color) + ':' +
        hex32(rectangle.readS32()) + ':' + hex32(rectangle.add(4).readS32()) +
        ':' + hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + hex32(point.readS32()) +
        ':' + hex32(point.add(4).readS32()) + ':' + hex32(mode) + ':' +
        pointerName(dc));
  return current.tile_result;
}, 'uint', ['pointer', 'pointer', 'uint', 'pointer', 'pointer', 'int'], 'mscdecl');
const createBrush = new NativeCallback(color => {
  event('brush=' + hex32(color));
  return brush;
}, 'pointer', ['uint'], 'stdcall');
const fillRectangle = new NativeCallback((dc, rectangle, object) => {
  event('fill=' + pointerName(dc) + ':' + hex32(rectangle.readS32()) + ':' +
        hex32(rectangle.add(4).readS32()) + ':' +
        hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + pointerName(object));
  return 1;
}, 'int', ['pointer', 'pointer', 'pointer'], 'stdcall');
const deleteObject = new NativeCallback(object => {
  event('delete=' + pointerName(object));
  return 1;
}, 'int', ['pointer'], 'stdcall');
const length = new NativeCallback(text => {
  const value = u32(text) === 0x486bf0 ? 2 : u32(text) === 0x486ab8 ? 3 : 0;
  event('length=' + hex32(text) + ':' + hex32(value));
  return value;
}, 'uint', ['pointer'], 'mscdecl');
const extent = new NativeCallback((dc, text, count, size) => {
  const label = u32(text) === 0x486bf0 ? 'first' :
      u32(text) === 0x486ab8 ? 'second' : 'other';
  const width = label === 'first' ? 25 : label === 'second' ? 19 : count;
  size.writeS32(width);
  size.add(4).writeS32(13);
  event('extent=' + label + ':' + hex32(count) + ':' + hex32(width) + ':' +
        hex32(13) + ':' + pointerName(dc));
  return 1;
}, 'int', ['pointer', 'pointer', 'int', 'pointer'], 'stdcall');
const extractText = new NativeCallback(source => {
  event('extract=' + pointerName(source));
  return recordText;
}, 'pointer', ['pointer'], 'thiscall');
const drawText = new NativeCallback((dc, text, count, rectangle, flags,
    textColor, shadowColor, parameters) => {
  const classPointer = address(0x48bea8).add((current.class_index & 0xff) * 4);
  const label = same(text, classPointer) ? 'class' :
      same(text, recordText) ? 'record' : 'other';
  event('text=' + label + ':' + hex32(count) + ':' +
        hex32(rectangle.readS32()) + ':' + hex32(rectangle.add(4).readS32()) +
        ':' + hex32(rectangle.add(8).readS32()) + ':' +
        hex32(rectangle.add(12).readS32()) + ':' + hex32(flags) + ':' +
        hex32(textColor) + ':' + hex32(shadowColor) + ':' +
        pointerName(parameters) + ':' + pointerName(dc));
}, 'void', ['pointer', 'pointer', 'int', 'pointer', 'uint', 'uint', 'uint',
            'pointer'], 'mscdecl');
const recordClass = new NativeCallback(source => {
  event('class=' + pointerName(source));
  return current.class_index & 0xff;
}, 'uint', ['pointer'], 'thiscall');
const recordCondition = new NativeCallback(source => {
  event('condition=' + pointerName(source));
  return current.condition & 0xff;
}, 'uint', ['pointer'], 'thiscall');
const threshold = new NativeCallback((classIndex, value) => {
  event('threshold=' + hex32(classIndex) + ':' + hex32(value));
  return current.qualified;
}, 'uint', ['uint', 'uint'], 'mscdecl');
const createPen = new NativeCallback((style, width, color) => {
  event('pen=' + hex32(style) + ':' + hex32(width) + ':' + hex32(color));
  return color === 0xffffff ? whitePen : silverPen;
}, 'pointer', ['int', 'int', 'uint'], 'stdcall');
const selectObject = new NativeCallback((dc, object) => {
  event('select=' + pointerName(dc) + ':' + pointerName(object));
  return originalObject;
}, 'pointer', ['pointer', 'pointer'], 'stdcall');
const moveTo = new NativeCallback((dc, x, y, previous) => {
  event('move=' + pointerName(dc) + ':' + hex32(x) + ':' + hex32(y) + ':' +
        pointerName(previous));
  return 1;
}, 'int', ['pointer', 'int', 'int', 'pointer'], 'stdcall');
const lineTo = new NativeCallback((dc, x, y) => {
  event('line=' + pointerName(dc) + ':' + hex32(x) + ':' + hex32(y));
  return 1;
}, 'int', ['pointer', 'int', 'int'], 'stdcall');

installMethod(0x40ac82, initialize, 2);
installMethod(0x40b0b8, globalMode, 0);
Interceptor.replace(address(0x481100), registerExit);
replaceImport('GetDlgItem', getItem);
replaceImport('SendMessageA', sendMessage);
replaceImport('GetCursorPos', getCursor);
replaceImport('PtInRect', contains);
replaceImport('IsWindowEnabled', enabled);
installMethod(0x40b540, palette, 2);
replaceImport('CreateRectRgnIndirect', createRegion);
replaceImport('SelectClipRgn', selectClip);
installMethod(0x40ad27, drawTiled, 5);
replaceImport('CreateSolidBrush', createBrush);
replaceImport('FillRect', fillRectangle);
replaceImport('DeleteObject', deleteObject);
Interceptor.replace(address(0x4813c0), length);
replaceImport('GetTextExtentPoint32A', extent);
Interceptor.replace(address(0x407757), extractText);
Interceptor.replace(address(0x47130c), drawText);
Interceptor.replace(address(0x4065d0), recordCondition);
Interceptor.replace(address(0x406610), recordClass);
Interceptor.replace(address(0x468c7d), threshold);
replaceImport('CreatePen', createPen);
replaceImport('SelectObject', selectObject);
replaceImport('MoveToEx', moveTo);
replaceImport('LineTo', lineTo);
Interceptor.flush();

const paint = new NativeFunction(address(0x46a1a3), 'uint',
    ['pointer', 'pointer'], 'thiscall');
keepAlive.push(paint);

function snapshot(vector) {
  current = vector;
  events = '';
  receiver.add(4).writePointer(dialog);
  drawItem.writeByteArray(new Array(0x30).fill(0));
  drawItem.add(8).writeU32(0x12345678);
  drawItem.add(16).writeU32(1);
  drawItem.add(20).writePointer(vector.item_window_match ? list : drawItem);
  drawItem.add(24).writePointer(deviceContext);
  drawItem.add(28).writeS32(vector.left);
  drawItem.add(32).writeS32(vector.top);
  drawItem.add(36).writeS32(vector.right);
  drawItem.add(40).writeS32(vector.bottom);
  address(0x4b68c4).writeU8(vector.flags & 1);
  address(0x48bea8).add((vector.class_index & 0xff) * 4)
      .writePointer(address(0x48bea8).add((vector.class_index & 0xff) * 4));
  const result = paint(receiver, drawItem);
  return events + 'result=' + hex32(result);
}

try {
  send({rows: vectors.map(snapshot), done: true});
} catch (error) {
  send({error: String(error) + '\n' + error.stack});
}
